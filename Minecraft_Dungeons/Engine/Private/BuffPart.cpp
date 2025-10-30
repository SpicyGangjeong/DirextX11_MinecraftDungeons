#include "pch.h"
#include "BuffPart.h"
#include "GameInstance.h"

const CBuffPart::BUFFINFO CBuffPart::s_BuffInfo[ENUM_CLASS(BUFFID::END)] = {
	/* FIRE */ 
	{ 6, 0.75f, 75.f },
	/* REGENERATION */
	{ 10, 0.25f, 120.f },
};

CBuffPart::CBuffPart(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CPartObject(pDevice, pContext)
{
}

CBuffPart::CBuffPart(const CBuffPart& rhs)
	: CPartObject(rhs)
{
}

HRESULT CBuffPart::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CBuffPart::Initialize(void* pArg)
{
	BUFFEFFECTS* pEffects = static_cast<BUFFEFFECTS*>(pArg);
	for (_int i = 0; i < ENUM_CLASS(BUFFID::END); ++i) {
		m_funcEnterEvent[i] = pEffects->funcEnterEvent[i];
		m_funcActiveEvent[i] = pEffects->funcActiveEvent[i];
		m_funcPassiveEvent[i] = pEffects->funcPassiveEvent[i];
		m_funcEndEvent[i] = pEffects->funcEndEvent[i];
	}

	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}

	return S_OK;
}

void CBuffPart::Priority_Update(_float fTimeDelta)
{
}

void CBuffPart::Update(_float fTimeDelta)
{
	Apply_Buff(fTimeDelta);
}

void CBuffPart::Late_Update(_float fTimeDelta)
{
}

HRESULT CBuffPart::Render()
{
	return S_OK;
}
HRESULT CBuffPart::Render_Shadow()
{
	return S_OK;
}

HRESULT CBuffPart::Push_Buff(BUFFID eID)
{
	_uint iBuffIndex = ENUM_CLASS(eID);
	if (nullptr == m_funcActiveEvent[iBuffIndex]) {
		return E_FAIL;
	}
	if (0 == m_Buffs[iBuffIndex].iRemainingTick) {
		if (nullptr != m_funcEnterEvent[iBuffIndex]) {
			m_funcEnterEvent[iBuffIndex]();
		}
	}
	m_Buffs[iBuffIndex].iRemainingTick = CBuffPart::s_BuffInfo[iBuffIndex].iMaximumTick + 1;

	return S_OK;
}

HRESULT CBuffPart::Ready_Components(void* pArg)
{
	return S_OK;
}

HRESULT CBuffPart::Bind_ShaderResources()
{
	return S_OK;
}

HRESULT CBuffPart::Apply_Buff(_float fTimeDelta)
{
	for (_uint iIndex = 0; iIndex < ENUM_CLASS(CBuffPart::BUFFID::END); ++iIndex) {
		if (0 == m_Buffs[iIndex].iRemainingTick) {
			continue;
		}
		if (nullptr != m_funcPassiveEvent[iIndex]) {
			m_funcPassiveEvent[iIndex]();
		}
		m_Buffs[iIndex].fRemainingTime -= fTimeDelta;
		if (0.f >= m_Buffs[iIndex].fRemainingTime) {
			m_Buffs[iIndex].fRemainingTime = CBuffPart::s_BuffInfo[iIndex].fTickInterval;
			m_funcActiveEvent[iIndex](CBuffPart::s_BuffInfo[iIndex].fBuffStrength);

			m_Buffs[iIndex].iRemainingTick--;
			if (0 == m_Buffs[iIndex].iRemainingTick) {
				if (nullptr != m_funcEndEvent[iIndex]) {
					m_funcEndEvent[iIndex]();
				}
			}
		}
	}
	return S_OK;
}

CBuffPart* CBuffPart::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CBuffPart* pInstance = new CBuffPart(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CBuffPart");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CBuffPart* CBuffPart::Clone(void* pArg, class CGameObject* pOwner)
{
	CBuffPart* pInstance = new CBuffPart(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CBuffPart");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CBuffPart::Free()
{
	__super::Free();
}

void CBuffPart::Describe_Entity()
{
}
