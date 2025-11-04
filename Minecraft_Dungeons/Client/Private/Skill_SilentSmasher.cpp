#include "pch.h"
#include "Skill_SilentSmasher.h"


CSkill_SilentSmasher::CSkill_SilentSmasher(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    : CSkill(pDevice, pContext)
{
}

void CSkill_SilentSmasher::Update(_float fTimeDelta)
{
    if (NOT(m_bEquipped)) {
        return;
    }
    Reduce_CoolTime(fTimeDelta);
}

HRESULT CSkill_SilentSmasher::UseSkill()
{
    if (m_fRemainingCoolTime == 0) {
        m_fRemainingCoolTime = m_fInitialCoolTime;
        return S_OK;
    }
    return E_FAIL;
}
HRESULT CSkill_SilentSmasher::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg))) {
        return E_FAIL;
    }

    return S_OK;
}
HRESULT CSkill_SilentSmasher::Initialize_Prototype(void* pArg)
{
    if (FAILED(__super::Initialize_Prototype(pArg))) {
        return E_FAIL;
    }

    m_iKind = SKILLKIND_ACTIVE | SKILLKIND_OTHER_TARGET;
    m_iSerialCode = { 15 }; // 텍스쳐 인덱스에 쓰이는거
    m_fRemainingCoolTime = { 12.f };
    m_fInitialCoolTime = { 12.f };

    return S_OK;
}

CSkill_SilentSmasher* CSkill_SilentSmasher::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
    CSkill_SilentSmasher* pInstance = new CSkill_SilentSmasher(pDevice, pContext);

    if (FAILED(pInstance->Initialize_Prototype(pArg)))
    {
        MSG_BOX("Failed to Created : CSkill_SilentSmasher");
        SAFE_RELEASE(pInstance);
    }

    return pInstance;
}

void CSkill_SilentSmasher::Free()
{
    __super::Free();
}

void CSkill_SilentSmasher::Describe_Entity()
{
}
