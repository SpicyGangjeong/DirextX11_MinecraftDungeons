#include "pch.h"
#include "InfoInstance.h"
#include "GameInstance.h"
#include "GameObject.h"
#include "PlayerInfo.h"
#include "MonsterInfo.h"
#include "BuffInfo.h"
#include "Cell.h"

IMPLEMENT_SINGLETON(CInfoInstance)
CInfoInstance::CInfoInstance()
	: m_pGameInstance { CGameInstance::GetInstance() }
{ 
	SAFE_ADDREF(m_pGameInstance);
}

HRESULT CInfoInstance::Initialize_Informations(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	m_pDevice = pDevice;
	m_pContext = pContext;
	SAFE_ADDREF(m_pDevice);
	SAFE_ADDREF(m_pContext);

	m_pPlayerInfo = CPlayerInfo::Create(pDevice, pContext);
	if (nullptr == m_pPlayerInfo) {
		return E_FAIL;
	}
	m_pMonsterInfo = CMonsterInfo::Create(pDevice, pContext);
	if (nullptr == m_pMonsterInfo) {
		return E_FAIL;
	}
	m_pBuffInfo = CBuffInfo::Create(pDevice, pContext);
	if (nullptr == m_pBuffInfo) {
		return E_FAIL;
	}

	return S_OK;
}
void CInfoInstance::Release_Informations()
{
	if (nullptr == m_pInstance) {
		return;
	}
	DestroyInstance();

	SAFE_RELEASE(m_pPlayerInfo);
	SAFE_RELEASE(m_pMonsterInfo);
}

HRESULT CInfoInstance::Update(_float fTimeDelta)
{
	m_pPlayerInfo->Update(fTimeDelta);
	m_pMonsterInfo->Update(fTimeDelta);
	m_pBuffInfo->Update(fTimeDelta);
	return S_OK;
}

_float CInfoInstance::Modify_Stat(_uint iType, _float fVariation)
{
	return m_pPlayerInfo->Modify_Stat(iType, fVariation);
}

_float CInfoInstance::Get_Stat(_uint iType)
{
	return m_pPlayerInfo->Get_Stat(iType);
}

void	CInfoInstance::Set_Stat(_uint iType, _float fVariation) 
{
	return m_pPlayerInfo->Set_Stat(iType, fVariation);
}
_uint CInfoInstance::Get_SkillSerialCode(_uint iDestSlot)
{
	return m_pPlayerInfo->Get_SkillSerialCode(iDestSlot);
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

HRESULT CInfoInstance::Skill_Initialize(_uint iSkillSerialCode, void* pArg) 
{
	m_pPlayerInfo->Skill_Initialize(iSkillSerialCode, pArg);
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

void CInfoInstance::Change_Level(LEVEL eNextLevel)
{
	m_pPlayerInfo->Change_Level();
	m_pMonsterInfo->Change_Level();

}

void CInfoInstance::Push_Cells(vector<CCell*>* Cells)
{
	for (CCell* pCell : m_pCurrentCells) {
		SAFE_RELEASE(pCell);
	}
	m_pCurrentCells = *Cells;
	for (CCell* pCell : m_pCurrentCells) {
		SAFE_ADDREF(pCell);
	}
}

void CInfoInstance::Push_PlayerForce(CGameObject* pObject)
{
	return m_pMonsterInfo->Push_PlayerForce(pObject);
}
pair<CGameObject*, _float> CInfoInstance::Get_NearestPlayerForce(_fvector vPosition)
{
	return m_pMonsterInfo->Get_NearestPlayerForce(vPosition);
}

void CInfoInstance::Push_Buff(CGameObject* pObject, _int iDamage, _float fDuration)
{
	m_pBuffInfo->Push_Buff(pObject, iDamage, fDuration);
}
_float4* CInfoInstance::Get_BeforeMousePickedCellPos()
{
	return &m_vPrevPickedCellPos;
}

void CInfoInstance::PickCells(_fmatrix matWorldInv)
{
	_matrix iden = XMMatrixIdentity();
	_float3 vOut = {};
	m_pGameInstance->Ray_WorldToLocal(&iden);
	for (int i = 0; i < m_pCurrentCells.size(); ++i) {
		if (true == (m_pGameInstance->MousePicking_InLocalSpace(*m_pCurrentCells[i]->Get_ConstPoint(NAVI_POINT::A), 
			*m_pCurrentCells[i]->Get_ConstPoint(NAVI_POINT::B),
			*m_pCurrentCells[i]->Get_ConstPoint(NAVI_POINT::C), vOut))) {
			m_vPrevPickedCellPos = { vOut.x, vOut.y, vOut.z, 1.f };
			return;
		}
	}
}

_bool CInfoInstance::IsRestartable()
{
	return m_bRestartable;
}

void CInfoInstance::Set_RestartPosition(const _char* szRestartTriggerBoxName, LEVEL eLevelRestart)
{
	m_bRestartable = true;
	m_eLevelRestart = eLevelRestart;
	memset(m_szRestartTriggerBoxName, 0, sizeof(_char) * MAX_PATH);
	strcpy_s(m_szRestartTriggerBoxName, sizeof(_char) * MAX_PATH, szRestartTriggerBoxName);
}

const _char* CInfoInstance::Get_RestartPosition()
{
	return m_szRestartTriggerBoxName;
}

LEVEL CInfoInstance::Get_RestartLevel()
{
	return m_eLevelRestart;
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

HRESULT CInfoInstance::Use_SuperCadenza()
{
	return m_pPlayerInfo->Use_SuperCadenza();
}

void CInfoInstance::Push_Item(CItem* pSrcItem)
{
	return m_pPlayerInfo->Push_Item(pSrcItem);
}
void CInfoInstance::Swap_ItemSlots(_int iSrcIndex, _int iDestIndex)
{
	return m_pPlayerInfo->Swap_ItemSlots(iSrcIndex, iDestIndex);
}
void CInfoInstance::ReduceRageSkillCoolTime()
{
	return m_pPlayerInfo->ReduceRageSkillCoolTime();
}


pair<_float, _int> CInfoInstance::Get_RageInfo()
{
	return m_pPlayerInfo->Get_RageInfo();
}
void CInfoInstance::Free()
{
	__super::Free();

	for (CCell* pCell : m_pCurrentCells) {
		SAFE_RELEASE(pCell);
	}
	SAFE_RELEASE(m_pBuffInfo);
	SAFE_RELEASE(m_pMonsterInfo);
	SAFE_RELEASE(m_pGameInstance);
	SAFE_RELEASE(m_pDevice);
	SAFE_RELEASE(m_pContext);
}