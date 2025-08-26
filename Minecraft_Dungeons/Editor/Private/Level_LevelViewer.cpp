#include "pch.h"
#include "Level_LevelViewer.h"
#include "GameInstance.h"
#include "Terrain.h"
#include "DebugCamera.h"
#include "Material.h"
#include "Model.h"
#include "Mesh.h"
#include "DummyObject.h"
#include "Information.h"


CLevel_LevelViewer::CLevel_LevelViewer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID)
	: CLevel{ pDevice, pContext, ENUM_CLASS(eLevelID) }
{

}

HRESULT CLevel_LevelViewer::Initialize()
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

void CLevel_LevelViewer::Update(_float fTimeDelta)
{
	if (m_bWelcome) {
		Render_Welcome();
		return;
	}
	Render_Objects();
}

HRESULT CLevel_LevelViewer::Render()
{
	SetWindowText(g_hWnd, TEXT("에디터레벨입니다"));
	return S_OK;
}

HRESULT CLevel_LevelViewer::Ready_Lights()
{


	return S_OK;
}

HRESULT CLevel_LevelViewer::Ready_Layer_BackGround(const _wstring& strLayerTag)
{
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CTerrain>(ENUM_CLASS(LEVEL::STATIC), ENUM_CLASS(LEVEL::OBJECT), strLayerTag))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CLevel_LevelViewer::Ready_Layer_Camera(const _wstring& strLayerTag)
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

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CDebugCamera>(ENUM_CLASS(LEVEL::STATIC), ENUM_CLASS(LEVEL::OBJECT), strLayerTag, &CameraDesc))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CLevel_LevelViewer::Ready_Layer_Cubes(const _wstring& strLayerTag)
{
	return S_OK;
}

HRESULT CLevel_LevelViewer::Render_Welcome()
{
	GUI::Begin("option");
	GUI::InputText("Path", m_szPath, ((int)(sizeof(m_szPath) / sizeof(*(m_szPath)))));
	if (GUI::Button("Load Object Binary")) {
		m_bWelcome = false;
		Load_Model(m_szPath); 
		_char szPath[MAX_PATH] = {};
		strcpy_s(szPath, CInformation::GetInstance()->m_szLevelPaths[0]);
		strcat_s(szPath, "menudummy.json");
		CInformation::GetInstance()->DecodeJson_Level(szPath);
	}
	GUI::End();
	return S_OK;
}

HRESULT CLevel_LevelViewer::Render_Objects()
{
	m_pGameInstance->Render_Describe();
	GUI::Begin("Object_Option");
	// GUI::Button();
	GUI::End();
	return E_NOTIMPL;
}

HRESULT CLevel_LevelViewer::Load_Model(const _char* pModelFilePath)
{
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CDummyObject>(ENUM_CLASS(LEVEL::STATIC), ENUM_CLASS(LEVEL::OBJECT), TEXT("Layer_DummyObject"), nullptr, nullptr, (CGameObject**)(&m_pSelectedObject)))) {
		return E_FAIL;
	}
	return S_OK;
}

CLevel_LevelViewer* CLevel_LevelViewer::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID)
{
	CLevel_LevelViewer* pInstance = new CLevel_LevelViewer(pDevice, pContext, eLevelID);

	if (FAILED(pInstance->Initialize()))
	{
		MSG_BOX("Failed to Created : CLevel_LevelViewer");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CLevel_LevelViewer::Free()
{
	__super::Free();
}
