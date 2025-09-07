#include "pch.h"
#include "State_Player_Attack.h"
#include "Body_Reaper.h"
#include "FSM.h"
#include "ContainerObject.h"
#include "InfoInstance.h"

CState_Player_Attack::CState_Player_Attack(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Player(pDevice, pContext)
{
}

HRESULT CState_Player_Attack::OnAttacked()
{
	return S_OK;
}
HRESULT CState_Player_Attack::Await()
{
	return S_OK;
}

HRESULT CState_Player_Attack::Enter()
{
	Enable_State(PLAYER_STATE::ATTACK);
	ChangeAnim();
	return S_OK;
}

HRESULT CState_Player_Attack::Update(_float fDeltaTime)
{
	//GUI::Text("AnimIndex %d, %d", m_iAdditionalAnimIndexOffset.first, m_iAdditionalAnimIndexOffset.second);
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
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
		if (true == (m_pModels[ENUM_CLASS(*m_pStance)]->IsFinishedAnim())) {
			m_pModels[ENUM_CLASS(*m_pStance)]->RefreshAnim();
			IncreaseAnimIndexOffset();
			ChangeAnim();
		}
	}
	else {
		switch (*m_pStance)
		{
		case STANCE::STEVE:

			break;
		case STANCE::REAPER:
			if (false == (m_pModels[ENUM_CLASS(*m_pStance)]->IsFinishedAnim())) {
				return;
			}
			break;
		default:
			break;
		}
		if (SUCCEEDED(InputRun())) {
			m_pFSM->ChangeState(PLAYER_STATE::RUN);
		}
		else {
			m_pFSM->ChangeState(PLAYER_STATE::IDLE);
		}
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

	m_fAnimLerpDuration = { 0.2f, 0.2f };
	m_iAdditionalAnimIndexMax = { 2, 9 };
	m_bLoopAnim = { false, false };
	m_iSteveAnimStartIndex = { 4, m_iAdditionalAnimIndexMax.first };
	m_iReaperAnimStartIndex = { 5, m_iAdditionalAnimIndexMax .second };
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
