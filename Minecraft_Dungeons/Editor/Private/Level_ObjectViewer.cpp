#include "pch.h"
#include "Level_ObjectViewer.h"
#include "GameInstance.h"
#include "DebugCamera.h"
#include "Material.h"
#include "Model.h"
#include "Mesh.h"
#include "Bone.h"
#include "DummyObject.h"
#include "InfoInstance.h"



CLevel_ObjectViewer::CLevel_ObjectViewer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID)
	: CLevel{ pDevice, pContext, ENUM_CLASS(eLevelID) }
{

}

HRESULT CLevel_ObjectViewer::Initialize()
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

void CLevel_ObjectViewer::Update(_float fTimeDelta)
{
	Render_Log();
	if (m_bWelcome) {
		if (FAILED(Render_Welcome())) {
			assert(false);
		}
		return;
	}
	if (NOT(m_bSaved)) {
		if (FAILED(Render_ObjectOption())) {
			assert(false);
		}
	}
}

HRESULT CLevel_ObjectViewer::Render()
{
	SetWindowText(g_hWnd, TEXT("오브젝트에디터레벨입니다"));
	return S_OK;
}


void CLevel_ObjectViewer::Ready_Lights()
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
HRESULT CLevel_ObjectViewer::Ready_Layer_BackGround(const _wstring& strLayerTag)
{
	return S_OK;
}

HRESULT CLevel_ObjectViewer::Ready_Layer_Camera(const _wstring& strLayerTag)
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

	return S_OK;
}

HRESULT CLevel_ObjectViewer::Render_Welcome()
{
	GUI::Begin("option");

	static int item_current = 1;
	GUI::ListBox("Object_Path", &item_current, CInfoInstance::GetInstance()->m_szModelPaths, MODEL_CNT);
	m_strPath = CInfoInstance::GetInstance()->m_szModelPaths[item_current];
	if (GUI::Button("Parse All_Object")) {
		m_bSaved = true;
		m_bWelcome = false;
		if (FAILED(Load_Model())){
			GUI::End();
			return E_FAIL;
		}
	}
	if (GUI::Button("Load Object Binary")) {
		m_bSaved = true;
		m_bWelcome = false;
		if (FAILED(Load_Model(m_strPath.c_str()))) {
			GUI::End();
			return E_FAIL;
		}
	}
	if (GUI::Button("Load Object Assimp")) {
		m_bWelcome = false;
		_matrix matPreTransform = XMMatrixIdentity();
		CalcModelMatrix(matPreTransform, (_uint)item_current);
		if (FAILED(Load_Model(m_strPath.c_str(), CInfoInstance::GetInstance()->m_eModelTypes[item_current], matPreTransform, CInfoInstance::GetInstance()->m_iModelRootBoneIndex[item_current]))) {
			GUI::End();
			return E_FAIL;
		}
	}
	GUI::End();
	return S_OK;
}

HRESULT CLevel_ObjectViewer::Render_Log()
{
	GUI::Begin("LOG");
	GUI::Text(item_Log.c_str());
	GUI::End();
	return S_OK;
}

HRESULT CLevel_ObjectViewer::Render_ObjectOption()
{
	GUI::Begin("Object_Option");
	if (GUI::Button("SaveObjectToBinary")) {
		m_bSaved = true;
		if (FAILED(Save_Model(m_strPath.c_str()))) {
			return E_FAIL;
		}
	}
	GUI::End();
	return S_OK;
}

HRESULT CLevel_ObjectViewer::Load_Model(const _char* pModelFilePath, MODEL eType, _fmatrix& PreTransformMatrix, _uint iRootBoneIndex)
{
	if (FAILED(Assimp_Model_Load(pModelFilePath, eType, PreTransformMatrix, iRootBoneIndex))) {
		return E_FAIL;
	}
#pragma region DUMMY_OBJECT
	if (FAILED(Create_Model())) {
		return E_FAIL;
	}
#pragma endregion
	return S_OK;
}

HRESULT CLevel_ObjectViewer::Load_Model(const _char* pModelFilePath)
{
	if (FAILED(m_pGameInstance->Load_Model_Desc(m_strPath.c_str(), TEXT("Desc_DummyObject")))) {
		return E_FAIL;
	}
	m_pDesc = m_pGameInstance->Find_Model_Desc(TEXT("Desc_DummyObject"));
	if (nullptr == m_pDesc) {
		return E_FAIL;
	}
#pragma region DUMMY_OBJECT
	if (FAILED(Create_Model())) {
		return E_FAIL;
	}
#pragma endregion
	return S_OK;
}

