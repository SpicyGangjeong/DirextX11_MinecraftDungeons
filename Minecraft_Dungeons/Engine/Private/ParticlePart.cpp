#include "pch.h"
#include "ParticlePart.h"
#include "EffectGroup.h"
#include "GameInstance.h"

CParticlePart::CParticlePart(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CPartObject(pDevice, pContext)
{
}

CParticlePart::CParticlePart(const CParticlePart& rhs)
	:CPartObject(rhs)
{
}

void CParticlePart::Priority_Update(_float fTimeDelta)
{
}
void CParticlePart::Update(_float fTimeDelta)
{
	XMStoreFloat4x4(&m_CombinedWorldMatrix,
		XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()) * XMLoadFloat4x4(m_pParentTransformCom->Get_WorldMatrixPtr()));
}
void CParticlePart::Late_Update(_float fTimeDelta)
{
	if (true == m_pEffectGroup->isDead()) {
		return;
	}
	if (true == m_bVisible) {
		_float4* vPos = (_float4*)(m_CombinedWorldMatrix.m[3]);
		Compute_Depth();
		m_pGameInstance->Add_RenderGroup(RENDER::BLUR, this, *vPos, m_pTransformCom->Get_Radius());
		m_pGameInstance->Add_RenderGroup(RENDER::BLEND, this, *vPos, m_pTransformCom->Get_Radius());
	}
}
HRESULT CParticlePart::Render()
{
	if (true == m_pEffectGroup->isDead()) {
		return S_OK;
	}
	if (FAILED(Bind_ShaderResources())) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Begin(0))) {
		return E_FAIL;
	}
	if (FAILED(m_pVIBuffer->Render())) {
		return E_FAIL;
	}
	return S_OK;
}
HRESULT CParticlePart::Initialize_Prototype()
{
	return S_OK;
}
HRESULT CParticlePart::Initialize(void* pArg)
{
	m_pEffectGroup = static_cast<CEffectGroup*>(m_pOwner);
	PARTICLEPART_DESC* pDesc = static_cast<PARTICLEPART_DESC*>(pArg);
	m_iFuncIndex = pDesc->iFunc;
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CParticlePart::Ready_Components(void* pArg)
{
	{
		CTransform::TRANSFORM_DESC Desc = {};
		Desc.fRadius = 10.f;
		Desc.fRotationPerSec = XMConvertToRadians(60.f);
		Desc.fSpeedPerSec = 20.f;
		if (FAILED(__super::Ready_Components(&Desc))) {
			return E_FAIL;
		}
	}
	{
		/* Com_Shader */
		if (FAILED(Add_Component<CShader>("Main_CShader", g_iStaticLevel, &m_pShaderCom,
			m_pGameInstance->Find_Shader_Effects(TEXT("FX_MESH"))))) {
			return E_FAIL;
		}
	}
	{
		/* m_pVIBuffer */
		if (FAILED(Add_Component<CVIBuffer_Instance_Point>("Main_CVIBuffer_Instance_Point", g_iStaticLevel, &m_pVIBuffer,
			m_pGameInstance->Find_Shader_Effects(TEXT("FX_PARTICLE"))))) {
			return E_FAIL;
		}
	}
	return S_OK;
}
HRESULT CParticlePart::Bind_ShaderResources()
{
	if (m_bDead == true) {
		return S_OK;
	}
	if (FAILED(m_pShaderCom->Bind_Matrix("g_matWorld", &m_CombinedWorldMatrix))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_Matrix("g_matView", m_pGameInstance->Get_Transform_Float4x4(D3DTS::VIEW)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_Matrix("g_matProj", m_pGameInstance->Get_Transform_Float4x4(D3DTS::PROJ)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_vCamPosition", m_pGameInstance->Get_CamPosition(), sizeof(_float4)))) {
		return E_FAIL;
	}
	if (FAILED(m_pVIBuffer->Bind_SRV(m_pShaderCom, "g_DiffuseTexture", 0))) {
		return E_FAIL;
	}
	if (FAILED(m_pVIBuffer->Bind_SRV(m_pShaderCom, "g_MaskingTexture", 1))) {
		return E_FAIL;
	}
	if (FAILED(m_pVIBuffer->Bind_SRV(m_pShaderCom, "g_DisolveTexture", 2))) {
		return E_FAIL;
	}
	return S_OK;
}
CParticlePart* CParticlePart::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CParticlePart* pInstance = new CParticlePart(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CParticlePart");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CParticlePart* CParticlePart::Clone(void* pArg, class CGameObject* pOwner)
{
	CParticlePart* pInstance = new CParticlePart(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CParticlePart");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
void CParticlePart::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pShaderCom);
	SAFE_RELEASE(m_pVIBuffer);
}
void CParticlePart::Describe_Entity()
{
}