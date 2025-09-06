#include "pch.h"
#include "InfoInstance.h"
#include "State_Player_Attack.h"
#include "Body_Player.h"
#include "FSM.h"
#include "ContainerObject.h"
#include "FSM.h"

CState_Player_Attack::CState_Player_Attack(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Player(pDevice, pContext)
{
}

HRESULT CState_Player_Attack::Await()
{
	return S_OK;
}

HRESULT CState_Player_Attack::Enter()
{
	Enable_State(PLAYER_STATE::ATTACK);
	switch (CInfoInstance::GetInstance()->Get_Stance())
	{
	case STANCE::STEVE:
		m_pModel->Change_AnimationIndex(m_iSteveAttackIndex.first + m_iAdditionalAnimIndexOffset.first, false, 0.1f);
		break;
	case STANCE::REAPER:
		m_pModel->Change_AnimationIndex(m_iReaperAttackIndex.first + m_iAdditionalAnimIndexOffset.second, false, 0.1f);
		break;
	default:
		break;
	}
	return S_OK;
}

HRESULT CState_Player_Attack::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}

	if (m_pModel->IsFinishedLerp()) {
		if (m_pGameInstance->Mouse_Pressing(DIM_LBUTTON)) {
			m_pFSM->ChangeState(ATTACK);
		}
		else {
			m_pFSM->ChangeState(IDLE);
		}
	}

	return S_OK;
}

void CState_Player_Attack::Key_Input()
{
	if (SUCCEEDED(InputSystem())) {

	}
	else if (SUCCEEDED(InputSkill())) {

	}
	else if (SUCCEEDED(InputAttack())) {
		m_pFSM->ChangeState(PLAYER_STATE::ATTACK);
	}
	else if (SUCCEEDED(InputRun())) {
		m_pFSM->ChangeState(PLAYER_STATE::RUN);
	}
	else {

	}
}

HRESULT CState_Player_Attack::Exit()
{
	Disable_State(PLAYER_STATE::ATTACK);
	m_iAdditionalAnimIndexOffset.first = 0;
	m_iAdditionalAnimIndexOffset.second = 0;
	return S_OK;
}

HRESULT CState_Player_Attack::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	m_iAdditionalAnimIndexMax = { 2, 9 };
	m_iSteveAttackIndex = { 4, m_iAdditionalAnimIndexMax.first };
	m_iReaperAttackIndex = { 5, m_iAdditionalAnimIndexMax .second };
	STATE_PLAYER_ATTACK_DESC* pDesc = static_cast<STATE_PLAYER_ATTACK_DESC*>(pArg);

	return S_OK;
}

CState_Player_Attack* CState_Player_Attack::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Player_Attack* pInstance = new CState_Player_Attack(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Player_Attack");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Player_Attack::Free()
{
	__super::Free();


}

void CState_Player_Attack::Describe_Entity()
{
}
