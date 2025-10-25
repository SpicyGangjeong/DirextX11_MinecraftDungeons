#include "pch.h"
#include "EffectGroup.h"
#include "EffectParts.h"

CEffectGroup::CEffectGroup(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CContainerObject{ pDevice, pContext }
{
}

CEffectGroup::CEffectGroup(const CEffectGroup& rhs)
	: CContainerObject(rhs),
	m_iClippingTextureIndex{ rhs.m_iClippingTextureIndex },
	m_iDisolvingTextureIndex{ rhs.m_iDisolvingTextureIndex }
{
}


HRESULT CEffectGroup::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CEffectGroup::Ready_Components(void* pArg)
{
	if (FAILED(Add_Component<CTexture>("Sub_ClippingTexture", g_iStaticLevel, &m_pClippingTextureCom, m_pGameInstance->Find_Textures(TEXT("Clipping"))))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CTexture>("Sub_DisolvingTexture", g_iStaticLevel, &m_pDisolvingTextureCom, m_pGameInstance->Find_Textures(TEXT("Disolving"))))) {
		return E_FAIL;
	}
	EFFECTGROUP_DESC* pDesc = static_cast<EFFECTGROUP_DESC*>(pArg);
	m_fMaximumLifeTime = pDesc->fMaximumLifeTime;
	m_fAnimDuration = pDesc->fAnimDuration;
	m_fPlaySpeed = pDesc->fPlaySpeed;
	m_pTransformCom->Set_WorldMatrix(XMMatrixScalingFromVector(XMLoadFloat3(&pDesc->vScale)) * XMMatrixRotationRollPitchYawFromVector(XMLoadFloat3(&pDesc->vEulerRadian)) * XMMatrixTranslationFromVector(XMLoadFloat3(&pDesc->vTranslation)));
	return S_OK;
}

void CEffectGroup::Priority_Update(_float fTimeDelta)
{
	fTimeDelta *= m_fPlaySpeed;

	while (NOT(m_StartList.empty()))
	{
		if (m_fAccumulatedTime > m_StartList.front().first) {
			m_StartList.front().second->Set_Visible(true);
			m_StartList.pop_front();
		}
		else {
			break;
		}
	}
	__super::Priority_Update(fTimeDelta);
}

void CEffectGroup::Update(_float fTimeDelta)
{
	if (nullptr != m_pOwner) {
		if (true == m_pOwner->isDead()) {
			Set_Dead();
		}
	}
	fTimeDelta *= m_fPlaySpeed;

	m_fAccumulatedTime += fTimeDelta;
	m_fRatio = m_fAccumulatedTime / m_fMaximumLifeTime;
	__super::Update(fTimeDelta);
	if (m_fAccumulatedTime >= m_fMaximumLifeTime) {
		m_bDead = true;
	}
}

void CEffectGroup::Late_Update(_float fTimeDelta)
{
	fTimeDelta *= m_fPlaySpeed;

	__super::Late_Update(fTimeDelta);
}

HRESULT CEffectGroup::Render()
{
	return S_OK;
}

void CEffectGroup::Additional_BlendingShaderResources(CEffectParts* pEndedPart)
{
	CShader* pShader = pEndedPart->Find_Component<CShader>("Main_CShader");
	m_pClippingTextureCom->Bind_ShaderResource(pShader, "g_ClippingTexture", m_iClippingTextureIndex);

	_float2 vClipBoxInfo = { 0.5f, 0.5f };
	pShader->Bind_RawValue("g_vClipBoxSize", &vClipBoxInfo, sizeof(_float2));

	vClipBoxInfo = { 0.f, 0.f };
	pShader->Bind_RawValue("g_vClipBoxLTPos", &vClipBoxInfo, sizeof(_float2));
}

void CEffectGroup::OnCollision(CGameObject* pOther)
{
}
void CEffectGroup::OnHit(CGameObject* pOther, CGameObject* pCaller)
{
}
void CEffectGroup::RegisterEffectParts(_float fStartTimeRatio, _float fMaximumLifeTime, CEffectParts* pDestPart)
{
	m_StartList.emplace_back(make_pair(fStartTimeRatio * m_fAnimDuration, pDestPart));
	pDestPart->Set_MaximumLifeTime(fMaximumLifeTime);
}
HRESULT CEffectGroup::Binding_DisolvingResource(CShader* pShader)
{
	if (FAILED(m_pDisolvingTextureCom->Bind_ShaderResource(pShader, "g_DisolveTexture", m_iDisolvingTextureIndex))) {
		return E_FAIL;
	}
	return S_OK;
}
void CEffectGroup::Free()
{
	for (auto& Pair : m_PartObjects) {
		Pair.second->Set_Dead();
	}

	__super::Free();

	SAFE_RELEASE(m_pDisolvingTextureCom);
	SAFE_RELEASE(m_pClippingTextureCom);
}

HRESULT CEffectGroup::Bind_ShaderResources()
{
	return S_OK;
}
