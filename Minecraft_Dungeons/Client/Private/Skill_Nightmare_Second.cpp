#include "pch.h"
#include "Skill_Nightmare_Second.h"
#include "GameObject.h"
#include "InfoInstance.h"
#include "PlayerInfo.h"


CSkill_Nightmare_Second::CSkill_Nightmare_Second(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    : CSkill(pDevice, pContext)
{
}

void CSkill_Nightmare_Second::Update(_float fTimeDelta)
{
    if (NOT(m_bEquipped)) {
        return;
    }
    if (nullptr == m_pTargetObject || true == m_pTargetObject->isDead() || m_fRemainingCoolTime <= 0) {
        CInfoInstance::GetInstance()->Skill_Equip(21, m_iInputKey);
    }

    if (m_fRemainingCoolTime > 0) {
        m_fRemainingCoolTime -= fTimeDelta;
    }
}

HRESULT CSkill_Nightmare_Second::UseSkill()
{
    if (NOT(m_pTargetObject->isDead()) && m_fRemainingCoolTime > 0) {
        return S_OK;
    }
    return E_FAIL;
}
void CSkill_Nightmare_Second::EnableSkill(CGameObject* pTarget)
{
    if (nullptr != m_pTargetObject) {
        SAFE_RELEASE(m_pTargetObject);
    }
    m_pTargetObject = pTarget;
    SAFE_ADDREF(pTarget);
    m_fRemainingCoolTime = m_fInitialCoolTime;
}
void CSkill_Nightmare_Second::Set_Equip(_int iKey)
{
    m_iInputKey = iKey; m_bEquipped = true;
}
void CSkill_Nightmare_Second::Set_UnEquip()
{
    m_iInputKey = 0; m_bEquipped = false;
    SAFE_RELEASE(m_pTargetObject);
    m_pTargetObject = nullptr;
    m_fRemainingCoolTime = m_fInitialCoolTime;
}

void CSkill_Nightmare_Second::Change_Level()
{
    SAFE_RELEASE(m_pTargetObject);
    m_pTargetObject = nullptr;
}

HRESULT CSkill_Nightmare_Second::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg))) {
        return E_FAIL;
    }

    CSkill_Nightmare_Second::Skill_Nightmare_Second_DESC* pDesc = static_cast<CSkill_Nightmare_Second::Skill_Nightmare_Second_DESC*>(pArg);
    EnableSkill(pDesc->pTarget);
    return S_OK;
}

HRESULT CSkill_Nightmare_Second::Initialize_Prototype(void* pArg)
{
    if (FAILED(__super::Initialize_Prototype(pArg))) {
        return E_FAIL;
    }

    m_iKind = SKILLKIND_ACTIVE | SKILLKIND_OTHER_TARGET;
    m_iSerialCode = { 29 }; // 텍스쳐 인덱스에 쓰이는거
    m_fRemainingCoolTime = { 8.f };
    m_fInitialCoolTime = { 8.f };

    return S_OK;
}

CSkill_Nightmare_Second* CSkill_Nightmare_Second::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
    CSkill_Nightmare_Second* pInstance = new CSkill_Nightmare_Second(pDevice, pContext);

    if (FAILED(pInstance->Initialize_Prototype(pArg)))
    {
        MSG_BOX("Failed to Created : CSkill_Nightmare_Second");
        SAFE_RELEASE(pInstance);
    }

    return pInstance;
}

void CSkill_Nightmare_Second::Free()
{
    __super::Free();
    SAFE_RELEASE(m_pTargetObject);
}

void CSkill_Nightmare_Second::Describe_Entity()
{
}
