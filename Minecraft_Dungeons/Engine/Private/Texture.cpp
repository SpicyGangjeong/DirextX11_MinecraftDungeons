#include "pch.h"
#include "Texture.h"

CTexture::CTexture(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CComponent(pDevice, pContext)
{
}

CTexture::CTexture(const CTexture& rhs)
	:CComponent(rhs)
	, m_pSRVs{ rhs.m_pSRVs }
{
}

HRESULT CTexture::Set_Texture(_uint iTextureIndex)
{
	return E_NOTIMPL;
}

HRESULT CTexture::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CTexture::Initialize(void* pArg)
{
	m_pSRVs = static_cast<vector<ID3D11ShaderResourceView*>*>(pArg);
	if (nullptr == pArg) {
		return E_FAIL;
	}

	for (auto& iter : *m_pSRVs) {
	    Safe_AddRef(iter);
	}
	return S_OK;
}

CTexture* CTexture::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CTexture* pInstance = new CTexture(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CTexture");
		Safe_Release(pInstance);
	}

	return pInstance;
}

CComponent* CTexture::Clone(void* pArg, CGameObject* pOwner)
{
	CTexture* pInstance = new CTexture(*this);
	pInstance->m_pOwner = pOwner;
	
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CTexture");
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CTexture::Free()
{
	__super::Free();
	if (m_bCloned) {
		for (auto& pSRV : *m_pSRVs) {
			Safe_Release(pSRV);
		}
		//m_pSRVs->clear();
	}

}

void CTexture::Describe_Entity()
{
}
