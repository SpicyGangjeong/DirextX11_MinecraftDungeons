#include "pch.h"
#include "PlayerInfo.h"
#include "SkillIndicator.h"
#include "Skill_ShadowDot.h"
#include "Skill_Distortion.h"
#include "Skill_ShadowTrap.h"
#include "Skill_GlowingBrand.h"
#include "Skill_RageSpear.h"
#include "Skill_SilentSmasher.h"
#include "Skill_DanceofFury.h"
#include "Skill_Nightmare.h"
#include "Skill_Nightmare_Second.h"
#include "Skill_SetBlock.h"
#include "Skill_Potion.h"
#include "Skill_TNT.h"
#include "Item.h"

#include "InventorySlot.h"
CPlayerInfo::CPlayerInfo(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    : m_pDevice(pDevice),
    m_pContext(pContext)
{
    SAFE_ADDREF(m_pDevice);
    SAFE_ADDREF(m_pContext);
}

HRESULT CPlayerInfo::Update(_float fTimeDelta) 
{
    m_fStats[ENUM_CLASS(STAT::RAGE)] -= fTimeDelta;
    Clipping_Rage();
    for (CSkill* pSkill : m_pEquippedSkills) {
        if (nullptr == pSkill) {
            continue;
        }
        pSkill->Update(fTimeDelta);
    }
    if (m_fStats[ENUM_CLASS(STAT::HP)] > m_fStats[ENUM_CLASS(STAT::MAXHP)]) {
        m_fStats[ENUM_CLASS(STAT::HP)] = m_fStats[ENUM_CLASS(STAT::MAXHP)];
    }
    return S_OK;
}

_float CPlayerInfo::Modify_Stat(_uint iType, _float fVariation)
{
    m_fStats[iType] = max(0.f, m_fStats[iType] + fVariation);
    return m_fStats[iType];
}

_float CPlayerInfo::Get_Stat(_uint iType)
{
    return m_fStats[iType];
}

void CPlayerInfo::Set_Stat(_uint iType, _float fVariation)
{
    m_fStats[iType] = fVariation;
}

_uint CPlayerInfo::Get_SkillSerialCode(_uint iDestSlot)
{
    return m_pEquippedSkills[iDestSlot]->Get_SkillSerialCode();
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

HRESULT CPlayerInfo::Skill_Initialize(_uint iSkillSerialCode, void* pArg)
{
    CSkill* pExistedSkill = m_pSkills[iSkillSerialCode];
    pExistedSkill->Initialize(pArg);
    return S_OK;
}

void CPlayerInfo::ReduceRageSkillCoolTime()
{
    for (int i = ENUM_CLASS(SKILLSLOT::REAPER4); i < ENUM_CLASS(SKILLSLOT::END); ++i) {
        m_pEquippedSkills[i]->Reduce_CoolTime(1.5f);
    }
}

HRESULT CPlayerInfo::Use_SuperCadenza()
{
    _uint iRage = ENUM_CLASS(STAT::RAGE);
    if (200.f > m_fStats[iRage]) {
        return E_FAIL;
    }
    m_fStats[iRage] = 0.f;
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
    if (nullptr == pSlot) {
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
        if (nullptr == pSlot) {
            continue;
        }
        pSlot->DeSubscribe_Skill();
        SAFE_RELEASE(pSlot);
    }
    memset(m_pSkillSlots, 0, sizeof(m_pSkillSlots));
    for (CSkill* pSkill : m_pSkills) {
        if (nullptr == pSkill) {
            continue;
        }
        if (nullptr != pSkill) {
            pSkill->Change_Level();
        }
    }
}

void CPlayerInfo::Change_Stance()
{
    switch (m_eStance) {
    case STANCE::STEVE:
        m_eStance = STANCE::REAPER;
    break;
    case STANCE::REAPER:
        m_eStance = STANCE::STEVE;
    break;
    }
}

pair<_float, _int> CPlayerInfo::Get_RageInfo()
{
    Clipping_Rage();
    return { m_fStats[ENUM_CLASS(STAT::RAGE)], m_iRageLevel, };
}

void CPlayerInfo::Add_Rage(_float fAmount)
{
    m_fStats[ENUM_CLASS(STAT::RAGE)] += fAmount;
    Clipping_Rage();
}

HRESULT CPlayerInfo::UseSkill(_char cKey)
{
    _uint iSkillIndex = (m_eStance == STANCE::REAPER) ? ENUM_CLASS(SKILLSLOT::REAPER0) : 0;
    switch (cKey)
    {
    case 'Q':
        iSkillIndex += 0;
        break;      
    case 'E':       
        iSkillIndex += 1;
        break;      
    case 'R':       
        iSkillIndex += 2;
        break;      
    case 'F':       
        iSkillIndex += 3;
        break;      
    case 'Z':       
        iSkillIndex += 4;
        break;      
    case 'X':       
        iSkillIndex += 5;
        break;      
    case 'C':       
        iSkillIndex += 6;
        break;      
    case 'V':       
        iSkillIndex += 7;
        break;
    default:
        assert(false);
        return E_FAIL;
        break;
    }
    if (FAILED(m_pEquippedSkills[iSkillIndex]->UseSkill())) {
        return E_FAIL;
    }
    return S_OK;
}

void CPlayerInfo::Push_Item(CItem* pSrcItem)
{
    CItem* pDestItem = Find_ItemByCode(pSrcItem->Get_Code());
    if (nullptr == pDestItem) {
        _int iSlotIndex =  Find_EmptyItemSlot();
        if (-1 == iSlotIndex) {
            m_InventoryItems.push_back(pSrcItem);
        }
        else {
            m_InventoryItems[iSlotIndex] = pSrcItem;
        }
        return;
    }

    pDestItem->Push_AdditionalItem(pSrcItem->Get_ItemCount());
    SAFE_RELEASE(pSrcItem);
}

void CPlayerInfo::Swap_ItemSlots(_int iSrcIndex, _int iDestIndex)
{
    swap(m_InventoryItems[iSrcIndex], m_InventoryItems[iDestIndex]);
}

HRESULT CPlayerInfo::Initialize() {
    m_fStats[ENUM_CLASS(STAT::POWER)] = 680;
    m_fStats[ENUM_CLASS(STAT::AGILITY)] = 10;
    m_fStats[ENUM_CLASS(STAT::INTELLIGENT)] = 10;
    m_fStats[ENUM_CLASS(STAT::MAXHP)] = 1700;
    m_fStats[ENUM_CLASS(STAT::HP)] = 1700;
    m_fStats[ENUM_CLASS(STAT::ARMOR)] = 10;
    m_fStats[ENUM_CLASS(STAT::SPEED)] = 2;
    m_fStats[ENUM_CLASS(STAT::RAGE)] = 0;

    m_eCamPos = CAMERAPOS::TOP;

    {
        CSkill_ShadowDot::Skill_ShadowDot_DESC SkillDesc = {};
        SkillDesc.iSerialCode = 4;
        m_pSkills[SkillDesc.iSerialCode] = CSkill_ShadowDot::Create(m_pDevice, m_pContext, &SkillDesc);
    }
    {
        CSkill_Distortion::Skill_Distortion_DESC SkillDesc = {};
        SkillDesc.iSerialCode = 8;
        m_pSkills[SkillDesc.iSerialCode] = CSkill_Distortion::Create(m_pDevice, m_pContext, &SkillDesc);
    }
    {
        CSkill_ShadowTrap::Skill_ShadowTrap_DESC SkillDesc = {};
        SkillDesc.iSerialCode = 12;
        m_pSkills[SkillDesc.iSerialCode] = CSkill_ShadowTrap::Create(m_pDevice, m_pContext, &SkillDesc);
    }
    {
        CSkill_GlowingBrand::Skill_GlowingBrand_DESC SkillDesc = {};
        SkillDesc.iSerialCode = 13;
        m_pSkills[SkillDesc.iSerialCode] = CSkill_GlowingBrand::Create(m_pDevice, m_pContext, &SkillDesc);
    }
    {
        CSkill_RageSpear::Skill_RageSpear_DESC SkillDesc = {};
        SkillDesc.iSerialCode = 14;
        m_pSkills[SkillDesc.iSerialCode] = CSkill_RageSpear::Create(m_pDevice, m_pContext, &SkillDesc);
    }
    {
        CSkill_SilentSmasher::Skill_SilentSmasher_DESC SkillDesc = {};
        SkillDesc.iSerialCode = 15;
        m_pSkills[SkillDesc.iSerialCode] = CSkill_SilentSmasher::Create(m_pDevice, m_pContext, &SkillDesc);
    }
    {
        CSkill_DanceofFury::Skill_DanceofFury_DESC SkillDesc = {};
        SkillDesc.iSerialCode = 16;
        m_pSkills[SkillDesc.iSerialCode] = CSkill_DanceofFury::Create(m_pDevice, m_pContext, &SkillDesc);
    }
    {
        CSkill_Nightmare::Skill_NightMare_DESC SkillDesc = {};
        SkillDesc.iSerialCode = 21;
        m_pSkills[SkillDesc.iSerialCode] = CSkill_Nightmare::Create(m_pDevice, m_pContext, &SkillDesc);
    }
    {
        CSkill_SetBlock::tagSkill_SetBlock_DESC SkillDesc = {};
        SkillDesc.iSerialCode = 26;
        m_pSkills[SkillDesc.iSerialCode] = CSkill_SetBlock::Create(m_pDevice, m_pContext, &SkillDesc);
    }
    {
        CSkill_TNT::tagSkill_TNT_DESC SkillDesc = {};
        SkillDesc.iSerialCode = 27;
        m_pSkills[SkillDesc.iSerialCode] = CSkill_TNT::Create(m_pDevice, m_pContext, &SkillDesc);
    }
    {
        CSkill_Potion::tagSkill_Potion_DESC SkillDesc = {};
        SkillDesc.iSerialCode = 28;
        m_pSkills[SkillDesc.iSerialCode] = CSkill_Potion::Create(m_pDevice, m_pContext, &SkillDesc);
    }
    {
        CSkill_Nightmare_Second::tagSkill_Nightmare_Second_DESC SkillDesc = {};
        SkillDesc.iSerialCode = 29;
        m_pSkills[SkillDesc.iSerialCode] = CSkill_Nightmare_Second::Create(m_pDevice, m_pContext, &SkillDesc);
    }
    m_InventoryItems.resize(INVEN_SIZE);


    return S_OK;
}

void CPlayerInfo::Clipping_Rage()
{
    _uint indexRage = ENUM_CLASS(STAT::RAGE);
    _float fRage = m_fStats[indexRage];
    
    if (fRage < 0.f) { //Clipping
        m_fStats[indexRage] = 0.f;
        m_iRageLevel = 0;
    }
    else if (fRage > 300.f) {
        m_fStats[indexRage] = 300.f;
        m_iRageLevel = 2;
    }
    else if (fRage > 200.f) {
        m_iRageLevel = 2;
    }
    else if (fRage > 100.f) {
        m_iRageLevel = 1;
    }
    else {
        m_iRageLevel = 0;
    }
}

_int CPlayerInfo::Find_EmptyItemSlot()
{
    for (_int i = 0; i < m_InventoryItems.size(); ++i) {
        if (nullptr == m_InventoryItems[i]) {
            return i;
        }
    }
    return -1;
}

CItem* CPlayerInfo::Find_ItemByCode(_uint itemCode)
{
    for (int i = 0; i < m_InventoryItems.size(); ++i) {
        if (nullptr == m_InventoryItems[i]) {
            continue;
        }
        if (true == m_InventoryItems[i]->Compare(itemCode)) {
            return m_InventoryItems[i];
        }
    }
    return nullptr;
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
