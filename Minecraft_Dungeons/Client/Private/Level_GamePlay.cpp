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
#include "Camera_Player.h"
#include "Terrain.h"
#include "Layer.h"
#include "InfoInstance.h"
#include "Marker.h"
#include "Chunk.h"



CLevel_GamePlay::CLevel_GamePlay(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID)
	: CLevel{ pDevice, pContext, ENUM_CLASS(eLevelID) }
{

}

HRESULT CLevel_GamePlay::Initialize(void* pArg)
{
	LEVELGAMEPLAY_DESC* pDesc = static_cast<LEVELGAMEPLAY_DESC*>(pArg);
	m_Chunks = *pDesc->pChunks;
	m_Markers = *pDesc->pMarkers;

	// for (CMarker* pMarker : *m_pMarkers) {
	//	SAFE_ADDREF(pMarker);
	// } // 마커는 GameObject가 아니라서 addref 하면 안됨, 레벨에서 안지워주면 안지워짐

	for (CChunk* pChunks : m_Chunks) {
		SAFE_ADDREF(pChunks);
	}

	if (FAILED(Ready_Lights())) {
		return E_FAIL;
	}

	if (FAILED(Ready_Cells())) {
		return E_FAIL;
	}

	if (FAILED(Ready_Layer_Player(LAYER_PLAYER))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Layer_Camera(LAYER_CAMERA))) {
		return E_FAIL;
	}

	if (FAILED(Ready_Layer_UI(LAYER_UI))) {
		return E_FAIL;
	}

	if (FAILED(Ready_Layer_BackGround(LAYER_BACKGROUND))) {
		return E_FAIL;
	}

	if (FAILED(Ready_Layer_Monster(LAYER_MONSTER))) {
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
		//m_pGameInstance->Collide(ENUM_CLASS(COLLIDABLEOBJECT::MONSTER), ENUM_CLASS(COLLIDABLEOBJECT::ALLY_HITBOX));

		//m_pGameInstance->Collide(ENUM_CLASS(COLLIDABLEOBJECT::PLAYER), ENUM_CLASS(COLLIDABLEOBJECT::HOSTILE_HITBOX));
		//m_pGameInstance->Collide(ENUM_CLASS(COLLIDABLEOBJECT::PLAYER), ENUM_CLASS(COLLIDABLEOBJECT::NEUTRAL_HITBOX));
		//m_pGameInstance->Collide(ENUM_CLASS(COLLIDABLEOBJECT::PLAYER), ENUM_CLASS(COLLIDABLEOBJECT::MONSTER));


		//m_pGameInstance->Collide(ENUM_CLASS(COLLIDABLEOBJECT::MONSTER), ENUM_CLASS(COLLIDABLEOBJECT::NEUTRAL_HITBOX));

		//m_pGameInstance->Collide(ENUM_CLASS(COLLIDABLEOBJECT::ENVIRIONMENT), ENUM_CLASS(COLLIDABLEOBJECT::ALLY_HITBOX));
		//m_pGameInstance->Collide(ENUM_CLASS(COLLIDABLEOBJECT::ENVIRIONMENT), ENUM_CLASS(COLLIDABLEOBJECT::NEUTRAL_HITBOX));
		//m_pGameInstance->Collide(ENUM_CLASS(COLLIDABLEOBJECT::ENVIRIONMENT), ENUM_CLASS(COLLIDABLEOBJECT::HOSTILE_HITBOX));

		//m_pGameInstance->Collide(ENUM_CLASS(COLLIDABLEOBJECT::ITEM), ENUM_CLASS(COLLIDABLEOBJECT::NEUTRAL_HITBOX));
		//m_pGameInstance->Collide(ENUM_CLASS(COLLIDABLEOBJECT::ITEM), ENUM_CLASS(COLLIDABLEOBJECT::HOSTILE_HITBOX));

		m_pGameInstance->Refresh_Collider_Manager();
	}

	CInfoInstance::GetInstance()->Update(fTimeDelta);

	if (true == m_pGameInstance->Check_LevelShouldChange()) {
		if (FAILED(m_pGameInstance->Change_Level(CLevel_Loading::Create(m_pDevice, m_pContext, LEVEL::LOADING, LEVEL::WOODS)))) {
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


	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Cells()
{
	m_pCells = m_pGameInstance->Find_Cells(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szMapName[NEXT_LEVEL]));
	CInfoInstance::GetInstance()->Push_Cells(m_pCells);
	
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
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CGamePlayCanvas>(g_iStaticLevel, ENUM_CLASS(LEVEL::GAMEPLAY), LAYER_UI, &UIDesc))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Layer_BackGround(const _wstring& strLayerTag)
{
	vector<CMarker*>::iterator iter = m_Markers.begin();
	for (; iter != m_Markers.end();) {
		if ((*iter)->Compare_UnitCode(3)) {
			(*iter)->ParseToObject(m_pCells);
			iter = m_Markers.erase(iter);
		}
		else {
			iter++;
		}
	}
	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Layer_Camera(const _wstring& strLayerTag)
{
	CCamera_Player::CAMERA_PLAYER_DESC			CameraDesc{};
	CameraDesc.fFovy = XMConvertToRadians(60.0f);
	CameraDesc.fNear = 0.1f;
	CameraDesc.fFar = 500.f;
	CameraDesc.vEye = _float3(0.f, 10.f, -10.f);
	CameraDesc.vAt = _float3(0.f, 0.f, 0.f);
	CameraDesc.fSpeedPerSec = 5.f;
	CameraDesc.fRotationPerSec = XMConvertToRadians(90.f);
	CameraDesc.fMouseSensor = 0.05f;
	CameraDesc.pTarget = (CGameObject*)m_pGameInstance->Get_Layer(ENUM_CLASS(LEVEL::GAMEPLAY), LAYER_PLAYER)->Get_Object_Reverse<CPlayer>();
	CameraDesc.fDistance = 50.f;

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CCamera_Player>(g_iStaticLevel, ENUM_CLASS(LEVEL::GAMEPLAY), strLayerTag, &CameraDesc))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Layer_Player(const _wstring& strLayerTag)
{
	vector<CMarker*>::iterator iter = m_Markers.begin();
	for (; iter != m_Markers.end();) {
		if ((*iter)->Compare_UnitCode(1)) {
			(*iter)->ParseToObject(m_pCells);
			iter = m_Markers.erase(iter);
		}
		else {
			iter++;
		}
	}
	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Layer_Monster(const _wstring& strLayerTag)
{
	vector<CMarker*>::iterator iter = m_Markers.begin();
	for (; iter != m_Markers.end();) {
		if ((*iter)->Compare_UnitCode(2)) {
			(*iter)->ParseToObject(m_pCells);
			iter = m_Markers.erase(iter);
		}
		else {
			iter++;
		}
	}
	{
		CRedStoneMonstrosity* pObject = { nullptr };
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CRedStoneMonstrosity>(g_iStaticLevel, ENUM_CLASS(LEVEL::GAMEPLAY), strLayerTag, nullptr, nullptr, (CGameObject**)&pObject))) {
			return E_FAIL;
		}
		pObject->Set_Target(m_pGameInstance->Get_Layer(ENUM_CLASS(LEVEL::GAMEPLAY), LAYER_PLAYER)->Get_Object<CPlayer>());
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
}
