#include "pch.h"
#include "TriggerBox.h"

CTriggerBox::CTriggerBox(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CGameObject(pDevice, pContext)
{
}

CTriggerBox::CTriggerBox(const CTriggerBox& rhs)
	:CGameObject(rhs)
{
}

HRESULT CTriggerBox::SaveAsBinary(HANDLE hFile, DWORD& dwByte) {
	WriteFile(hFile, m_pTransformCom->Get_WorldMatrixPtr(), sizeof(_float4x4), &dwByte, nullptr);
	_uint iSize = (_uint)m_strTriggerName.length();
	WriteFile(hFile, &iSize, sizeof(_uint), &dwByte, nullptr);
	WriteFile(hFile, m_strTriggerName.data(), (DWORD)iSize, &dwByte, nullptr);
	iSize = (_uint)m_strEventName.length();
	WriteFile(hFile, &iSize, sizeof(_uint), &dwByte, nullptr);
	WriteFile(hFile, m_strEventName.data(), (DWORD)iSize, &dwByte, nullptr);
	return S_OK;
}

HRESULT CTriggerBox::LoadAsBinary(HANDLE hFile, DWORD& dwByte)
{
	_float4x4 tempWorldMatrix = {};
	if (!ReadFile(hFile, &tempWorldMatrix, sizeof(_float4x4), &dwByte, nullptr)) {
		return E_FAIL;
	}
	m_pTransformCom->Set_WorldMatrix(tempWorldMatrix);
	_uint iSize = {  };
	if (!ReadFile(hFile, &iSize, sizeof(_uint), &dwByte, nullptr)) {
		return E_FAIL;
	}
	m_strTriggerName.resize(iSize);
	if (!ReadFile(hFile, (void*)m_strTriggerName.data(), (DWORD)iSize, &dwByte, nullptr)) {
		return E_FAIL;
	}
	if (!ReadFile(hFile, &iSize, sizeof(_uint), &dwByte, nullptr)) {
		return E_FAIL;
	}
	m_strEventName.resize(iSize);
	if (!ReadFile(hFile, (void*)m_strEventName.data(), (DWORD)iSize, &dwByte, nullptr)) {
		return E_FAIL;
	}
	return S_OK;
}
void CTriggerBox::Priority_Update(_float fTimeDelta)
{
}

void CTriggerBox::Update(_float fTimeDelta)
{

}

void CTriggerBox::Late_Update(_float fTimeDelta)
{
	_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this, *vPos, m_pTransformCom->Get_Radius());
}

HRESULT CTriggerBox::Render()
{
	ID3D11RasterizerState* pRsOld = {};
	m_pContext->RSGetState(&pRsOld);
	m_pGameInstance->Set_RenderState(RENDERSTATE::RASTERIZE, TEXT("RS_NOCULL_WIREFRAME"));

	if (FAILED(Bind_ShaderResources())) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Begin(0))) {
		return E_FAIL;
	}
	if (FAILED(m_pVIBufferCom->Bind_Resources())) {
		return E_FAIL;
	}
	if (FAILED(m_pVIBufferCom->Render())) {
		return E_FAIL;
	}

	m_pContext->RSSetState(pRsOld);
	SAFE_RELEASE(pRsOld);

	return S_OK;
}

HRESULT CTriggerBox::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CTriggerBox::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}
	TRIGGERBOX_DESC* pDesc = static_cast<TRIGGERBOX_DESC*>(pArg);
	m_strTriggerName = pDesc->strTriggerName;
	m_strEventName = pDesc->strEventName;


	return S_OK;
}

HRESULT CTriggerBox::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_matWorld"))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_Matrix("g_matView", m_pGameInstance->Get_Transform_Float4x4(D3DTS::VIEW)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_Matrix("g_matProj", m_pGameInstance->Get_Transform_Float4x4(D3DTS::PROJ)))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CTriggerBox::Ready_Components(void* pArg)
{
	CTransform::TRANSFORM_DESC DescTransfrom = {};
	DescTransfrom.fRadius = 300.f;
	DescTransfrom.fRotationPerSec = 0.f;
	DescTransfrom.fSpeedPerSec = 0.f;
	if (FAILED(__super::Ready_Components(&DescTransfrom))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CVIBuffer_Cube>(g_iStaticLevel,
		&m_pVIBufferCom))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CShader>(g_iStaticLevel,
		&m_pShaderCom,
		m_pGameInstance->Find_Effects(FX_POSTEX)))) {
		return E_FAIL;
	}

	return S_OK;
}

CTriggerBox* CTriggerBox::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CTriggerBox* pInstance = new CTriggerBox(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CTriggerBox");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CTriggerBox* CTriggerBox::Clone(void* pArg, CGameObject* pOwner)
{
	CTriggerBox* pInstance = new CTriggerBox(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CTriggerBox");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CTriggerBox::Free()
{
	__super::Free();


	SAFE_RELEASE(m_pVIBufferCom);
	SAFE_RELEASE(m_pShaderCom);
}

void CTriggerBox::Describe_Entity()
{
}
