#include "pch.h"
#include "Level_EffectViewer.h"
#include "GameInstance.h"
#include "InfoInstance.h"
#include "DebugCamera.h"
#include "EffectDummyObject.h"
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
	m_Meshes.reserve(EFFECT_MESH_CNT);

	return S_OK;
}

void CLevel_EffectViewer::Update(_float fTimeDelta)
{
	Render_LoadOption();
	Render_Log();
	if (nullptr != m_pEffect) {
		DescribeEffect();
	}
	if (item_Log.size() < 20) {
		if (GUI::Button("ParseAll")) {
			ParseAll();
		}
	}
}

HRESULT CLevel_EffectViewer::Render()
{
	SetWindowText(g_hWnd, TEXT("이펙트에디터레벨입니다"));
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

	if (FAILED(m_pGameInstance->On_Light(NEXT_LEVEL, TEXT("Main_Light"), LightDesc, nullptr))) {
		return ;
	}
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

HRESULT CLevel_EffectViewer::ParseAll()
{
	for (int iIndex = 0; iIndex < EFFECT_VARIATION; ++iIndex) {
		Load_Effect(CInfoInstance::GetInstance()->m_szEffectVariation[iIndex]);
		SAFE_ADDREF(m_pEffect);
		const _char* pPath = m_pEffect->Get_MeshPath();
		HRESULT hrResult = E_FAIL;
		if (SUCCEEDED(ParsingBehavior(iIndex))) {
			Save_Effect(CInfoInstance::GetInstance()->m_szEffectVariation[iIndex]);
			hrResult = S_OK;
			item_Log.append("Save Success\t");
			item_Log.append(CInfoInstance::GetInstance()->m_szEffectVariation[iIndex]);
			item_Log.append("\n");
		}
		if (FAILED(hrResult)) {
			item_Log.append("Save Failed\t");
			item_Log.append(CInfoInstance::GetInstance()->m_szEffectVariation[iIndex]);
			item_Log.append("\n");
		}
		m_pEffect->Set_Dead();
		SAFE_RELEASE(m_pEffect);
	}
	return S_OK;
}
HRESULT CLevel_EffectViewer::ParsingBehavior(_uint iEffectIndex)
{
	/*
	* // AbnormalMeshParse
		for (int j = 0; j < EFFECT_MESH_CNT; ++j) {
			if (0 == strcmp(m_szMeshPaths[j], pPath)) {
				m_pEffect->Set_MeshPath(m_szMeshPaths[j], m_Meshes[j]);
				break;
			}
		}
	*/
	// AbnormalInfoParse
	{
		return S_OK;
	}
	return S_OK;
}
HRESULT CLevel_EffectViewer::Render_Log()
{
	GUI::Begin("LOG");
	GUI::Text(item_Log.c_str());
	GUI::End();
	return S_OK;
}


HRESULT CLevel_EffectViewer::Assimp_Mesh_Load(const _char* pModelFilePath, _int iIndex)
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
	if (FAILED(Ready_Meshes(pAIScene, iIndex))) {
		return E_FAIL;
	}
#pragma endregion
	return S_OK;
}

