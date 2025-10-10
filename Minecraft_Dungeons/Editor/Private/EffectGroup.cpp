#include "pch.h"
#include "EffectGroup.h"
#include "EffectParts.h"
#include "Information.h"

CEffectGroup::CEffectGroup(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CContainerObject{ pDevice, pContext }
{
}

CEffectGroup::CEffectGroup(const CEffectGroup& rhs)
	: CContainerObject(rhs)
{
}

HRESULT CEffectGroup::Initialize_Prototype()
{
	return S_OK;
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
	m_fAccumulatedTime += fTimeDelta;
	__super::Update(fTimeDelta);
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

}

HRESULT CEffectGroup::Bind_ShaderResources()
{
	return S_OK;
}
