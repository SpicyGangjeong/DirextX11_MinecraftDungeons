#include "pch.h"
#include "Level_ParticleViewer.h"
#include "GameInstance.h"
#include "InfoInstance.h"
#include "DebugCamera.h"
#include "ParticleDummyObject.h"
#include "DummyCube.h"



CLevel_ParticleViewer::CLevel_ParticleViewer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID)
	: CLevel{ pDevice, pContext, ENUM_CLASS(eLevelID) }
{

}

HRESULT CLevel_ParticleViewer::Initialize()
{
	Ready_Lights();
	if (FAILED(Ready_Layer_Camera(TEXT("Layer_Camera")))) {
		return E_FAIL;
	}

	if (FAILED(Ready_Layer_BackGround(TEXT("Layer_BackGround")))) {
		return E_FAIL;
	}
	return S_OK;
}

void CLevel_ParticleViewer::Update(_float fTimeDelta)
{
	Render_LoadOption();
	Render_Log();
	if (nullptr != m_pParticle) {
		DescribeParticle();
	}
}

HRESULT CLevel_ParticleViewer::Render()
{
	SetWindowText(g_hWnd, TEXT("파티클에디터레벨입니다"));
	return S_OK;
}


void CLevel_ParticleViewer::Ready_Lights()
{
	LIGHT_DESC			LightDesc{};

	LightDesc.eType = LIGHT::DIRECTIONAL;
	LightDesc.vDiffuse = _float4(0.5f, 0.5f, 0.5f, 1.f);
	LightDesc.vAmbient = _float4(0.2f, 0.2f, 0.2f, 1.f);
	LightDesc.vSpecular = _float4(1.f, 1.f, 1.f, 1.f);
	LightDesc.vDirection = _float4(1.f, -1.f, 1.f, 0.f);

	m_pGameInstance->Add_Light(LightDesc);

	LightDesc.eType = LIGHT::POINT;
	LightDesc.vDiffuse = _float4(1.f, 0.0f, 0.f, 1.f);
	LightDesc.vAmbient = _float4(0.4f, 0.2f, 0.2f, 1.f);
	LightDesc.vSpecular = LightDesc.vDiffuse;
	LightDesc.vPosition = _float4(20.f, 5.f, 20.f, 1.f);
	LightDesc.fRange = 10.f;

	m_pGameInstance->Add_Light(LightDesc);

	LightDesc.eType = LIGHT::POINT;
	LightDesc.vDiffuse = _float4(0.f, 1.f, 0.f, 1.f);
	LightDesc.vAmbient = _float4(0.2f, 0.4f, 0.2f, 1.f);
	LightDesc.vSpecular = LightDesc.vDiffuse;
	LightDesc.vPosition = _float4(30.f, 5.f, 20.f, 1.f);
	LightDesc.fRange = 10.f;

	m_pGameInstance->Add_Light(LightDesc);
}
HRESULT CLevel_ParticleViewer::Ready_Layer_BackGround(const _wstring& strLayerTag)
{
	return S_OK;
}

void CLevel_ParticleViewer::Render_LoadOption()
{
	GUI::Begin("ParticleOption");
	if (nullptr != m_pParticle) {

	}
	else {
		if (false == m_bReadyToCreate) {
			if (GUI::Button("Assimp_Load")) {
				m_bReadyToCreate = true;
			}
		}
		else {
			if (GUI::Button("Create_NewParticle")) {
				Create_Particle();
			}
			if (GUI::Button("Load_ExistingParticle")) {
				Load_Particle(CInfoInstance::GetInstance()->m_szParticleVariation[m_iParticleName]);
			}
			GUI::ListBox("Name", &m_iParticleName, CInfoInstance::GetInstance()->m_szParticleVariation, PARTICLE_VARIATION);
		}
	}
	GUI::End();
}
void CLevel_ParticleViewer::Render_Log()
{
	GUI::Begin("LOG");
	GUI::Text(item_Log.c_str());
	GUI::End();
}

void CLevel_ParticleViewer::DescribeParticle()
{
	GUI::Begin("Particle");
	GUI::PushID(0);
	GUI::ListBox("Name", &m_iParticleName, CInfoInstance::GetInstance()->m_szParticleVariation, PARTICLE_VARIATION);
	if (GUI::Button("SaveParticle")) {
		Save_Particle(CInfoInstance::GetInstance()->m_szParticleVariation[m_iParticleName]);
	}
	m_pParticle->Describe_Entity();
	GUI::PopID();
	GUI::End();
}
HRESULT CLevel_ParticleViewer::Create_Particle()
{
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CParticleDummyObject>(g_iStaticLevel, CURRENT_LEVEL, LAYER_PLAYER, nullptr, nullptr, (CGameObject**)&m_pParticle))) {
		return E_FAIL;
	}
	return S_OK;
}
HRESULT CLevel_ParticleViewer::Ready_Layer_Camera(const _wstring& strLayerTag)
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

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CDebugCamera>(g_iStaticLevel, ENUM_CLASS(LEVEL::OBJECT), strLayerTag, &CameraDesc))) {
		return E_FAIL;
	}

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CDummyCube>(g_iStaticLevel, ENUM_CLASS(LEVEL::OBJECT), strLayerTag))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CLevel_ParticleViewer::Save_Particle(const _char* pFileName)
{
	_wstring wstrFileName = CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szParticleElementsPath + _string(pFileName) + ".ptc");
	HANDLE	hFile = CreateFile(wstrFileName.c_str(),
		GENERIC_WRITE, NULL,
		NULL, CREATE_ALWAYS,
		FILE_ATTRIBUTE_NORMAL, NULL
	);

	if (hFile == INVALID_HANDLE_VALUE)
	{
		MessageBox(g_hWnd, wstrFileName.c_str(), _T(" Save Fail"), MB_OK);
		return E_FAIL;
	}

	DWORD	dwByte(0);
	if (FAILED(m_pParticle->SaveAsBinary(hFile, dwByte))) {
		CloseHandle(hFile);
		return E_FAIL;
	}

	CloseHandle(hFile);
	return S_OK;
}
HRESULT CLevel_ParticleViewer::Load_Particle(const _char* pFileName)
{
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CParticleDummyObject>(g_iStaticLevel, CURRENT_LEVEL, LAYER_PLAYER, nullptr, nullptr, (CGameObject**)&m_pParticle))) {
		return E_FAIL;
	}

	_wstring wstrFileName = CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szParticleElementsPath + _string(pFileName) + ".ptc");
	HANDLE		hFile = CreateFile(wstrFileName.c_str(), GENERIC_READ, 0, nullptr,
		OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
	if (0 == hFile) {
		return E_FAIL;
	}
	DWORD	dwByte = { 0 };
	if (FAILED(m_pParticle->LoadAsBinary(hFile, dwByte))) {
		return E_FAIL;
	}
	CloseHandle(hFile);
	return S_OK;
}
CLevel_ParticleViewer* CLevel_ParticleViewer::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID)
{
	CLevel_ParticleViewer* pInstance = new CLevel_ParticleViewer(pDevice, pContext, eLevelID);

	if (FAILED(pInstance->Initialize()))
	{
		MSG_BOX("Failed to Created : CLevel_ParticleViewer");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CLevel_ParticleViewer::Free()
{
	__super::Free();


}
