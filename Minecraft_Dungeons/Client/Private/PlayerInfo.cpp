#include "pch.h"
#include "PlayerInfo.h"
#include "Skill.h"
#include "SkillIndicator.h"
#include "Skill_SetBlock.h"


CPlayerInfo* CPlayerInfo::s_pInstance = nullptr;

void CPlayerInfo::Free()
{
    __super::Free();


    for (CSkillIndicator* pSlot : m_pSlots) {
        SAFE_RELEASE(pSlot);
    }
    for (CSkill* pEquippedSkill : m_pEquippedSkills) {
        SAFE_RELEASE(pEquippedSkill);
    }
    for (CSkill* pSkill : m_pSkills) {
        SAFE_RELEASE(pSkill);
    }


    SAFE_RELEASE(m_pDevice);
    SAFE_RELEASE(m_pContext);
}

CPlayerInfo* CPlayerInfo::Get_Instance(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    if (nullptr == s_pInstance) {
        s_pInstance = new CPlayerInfo(pDevice, pContext);
        if (FAILED(s_pInstance->Initialize())) {
            SAFE_RELEASE(s_pInstance);
        }
    }
    return s_pInstance;
}

_uint CPlayerInfo::Destroy_Instance() {
    unsigned int iRefCnt = {}; 
    if (nullptr != s_pInstance) {
        iRefCnt = s_pInstance->Release(); 
        if (0 == iRefCnt) {
            s_pInstance = nullptr;
        }
    } return iRefCnt;
};


CPlayerInfo::CPlayerInfo(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    : m_pDevice(pDevice),
    m_pContext(pContext)
{
    SAFE_ADDREF(m_pDevice);
    SAFE_ADDREF(m_pContext);
}

HRESULT CPlayerInfo::Update(_float fTimeDelta) {

    for (CSkill* pSkill : m_pEquippedSkills) {
        if (nullptr == pSkill) {
            continue;
        }
        pSkill->Update(fTimeDelta);
    }

    return S_OK;
}

HRESULT CPlayerInfo::Skill_Equip(_uint iSkillSerialCode, _uint iDestSlot)
{
    CSkill* pSkill = m_pSkills[iSkillSerialCode]; // 스킬을 꺼내고
    if (nullptr == pSkill) {
        return E_FAIL;
    }

    if (FAILED(Skill_UnEquip(iDestSlot))) { // 탈착
        return E_FAIL;
    }

    pSkill->Set_Equip(iDestSlot); // 장착 이벤트 불러주고
    m_pSlots[iDestSlot]->Subscribe_Skill(pSkill); // 슬롯에 넣어주고
    m_pEquippedSkills[iDestSlot] = pSkill; // 채워준 다음에
    SAFE_ADDREF(pSkill); // 레퍼카운터 올려줌

    return S_OK;
}

HRESULT CPlayerInfo::Skill_UnEquip(_uint iDestSlot)
{
    CSkill* pExistedSkill = m_pEquippedSkills[iDestSlot]; // 기존 스킬을
    if (nullptr != pExistedSkill) {
        pExistedSkill->Set_UnEquip(); // 탈착이벤트 불러주고
        m_pSlots[iDestSlot]->DeSubscribe_Skill(); // 슬롯에서 빼주고
        m_pEquippedSkills[iDestSlot] = nullptr; // 비워준 다음에
        SAFE_RELEASE(pExistedSkill); // 레퍼카운터 내려줌
    }
    return S_OK;
}

HRESULT CPlayerInfo::Designate_Slot(_uint iKey, CSkillIndicator* pIndicator)
{
    if (nullptr != m_pSlots[iKey] || nullptr == pIndicator) {
        assert(false);
        return E_FAIL;
    }

    m_pSlots[iKey] = pIndicator;
    SAFE_ADDREF(pIndicator);
    if (nullptr != m_pEquippedSkills[iKey]) {
        m_pSlots[iKey]->Subscribe_Skill(m_pEquippedSkills[iKey]);
    }
    return S_OK;
}

void CPlayerInfo::Change_Level()
{
    for (CSkillIndicator* pSlot : m_pSlots) {
        pSlot->DeSubscribe_Skill();
        SAFE_RELEASE(pSlot);
    }
    memset(m_pSlots, 0, sizeof(m_pSlots));
}

HRESULT CPlayerInfo::Initialize() {


    m_iStats[ENUM_CLASS(STAT::POWER)] = 10;
    m_iStats[ENUM_CLASS(STAT::AGILITY)] = 10;
    m_iStats[ENUM_CLASS(STAT::INTELLIGENT)] = 10;
    m_iStats[ENUM_CLASS(STAT::MAXHP)] = 100;
    m_iStats[ENUM_CLASS(STAT::HP)] = 90;
    m_iStats[ENUM_CLASS(STAT::ARMOR)] = 10;
    m_iStats[ENUM_CLASS(STAT::SPEED)] = 10;
    m_iStats[ENUM_CLASS(STAT::RAGE)] = 0;

    m_eStance = STANCE::STEVE;
    m_eCamPos = CAMERAPOS::TOP;

    CSkill_SetBlock::SKILLDESC_SetBlock SkillDesc = {};
    SkillDesc.iSerialCode = 26;
    m_pSkills[26] = CSkill_SetBlock::Create(m_pDevice, m_pContext, &SkillDesc);

    return S_OK;
}