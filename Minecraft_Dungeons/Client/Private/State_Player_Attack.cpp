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
	LookAtMousePos();
	return S_OK;
}

HRESULT CState_Player_Attack::Update(_float fDeltaTime)
{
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
		if (*m_pStance == STANCE::REAPER) {
			_int iPosition = m_pModels[ENUM_CLASS(STANCE::REAPER)]->Get_AnimProgressPostion("b_root");
			if (iPosition == 18) {
				LookAtMousePos();
			}
			else if (iPosition == 38) {
				LookAtMousePos();
			}
		}
		else {
			_int iPosition = m_pModels[ENUM_CLASS(STANCE::STEVE)]->Get_AnimProgressPostion("J_Neck");
			if (iPosition == 13) {
				LookAtMousePos();
			}
			else if (iPosition == 43) {
				LookAtMousePos();
			}
			else if (iPosition == 73) {
				LookAtMousePos();
			}
		}
	}
	else {
		if (SUCCEEDED(InputRun())) {
			m_pFSM->ChangeState(PLAYER_STATE::RUN);
		} else {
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
	m_iAdditionalAnimIndexMax = { 0, 0 };
	m_bLoopAnim = { false, false };
	m_iSteveAnimStartIndex = { 1, m_iAdditionalAnimIndexMax.first };
	m_iReaperAnimStartIndex = { 0, m_iAdditionalAnimIndexMax .second };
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
