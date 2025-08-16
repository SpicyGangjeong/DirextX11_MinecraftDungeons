#include "pch.h"
#include "PlayerInfo.h"
#include "SkillIndicator.h"
#include "Skill_SetBlock.h"
#include "Item.h"

#include "InventorySlot.h"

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
    m_pSkillSlots[iDestSlot]->Subscribe_Skill(pSkill); // 슬롯에 넣어주고
    m_pEquippedSkills[iDestSlot] = pSkill; // 채워준 다음에
    SAFE_ADDREF(pSkill); // 레퍼카운터 올려줌

    return S_OK;
}

HRESULT CPlayerInfo::Skill_UnEquip(_uint iDestSlot)
{
    CSkill* pExistedSkill = m_pEquippedSkills[iDestSlot]; // 기존 스킬을
    if (nullptr != pExistedSkill) {
        pExistedSkill->Set_UnEquip(); // 탈착이벤트 불러주고
        m_pSkillSlots[iDestSlot]->DeSubscribe_Skill(); // 슬롯에서 빼주고
        m_pEquippedSkills[iDestSlot] = nullptr; // 비워준 다음에
        SAFE_RELEASE(pExistedSkill); // 레퍼카운터 내려줌
    }
    return S_OK;
}

HRESULT CPlayerInfo::Designate_Slot(_uint iKey, CSkillIndicator* pSlot)
{
    if (nullptr != m_pSkillSlots[iKey] || nullptr == pSlot) {
        assert(false);
        return E_FAIL;
    }

    m_pSkillSlots[iKey] = pSlot;
    SAFE_ADDREF(pSlot);
    if (nullptr != m_pEquippedSkills[iKey]) {
        m_pSkillSlots[iKey]->Subscribe_Skill(m_pEquippedSkills[iKey]);
    }
    return S_OK;
}

HRESULT CPlayerInfo::Designate_Slot(_uint iIndex, CInventorySlot* pSlot)
{
    if (nullptr == m_InventoryItems[iIndex] || nullptr == pSlot) {
        assert(false);
        return E_FAIL;
    }
    if (iIndex >= INVEN_SIZE) {
        assert(false);
        return E_FAIL;
    }
    pSlot->Designate_Item(&m_InventoryItems[iIndex]);

    return S_OK;
}

void CPlayerInfo::Change_Level()
{
    for (CSkillIndicator* pSlot : m_pSkillSlots) {
        pSlot->DeSubscribe_Skill();
        SAFE_RELEASE(pSlot);
    }
    memset(m_pSkillSlots, 0, sizeof(m_pSkillSlots));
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

    m_InventoryItems.reserve(INVEN_SIZE);
    CItem::ITEMDESC ItemDesc = {};
    for (int i = 0; i < INVEN_SIZE; ++i) {
        ItemDesc.iSerialCode = i;
        m_InventoryItems.push_back(CItem::Create(m_pDevice, m_pContext, &ItemDesc));
    }

    return S_OK;
}


CPlayerInfo* CPlayerInfo::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    CPlayerInfo* pInstance = new CPlayerInfo(pDevice, pContext);

    if (FAILED(pInstance->Initialize()))
    {
        MSG_BOX("Failed to Created : CPlayerInfo");
        SAFE_RELEASE(pInstance);
    }

    return pInstance;
}

void CPlayerInfo::Free()
{
    __super::Free();


    for (CSkillIndicator* pSlot : m_pSkillSlots) {
        SAFE_RELEASE(pSlot);
    }
    for (CSkill* pEquippedSkill : m_pEquippedSkills) {
        SAFE_RELEASE(pEquippedSkill);
    }
    for (CSkill* pSkill : m_pSkills) {
        SAFE_RELEASE(pSkill);
    }
    for (CItem* pItem : m_InventoryItems) {
        SAFE_RELEASE(pItem);
    }

    SAFE_RELEASE(m_pDevice);
    SAFE_RELEASE(m_pContext);
}
