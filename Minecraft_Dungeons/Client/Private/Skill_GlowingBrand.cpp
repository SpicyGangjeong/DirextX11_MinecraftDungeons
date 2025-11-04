#include "pch.h"
#include "Skill_GlowingBrand.h"


CSkill_GlowingBrand::CSkill_GlowingBrand(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    : CSkill(pDevice, pContext)
{
}

void CSkill_GlowingBrand::Update(_float fTimeDelta)
{
    if (NOT(m_bEquipped)) {
        return;
    }
    Reduce_CoolTime(fTimeDelta);
}

HRESULT CSkill_GlowingBrand::UseSkill()
{
    if (m_fRemainingCoolTime == 0) {
        m_fRemainingCoolTime = m_fInitialCoolTime;
        return S_OK;
    }
    return E_FAIL;
}
HRESULT CSkill_GlowingBrand::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg))) {
        return E_FAIL;
    }

    return S_OK;
}
HRESULT CSkill_GlowingBrand::Initialize_Prototype(void* pArg)
{
    if (FAILED(__super::Initialize_Prototype(pArg))) {
        return E_FAIL;
    }

    m_iKind = SKILLKIND_ACTIVE | SKILLKIND_OTHER_TARGET;
    m_iSerialCode = { 13 }; // 텍스쳐 인덱스에 쓰이는거
    m_fRemainingCoolTime = { 23.f };
    m_fInitialCoolTime = { 23.f };

    return S_OK;
}

CSkill_GlowingBrand* CSkill_GlowingBrand::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
    CSkill_GlowingBrand* pInstance = new CSkill_GlowingBrand(pDevice, pContext);

    if (FAILED(pInstance->Initialize_Prototype(pArg)))
    {
        MSG_BOX("Failed to Created : CSkill_GlowingBrand");
        SAFE_RELEASE(pInstance);
    }

    return pInstance;
}

void CSkill_GlowingBrand::Free()
{
    __super::Free();
}

void CSkill_GlowingBrand::Describe_Entity()
{
}
