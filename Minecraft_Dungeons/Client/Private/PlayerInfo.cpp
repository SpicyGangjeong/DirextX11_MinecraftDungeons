#include "pch.h"
#include "PlayerInfo.h"

CPlayerInfo* CPlayerInfo::s_pInstance = nullptr;

CPlayerInfo* CPlayerInfo::Get_Instance()
{
    if (nullptr == s_pInstance) {
        s_pInstance = new CPlayerInfo;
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

HRESULT CPlayerInfo::Initialize() {
    m_iStats[ENUM_CLASS(STAT::POWER)] = 10;
    m_iStats[ENUM_CLASS(STAT::AGILITY)] = 10;
    m_iStats[ENUM_CLASS(STAT::INTELLIGENT)] = 10;
    m_iStats[ENUM_CLASS(STAT::MAXHP)] = 100;
    m_iStats[ENUM_CLASS(STAT::HP)] = 90;
    m_iStats[ENUM_CLASS(STAT::ARMOR)] = 10;
    m_iStats[ENUM_CLASS(STAT::SPEED)] = 10;
    m_iStats[ENUM_CLASS(STAT::RAGE)] = 0;

    m_eStance = STANCE::STEAVE;
    m_eCamPos = CAMERAPOS::TOP;

    memset(m_iSkillCoolTime, 0, sizeof(m_iSkillCoolTime));

    return S_OK;
}