#include "pch.h"
#include "InfoInstance.h"
#include "PlayerInfo.h"

IMPLEMENT_SINGLETON(CInfoInstance)
CInfoInstance::CInfoInstance() { }

HRESULT CInfoInstance::Initialize_Informations(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	m_pDevice = pDevice;
	m_pContext = pContext;

	m_pPlayerInfo = CPlayerInfo::Create(pDevice, pContext);
	if (nullptr == m_pPlayerInfo) {
		return E_FAIL;
	}

	return S_OK;
}
void CInfoInstance::Release_Informations()
{
	if (nullptr == m_pInstance) {
		assert(false);
		return;
	}
	DestroyInstance();

	SAFE_RELEASE(m_pPlayerInfo);
}

HRESULT CInfoInstance::Update(_float fTimeDelta)
{
	m_pPlayerInfo->Update(fTimeDelta);
	return S_OK;
}

HRESULT CInfoInstance::Skill_Equip(_uint iSkillSerialCode, _uint iDestSlot)
{
	m_pPlayerInfo->Skill_Equip(iSkillSerialCode, iDestSlot);
	return S_OK;
}

HRESULT CInfoInstance::Skill_UnEquip(_uint iDestSlot)
{
	m_pPlayerInfo->Skill_UnEquip(iDestSlot);
	return S_OK;
}

HRESULT CInfoInstance::Designate_Slot(_uint iKey, CSkillIndicator* pSlot)
{
	m_pPlayerInfo->Designate_Slot(iKey, pSlot);
	return S_OK;
}

HRESULT CInfoInstance::Designate_Slot(_uint iKey, CInventorySlot* pSlot)
{
	m_pPlayerInfo->Designate_Slot(iKey, pSlot);
	return S_OK;
}

void CInfoInstance::Change_Level()
{
	m_pPlayerInfo->Change_Level();
}

void CInfoInstance::Change_Stance()
{
	return m_pPlayerInfo->Change_Stance();
}
const STANCE* CInfoInstance::Get_StancePtr()
{
	return m_pPlayerInfo->Get_PlayerStancePtr();
}
HRESULT CInfoInstance::UseSkill(_char cKey) {
	return m_pPlayerInfo->UseSkill(cKey);
}
pair<_float, _int> CInfoInstance::Get_RageInfo()
{
	return m_pPlayerInfo->Get_RageInfo();
}
void CInfoInstance::Add_Rage(_float fAmount)
{
	return m_pPlayerInfo->Add_Rage(fAmount);
}

void CInfoInstance::Free()
{
	__super::Free();
}