HRESULT CLevel_ObjectViewer::Load_Model()
{

	for (_uint i = 0; i < MODEL_CNT; ++i) {
		const _char keyCount = 'v';
		m_strKey = i;
		_matrix matPreTransform = XMMatrixIdentity();
		CalcModelMatrix(matPreTransform, i);
		if (FAILED(Assimp_Model_Load(
			CInfoInstance::GetInstance()->m_szModelPaths[i],
			CInfoInstance::GetInstance()->m_eModelTypes[i],
			matPreTransform,
			CInfoInstance::GetInstance()->m_iModelRootBoneIndex[i] ))) 
		{
			item_Log.append("Save Failed\t");
			item_Log.append(CInfoInstance::GetInstance()->m_szModelPaths[i]);
			item_Log.append("\n");
			//return E_FAIL;
		}
		Save_Model(
			CInfoInstance::GetInstance()->m_szModelPaths[i]
		);
	}
	
	return S_OK;
}

void CLevel_ObjectViewer::CalcModelMatrix(_matrix& matPreTransform, _uint i)
{
	switch (i)
		{
	case 0:
		{
			matPreTransform = XMMatrixScaling(0.01f, 0.01f, 0.01f);
		} break;
	case 1:
		{
			matPreTransform = XMMatrixMultiply(XMMatrixScaling(0.01f, 0.01f, 0.01f), XMMatrixRotationX(XMConvertToRadians(270)));
		} break;
	case 2:
		{
			matPreTransform = XMMatrixRotationY(XMConvertToRadians(180.f));
		} break;
	case 5:
		{
			matPreTransform = XMMatrixMultiply(XMMatrixScaling(0.02f, 0.02f, 0.02f), XMMatrixRotationY(XMConvertToRadians(90)));
		} break;
	case 7:
		{
			matPreTransform = XMMatrixMultiply(XMMatrixScaling(0.02f, 0.02f, 0.02f), XMMatrixRotationY(XMConvertToRadians(-90)));
		} break;
	case 9:
		{
			matPreTransform = XMMatrixMultiply(XMMatrixScaling(0.02f, 0.02f, 0.02f), XMMatrixRotationZ(XMConvertToRadians(-90)));
		} break;
	case 14:
		{
			_matrix rotQuat = XMMatrixRotationRollPitchYawFromVector(XMVectorSet(341.f, 75.f, 98.f, 0.f));
			matPreTransform = XMMatrixMultiply(XMMatrixScaling(0.01f, 0.01f, 0.01f), rotQuat);
		} break;
	case 15:
		{
			matPreTransform = XMMatrixScaling(0.02f, 0.02f, 0.02f);
		} break;
	case 19:
		{
			matPreTransform = XMMatrixMultiply(XMMatrixScaling(0.01f, 0.01f, 0.01f), XMMatrixRotationY(XMConvertToRadians(-90)));
		} break;
	default:
		{
			matPreTransform = XMMatrixMultiply(XMMatrixScaling(0.01f, 0.01f, 0.01f), XMMatrixRotationY(XMConvertToRadians(180.f)));
		} break;
	}
}

HRESULT CLevel_ObjectViewer::Create_Model()
{
	for (int i = 0; i < 1; ++i) {
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CDummyObject>(g_iStaticLevel, ENUM_CLASS(LEVEL::OBJECT), TEXT("Layer_DummyObject"), nullptr, nullptr, (CGameObject**)(&m_pSelectedObject)))) {
			return E_FAIL;
		}
		/* Com_Shader */
		if (FAILED(m_pSelectedObject->Add_Component<CShader>("Main_CShader", g_iStaticLevel,
			&m_pSelectedObject->m_pShaderCom,
			m_pGameInstance->Find_Shader_Effects((m_pDesc->eType == MODEL::ANIM) ? FX_ANIMMESH : FX_MESH)))) {
			return E_FAIL;
		}
		/* Com_Model */
		if (FAILED(m_pSelectedObject->Add_Component<CModel>("Main_CModel", g_iStaticLevel,
			&m_pSelectedObject->m_pModelCom,
			m_pDesc))) {
			return E_FAIL;
		}
		if (m_pDesc->eType == MODEL::ANIM) {
			m_pSelectedObject->m_pModelCom->Change_AnimationIndex(i, true, 2.f);
			m_pSelectedObject->Find_Component<CTransform>("Main_CTransform")->Set_State(STATE::POSITION, XMVectorSet(
				m_pGameInstance->Random_Float(0.f, 10.f),
				4.f,
				m_pGameInstance->Random_Float(0.f, 10.f),
				1.f));
			m_pSelectedObject->m_pModelCom->Set_RootBoneIndex(2);
		}
	}
	return S_OK;
}