HRESULT CLevel_EffectViewer::Ready_Meshes(const aiScene* pAIScene, _int iIndex)
{
	_uint iNumMeshes = pAIScene->mNumMeshes;

	vector<CBone*> tempBoneVector = {};
	_matrix PreMatrix = Calculate_InitialMatrix(iIndex);
	for (size_t i = 0; i < iNumMeshes; ++i)
	{
		CMesh* pMesh = CMesh::Create(m_pDevice, m_pContext, MODEL::NONANIM,
			tempBoneVector, pAIScene->mMeshes[i], PreMatrix);
		if (nullptr == pMesh) {
			return E_FAIL;
		}

		m_Meshes.push_back(pMesh);
	}
	return S_OK;
}
HRESULT CLevel_EffectViewer::Create_Effect()
{
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectDummyObject>(g_iStaticLevel, CURRENT_LEVEL, LAYER_PLAYER, nullptr, nullptr, (CGameObject**)&m_pEffect))) {
		return E_FAIL;
	}
	return S_OK;
}
_matrix CLevel_EffectViewer::Calculate_InitialMatrix(_int iIndex)
{
	_matrix matResult = XMMatrixIdentity();
	switch (iIndex) {
	case 0:
		matResult =
			XMMatrixScaling(4.f, 4.f, 4.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(90.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 1:
		matResult =
			XMMatrixScaling(4.f, 4.f, 4.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(90.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 2:
		matResult =
			XMMatrixScaling(6.f, 6.f, 6.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(90.f), XMConvertToRadians(0.f), XMConvertToRadians(180.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 3:
		matResult =
			XMMatrixScaling(10.f, 10.f, 10.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(90.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 4:
		matResult =
			XMMatrixScaling(10.f, 10.f, 10.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(0.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 5:
		matResult =
			XMMatrixScaling(4.f, 4.f, 4.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(90.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 6:
		matResult =
			XMMatrixScaling(6.f, 6.f, 6.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(180.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 7:
		matResult =
			XMMatrixScaling(2.5f, 2.5f, 2.5f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(90.f), XMConvertToRadians(-90.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 8:
		matResult =
			XMMatrixScaling(4.f, 4.f, 4.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(90.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 9:
		matResult =
			XMMatrixScaling(4.f, 4.f, 4.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(90.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 10:
		matResult =
			XMMatrixScaling(4.f, 4.f, 4.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(90.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 11:
		matResult =
			XMMatrixScaling(4.f, 4.f, 4.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(90.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 12:
		matResult =
			XMMatrixScaling(4.f, 4.f, 4.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(90.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 13:
		matResult =
			XMMatrixScaling(4.f, 4.f, 4.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(90.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 14:
		matResult =
			XMMatrixScaling(0.5f, 0.5f, 0.5f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(90.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 15:
		matResult =
			XMMatrixScaling(4.f, 4.f, 4.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(90.f), XMConvertToRadians(90.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 16:
		matResult =
			XMMatrixScaling(4.f, 4.f, 4.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(0.f), XMConvertToRadians(0.f), XMConvertToRadians(270.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 17:
		matResult =
			XMMatrixScaling(4.f, 4.f, 4.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(0.f), XMConvertToRadians(0.f), XMConvertToRadians(270.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 18:
		matResult =
			XMMatrixScaling(4.f, 4.f, 4.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(0.f), XMConvertToRadians(0.f), XMConvertToRadians(270.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 19:
		matResult =
			XMMatrixScaling(6.f, 6.f, 6.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(0.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 20:
		matResult =
			XMMatrixScaling(4.f, 4.f, 4.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(-90.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 21:
		matResult =
			XMMatrixScaling(3.f, 3.f, 3.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(0.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 22:
		matResult =
			XMMatrixScaling(0.5f, 0.5f, 0.75f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(0.f), XMConvertToRadians(90.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, -0.625f);
		break;
	case 23:
		matResult =
			XMMatrixScaling(4.f, 4.f, 4.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(90.f), XMConvertToRadians(90.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 24:
		matResult =
			XMMatrixScaling(4.f, 4.f, 4.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(-90.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 25:
		matResult =
			XMMatrixScaling(4.f, 4.f, 4.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(0.f), XMConvertToRadians(-90.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 26:
		matResult =
			XMMatrixScaling(10.f, 10.f, 10.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(0.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 27:
		matResult =
			XMMatrixScaling(10.f, 10.f, 10.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(0.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 28:
		matResult =
			XMMatrixScaling(10.f, 10.f, 10.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(0.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 29:
		matResult =
			XMMatrixScaling(10.f, 10.f, 10.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(0.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 30:
		matResult =
			XMMatrixScaling(10.f, 10.f, 10.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(0.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 31:
		matResult =
			XMMatrixScaling(4.f, 4.f, 4.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(90.f), XMConvertToRadians(-92.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 32:
		matResult =
			XMMatrixScaling(4.f, 4.f, 4.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(0.f), XMConvertToRadians(180.f), XMConvertToRadians(90.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 33:
		matResult =
			XMMatrixScaling(4.f, 4.f, 4.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(90.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 34:
		matResult =
			XMMatrixScaling(3.f, 3.f, 3.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(90.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 35:
		matResult =
			XMMatrixScaling(4.f, 4.f, 4.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(90.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 36:
		matResult =
			XMMatrixScaling(2.f, 2.f, 2.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(90.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 37:
		matResult =
			XMMatrixScaling(10.f, 10.f, 10.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(0.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 38:
		matResult =
			XMMatrixScaling(4.f, 4.f, 4.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(0.f), XMConvertToRadians(0.f), XMConvertToRadians(90.f)) *
			XMMatrixTranslation(0.f, 2.f, 0.f);
		break;
	case 39:
		matResult =
			XMMatrixScaling(24.f, 24.f, 24.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(90.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 40:
		matResult =
			XMMatrixScaling(2.f, 2.f, 4.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(180.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 41:
		matResult =
			XMMatrixScaling(4.f, 4.f, 4.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(90.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 42:
		matResult =
			XMMatrixScaling(4.f, 4.f, 4.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(-90.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 43:
		matResult =
			XMMatrixScaling(4.f, 4.f, 4.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(90.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	case 44:
		matResult =
			XMMatrixScaling(4.f, 4.f, 4.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(90.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	default:
		matResult =
			XMMatrixScaling(4.f, 4.f, 4.f) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(0.f), XMConvertToRadians(0.f), XMConvertToRadians(0.f)) *
			XMMatrixTranslation(0.f, 0.f, 0.f);
		break;
	}
	return matResult;
}
void CLevel_EffectViewer::Render_LoadOption()
{
	GUI::Begin("EffectOption");
	if (nullptr != m_pEffect) {
		GUI::PushItemWidth(350.f);
		{
			if (GUI::Button("SetDead_Effect")) {
				m_pEffect->Set_Dead();
				m_pEffect = nullptr;
				GUI::End();
				return;
			}
			if (GUI::ListBox("##MESH", &m_iCurrentMeshIndex, m_szMeshPaths, EFFECT_MESH_CNT)){
				m_pEffect->Set_MeshPath(m_szMeshPaths[m_iCurrentMeshIndex], m_Meshes[m_iCurrentMeshIndex]);
			}

			if (GUI::ListBox("##PASS", m_pEffect->Get_ShaderPassIndex(), m_szShaderPassKeys, ENUM_CLASS(SHADER_PASS_MESH::END))){
				
			}

			GUI::BeginChild("##DIFFUSE", ImVec2(350.f, 175.f), true, ImGuiWindowFlags_HorizontalScrollbar);
			{
				_uint iCurrentCol = 0;
				for (_uint i = 0; i < m_pDiffuseSRVs->size(); ++i) {
					if (GUI::ImageButton(m_DiffuseTextureNames[i].c_str(), (*m_pDiffuseSRVs)[i], { 64, 64 })) {
						m_iDiffuseTextureIndex = i;
						m_pEffect->Set_DiffuseTexturePath((m_szTexturePaths[0] + m_DiffuseTextureNames[m_iDiffuseTextureIndex]).c_str(), (*m_pDiffuseSRVs)[m_iDiffuseTextureIndex]);
					}
					if (iCurrentCol < 3) { GUI::SameLine(); ++iCurrentCol; }
					else { iCurrentCol = 0; }
				}
			}
			GUI::EndChild();
			GUI::BeginChild("##MASKING", ImVec2(350.f, 175.f), true, ImGuiWindowFlags_HorizontalScrollbar);
			{
				_uint iCurrentCol = 0;
				for (_uint i = 0; i < m_pMaskingSRVs->size(); ++i) {
					if (GUI::ImageButton(m_MaskingTextureNames[i].c_str(), (*m_pMaskingSRVs)[i], { 64, 64 })) {
						m_iMaskingTextureIndex = i;
						m_pEffect->Set_MaskingTexturePath((m_szTexturePaths[1] + m_MaskingTextureNames[m_iMaskingTextureIndex]).c_str(), (*m_pMaskingSRVs)[m_iMaskingTextureIndex]);
					}
					if (iCurrentCol < 3) { GUI::SameLine(); ++iCurrentCol; }
					else { iCurrentCol = 0; }
				}
			}
			GUI::EndChild();
		}
		GUI::PopItemWidth();
	}
	else {
		if (false == m_bReadyToCreate) {
			if (GUI::Button("Assimp_Load")) {
				m_bReadyToCreate = true;
				m_DiffuseTextureNames = *m_pGameInstance->Find_FileNames(TEXT("Diffuse"));
				m_MaskingTextureNames = *m_pGameInstance->Find_FileNames(TEXT("Masking"));
				m_pDiffuseSRVs = m_pGameInstance->Find_Textures(TEXT("Diffuse"));
				m_pMaskingSRVs = m_pGameInstance->Find_Textures(TEXT("Masking"));
				for (int i = 0; i < EFFECT_MESH_CNT; ++i) {
					if (FAILED(Assimp_Mesh_Load(m_szMeshPaths[i], i))) {
						assert(false);
						GUI::End();
						return ;
					}
				}
			}
		}
		else {
			if (GUI::Button("Create_NewEffect")) {
				Create_Effect();
			}
			if (GUI::Button("Load_ExistingEffect")) {
				Load_Effect(CInfoInstance::GetInstance()->m_szEffectVariation[m_iEffectName]);
			}
			GUI::ListBox("Name", &m_iEffectName, CInfoInstance::GetInstance()->m_szEffectVariation, EFFECT_VARIATION);
		}
	}
	GUI::End();
}
void CLevel_EffectViewer::DescribeEffect()
{
	GUI::Begin("Effect");
	GUI::PushID(0);
	GUI::ListBox("Name", &m_iEffectName, CInfoInstance::GetInstance()->m_szEffectVariation, EFFECT_VARIATION);
	if (GUI::Button("SaveEffect")) {
		Save_Effect(CInfoInstance::GetInstance()->m_szEffectVariation[m_iEffectName]);
	}
	m_pEffect->Describe_Entity();
	GUI::PopID();
	GUI::End();
}
HRESULT CLevel_EffectViewer::Save_Effect(const _char* pFileName)
{
	_wstring wstrFileName = CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectElementsPath + _string(pFileName) + ".efx");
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
	if (FAILED(m_pEffect->SaveAsBinary(hFile, dwByte))) {
		CloseHandle(hFile);
		return E_FAIL;
	}

	CloseHandle(hFile);
	return S_OK;
}
HRESULT CLevel_EffectViewer::Load_Effect(const _char* pFileName)
{
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectDummyObject>(g_iStaticLevel, CURRENT_LEVEL, LAYER_PLAYER, nullptr, nullptr, (CGameObject**)&m_pEffect))) {
		return E_FAIL;
	}

	_wstring wstrFileName = CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectElementsPath + _string(pFileName) + ".efx");
	HANDLE		hFile = CreateFile(wstrFileName.c_str(), GENERIC_READ, 0, nullptr,
		OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
	if (0 == hFile) {
		return E_FAIL;
	}
	DWORD	dwByte = { 0 };
	if (FAILED(m_pEffect->LoadAsBinary(hFile, dwByte))) {
		return E_FAIL;
	}
	CloseHandle(hFile);
	return S_OK;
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

	for (int i = 0; i < m_Meshes.size(); ++i) {
		SAFE_RELEASE(m_Meshes[i]);
	}
	if (nullptr != m_pDiffuseSRVs) {
		for (int i = 0; i < m_pDiffuseSRVs->size(); ++i) {
			SAFE_RELEASE((*m_pDiffuseSRVs)[i]);
		}
	}
	if (nullptr != m_pMaskingSRVs) {
		for (int i = 0; i < m_pMaskingSRVs->size(); ++i) {
			SAFE_RELEASE((*m_pMaskingSRVs)[i]);
		}
	}
}
