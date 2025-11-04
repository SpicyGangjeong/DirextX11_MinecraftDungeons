#include "pch.h"
#include "State_Player_SetBlock.h"
#include "Body_Reaper.h"
#include "ContainerObject.h"
#include "FSMPart.h"
#include "InfoInstance.h"
#include "PlayerInfo.h"


CState_Player_SetBlock::CState_Player_SetBlock(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Player(pDevice, pContext)
{
}

HRESULT CState_Player_SetBlock::OnAttacked()
{
	return S_OK;
}
HRESULT CState_Player_SetBlock::Await()
{
	return S_OK;
}

HRESULT CState_Player_SetBlock::Enter()
{
	Enable_State(PLAYER_STATE::SETBLOCK);
	ChangeAnim();
	LookAtMousePos();
	
	if (m_pInfoInstance->Get_Stat(ENUM_CLASS(CPlayerInfo::STAT::POWER)) > 800.f) {
		m_pInfoInstance->Set_Stat(ENUM_CLASS(CPlayerInfo::STAT::POWER), m_fPowerStat.y);
	}
	else {
		m_pInfoInstance->Set_Stat(ENUM_CLASS(CPlayerInfo::STAT::POWER), m_fPowerStat.x);
	}
	return S_OK;
}

HRESULT CState_Player_SetBlock::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	if (true == m_pModels[ENUM_CLASS(*m_pStance)]->IsFinishedAnim()) {
		m_pFSM->ChangeState(IDLE);
	}
	m_pInfoInstance->Set_Stat(ENUM_CLASS(CPlayerInfo::STAT::HP), m_pInfoInstance->Get_Stat(ENUM_CLASS(CPlayerInfo::STAT::MAXHP)));
	return S_OK;
}

void CState_Player_SetBlock::Key_Input()
{
	if (SUCCEEDED(InputSystem())) {

	}
	//else if (SUCCEEDED(InputSkill())) {

	//}
	//else if (SUCCEEDED(InputAttack())) {
	//	m_pFSM->ChangeState(PLAYER_STATE::ATTACK);
	//}
	//else if (SUCCEEDED(InputRun())) {
	//	m_pFSM->ChangeState(PLAYER_STATE::RUN);
	//}
	//else {
	//	m_pFSM->ChangeState(PLAYER_STATE::IDLE);
	//}
}

HRESULT CState_Player_SetBlock::Exit()
{
	Disable_State(PLAYER_STATE::SETBLOCK);
	m_iAdditionalAnimIndexOffset.first = 0;
	m_iAdditionalAnimIndexOffset.second = 0;
	return S_OK;
}

HRESULT CState_Player_SetBlock::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	m_fAnimLerpDuration = { 0.2f, 0.2f };
	m_bLoopAnim = { false, false };
	m_iAdditionalAnimIndexMax = { 0, 0 };
	m_iSteveAnimStartIndex = { 15, m_iAdditionalAnimIndexMax.second };
	m_iReaperAnimStartIndex = { 36, m_iAdditionalAnimIndexMax.first };
	STATE_PLAYER_SETBLOCK_DESC* pDesc = static_cast<STATE_PLAYER_SETBLOCK_DESC*>(pArg);

	return S_OK;
}

CState_Player_SetBlock* CState_Player_SetBlock::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Player_SetBlock* pInstance = new CState_Player_SetBlock(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Player_SetBlock");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Player_SetBlock::Free()
{
	__super::Free();


}

void CState_Player_SetBlock::Describe_Entity()
{
}
