#include "pch.h"
#include "Skill_Empty.h"


CSkill_Empty::CSkill_Empty(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    : CSkill(pDevice, pContext)
{
}

HRESULT CSkill_Empty::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg))) {
        return E_FAIL;
    }

    return S_OK;
}

void CSkill_Empty::Update(_float fTimeDelta)
{
    if (NOT(m_bEquipped)) {
        return;
    }
    Reduce_CoolTime(fTimeDelta);
}

HRESULT CSkill_Empty::UseSkill()
{
    if (m_fRemainingCoolTime == 0) {
        m_fRemainingCoolTime = m_fInitialCoolTime;
        return S_OK;
    }
    return E_FAIL;
}
HRESULT CSkill_Empty::Initialize_Prototype(void* pArg)
{
    if (FAILED(__super::Initialize(pArg))) {
        return E_FAIL;
    }

    m_iKind = SKILLKIND_NO_INITIALIZED;
    m_iSerialCode = { 31 }; // 텍스쳐 인덱스에 쓰이는거
    m_fRemainingCoolTime = { 5.f};
    m_fInitialCoolTime = { 8.f };

    return S_OK;
}

void CSkill_Empty::Free()
{
    __super::Free();
}

void CSkill_Empty::Describe_Entity()
{
}
