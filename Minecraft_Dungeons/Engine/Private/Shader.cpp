#include "pch.h"
#include "Shader.h"

CShader::CShader(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :CComponent(pDevice, pContext)
{
}

CShader::CShader(const CShader& rhs)
    :CComponent(rhs)
{
}

HRESULT CShader::Initialize_Prototype(const _tchar* pShaderFilePath, const D3D11_INPUT_ELEMENT_DESC* pElements, _uint iNumElements)
{
	UINT HLSLFlags = D3DCOMPILE_ENABLE_STRICTNESS;
	#ifdef _DEBUG
		HLSLFlags |= D3DCOMPILE_DEBUG;
	#endif
	D3DX11CompileEffectFromFile(pShaderFilePath, nullptr, nullptr, HLSLFlags, 0, m_pDevice,  &m_pEffect, nullptr);



	m_pEffect->GetTechniqueByIndex(0);

    return S_OK;
}

HRESULT CShader::Initialize(void* pArg)
{
    return S_OK;
}

CShader* CShader::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const _tchar* pShaderFilePath, const D3D11_INPUT_ELEMENT_DESC* pElements, _uint iNumElements)
{
	CShader* pInstance = new CShader(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype(pShaderFilePath, pElements, iNumElements)))
	{
		MSG_BOX("Failed to Created : CShader");
		Safe_Release(pInstance);
	}

	return pInstance;
}

CComponent* CShader::Clone(void* pArg, CGameObject* pOwner)
{
	CShader* pInstance = new CShader(*this);
	pInstance->m_pOwner = pOwner;

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CShader");
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CShader::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pEffect);
}

void CShader::Describe_Entity()
{
}
