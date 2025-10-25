#include "pch.h"
#include "Model_Captured.h" 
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
		(*iter)->fCaptureLifeTime -= fDeltaTime;
		_float fTime = (*iter)->fCaptureLifeTime;
		if (0 >= fTime) {
			Safe_Delete_Array((*iter)->pCaptureMatrices);
			Safe_Delete((*iter));
			iter = m_CaptureInfos.erase(iter);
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
	CAPTUREINFO* pInfo = new CAPTUREINFO();
	pInfo->pCaptureMatrices = pModel->Get_BoneMatrices();
	pInfo->matWorld = matCurrentWorld;
	pInfo->fCaptureLifeTime = m_fMaxCaptureLifeTime;
	if (nullptr == pInfo->pCaptureMatrices) {
		return E_FAIL;
	}
	m_CaptureInfos.emplace_back(pInfo);
	if (m_CaptureInfos.size() > m_iMaximumCapture) {
		auto& iter = m_CaptureInfos.front();
		Safe_Delete_Array(iter->pCaptureMatrices);
		Safe_Delete(iter);
		m_CaptureInfos.pop_front();
	}
	return S_OK;
}

HRESULT CModel_Capture::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CModel_Capture::Initialize(void* pArg)
{
	MODELCAPTURE_DESC* pDesc = (static_cast<MODELCAPTURE_DESC*>(pArg));
	m_fMaxCaptureLifeTime	= pDesc->fMaxCaptureLifeTime;
	m_Meshes				= *pDesc->pMeshes;
	m_iShaderPass			= pDesc->iShaderPass;
	m_iMaximumCapture		= pDesc->iMaximumCapture;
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
	for (auto& pMeshes : m_Meshes) {
		SAFE_RELEASE(pMeshes);
	}
}

void CModel_Capture::Describe_Entity()
{
}
