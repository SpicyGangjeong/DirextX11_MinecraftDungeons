#include "pch.h"
#include "EffectParts.h"
#include "GameInstance.h"
#include "EffectGroup.h"


CEffectParts::CEffectParts(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CEffectObject(pDevice, pContext)
{
}
CEffectParts::CEffectParts(const CEffectParts& rhs)
	: CEffectObject(rhs)
{
}
void CEffectParts::Priority_Update(_float fTimeDelta)
{
}
void CEffectParts::Update(_float fTimeDelta)
{
	if (true == m_bVisible) {
		{
			m_Desc.Info.fAccumulatedTime += fTimeDelta;
			if (m_Desc.Info.fAccumulatedTime >= m_Desc.Info.fMaximumTime) {
				if (false == m_Desc.Info.bRepeat) {
					m_Desc.Info.fAccumulatedTime = m_Desc.Info.fMaximumTime;
					m_bVisible = false;
					if (nullptr != m_funcOnEnd) {
						m_funcOnEnd(this);
					}
					return;
				}
				else {
					InitializeEffect();
				}
			}
			ApplyDelta(fTimeDelta);
		}
		XMStoreFloat4x4(&m_CombinedWorldMatrix,
			XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()) * XMLoadFloat4x4(m_pParentTransformCom->Get_WorldMatrixPtr()));
	}
}
void CEffectParts::Late_Update(_float fTimeDelta)
{
	if (true == m_bVisible) {
		_float4* vPos = (_float4*)(m_CombinedWorldMatrix.m[3]);
		m_pGameInstance->Add_RenderGroup(RENDER::BLEND, this, *vPos, m_pTransformCom->Get_Radius());
	}
}
void CEffectParts::InitializeEffectPart()
{
	InitializeEffect();
	m_bVisible = true;
}
void CEffectParts::Set_Visible(_bool bVisible)
{
	m_bVisible = bVisible;
}
void CEffectParts::Set_AccumulatedTime(_float fTime)
{
	m_Desc.Info.fAccumulatedTime = fTime;
}
void CEffectParts::Set_EndEvent(function<void(CEffectParts*)> funcEndEvent) 
{
	m_funcOnEnd = funcEndEvent; 
}
HRESULT CEffectParts::Initialize_Prototype()
{
	return S_OK;
}
HRESULT CEffectParts::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}
	EffectParts_DESC* pDesc = static_cast<EffectParts_DESC*>(pArg);
	m_funcAdditionalBidingResources_AlphaBlend = pDesc->funcAdditionalBidingResources_AlphaBlend;
		
	return S_OK;
}
HRESULT CEffectParts::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}
	return S_OK;
}
HRESULT CEffectParts::Bind_ShaderResources()
{
	if (m_bDead == true) {
		return S_OK;
	}
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_matWorld"))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_Matrix("g_matView", m_pGameInstance->Get_Transform_Float4x4(D3DTS::VIEW)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_Matrix("g_matProj", m_pGameInstance->Get_Transform_Float4x4(D3DTS::PROJ)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fFar", m_pGameInstance->Get_CurrentCameraFar(), sizeof(_float)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fTime", &m_Desc.Info.fAccumulatedTime, sizeof(_float)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fDeltaU", &m_Desc.Info.fDeltaU, sizeof(_float)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fDeltaV", &m_Desc.Info.fDeltaV, sizeof(_float)))) {
		return E_FAIL;
	}
	if (nullptr != m_funcAdditionalBidingResources_AlphaBlend) {
		m_funcAdditionalBidingResources_AlphaBlend(this);
	}
	return S_OK;
}
CEffectParts* CEffectParts::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CEffectParts* pInstance = new CEffectParts(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CEffectParts");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CEffectParts* CEffectParts::Clone(void* pArg, class CGameObject* pOwner)
{
	CEffectParts* pInstance = new CEffectParts(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CEffectParts");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
void CEffectParts::Free()
{
	__super::Free();
}
void CEffectParts::Describe_Entity()
{
}