HRESULT CLevel_ObjectViewer::Assimp_Model_Load(const _char* pModelFilePath, MODEL eType, _fmatrix& PreTransformMatrix, _uint iRootBoneIndex)
{
	m_pDesc = new MODEL_DESC;
	m_pGameInstance->Load_Model_Desc(CMyTools::ToWstring(m_strKey).c_str(), m_pDesc);
	m_pDesc->eType = eType;
	m_pDesc->iRootBoneIndex = iRootBoneIndex;
	XMStoreFloat4x4(&m_pDesc->PreTransformMatrix, PreTransformMatrix);

	_uint			iFlag = {};
	iFlag = aiProcess_ConvertToLeftHanded | aiProcessPreset_TargetRealtime_Fast;

	if (MODEL::NONANIM == eType) {
		iFlag |= aiProcess_PreTransformVertices;
	}

	Assimp::Importer Importer = {};
	const aiScene* pAIScene = { nullptr };

	pAIScene = Importer.ReadFile(pModelFilePath, iFlag);
	if (nullptr == pAIScene) {
		return E_FAIL;
	}

#pragma region Bone
	m_pDesc->pBones = new vector<CBone*>;
	if (FAILED(Ready_Bones(pAIScene->mRootNode, -1))) {
		return E_FAIL;
	}
#pragma endregion
#pragma region Mesh
	if (FAILED(Ready_Meshes(eType, pAIScene, PreTransformMatrix))) {
		return E_FAIL;
	}
#pragma endregion
#pragma region Material
	if (FAILED(Ready_Materials(pAIScene, pModelFilePath))) {
		return E_FAIL;
	}
#pragma endregion
#pragma region Animation
	if (FAILED(Ready_Animations(pAIScene))) {
		return E_FAIL;
	}
#pragma endregion
	return S_OK;
}

HRESULT CLevel_ObjectViewer::Save_Model(const _char* pModelFilePath)
{
	_char		szTextureFilePath[MAX_PATH] = {};
	_char		szDrive[MAX_PATH] = {};
	_char		szDir[MAX_PATH] = {};
	_char		szFileName[MAX_PATH] = {};
	_splitpath_s(pModelFilePath, szDrive, MAX_PATH, szDir, MAX_PATH, szFileName, MAX_PATH, nullptr, 0);


	strcpy_s(szTextureFilePath, szDrive);
	strcat_s(szTextureFilePath, szDir);
	strcat_s(szTextureFilePath, szFileName);
	strcat_s(szTextureFilePath, ".bin");

	_wstring wstrPath = CMyTools::ToWstring(string(szTextureFilePath));
	HANDLE	hFile = CreateFile(wstrPath.c_str(),
		GENERIC_WRITE, NULL,
		NULL, CREATE_ALWAYS,
		FILE_ATTRIBUTE_NORMAL, NULL
	);

	if (hFile == INVALID_HANDLE_VALUE)
	{
		item_Log.append(szTextureFilePath);
		item_Log.append("Save Fail\n");
		//MessageBox(g_hWnd, wstrPath.c_str(), _T(" Save Fail"), MB_OK);
		CloseHandle(hFile);
		return E_FAIL;
	}

	DWORD	dwByte(0);

	_uint iNumBone = (_uint)m_pDesc->pBones->size();
	_uint iNumMesh = (_uint)m_pDesc->pMeshes->size();
	_uint iNumMaterial = (_uint)m_pDesc->pMaterials->size();
	_uint iNumAnimation = (_uint)m_pDesc->pAnimations->size();
	WriteFile(hFile, &iNumBone, sizeof(_uint), &dwByte, nullptr);
	WriteFile(hFile, &iNumMesh, sizeof(_uint), &dwByte, nullptr);
	WriteFile(hFile, &iNumMaterial, sizeof(_uint), &dwByte, nullptr);
	WriteFile(hFile, &iNumAnimation, sizeof(_uint), &dwByte, nullptr);
	WriteFile(hFile, &m_pDesc->eType, sizeof(MODEL), &dwByte, nullptr);
	WriteFile(hFile, &m_pDesc->PreTransformMatrix, sizeof(_float4x4), &dwByte, nullptr);
	WriteFile(hFile, &m_pDesc->iRootBoneIndex, sizeof(_uint), &dwByte, nullptr);
	for (_uint i = 0; i < iNumBone; ++i) { // 본 저장구문
		if (FAILED((*m_pDesc->pBones)[i]->SaveAsBinary(hFile, dwByte))) {
			return E_FAIL;
		}
	}
	for (_uint i = 0; i < iNumMesh; ++i) { // 메시 저장구문
		if (FAILED((*m_pDesc->pMeshes)[i]->SaveAsBinary(hFile, dwByte))) {
			return E_FAIL;
		}
	}
	for (_uint i = 0; i < iNumMaterial; ++i) { // 머테리얼 저장구문
		if (FAILED((*m_pDesc->pMaterials)[i]->SaveAsBinary(hFile, dwByte))) {
			return E_FAIL;
		}
	}
	for (_uint i = 0; i < iNumAnimation; ++i) { // 애니메이션 저장구문
		if (FAILED((*m_pDesc->pAnimations)[i]->SaveAsBinary(hFile, dwByte))) {
			return E_FAIL;
		}
	}

	CloseHandle(hFile);

	item_Log.append("Save Success\t");
	item_Log.append(szTextureFilePath);
	item_Log.append("\n");
	//MessageBox(g_hWnd, wstrPath.c_str(), _T("성공"), MB_OK);

	return S_OK;
}

