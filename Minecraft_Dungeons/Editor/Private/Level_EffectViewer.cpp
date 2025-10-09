#include "pch.h"
#include "Level_EffectViewer.h"
#include "GameInstance.h"
#include "DebugCamera.h"
#include "EffectObject.h"
#include "DummyCube.h"



CLevel_EffectViewer::CLevel_EffectViewer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID)
	: CLevel{ pDevice, pContext, ENUM_CLASS(eLevelID) }
{

}

HRESULT CLevel_EffectViewer::Initialize()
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

void CLevel_EffectViewer::Update(_float fTimeDelta)
{
}

HRESULT CLevel_EffectViewer::Render()
{
	SetWindowText(g_hWnd, TEXT("이펙트에디터레벨입니다"));
	Render_LoadOption();
	return S_OK;
}


void CLevel_EffectViewer::Ready_Lights()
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
HRESULT CLevel_EffectViewer::Ready_Layer_BackGround(const _wstring& strLayerTag)
{
	return S_OK;
}

HRESULT CLevel_EffectViewer::Ready_Layer_Camera(const _wstring& strLayerTag)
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

HRESULT CLevel_EffectViewer::Assimp_Mesh_Load(const _char* pModelFilePath)
{
	_uint			iFlag = {};
	iFlag = aiProcess_ConvertToLeftHanded | aiProcessPreset_TargetRealtime_Fast;

	Assimp::Importer Importer = {};
	const aiScene* pAIScene = { nullptr };

	pAIScene = Importer.ReadFile(pModelFilePath, iFlag);
	if (nullptr == pAIScene) {
		return E_FAIL;
	}

#pragma region Mesh
	if (FAILED(Ready_Meshes(pAIScene))) {
		return E_FAIL;
	}
#pragma endregion
	return S_OK;
}

HRESULT CLevel_EffectViewer::Ready_Meshes(const aiScene* pAIScene)
{
	_uint iNumMeshes = pAIScene->mNumMeshes;

	vector<CMesh*>* pMeshes = m_pMeshes = new vector<CMesh*>;
	pMeshes->reserve(iNumMeshes);
	vector<CBone*> tempBoneVector = {};
	_matrix tempMatrix = XMMatrixIdentity();
	for (size_t i = 0; i < iNumMeshes; ++i)
	{
		CMesh* pMesh = CMesh::Create(m_pDevice, m_pContext, MODEL::NONANIM,
			tempBoneVector, pAIScene->mMeshes[i], tempMatrix);
		if (nullptr == pMesh) {
			return E_FAIL;
		}

		pMeshes->push_back(pMesh);
	}
	pMeshes->shrink_to_fit();
	Create_Object();
	return S_OK;
}
HRESULT CLevel_EffectViewer::Create_Object()
{
	CEffectObject::EFFECT_DESC Desc{};
	Desc.pMeshCom = (*m_pMeshes)[0];
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectObject>(g_iStaticLevel, CURRENT_LEVEL, LAYER_PLAYER, &Desc, nullptr, (CGameObject**)&m_pObject))) {
		return E_FAIL;
	}
	return S_OK;
}
void CLevel_EffectViewer::Render_LoadOption()
{
	GUI::Begin("LoadOption");
	if (GUI::Button("Assimp_Load")) {
		Assimp_Mesh_Load(m_szMeshPaths[2]);
	}
	GUI::End();
}
CLevel_EffectViewer* CLevel_EffectViewer::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID)
{
	CLevel_EffectViewer* pInstance = new CLevel_EffectViewer(pDevice, pContext, eLevelID);

	if (FAILED(pInstance->Initialize()))
	{
		MSG_BOX("Failed to Created : CLevel_EffectViewer");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CLevel_EffectViewer::Free()
{
	__super::Free();


}
