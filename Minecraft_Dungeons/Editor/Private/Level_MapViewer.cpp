#include "pch.h"
#include "Level_MapViewer.h"
#include "GameInstance.h"
#include "Terrain.h"
#include "DebugCamera.h"


const _wstring	CLevel_MapViewer::s_wstrSaveLevelsArr[ENUM_CLASS(LEVELPATH::END)] = {

};
_char 			CLevel_MapViewer::s_szFileName[32] = {

};
_uint			CLevel_MapViewer::s_iLevelSelected = { };
_point			CLevel_MapViewer::s_ptPoint = { };
CLevel_MapViewer::EDITOR_STATE		CLevel_MapViewer::s_eEditorState = { };


CLevel_MapViewer::CLevel_MapViewer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID)
	: CLevel{ pDevice, pContext, ENUM_CLASS(eLevelID) }
{

}

HRESULT CLevel_MapViewer::Initialize()
{
	if (FAILED(Ready_Lights())) {
		return E_FAIL;
	}

	if (FAILED(Ready_Layer_Camera(TEXT("Layer_Camera")))) {
		return E_FAIL;
	}

	if (FAILED(Ready_Layer_BackGround(TEXT("Layer_BackGround")))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Layer_Cubes(TEXT("Layer_Cubes")))) {
		return E_FAIL;
	}
	return S_OK;
}

void CLevel_MapViewer::Update(_float fTimeDelta)
{
	//CInfoInstance::GetInstance()->Update(fTimeDelta);
}

HRESULT CLevel_MapViewer::Render()
{
	SetWindowText(g_hWnd, TEXT("에디터레벨입니다"));
	return S_OK;
}

HRESULT CLevel_MapViewer::Ready_Lights()
{


	return S_OK;
}

HRESULT CLevel_MapViewer::Ready_Layer_BackGround(const _wstring& strLayerTag)
{
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CTerrain>(ENUM_CLASS(LEVEL::STATIC), ENUM_CLASS(LEVEL::MAP), strLayerTag))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CLevel_MapViewer::Ready_Layer_Camera(const _wstring& strLayerTag)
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

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CDebugCamera>(ENUM_CLASS(LEVEL::STATIC), ENUM_CLASS(LEVEL::MAP), strLayerTag, &CameraDesc))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CLevel_MapViewer::Ready_Layer_Cubes(const _wstring& strLayerTag)
{
	return S_OK;
}

CLevel_MapViewer* CLevel_MapViewer::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID)
{
	CLevel_MapViewer* pInstance = new CLevel_MapViewer(pDevice, pContext, eLevelID);

	if (FAILED(pInstance->Initialize()))
	{
		MSG_BOX("Failed to Created : CLevel_MapViewer");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CLevel_MapViewer::Free()
{
	__super::Free();


}