HRESULT CLevel_ObjectViewer::Ready_Meshes(MODEL eType, const aiScene* pAIScene, _fmatrix& PreTransformMatrix)
{
	_uint iNumMeshes = pAIScene->mNumMeshes;

	vector<CMesh*>* pMeshes = m_pDesc->pMeshes = new vector<CMesh*>;
	pMeshes->reserve(iNumMeshes);

	for (size_t i = 0; i < iNumMeshes; ++i)
	{
		CMesh* pMesh = CMesh::Create(m_pDevice, m_pContext, eType, *(m_pDesc->pBones), pAIScene->mMeshes[i], PreTransformMatrix);
		if (nullptr == pMesh) {
			return E_FAIL;
		}

		pMeshes->push_back(pMesh);
	}
	pMeshes->shrink_to_fit();
	return S_OK;
}

HRESULT CLevel_ObjectViewer::Ready_Materials(const aiScene* pAIScene, const _char* pModelFilePath)
{
	_uint iNumMaterials = pAIScene->mNumMaterials;
	vector<CMaterial*>* pMaterials = m_pDesc->pMaterials = new vector<CMaterial*>;
	pMaterials->reserve(iNumMaterials);
	for (size_t i = 0; i < iNumMaterials; ++i) {
		CMaterial* pMaterial = CMaterial::Create(m_pDevice, m_pContext, pModelFilePath, pAIScene->mMaterials[i]);
		if (nullptr == pMaterial) {
			return E_FAIL;
		}
		pMaterials->push_back(pMaterial);
	}
	pMaterials->shrink_to_fit();
	return S_OK;
}

HRESULT CLevel_ObjectViewer::Ready_Animations(const aiScene* pAIScene)
{
	_uint iNumAnimations = pAIScene->mNumAnimations;
	vector<CAnimation*>* pAnimations = m_pDesc->pAnimations = new vector<CAnimation*>;
	pAnimations->reserve(iNumAnimations);
	for (size_t i = 0; i < iNumAnimations; i++)
	{
		CAnimation* pAnimation = CAnimation::Create(*m_pDesc->pBones, pAIScene->mAnimations[i]);
		if (nullptr == pAnimation)
			return E_FAIL;

		m_pDesc->pAnimations->push_back(pAnimation);
	}

	return S_OK;
}

HRESULT CLevel_ObjectViewer::Ready_Bones(const aiNode* pAINode, _int iParentIndex)
{
	CBone* pBone = CBone::Create(pAINode, iParentIndex);
	if (nullptr == pBone) {
		return E_FAIL;
	}

	m_pDesc->pBones->push_back(pBone);

	_int	iParent = (_int)(m_pDesc->pBones->size() - 1);

	for (size_t i = 0; i < pAINode->mNumChildren; i++)
	{
		Ready_Bones(pAINode->mChildren[i], iParent);
	}

	return S_OK;
}

CLevel_ObjectViewer* CLevel_ObjectViewer::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID)
{
	CLevel_ObjectViewer* pInstance = new CLevel_ObjectViewer(pDevice, pContext, eLevelID);

	if (FAILED(pInstance->Initialize()))
	{
		MSG_BOX("Failed to Created : CLevel_ObjectViewer");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CLevel_ObjectViewer::Free()
{
	__super::Free();


}
