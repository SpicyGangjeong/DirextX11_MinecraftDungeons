#include "pch.h"
#include "Skill_RageSpear.h"


CSkill_RageSpear::CSkill_RageSpear(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    : CSkill(pDevice, pContext)
{
}

void CSkill_RageSpear::Update(_float fTimeDelta)
{
    if (NOT(m_bEquipped)) {
        return;
    }
    Reduce_CoolTime(fTimeDelta);
}

HRESULT CSkill_RageSpear::UseSkill()
{
    if (m_fRemainingCoolTime == 0) {
        m_fRemainingCoolTime = m_fInitialCoolTime;
        return S_OK;
    }
    return E_FAIL;
}
HRESULT CSkill_RageSpear::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg))) {
        return E_FAIL;
    }

    return S_OK;
}
HRESULT CSkill_RageSpear::Initialize_Prototype(void* pArg)
{
    if (FAILED(__super::Initialize_Prototype(pArg))) {
        return E_FAIL;
    }

    m_iKind = SKILLKIND_ACTIVE | SKILLKIND_OTHER_TARGET;
    m_iSerialCode = { 14 }; // 텍스쳐 인덱스에 쓰이는거
    m_fRemainingCoolTime = { 17.f };
    m_fInitialCoolTime = { 17.f };

    return S_OK;
}

CSkill_RageSpear* CSkill_RageSpear::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
    CSkill_RageSpear* pInstance = new CSkill_RageSpear(pDevice, pContext);

    if (FAILED(pInstance->Initialize_Prototype(pArg)))
    {
        MSG_BOX("Failed to Created : CSkill_RageSpear");
        SAFE_RELEASE(pInstance);
    }

    return pInstance;
}

void CSkill_RageSpear::Free()
{
    __super::Free();
}

void CSkill_RageSpear::Describe_Entity()
{
}
