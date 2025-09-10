#include "pch.h"
#include "Skill_SetBlock.h"


CSkill_SetBlock::CSkill_SetBlock(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    : CSkill(pDevice, pContext)
{
}

void CSkill_SetBlock::Update(_float fTimeDelta)
{
    if (NOT(m_bEquipped)) {
        return;
    }
    Reduce_CoolTime(fTimeDelta);
}

HRESULT CSkill_SetBlock::UseSkill()
{
    if (m_fRemainingCoolTime == 0) {
        m_fRemainingCoolTime = m_fInitialCoolTime;
        return S_OK;
    }
    return E_FAIL;
}
HRESULT CSkill_SetBlock::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg))) {
        return E_FAIL;
    }

    m_iKind = SKILLKIND_ACTIVE | SKILLKIND_OTHER_TARGET;
    m_iSerialCode = { 26 }; // 텍스쳐 인덱스에 쓰이는거
    m_fRemainingCoolTime = { 10.f };
    m_fInitialCoolTime = { 10.f };

    return S_OK;
}

CSkill_SetBlock* CSkill_SetBlock::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
    CSkill_SetBlock* pInstance = new CSkill_SetBlock(pDevice, pContext);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        MSG_BOX("Failed to Created : CSkill_SetBlock");
        SAFE_RELEASE(pInstance);
    }

    return pInstance;
}

void CSkill_SetBlock::Free()
{
    __super::Free();
}

void CSkill_SetBlock::Describe_Entity()
{
}
