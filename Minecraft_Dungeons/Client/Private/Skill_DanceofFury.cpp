#include "pch.h"
#include "Skill_DanceofFury.h"


CSkill_DanceofFury::CSkill_DanceofFury(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    : CSkill(pDevice, pContext)
{
}

void CSkill_DanceofFury::Update(_float fTimeDelta)
{
    if (NOT(m_bEquipped)) {
        return;
    }
    Reduce_CoolTime(fTimeDelta);
}

HRESULT CSkill_DanceofFury::UseSkill()
{
    if (m_fRemainingCoolTime == 0) {
        m_fRemainingCoolTime = m_fInitialCoolTime;
        return S_OK;
    }
    return E_FAIL;
}
HRESULT CSkill_DanceofFury::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg))) {
        return E_FAIL;
    }

    return S_OK;
}
HRESULT CSkill_DanceofFury::Initialize_Prototype(void* pArg)
{
    if (FAILED(__super::Initialize_Prototype(pArg))) {
        return E_FAIL;
    }

    m_iKind = SKILLKIND_ACTIVE | SKILLKIND_OTHER_TARGET;
    m_iSerialCode = { 16 }; // 텍스쳐 인덱스에 쓰이는거
    m_fRemainingCoolTime = { 16.f };
    m_fInitialCoolTime = { 16.f };

    return S_OK;
}

CSkill_DanceofFury* CSkill_DanceofFury::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
    CSkill_DanceofFury* pInstance = new CSkill_DanceofFury(pDevice, pContext);

    if (FAILED(pInstance->Initialize_Prototype(pArg)))
    {
        MSG_BOX("Failed to Created : CSkill_DanceofFury");
        SAFE_RELEASE(pInstance);
    }

    return pInstance;
}

void CSkill_DanceofFury::Free()
{
    __super::Free();
}

void CSkill_DanceofFury::Describe_Entity()
{
}
