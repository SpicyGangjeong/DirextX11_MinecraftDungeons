#include "pch.h"
#include "Level_GamePlay.h"
#include "GameInstance.h"
#include "DebugCamera.h"
#include "GamePlayCanvas.h"
#include "Player.h"
#include "RedStoneMonstrosity.h"
#include "Skeleton.h"
#include "Body_Skeleton.h"
#include "Level_Loading.h"
#include "Camera_Gaze.h"
#include "Terrain.h"
#include "Layer.h"
#include "InfoInstance.h"
#include "Marker.h"
#include "Chunk.h"
#include "TriggerBox.h"
#include "SkyBox.h"



CLevel_GamePlay::CLevel_GamePlay(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID)
	: CLevel{ pDevice, pContext, ENUM_CLASS(eLevelID) }
{

}

HRESULT CLevel_GamePlay::Initialize(void* pArg)
{
	CLIENT_LEVEL_DESC* pDesc = static_cast<CLIENT_LEVEL_DESC*>(pArg);
	m_Chunks = *pDesc->pChunks;
	m_Markers = *pDesc->pMarkers;
	m_TriggerBox = *pDesc->pTriggerBox;
	

	// for (CMarker* pMarker : *m_pMarkers) {
	//	SAFE_ADDREF(pMarker);
	// } // 마커는 GameObject가 아니라서 addref 하면 안됨, 레벨에서 안지워주면 안지워짐

	for (CChunk* pChunks : m_Chunks) {
		SAFE_ADDREF(pChunks);
	}
	for (CTriggerBox* pTriggerBox : m_TriggerBox) {
		SAFE_ADDREF(pTriggerBox);
	}

	if (FAILED(Ready_Lights())) {
		return E_FAIL;
	}

	if (FAILED(Ready_Cells())) {
		return E_FAIL;
	}
	if (FAILED(Ready_Markers())) {
		return E_FAIL;
	}
	if (FAILED(Ready_TriggerBox())) {
		return E_FAIL;
	}
	if (FAILED(Ready_Layer_Camera())) {
		return E_FAIL;
	}
	if (FAILED(Ready_Layer_UI(LAYER_UI))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Layer_Effect(LAYER_EFFECT))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CLevel_GamePlay::Initialize()
{
	assert(false);
	return E_FAIL;
}

void CLevel_GamePlay::Update(_float fTimeDelta)
{
	{
		m_pGameInstance->Collide(ENUM_CLASS(COLLIDABLEOBJECT::PLAYER), ENUM_CLASS(COLLIDABLEOBJECT::REGION));


		m_pGameInstance->Collide(ENUM_CLASS(COLLIDABLEOBJECT::MONSTER), ENUM_CLASS(COLLIDABLEOBJECT::ALLY_HITBOX));

		m_pGameInstance->Collide(ENUM_CLASS(COLLIDABLEOBJECT::PLAYER), ENUM_CLASS(COLLIDABLEOBJECT::HOSTILE_HITBOX));
		m_pGameInstance->Collide(ENUM_CLASS(COLLIDABLEOBJECT::PLAYER), ENUM_CLASS(COLLIDABLEOBJECT::NEUTRAL_HITBOX));
		m_pGameInstance->Collide(ENUM_CLASS(COLLIDABLEOBJECT::PLAYER), ENUM_CLASS(COLLIDABLEOBJECT::TRIGGERBOX));
		m_pGameInstance->Collide(ENUM_CLASS(COLLIDABLEOBJECT::PLAYER), ENUM_CLASS(COLLIDABLEOBJECT::ITEM));


		m_pGameInstance->Collide(ENUM_CLASS(COLLIDABLEOBJECT::MONSTER), ENUM_CLASS(COLLIDABLEOBJECT::NEUTRAL_HITBOX));

		m_pGameInstance->Collide(ENUM_CLASS(COLLIDABLEOBJECT::ENVIRIONMENT), ENUM_CLASS(COLLIDABLEOBJECT::ALLY_HITBOX));
		m_pGameInstance->Collide(ENUM_CLASS(COLLIDABLEOBJECT::ENVIRIONMENT), ENUM_CLASS(COLLIDABLEOBJECT::NEUTRAL_HITBOX));
		m_pGameInstance->Collide(ENUM_CLASS(COLLIDABLEOBJECT::ENVIRIONMENT), ENUM_CLASS(COLLIDABLEOBJECT::HOSTILE_HITBOX));

		m_pGameInstance->Collide(ENUM_CLASS(COLLIDABLEOBJECT::ITEM), ENUM_CLASS(COLLIDABLEOBJECT::NEUTRAL_HITBOX));
		m_pGameInstance->Collide(ENUM_CLASS(COLLIDABLEOBJECT::ITEM), ENUM_CLASS(COLLIDABLEOBJECT::HOSTILE_HITBOX));

		m_pGameInstance->Refresh_Collider_Manager();
	}

	CInfoInstance::GetInstance()->Update(fTimeDelta);

	if (m_pGameInstance->Key_Down(DIK_INSERT)) {
		m_pGameInstance->Set_LevelToChange();
	}

	if (true == m_pGameInstance->Check_LevelShouldChange()) {
		if (FAILED(m_pGameInstance->Change_Level(CLevel_Loading::Create(m_pDevice, m_pContext, LEVEL::LOADING, LEVEL::FINAL)))) {
			return;
		}
	}
}

HRESULT CLevel_GamePlay::Render()
{
	SetWindowText(g_hWnd, TEXT("게임플레이레벨입니다"));
	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Lights()
{
	LIGHT_DESC			LightDesc{};

	LightDesc.eType = LIGHT::DIRECTIONAL;
	LightDesc.vDiffuse = _float4(0.8f, 0.8f, 0.8f, 1.f);
	LightDesc.vAmbient = _float4(0.8f, 0.8f, 0.8f, 1.f);
	LightDesc.vSpecular = _float4(1.f, 1.f, 1.f, 1.f);
	LightDesc.vDirection = _float4(1.f, -1.f, 1.f, 0.f);

	if (FAILED(m_pGameInstance->On_Light(NEXT_LEVEL, TEXT("Main_Light"), LightDesc))) {
		return E_FAIL;
	}

	SHADOW_LIGHT_DESC		ShadowDesc{};
	ShadowDesc.vEye			= _float4(50.f, 50.f, -50.f, 1.f);
	ShadowDesc.vAt			= _float4(-10.f, -10.f, 10.f, 1.f);
	ShadowDesc.fFovy		= XMConvertToRadians(120.0f);
	ShadowDesc.fAspect		= static_cast<_float>(g_iWinSizeX) / g_iWinSizeY;
	ShadowDesc.fNear		= 0.1f;
	ShadowDesc.fFar			= 300.f;

	if (FAILED(m_pGameInstance->Ready_Shadow_Light(ShadowDesc))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Cells()
{
	m_pCells = *m_pGameInstance->Find_Cells(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szMapName[NEXT_LEVEL]));
	CInfoInstance::GetInstance()->Push_Cells(&m_pCells);
	
	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Layer_UI(const _wstring& strLayerTag)
{
	CUIObject::UIOBJECT_DESC UIDesc = {};
	UIDesc.fSizeX = (_float)g_iWinSizeX;
	UIDesc.fSizeY = (_float)g_iWinSizeY;
	UIDesc.fX = _float(g_iWinSizeX >> 1);
	UIDesc.fY = _float(g_iWinSizeY >> 1);
	UIDesc.fSpeedPerSec = 5.f;
	UIDesc.fRotationPerSec = XMConvertToRadians(60.f);
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CGamePlayCanvas>(g_iStaticLevel, NEXT_LEVEL, LAYER_UI, &UIDesc))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Layer_Camera()
{
	m_pGameInstance->Bind_Camera(NEXT_LEVEL, TEXT("CAM_TOPVIEW"), true);
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CSkyBox>(g_iStaticLevel, NEXT_LEVEL, LAYER_BACKGROUND))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Markers()
{
	vector<CMarker*>::iterator iter = m_Markers.begin();
	for (; iter != m_Markers.end(); ++iter) {
		if (FAILED((*iter)->Ready(&m_pCells, &m_TriggerBox))) {
			return E_FAIL;
		}
	}
	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_TriggerBox()
{
	vector<CTriggerBox*>::iterator iter = m_TriggerBox.begin();
	for (; iter != m_TriggerBox.end(); ++iter) {
		_string* strBox = (*iter)->ReadBox();
		if (strBox->compare("BEGIN_PLAYER") == 0) {
			(*iter)->OnCollision(nullptr);
			break;
		}
	}
	return S_OK;
}
HRESULT CLevel_GamePlay::Ready_Layer_Effect(const _wstring& strLayerTag)
{

	return S_OK;
}

CLevel_GamePlay* CLevel_GamePlay::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID, void* pArg)
{
	CLevel_GamePlay* pInstance = new CLevel_GamePlay(pDevice, pContext, eLevelID);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CLevel_GamePlay");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CLevel_GamePlay::Free()
{
	__super::Free();

	for (CMarker* pMarker : m_Markers) {
		SAFE_RELEASE(pMarker);
	} m_Markers.clear();
	for (CChunk* pChunks : m_Chunks) {
		SAFE_RELEASE(pChunks);
	} m_Chunks.clear();
	for (CTriggerBox* pTrigger : m_TriggerBox) {
		SAFE_RELEASE(pTrigger);
	} m_TriggerBox.clear();
}
