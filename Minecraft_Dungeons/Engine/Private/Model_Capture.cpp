#include "pch.h"
#include "Model_Capture.h" 
#include "GameInstance.h" 

CModel_Capture::CModel_Capture(ID3D11Device* pDevice, ID3D11DeviceContext* pContext):
	CComponent(pDevice, pContext)
{
}

CModel_Capture::CModel_Capture(const CModel_Capture& rhs)
	: CComponent(rhs)
{
}

HRESULT CModel_Capture::Update_Capture(_float fDeltaTime)
{
	list<CAPTUREINFO*>::iterator iter =  m_CaptureInfos.begin();
	for (;iter != m_CaptureInfos.end();)
	{
		CAPTUREINFO* pInfo = (*iter);
		pInfo->fCaptureLifeTime -= fDeltaTime;
		_float fTime = pInfo->fCaptureLifeTime;
		if (0 >= fTime) {
			memset(pInfo->pCaptureMatrices, 0, sizeof(_float4x4) * m_iNumBones);
			m_RemainingInfos.push(pInfo);
			iter = m_CaptureInfos.erase(iter);
			continue;
		}
		else {
			iter++;
		}
	}
	return S_OK;
}

HRESULT CModel_Capture::Render(CShader* pShader)
{
	_uint	iNumMesh = (_uint)m_Meshes.size();
	_float	fRatio = { 1.f };
	CAPTUREINFO* pInfo = { nullptr };
	list<CAPTUREINFO*>::iterator iter = m_CaptureInfos.begin();
	for (; iter != m_CaptureInfos.end(); ++iter)
	{
		pInfo = (*iter);
		fRatio = (pInfo->fCaptureLifeTime / m_fMaxCaptureLifeTime);
		if (FAILED(pShader->Bind_Matrix("g_matWorld", &pInfo->matWorld))) {
			return E_FAIL;
		}
		if (FAILED(pShader->Bind_RawValue("g_LifeRatio", &fRatio, sizeof(_float)))) {
			return E_FAIL;
		}
		for (_uint iMeshIndex = 0; iMeshIndex < iNumMesh; ++iMeshIndex) {
			if (FAILED(m_Meshes[iMeshIndex]->Bind_BoneMatrices(pInfo->pCaptureMatrices, pShader, "g_BoneMatrices"))) {
				return E_FAIL;
			}
			if (FAILED(m_Meshes[iMeshIndex]->Bind_Resources())) {
				return E_FAIL;
			}
			if (FAILED(pShader->Begin(m_iShaderPass))) {
				return E_FAIL;
			}
			if (FAILED(m_Meshes[iMeshIndex]->Render())) {
				return E_FAIL;
			}
		}
	}
	return S_OK;
}

HRESULT CModel_Capture::Capture_Model(CModel* pModel, const _float4x4& matCurrentWorld)
{
	CAPTUREINFO* pInfo = { nullptr };
	if (m_RemainingInfos.empty()) {
		pInfo = m_CaptureInfos.front();
		memset(pInfo->pCaptureMatrices, 0, sizeof(_float4x4) * m_iNumBones);
		m_CaptureInfos.pop_front();
	}
	else {
		pInfo = m_RemainingInfos.front();
		m_RemainingInfos.pop();
	}
	pModel->Get_BoneMatrices(pInfo->pCaptureMatrices);
	pInfo->matWorld = matCurrentWorld;
	pInfo->fCaptureLifeTime = m_fMaxCaptureLifeTime;
	m_CaptureInfos.emplace_back(pInfo);

	
	return S_OK;
}

HRESULT CModel_Capture::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CModel_Capture::Initialize(void* pArg)
{
	MODELCAPTURE_DESC* pDesc	= (static_cast<MODELCAPTURE_DESC*>(pArg));
	m_fMaxCaptureLifeTime		= pDesc->fMaxCaptureLifeTime;
	m_Meshes					= *pDesc->pMeshes;
	m_iShaderPass				= pDesc->iShaderPass;
	m_iMaximumCapture			= pDesc->iMaximumCapture;
	m_iNumBones					= pDesc->iNumBones;
	if (nullptr == pDesc->pMeshes ||
		pDesc->iMaximumCapture == 0 ||
		pDesc->iNumBones == 0) {
		return E_FAIL;
	}
	for (_uint i = 0; i < pDesc->iMaximumCapture; ++i) {
		CAPTUREINFO* pInfo = new CAPTUREINFO();
		pInfo->pCaptureMatrices = new _float4x4[pDesc->iNumBones];
		m_RemainingInfos.push(pInfo);
	}

	for (auto& pMesh : m_Meshes) { 
		SAFE_ADDREF(pMesh); 
	}
	return S_OK;
}

CModel_Capture* CModel_Capture::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CModel_Capture* pInstance = new CModel_Capture(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CModel_Capture");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CModel_Capture* CModel_Capture::Clone(void* pArg, class CGameObject* pOwner)
{
	CModel_Capture* pInstance = new CModel_Capture(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CModel_Capture");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CModel_Capture::Free()
{
	__super::Free();


	list<CAPTUREINFO*>::iterator iter = m_CaptureInfos.begin();
	for (; iter != m_CaptureInfos.end();) {
		Safe_Delete_Array((*iter)->pCaptureMatrices);
		Safe_Delete((*iter));
		iter = m_CaptureInfos.erase(iter);
	}
	while (NOT(m_RemainingInfos.empty()))
	{
		CAPTUREINFO* pInfo = m_RemainingInfos.front();
		Safe_Delete_Array(pInfo->pCaptureMatrices);
		Safe_Delete(pInfo);
		m_RemainingInfos.pop();
	}
	for (auto& pMeshes : m_Meshes) {
		SAFE_RELEASE(pMeshes);
	} m_Meshes.clear();
}

void CModel_Capture::Describe_Entity()
{
}
