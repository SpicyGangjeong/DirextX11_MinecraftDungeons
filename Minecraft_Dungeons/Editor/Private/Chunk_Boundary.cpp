#include "pch.h"

#include "Chunk_Boundary.h"
#include "GameInstance.h"

CChunk_Boundary::CChunk_Boundary(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CPartObject{ pDevice, pContext }
{
}

CChunk_Boundary::CChunk_Boundary(const CChunk_Boundary& rhs)
	: CPartObject(rhs)
{
}

HRESULT CChunk_Boundary::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CChunk_Boundary::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}
	CHUNKVIBUFFER_DESC* pDesc = static_cast<CHUNKVIBUFFER_DESC*>(pArg);
	_float3 vScale = { (_float)pDesc->m_iWidthX, (_float)pDesc->m_iWidthY, (_float)pDesc->m_iWidthZ };
	m_pTransformCom->Set_Scale(vScale);

	return S_OK;
}

void CChunk_Boundary::Priority_Update(_float fTimeDelta)
{
}

void CChunk_Boundary::Update(_float fTimeDelta)
{
	XMStoreFloat4x4(&m_CombinedWorldMatrix,
		XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()) * XMLoadFloat4x4(m_pParentTransformCom->Get_WorldMatrixPtr()));
}

void CChunk_Boundary::Late_Update(_float fTimeDelta)
{
	_float4* vPos = (_float4*)(m_CombinedWorldMatrix.m[3]);
	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this, *vPos, m_pTransformCom->Get_Radius());
}

HRESULT CChunk_Boundary::IsPicked()
{
	_matrix WorldMatrix = XMLoadFloat4x4(&m_CombinedWorldMatrix);
	pair<_float3*, _uint*> VTXIDXPair = m_pVIBufferCom->Get_VBPosition();
	_float3 vA = {};
	_float3 vB = {};
	_float3 vC = {};
	_float3 vHittedPosition = {};
	for (int i = 0; i < 36;) {
		XMStoreFloat3(&vA, XMVector3TransformCoord(XMLoadFloat3(&VTXIDXPair.first[VTXIDXPair.second[i++]]), WorldMatrix));
		XMStoreFloat3(&vB, XMVector3TransformCoord(XMLoadFloat3(&VTXIDXPair.first[VTXIDXPair.second[i++]]), WorldMatrix));
		XMStoreFloat3(&vC, XMVector3TransformCoord(XMLoadFloat3(&VTXIDXPair.first[VTXIDXPair.second[i++]]), WorldMatrix));
		if (m_pGameInstance->MousePicking_InWorldSapce(vA, vB, vC, vHittedPosition)) {
			return S_OK;
		}
	}
	return E_FAIL;
}

HRESULT CChunk_Boundary::SaveAsBinary(HANDLE hFile, DWORD& dwByte) {
	WriteFile(hFile, m_pTransformCom->Get_WorldMatrixPtr(), sizeof(_float4x4), &dwByte, nullptr);
	return S_OK;
}

HRESULT CChunk_Boundary::LoadAsBinary(HANDLE hFile, DWORD& dwByte)
{
	_float4x4 tempWorldMatrix = {};
	if (!ReadFile(hFile, &tempWorldMatrix, sizeof(_float4x4), &dwByte, nullptr)) {
		return E_FAIL;
	}
	m_pTransformCom->Set_WorldMatrix(tempWorldMatrix);
	return S_OK;
}
HRESULT CChunk_Boundary::Render()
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
HRESULT CChunk_Boundary::Ready_Components(void* pArg)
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
		m_pGameInstance->Find_Effects(FX_NORTEX)))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CChunk_Boundary::Bind_ShaderResources()
{
	if (FAILED(m_pShaderCom->Bind_Matrix("g_matWorld", &m_CombinedWorldMatrix))) {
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

CChunk_Boundary* CChunk_Boundary::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CChunk_Boundary* pInstance = new CChunk_Boundary(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CChunk_Boundary");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CChunk_Boundary* CChunk_Boundary::Clone(void* pArg, class CGameObject* pOwner)
{
	CChunk_Boundary* pInstance = new CChunk_Boundary(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CChunk_Boundary");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CChunk_Boundary::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pVIBufferCom);
	SAFE_RELEASE(m_pShaderCom);
}

void CChunk_Boundary::Describe_Entity()
{
}
