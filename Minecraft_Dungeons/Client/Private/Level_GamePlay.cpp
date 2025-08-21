#include "pch.h"
#include "Level_GamePlay.h"
#include "GameInstance.h"
#include "Terrain.h"
#include "DebugCamera.h"
#include "GamePlayCanvas.h"
#include "DummyPlayer.h"
#include "DummyCube.h"
#include "Fiona.h"



CLevel_GamePlay::CLevel_GamePlay(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID)
	: CLevel{ pDevice, pContext, ENUM_CLASS(eLevelID) }
{

}

HRESULT CLevel_GamePlay::Initialize()
{
	if (FAILED(Ready_Lights())) {
		return E_FAIL;
	}

	if (FAILED(Ready_Layer_Camera(TEXT("Layer_Camera")))) {
		return E_FAIL;
	}

	if (FAILED(Ready_Layer_Player(TEXT("Layer_Player")))) {
		return E_FAIL;
	}

	if (FAILED(Ready_Layer_BackGround(TEXT("Layer_BackGround")))) {
		return E_FAIL;
	}

	if (FAILED(Ready_Layer_Monster(TEXT("Layer_Monster")))) {
		return E_FAIL;
	}

	if (FAILED(Ready_Layer_Effect(TEXT("Layer_Effect")))) {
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

HRESULT CLevel_GamePlay::Ready_Layer_BackGround(const _wstring& strLayerTag)
{
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CTerrain>(ENUM_CLASS(LEVEL::GAMEPLAY), ENUM_CLASS(LEVEL::GAMEPLAY), strLayerTag))) {
		return E_FAIL;
	}
	CUIObject::UIOBJECT_DESC UIDesc = {};
	UIDesc.fSizeX = (_float)g_iWinSizeX;
	UIDesc.fSizeY = (_float)g_iWinSizeY;
	UIDesc.fX = _float(g_iWinSizeX >> 1);
	UIDesc.fY = _float(g_iWinSizeY >> 1);
	UIDesc.fSpeedPerSec = 5.f;
	UIDesc.fRotationPerSec = XMConvertToRadians(60.f);
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CGamePlayCanvas>(ENUM_CLASS(LEVEL::STATIC), ENUM_CLASS(LEVEL::GAMEPLAY), LAYER_UI, &UIDesc))) {
		return E_FAIL;
	}
	Ready_Blocks(strLayerTag);

	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Layer_Camera(const _wstring& strLayerTag)
{
	CDebugCamera::CAMERA_DEBUG_DESC			CameraDesc{};
	CameraDesc.fFovy = XMConvertToRadians(60.0f);
	CameraDesc.fNear = 0.1f;
	CameraDesc.fFar = 500.f;
	CameraDesc.vEye = _float3(0.f, 10.f, -10.f);
	CameraDesc.vAt = _float3(0.f, 0.f, 0.f);
	CameraDesc.fSpeedPerSec = 5.f;
	CameraDesc.fRotationPerSec = XMConvertToRadians(90.f);
	CameraDesc.fMouseSensor = 0.05f;

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CDebugCamera>(ENUM_CLASS(LEVEL::GAMEPLAY), ENUM_CLASS(LEVEL::GAMEPLAY), strLayerTag, &CameraDesc))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Layer_Player(const _wstring& strLayerTag)
{
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CDummyPlayer>(ENUM_CLASS(LEVEL::STATIC), ENUM_CLASS(LEVEL::GAMEPLAY), strLayerTag))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Layer_Monster(const _wstring& strLayerTag)
{
	//if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CFiona>(ENUM_CLASS(LEVEL::GAMEPLAY), ENUM_CLASS(LEVEL::GAMEPLAY), strLayerTag))) {
	//	return E_FAIL;
	//}
	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Layer_Effect(const _wstring& strLayerTag)
{
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CDummyCube>(ENUM_CLASS(LEVEL::GAMEPLAY), ENUM_CLASS(LEVEL::GAMEPLAY), strLayerTag))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Blocks(const _wstring& strLayerTag)
{
	LPCWSTR path = TEXT("../Bin/Resources/Decompressed.txt");
	ReadFileEx(path, )
	HANDLE	hFile = CreateFile(path, GENERIC_WRITE, NULL, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
	if (hFile == INVALID_HANDLE_VALUE) {
		return;
	}
	DWORD	dwByte(0);
	DWORD size = (DWORD)(sizeof(uint16_t) * vals.size());
	WriteFile(hFile, &(vals[0]), size, &dwByte, nullptr);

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
