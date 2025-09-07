#include "pch.h"
#include "State_Player_Transition.h"
#include "Body_Player.h"
#include "ContainerObject.h"
#include "FSM.h"

CState_Player_Transition::CState_Player_Transition(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Player(pDevice, pContext)
{
}

HRESULT CState_Player_Transition::Await()
{
	return S_OK;
}

HRESULT CState_Player_Transition::Enter()
{
	Enable_State(PLAYER_STATE::TRANSITION);
	ChangeAnim();
	return S_OK;
}

HRESULT CState_Player_Transition::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	return S_OK;
}

void CState_Player_Transition::Key_Input()
{
	if (SUCCEEDED(InputSystem())) {

	}
	else if (SUCCEEDED(InputSkill())) {
		if () {
			m_pModel->RefreshAnim();
			IncreaseAnimIndexOffset();
			ChangeAnim();
		}
	}
	else if (true == (m_pModel->IsFinishedAnim())) {
		if (SUCCEEDED(InputAttack())) {
			m_pFSM->ChangeState(PLAYER_STATE::ATTACK);
		}
		else if (SUCCEEDED(InputRun())) {
			m_pFSM->ChangeState(PLAYER_STATE::RUN);
		}
		else {
			m_pFSM->ChangeState(PLAYER_STATE::IDLE);
		}
	}
}

HRESULT CState_Player_Transition::Exit()
{
	Disable_State(PLAYER_STATE::TRANSITION);
	m_iAdditionalAnimIndexOffset.first = 0;
	m_iAdditionalAnimIndexOffset.second = 0;
	return S_OK;
}

HRESULT CState_Player_Transition::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	m_fAnimLerpDuration = { 0.5f, 0.2f };
	m_iAdditionalAnimIndexMax = { 0, 0 };
	m_iSteveAnimStartIndex = { 21, 6 };
	m_iReaperAnimStartIndex = { 36, 3 };
	STATE_PLAYER_TRANSITION_DESC* pDesc = static_cast<STATE_PLAYER_TRANSITION_DESC*>(pArg);

	return S_OK;
}

CState_Player_Transition* CState_Player_Transition::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Player_Transition* pInstance = new CState_Player_Transition(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Player_Transition");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Player_Transition::Free()
{
	__super::Free();


}

void CState_Player_Transition::Describe_Entity()
{
}
