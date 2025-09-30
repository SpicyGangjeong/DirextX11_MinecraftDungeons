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

HRESULT CShader::Bind_RawValue(const _char* pConstantName, const void* pData, _uint iLength)
{
	ID3DX11EffectVariable* pVariable = m_pEffect->GetVariableByName(pConstantName);
	if (nullptr == pVariable)
		return E_FAIL;

	return pVariable->SetRawValue(pData, 0, iLength);
}

HRESULT CShader::Bind_Matrix(const _char* pConstantName, const _float4x4* pMatrix)
{
	ID3DX11EffectVariable* pVariable = m_pEffect->GetVariableByName(pConstantName);
	if (nullptr == pVariable){
		return E_FAIL;
	}

	ID3DX11EffectMatrixVariable* pMatrixVariable = pVariable->AsMatrix();
	if (nullptr == pMatrixVariable){
		return E_FAIL;
	}

	return pMatrixVariable->SetMatrix(reinterpret_cast<const _float*>(pMatrix));
}

HRESULT CShader::Bind_Matrices(const _char* pConstantName, const _float4x4* pMatrices, _uint iNumMatrices)
{
	ID3DX11EffectVariable* pVariable = m_pEffect->GetVariableByName(pConstantName);
	if (nullptr == pVariable) {
		return E_FAIL;
	}

	ID3DX11EffectMatrixVariable* pMatrixVariable = pVariable->AsMatrix();
	if (nullptr == pMatrixVariable) {
		return E_FAIL;
	}

	return pMatrixVariable->SetMatrixArray(reinterpret_cast<const _float*>(pMatrices), 0, iNumMatrices);
}

HRESULT CShader::Bind_SRV(const _char* pConstantName, ID3D11ShaderResourceView* pSRV)
{
	ID3DX11EffectVariable* pVariable = m_pEffect->GetVariableByName(pConstantName);
	if (nullptr == pVariable){
		return E_FAIL;
	}

	ID3DX11EffectShaderResourceVariable* pSRVariable = pVariable->AsShaderResource();
	if (nullptr == pSRVariable){
		return E_FAIL;
	}

	return pSRVariable->SetResource(pSRV);
}

HRESULT CShader::Bind_SRVs(const _char* pConstantName, ID3D11ShaderResourceView** pSRVs, _uint iOffset, _uint iCount)
{
	ID3DX11EffectVariable* pVariable = m_pEffect->GetVariableByName(pConstantName);
	if (nullptr == pVariable){
		return E_FAIL;
	}

	ID3DX11EffectShaderResourceVariable* pSRVariable = pVariable->AsShaderResource();
	if (nullptr == pSRVariable) {
		return E_FAIL;
	}

	return pSRVariable->SetResourceArray(pSRVs, iOffset, iCount);
}

HRESULT CShader::Begin(_uint iPassIndex)
{
	if (iPassIndex >= m_iPassNum){
		return E_FAIL;
	}

	m_pContext->IASetInputLayout(m_pLayouts[iPassIndex]);

	m_pEffect->GetTechniqueByIndex(0)->GetPassByIndex(iPassIndex)->Apply(0, m_pContext);

	return S_OK;
}

HRESULT CShader::Initialize_Prototype()
{
    return S_OK;
}

HRESULT CShader::Initialize(void* pArg)
{
	if (nullptr == pArg) {
		return E_FAIL;
	}
	pair<ID3DX11Effect*, vector<ID3D11InputLayout*>*>* pPairInputs = static_cast<pair<ID3DX11Effect*, vector<ID3D11InputLayout*>*>*> (pArg);
	m_pEffect = pPairInputs->first;
	m_pLayouts = *pPairInputs->second;
	SAFE_ADDREF(m_pEffect);
	for (ID3D11InputLayout* iter : m_pLayouts) {
		SAFE_ADDREF(iter);
		m_iPassNum++;
	}

	return S_OK;
}

CShader* CShader::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CShader* pInstance = new CShader(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CShader");
		SAFE_RELEASE(pInstance);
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
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CShader::Free()
{
	__super::Free();
	if (m_bCloned) {
		for (ID3D11InputLayout* iter : m_pLayouts) {
		SAFE_RELEASE(iter);
	}
	SAFE_RELEASE(m_pEffect);
}
}
//void CShader::Free()
//{
//	__super::Free();
//	for (ID3D11InputLayout* iter : m_pLayouts) {
//		SAFE_RELEASE(iter);
//	}
//	SAFE_RELEASE(m_pEffect);
//}
//

void CShader::Describe_Entity()
{
}
