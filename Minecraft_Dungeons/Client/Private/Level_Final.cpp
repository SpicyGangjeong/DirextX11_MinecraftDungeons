#include "pch.h"
#include "Level_Final.h"
#include "GameInstance.h"
#include "GamePlayCanvas.h"
#include "Player.h"
#include "RedStoneMonstrosity.h"
#include "SkyBox.h"
#include "Level_Loading.h"
#include "Camera_Gaze.h"
#include "Layer.h"
#include "InfoInstance.h"
#include "Marker.h"
#include "Chunk.h"
#include "TriggerBox.h"



CLevel_Final::CLevel_Final(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID)
	: CLevel{ pDevice, pContext, ENUM_CLASS(eLevelID) }
{

}

HRESULT CLevel_Final::Initialize(void* pArg)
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
	if (FAILED(Ready_Layer_UI(LAYER_UI))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Layer_Effect(LAYER_EFFECT))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CLevel_Final::Initialize()
{
	assert(false);
	return E_FAIL;
}

void CLevel_Final::Update(_float fTimeDelta)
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

	if (m_pGameInstance->Key_Down(DIK_K)) {
		if (SUCCEEDED(m_pGameInstance->Change_Level(CLevel_Loading::Create(m_pDevice, m_pContext, LEVEL::LOADING, LEVEL::RESTART)))) {
			return;
		}
	}

	if (m_pGameInstance->Key_Down(DIK_INSERT)) {
		m_pGameInstance->Set_LevelToChange();
	}
	if (true == m_pGameInstance->Check_LevelShouldChange()) {
		if (FAILED(m_pGameInstance->Change_Level(CLevel_Loading::Create(m_pDevice, m_pContext, LEVEL::LOADING, LEVEL::GAMEPLAY)))) {
			return;
		}
	}
}

HRESULT CLevel_Final::Render()
{
	SetWindowText(g_hWnd, TEXT("우드 레벨입니다"));
	return S_OK;
}

HRESULT CLevel_Final::Ready_Lights()
{
	LIGHT_DESC			LightDesc{};

	LightDesc.eType = LIGHT::DIRECTIONAL;
	LightDesc.vDiffuse = _float4(0.8f, 0.8f, 0.8f, 0.f);
	LightDesc.vAmbient = _float4(0.2f, 0.2f, 0.2f, 0.f);
	LightDesc.vSpecular = _float4(0.f, 0.f, 0.f, 0.f);
	LightDesc.vDirection = _float4(1.f, -1.f, 1.f, 0.f);

	if (FAILED(m_pGameInstance->On_Light(NEXT_LEVEL, TEXT("Main_Light"), LightDesc, nullptr))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CLevel_Final::Ready_Cells()
{
	m_pCells = *m_pGameInstance->Find_Cells(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szMapName[NEXT_LEVEL]));
	CInfoInstance::GetInstance()->Push_Cells(&m_pCells);

	return S_OK;
}

HRESULT CLevel_Final::Ready_Markers()
{
	vector<CMarker*>::iterator iter = m_Markers.begin();
	for (; iter != m_Markers.end(); ++iter) {
		if (FAILED((*iter)->Ready(&m_pCells, &m_TriggerBox))) {
			return E_FAIL;
		}
	}
	return S_OK;
}

HRESULT CLevel_Final::Ready_TriggerBox()
{
	const _char* szStartTriggerBox = "BEGIN_PLAYER";

	if (true == CInfoInstance::GetInstance()->IsRestartable()) {
		szStartTriggerBox = CInfoInstance::GetInstance()->Get_RestartPosition();
	}
	{
		vector<CTriggerBox*>::iterator iter = m_TriggerBox.begin();
		for (; iter != m_TriggerBox.end(); ++iter) {
			if ((*iter)->ReadBox()->compare(szStartTriggerBox) == 0) {
				(*iter)->OnCollision(nullptr);
				break;
			}
		}
	}
	return S_OK;

}
HRESULT CLevel_Final::Ready_Layer_UI(const _wstring& strLayerTag)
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
HRESULT CLevel_Final::Ready_Layer_Camera()
{
	m_pGameInstance->Bind_Camera(CURRENT_LEVEL, TEXT("CAM_TOPVIEW"), true);
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CSkyBox>(g_iStaticLevel, CURRENT_LEVEL, LAYER_BACKGROUND))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CLevel_Final::Ready_Layer_Sound()
{
	_uint iSound = SOUND::SD_KIND::BGM_FORGE;
	m_pGameInstance->Sound_Play((SOUND::SD_KIND)iSound, SD_CHANNEL_GROUP::BGM, true, false, 0.3f);
	return S_OK;
}

HRESULT CLevel_Final::Ready_Layer_Effect(const _wstring& strLayerTag)
{

	return S_OK;
}

pair<CLevel*, function<void()>> CLevel_Final::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID, void* pArg)
{
	CLevel_Final* pInstance = new CLevel_Final(pDevice, pContext, eLevelID);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CLevel_Final");
		SAFE_RELEASE(pInstance);
	}


	return { pInstance, [pInstance]() {
		pInstance->Ready_Layer_Sound();
		pInstance->Ready_Layer_Camera(); } };
}

void CLevel_Final::Free()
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
