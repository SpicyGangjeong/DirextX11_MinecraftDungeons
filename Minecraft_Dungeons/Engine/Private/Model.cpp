#include "pch.h"
#include "Model.h"
#include "Bone.h"
#include "Mesh.h"
#include "Material.h"
#include "Animation.h"
#include "LerpAnim.h"

CModel::CModel(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CComponent{ pDevice, pContext }
{
}

CModel::CModel(const CModel& rhs)
	: CComponent(rhs)
{
}

HRESULT CModel::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CModel::Initialize(void* pArg)
{
	MODEL_DESC* pDesc = (static_cast<MODEL_DESC*>(pArg));
	m_eType = pDesc->eType;
	m_PreTransformMatrix = pDesc->PreTransformMatrix;

	_uint iNumBones = (_uint)(pDesc->pBones->size());	// 본을 그대로 깊은복사, 본은 객체마다 모두 다른 본으로 가지고 있음
	m_Bones.reserve(iNumBones);
	for (_uint i = 0; i < iNumBones; ++i) {
		m_Bones.push_back((*pDesc->pBones)[i]->Clone()); // 멤버가 POD밖에 없기 때문에 그대로 복사가 가능함
	}

	m_Meshes = *(static_cast<vector<CMesh*>*>(pDesc->pMeshes)); // 메시는 디스크립션(원본)의 것을 얕은 복사
	m_iNumMeshes = (_uint)m_Meshes.size();
	for (auto& pMesh : m_Meshes) { SAFE_ADDREF(pMesh); }
	
	m_Materials = *(static_cast<vector<CMaterial*>*>(pDesc->pMaterials)); // 머테리얼도 원본의 것을 얕은 복사
	m_iNumMaterials = (_uint)m_Materials.size();
	for (auto& pMaterial : m_Materials) { SAFE_ADDREF(pMaterial); }

	m_iNumAnimations = (_uint)(pDesc->pAnimations->size()); // 애니메이션
	m_Animations.reserve(m_iNumAnimations);
	for (_uint i = 0; i < m_iNumAnimations; ++i) {
		m_Animations.push_back((*pDesc->pAnimations)[i]->Clone()); // 멤버 전부  얕은복사.
	}

	m_pLerpAnim = CLerpAnim::Create(iNumBones, m_fDuration, 1.f, m_Bones);

	return S_OK;
}

_int CModel::Get_BoneIndex(const _char* pBoneName, vector<class CBone*> Bones)
{
	_int iBoneIndex = {};
	vector<CBone*>::const_iterator iter = find_if(Bones.begin(), Bones.end(), [&](CBone* pBone)->_bool {
		if (true == pBone->Compare_Name(pBoneName)) {
			return true;
		}
		++iBoneIndex;
		return false;
		});
	if (iter == Bones.end()) {

		return -1;
	}

	return iBoneIndex;
}

void CModel::Change_AnimationIndex(_int iAnimationIndex, _bool bIsLoop)
{
	if (m_iCurrentAnimIndex == -1) { m_iCurrentAnimIndex = iAnimationIndex; return; }
	if (m_iCurrentAnimIndex == iAnimationIndex) { return; }
	m_bLerping = true;

	m_Animations[m_iCurrentAnimIndex]->Depart_Animation(); // 애니메이션 종료 이벤트 ( 럴프애님은 자체적으로 불림 )
	vector<_int>* BeforeAnimIndex = {}; 
	BeforeAnimIndex = m_Animations[m_iCurrentAnimIndex]->Capture_Bones(); // 영향을 받는 본 인덱스 추출 1
	vector<_int>* AfterAnimIndex = {}; 
	AfterAnimIndex =  m_Animations[iAnimationIndex]->Capture_Bones(); // 영향을 받는 본 인덱스 추출 2

	unordered_set<_int> UnionAnimIndex = {};
	vector<CLerpAnim::LERPDESC> LerpStartFrames;
	vector<CLerpAnim::LERPDESC> LerpEndFrames;
	for (_int i : *BeforeAnimIndex) {
		UnionAnimIndex.insert(i);
	}
	for (_int i : *AfterAnimIndex) {
		UnionAnimIndex.insert(i);
	}
	LerpStartFrames.reserve(UnionAnimIndex.size());
	LerpEndFrames.reserve(AfterAnimIndex->size());

	// 스타팅 키프레임 채우기 pair < 본인덱스, 키프레임 >
	for (auto iter = UnionAnimIndex.begin(); iter != UnionAnimIndex.end(); ++iter) {
		CLerpAnim::LERPDESC desc = {};
		desc.iSlot = *iter;
		m_Bones[desc.iSlot]->Get_KeyFrame(desc.tagKeyFrame, true); // 스타팅 키프레임 채우기
		LerpStartFrames.push_back(desc);
	}

	// 엔딩 키프레임 채우기 pair < 본인덱스, 키프레임 >
	vector<pair<_int, KEYFRAME*>> AfterKeyFrames = m_Animations[iAnimationIndex]->Get_StartFrameInfomations();
	for (auto iter = AfterKeyFrames.begin(); iter != AfterKeyFrames.end(); ++iter) {
		CLerpAnim::LERPDESC desc = {};
		desc.iSlot = (*iter).first;
		desc.tagKeyFrame = *(*iter).second;
		LerpEndFrames.push_back(desc);
	}

	// 럴프 애니메이션 시작
	m_pLerpAnim->Begin(m_Bones, LerpStartFrames, LerpEndFrames, m_fDuration);

	// 대상 애니메이션으로 이동
	m_iCurrentAnimIndex = iAnimationIndex;
	m_bIsLoop = bIsLoop;
}
HRESULT CModel::Bind_Material(_uint iMeshIndex, CShader* pShader, const _char* pConstantName, _uint iType, _uint iTextureIndex)
{
	if (iMeshIndex >= m_iNumMeshes) {
		return E_FAIL;
	}

	_uint		iMaterialIndex = m_Meshes[iMeshIndex]->Get_MaterialIndex();

	if (iMaterialIndex >= m_iNumMaterials) {
		return E_FAIL;
	}
	return m_Materials[iMaterialIndex]->Bind_SRV(pShader, pConstantName, iType, iTextureIndex);
}

HRESULT CModel::Bind_BoneMatrices(_uint iMeshIndex, CShader* pShader, const _char* pConstantName)
{
	if (iMeshIndex >= m_iNumMeshes) {
		return E_FAIL;
	}
	return m_Meshes[iMeshIndex]->Bind_BoneMatrices(m_Bones, pShader, pConstantName);
}

_bool CModel::Play_Animation(_float fTimeDelta)
{
	if (-1 == m_iCurrentAnimIndex || m_iCurrentAnimIndex >= (_int)m_iNumAnimations) {
		return false; // 잘못된 초기화
	}
	if (m_bLerping) { // 럴프중이면 자동으로 럴프 Update를 부름
		m_bLerping = m_pLerpAnim->Update_TransformationMatrices(m_Bones, fTimeDelta);
	}
	else { // 럴프중이지 않다면 실제 애니메이션 재생을 시작함
		m_bIsFinished = m_Animations[m_iCurrentAnimIndex]->Update_TransformationMatrices(m_Bones, m_bIsLoop, fTimeDelta);
	}

	for (auto& pBone : m_Bones) // 본 업데이트
	{
		pBone->Update_CombinedTransformationMatrix(m_Bones, XMLoadFloat4x4(&m_PreTransformMatrix));
	}

	return true;
}

_matrix CModel::Get_BoneMatrix(_uint iBoneIndex)
{
	return m_Bones[iBoneIndex]->Get_CombinedTransformationMatrix();
}

void CModel::Set_BoneCombinedTransformationMatrix(_uint iBoneIndex, _fmatrix dstMatrix)
{
	XMStoreFloat4x4(m_Bones[iBoneIndex]->Get_CombinedTransformationMatrixPtr(), dstMatrix);
}

HRESULT CModel::Render(_uint iMeshIndex)
{
	m_Meshes[iMeshIndex]->Bind_Resources();
	m_Meshes[iMeshIndex]->Render();

	return S_OK;
}

HRESULT CModel::Render_Indexed(_uint iMeshIndex, _uint IndexCount, _uint StartIndexLocation, _uint BaseVertexLocation)
{
	m_Meshes[iMeshIndex]->Bind_Resources();
	m_Meshes[iMeshIndex]->Render_Indexed(IndexCount, StartIndexLocation, BaseVertexLocation);

	return S_OK;
}

CModel* CModel::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CModel* pInstance = new CModel(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CModel");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CComponent* CModel::Clone(void* pArg, class CGameObject* pOwner)
{
	CModel* pInstance = new CModel(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CModel");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}


void CModel::Free()
{
	__super::Free();

	for (auto& pAnimation : m_Animations) {
		SAFE_RELEASE(pAnimation);
	}
	m_Animations.clear();

	for (auto& pMesh : m_Meshes) {
		SAFE_RELEASE(pMesh);
	}
	m_Meshes.clear();
	for (auto& pMaterial : m_Materials) {
		SAFE_RELEASE(pMaterial);
	}
	m_Materials.clear();
	for (auto& pBone : m_Bones) {
		SAFE_RELEASE(pBone);
	}
	m_Bones.clear();

	SAFE_RELEASE(m_pLerpAnim);
}

void CModel::Describe_Entity()
{
	GUI::Begin("Model_Desc");
	for (_uint i = 0; i < m_iNumAnimations; ++i) {
		if (GUI::Button(m_Animations[i]->Get_Name().c_str())) {
			Change_AnimationIndex(i, false);
		}
	}
	GUI::End();
	GUI::Begin("Bone_Desc");
	_uint iNumBones = (_uint)m_Bones.size();
	for (_uint i = 0; i < iNumBones; ++i){
		_float3 vPos = m_Bones[i]->Get_LocalPosition();
		GUI::PushID(i);
		GUI::DragFloat3(m_Bones[i]->Get_Name(), (_float*)&vPos, 1.f, 0.f, 0.f, "%.3f", ImGuiSliderFlags_NoInput);
		GUI::PopID();
	}
	GUI::End();
}
