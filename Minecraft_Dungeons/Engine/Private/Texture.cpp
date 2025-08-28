#include "pch.h"
#include "Texture.h"
#include "Shader.h"

CTexture::CTexture(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CComponent(pDevice, pContext)
{
}

CTexture::CTexture(const CTexture& rhs)
	:CComponent(rhs)
	, m_pSRVs{ rhs.m_pSRVs }
{
}


HRESULT CTexture::Bind_ShaderResource(CShader* pShader, const _char* pConstantName, _uint iTextureIndex)
{
	return pShader->Bind_SRV(pConstantName, (*m_pSRVs)[iTextureIndex]);
}

HRESULT CTexture::Bind_ShaderResources(CShader* pShader, const _char* pConstantName, _uint iOffset, _uint iCount)
{

	_uint iCnt = (iCount == UINT_MAX) ? (_uint)m_pSRVs->size() : iCount;
	return pShader->Bind_SRVs(pConstantName, m_pSRVs->data(), 0, iCnt);
}

ID3D11ShaderResourceView* CTexture::Get_SRV(_uint iTextureIndex)
{
	return (*m_pSRVs)[iTextureIndex];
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
	    SAFE_ADDREF(iter);
	}
	return S_OK;
}

CTexture* CTexture::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CTexture* pInstance = new CTexture(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CTexture");
		SAFE_RELEASE(pInstance);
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
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CTexture::Free()
{
	__super::Free();
	if (m_bCloned) {
		for (auto& pSRV : *m_pSRVs) {
			SAFE_RELEASE(pSRV);
		}
		//m_pSRVs->clear(); 이거 부르면 원본의 배열정보가 클리어돼서 하면 안댐
	}

}

void CTexture::Describe_Entity()
{
}
