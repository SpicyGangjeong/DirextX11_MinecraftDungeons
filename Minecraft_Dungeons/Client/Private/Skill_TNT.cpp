#include "pch.h"
#include "Skill_TNT.h"


CSkill_TNT::CSkill_TNT(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    : CSkill(pDevice, pContext)
{
}

void CSkill_TNT::Update(_float fTimeDelta)
{
    if (NOT(m_bEquipped)) {
        return;
    }
    Reduce_CoolTime(fTimeDelta);
}

HRESULT CSkill_TNT::UseSkill()
{
    if (m_fRemainingCoolTime == 0) {
        m_fRemainingCoolTime = m_fInitialCoolTime;
        return S_OK;
    }
    return E_FAIL;
}
HRESULT CSkill_TNT::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg))) {
        return E_FAIL;
    }

    return S_OK;
}

HRESULT CSkill_TNT::Initialize_Prototype(void* pArg)
{
    if (FAILED(__super::Initialize_Prototype(pArg))) {
        return E_FAIL;
    }

    m_iKind = SKILLKIND_ACTIVE | SKILLKIND_OTHER_TARGET;
    m_iSerialCode = { 27 }; // 텍스쳐 인덱스에 쓰이는거
    m_fRemainingCoolTime = { 4.f };
    m_fInitialCoolTime = { 4.f };

    return S_OK;
}

CSkill_TNT* CSkill_TNT::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
    CSkill_TNT* pInstance = new CSkill_TNT(pDevice, pContext);

    if (FAILED(pInstance->Initialize_Prototype(pArg)))
    {
        MSG_BOX("Failed to Created : CSkill_TNT");
        SAFE_RELEASE(pInstance);
    }

    return pInstance;
}

void CSkill_TNT::Free()
{
    __super::Free();
}

void CSkill_TNT::Describe_Entity()
{
}
