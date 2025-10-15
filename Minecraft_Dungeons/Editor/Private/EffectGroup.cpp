#include "pch.h"
#include "EffectGroup.h"
#include "EffectParts.h"
#include "Information.h"

CEffectGroup::CEffectGroup(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CContainerObject{ pDevice, pContext }
{
}

CEffectGroup::CEffectGroup(const CEffectGroup& rhs)
	: CContainerObject(rhs),
	m_iClippingTextureIndex{ rhs.m_iClippingTextureIndex }
{
}


HRESULT CEffectGroup::Initialize(void* pArg)
{
	m_iCollisionID = ENUM_CLASS(COLLIDABLEOBJECT::NOCOLLIDE);
	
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
	return S_OK;
}

void CEffectGroup::Update_MaximumLifeTime(_float fTime)
{
	if (fTime > m_fMaximumLifeTime) {
		m_fMaximumLifeTime = fTime;
	}
}

void CEffectGroup::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CEffectGroup::Update(_float fTimeDelta)
{
	static _float fPercent = 1.f;
	GUI::DragFloat("Speed", &fPercent, 0.01f, 0.f, 1.f);
	m_fAccumulatedTime += fTimeDelta * fPercent;
	m_fRatio = m_fAccumulatedTime / m_fMaximumLifeTime;
	__super::Update(fTimeDelta * fPercent);
	if (m_fAccumulatedTime >= m_fMaximumLifeTime) {
		m_bDead = true;
	}
}

void CEffectGroup::Late_Update(_float fTimeDelta)
{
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
void CEffectGroup::Free()
{
	for (auto& Pair : m_PartObjects) {
		Pair.second->Set_Dead();
	}

	__super::Free();

	SAFE_RELEASE(m_pClippingTextureCom);
}

HRESULT CEffectGroup::Bind_ShaderResources()
{
	return S_OK;
}
