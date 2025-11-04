#include "pch.h"
#include "Skill_ShadowTrap.h"


CSkill_ShadowTrap::CSkill_ShadowTrap(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    : CSkill(pDevice, pContext)
{
}

void CSkill_ShadowTrap::Update(_float fTimeDelta)
{
    if (NOT(m_bEquipped)) {
        return;
    }
    Reduce_CoolTime(fTimeDelta);
}

HRESULT CSkill_ShadowTrap::UseSkill()
{
    if (m_fRemainingCoolTime == 0) {
        m_fRemainingCoolTime = m_fInitialCoolTime;
        return S_OK;
    }
    return E_FAIL;
}
HRESULT CSkill_ShadowTrap::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg))) {
        return E_FAIL;
    }

    return S_OK;
}
HRESULT CSkill_ShadowTrap::Initialize_Prototype(void* pArg)
{
    if (FAILED(__super::Initialize_Prototype(pArg))) {
        return E_FAIL;
    }

    m_iKind = SKILLKIND_ACTIVE | SKILLKIND_OTHER_TARGET;
    m_iSerialCode = { 12 }; // 텍스쳐 인덱스에 쓰이는거
    m_fRemainingCoolTime = { 12.f };
    m_fInitialCoolTime = { 12.f };

    return S_OK;
}

CSkill_ShadowTrap* CSkill_ShadowTrap::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
    CSkill_ShadowTrap* pInstance = new CSkill_ShadowTrap(pDevice, pContext);

    if (FAILED(pInstance->Initialize_Prototype(pArg)))
    {
        MSG_BOX("Failed to Created : CSkill_ShadowTrap");
        SAFE_RELEASE(pInstance);
    }

    return pInstance;
}

void CSkill_ShadowTrap::Free()
{
    __super::Free();
}

void CSkill_ShadowTrap::Describe_Entity()
{
}
