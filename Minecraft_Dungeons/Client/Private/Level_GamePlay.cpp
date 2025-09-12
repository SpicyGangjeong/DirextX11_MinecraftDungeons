#include "pch.h"
#include "Level_GamePlay.h"
#include "GameInstance.h"
#include "DebugCamera.h"
#include "GamePlayCanvas.h"
#include "Player.h"
#include "RedStoneMonstrosity.h"
#include "Skeleton.h"
#include "Body_Skeleton.h"

#include "Camera_Player.h"
#include "Chunk.h"
#include "Terrain.h"
#include "Layer.h"
#include "InfoInstance.h"



CLevel_GamePlay::CLevel_GamePlay(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID)
	: CLevel{ pDevice, pContext, ENUM_CLASS(eLevelID) }
{

}

HRESULT CLevel_GamePlay::Initialize()
{
	if (FAILED(Ready_Lights())) {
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

	if (FAILED(Ready_Layer_Chunk(LAYER_CHUNK))) {
		return E_FAIL;
	}

	return S_OK;
}

void CLevel_GamePlay::Update(_float fTimeDelta)
{
	CInfoInstance::GetInstance()->Update(fTimeDelta);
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
	CTerrain::TERRAIN_DESC DescTerrain = {};
	DescTerrain.pCells = m_pGameInstance->Find_Cells(TEXT("Level_02"));
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CTerrain>(g_iStaticLevel, ENUM_CLASS(LEVEL::GAMEPLAY), LAYER_CELL, &DescTerrain))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Layer_Chunk(const _wstring& strLayerTag)
{
	if (FAILED(LoadChunksAsBinary())) {
		return E_FAIL;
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
	CameraDesc.fDistance = 10.f;

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CCamera_Player>(g_iStaticLevel, ENUM_CLASS(LEVEL::GAMEPLAY), strLayerTag, &CameraDesc))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Layer_Player(const _wstring& strLayerTag)
{
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CPlayer>(g_iStaticLevel, ENUM_CLASS(LEVEL::GAMEPLAY), strLayerTag))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Layer_Monster(const _wstring& strLayerTag)
{
	{
		CRedStoneMonstrosity* pObject = { nullptr };
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CRedStoneMonstrosity>(g_iStaticLevel, ENUM_CLASS(LEVEL::GAMEPLAY), strLayerTag, nullptr, nullptr, (CGameObject**)&pObject))) {
			return E_FAIL;
		}
		pObject->Set_Target(m_pGameInstance->Get_Layer(ENUM_CLASS(LEVEL::GAMEPLAY), LAYER_PLAYER)->Get_Object<CPlayer>());
	}
	{
		CSkeleton* pObject = { nullptr };
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CSkeleton>(g_iStaticLevel, ENUM_CLASS(LEVEL::GAMEPLAY), strLayerTag, nullptr, nullptr, (CGameObject**)&pObject))) {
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

HRESULT CLevel_GamePlay::LoadChunksAsBinary()
{
	_string temp = m_szMapPath;
	temp.append(m_szMapName);
	temp.append(".bin");
	_wstring wstrPath = CMyTools::ToWstring(temp);
	HANDLE	hFile = CreateFile(wstrPath.c_str(),
		GENERIC_READ, NULL,
		NULL, OPEN_EXISTING,
		FILE_ATTRIBUTE_NORMAL, NULL
	);

	if (hFile == INVALID_HANDLE_VALUE)
	{
		MessageBox(g_hWnd, wstrPath.c_str(), _T(" Load Fail"), MB_OK);
		return E_FAIL;
	}

	DWORD	dwByte(0);

	_uint iSize = {};
	if (!ReadFile(hFile, &iSize, sizeof(_uint), &dwByte, nullptr)) {
		return E_FAIL;
	}
	CChunk::CHUNK_DESC desc = {};
	desc.hFile = hFile;
	desc.dwByte = &dwByte;
	for (_uint i = 0; i < iSize; ++i) {
		CChunk* pChunk = { nullptr };
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CChunk>(g_iStaticLevel,
			NEXT_LEVEL, LAYER_CHUNK, &desc, nullptr, (CGameObject**)&pChunk))) {
			return E_FAIL;
		}
		m_CombinedChunk.push_back(pChunk);
		pChunk->Move(pChunk->Get_Component<CTransform>()->Get_State(STATE::POSITION) * -1.f);
	}

	CloseHandle(hFile);

	return S_OK;
}
CLevel_GamePlay* CLevel_GamePlay::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID)
{
	CLevel_GamePlay* pInstance = new CLevel_GamePlay(pDevice, pContext, eLevelID);

	if (FAILED(pInstance->Initialize()))
	{
		MSG_BOX("Failed to Created : CLevel_GamePlay");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CLevel_GamePlay::Free()
{
	__super::Free();


}
