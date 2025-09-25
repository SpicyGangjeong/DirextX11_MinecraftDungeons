#include "pch.h"
#include "Skill_Distortion.h"


CSkill_Distortion::CSkill_Distortion(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    : CSkill(pDevice, pContext)
{
}

void CSkill_Distortion::Update(_float fTimeDelta)
{
    if (NOT(m_bEquipped)) {
        return;
    }
    Reduce_CoolTime(fTimeDelta);
}

HRESULT CSkill_Distortion::UseSkill()
{
    if (m_fRemainingCoolTime == 0) {
        m_fRemainingCoolTime = m_fInitialCoolTime;
        return S_OK;
    }
    return E_FAIL;
}
HRESULT CSkill_Distortion::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg))) {
        return E_FAIL;
    }

    return S_OK;
}
HRESULT CSkill_Distortion::Initialize_Prototype(void* pArg)
{
    if (FAILED(__super::Initialize_Prototype(pArg))) {
        return E_FAIL;
    }

    m_iKind = SKILLKIND_ACTIVE | SKILLKIND_OTHER_TARGET;
    m_iSerialCode = { 8 }; // 텍스쳐 인덱스에 쓰이는거
    m_fRemainingCoolTime = { 4.f };
    m_fInitialCoolTime = { 4.f };

    return S_OK;
}

CSkill_Distortion* CSkill_Distortion::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
    CSkill_Distortion* pInstance = new CSkill_Distortion(pDevice, pContext);

    if (FAILED(pInstance->Initialize_Prototype(pArg)))
    {
        MSG_BOX("Failed to Created : CSkill_Distortion");
        SAFE_RELEASE(pInstance);
    }

    return pInstance;
}

void CSkill_Distortion::Free()
{
    __super::Free();
}

void CSkill_Distortion::Describe_Entity()
{
}
