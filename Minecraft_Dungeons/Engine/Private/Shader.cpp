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

HRESULT CShader::Bind_Resources()
{
	ID3DX11EffectMatrixVariable* pfxWvar = m_pEffect->GetVariableByName("g_matWorld")->AsMatrix();
	ID3DX11EffectMatrixVariable* pfxVvar = m_pEffect->GetVariableByName("g_matView")->AsMatrix();
	ID3DX11EffectMatrixVariable* pfxPvar = m_pEffect->GetVariableByName("g_matProj")->AsMatrix();

	XMMATRIX matWorld = XMMatrixTranspose(XMMatrixIdentity());
	XMMATRIX matView = XMMatrixTranspose(XMMatrixIdentity());
	XMMATRIX matProj = XMMatrixTranspose(XMMatrixOrthographicLH(1280, 720, 0.0f, 1.0f));

	pfxWvar->SetMatrix(reinterpret_cast<const float*>(&(matWorld)));
	pfxVvar->SetMatrix(reinterpret_cast<const float*>(&(matView)));
	pfxPvar->SetMatrix(reinterpret_cast<const float*>(&(matProj)));

	m_pContext->IASetInputLayout(m_pInputLayout);
	m_pEffect->GetTechniqueByIndex(0)->GetPassByIndex(0)->Apply(0, m_pContext);

	return S_OK;
}


HRESULT CShader::Initialize_Prototype()
{
    return S_OK;
}

HRESULT CShader::Initialize(void* pArg)
{
	m_pEffect = static_cast<ID3DX11Effect*>(pArg);
	if (nullptr == pArg) {
		return E_FAIL;
	}
	SAFE_ADDREF(m_pEffect);


	D3D11_INPUT_ELEMENT_DESC Elements[] = {
	{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
	{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
	};

	ID3DX11EffectTechnique* pTech = { nullptr };
	ID3DX11EffectPass* pPass = { nullptr };
	D3DX11_PASS_DESC passDesc = {};
	pTech = m_pEffect->GetTechniqueByIndex(0);
	pPass = pTech->GetPassByIndex(0);
	pPass->GetDesc(&passDesc);

	m_pDevice->CreateInputLayout(
		Elements,
		2,
		passDesc.pIAInputSignature,
		passDesc.IAInputSignatureSize,
		&m_pInputLayout
	);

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

	SAFE_RELEASE(m_pInputLayout);
	SAFE_RELEASE(m_pEffect);
}

void CShader::Describe_Entity()
{
}
