#include "pch.h"
#include "State_Player_Idle.h"
#include "Body_Reaper.h"
#include "ContainerObject.h"
#include "FSM.h"

CState_Player_Idle::CState_Player_Idle(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Player(pDevice, pContext)
{
}

HRESULT CState_Player_Idle::Await()
{
	return S_OK;
}

HRESULT CState_Player_Idle::Enter()
{
	Enable_State(PLAYER_STATE::IDLE);
	ChangeAnim();
	return S_OK;
}

HRESULT CState_Player_Idle::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	return S_OK;
}

//void CState_Player_Idle::Key_Input()
//{
//	if (SUCCEEDED(InputSystem())) {
//
//	}
//	else if (SUCCEEDED(InputSkill())) {
//
//	}
//	else if (SUCCEEDED(InputAttack())) {
//
//	}
//	else if (SUCCEEDED(InputRun())) {
//
//	}
//	else {
//
//	}
//}

void CState_Player_Idle::Key_Input()
{
	if (SUCCEEDED(InputSystem())) {

	}
	else if (SUCCEEDED(InputSkill())) {
		if (m_pGameInstance->Key_Down(DIK_T)) {
			m_pFSM->ChangeState(PLAYER_STATE::TRANSITION);
		}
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

HRESULT CState_Player_Idle::Exit()
{
	Disable_State(PLAYER_STATE::IDLE);
	m_iAdditionalAnimIndexOffset.first = 0;
	m_iAdditionalAnimIndexOffset.second = 0;
	return S_OK;
}

HRESULT CState_Player_Idle::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	m_fAnimLerpDuration = { 0.2f, 0.2f };
	m_bLoopAnim = { true, true };
	m_iAdditionalAnimIndexMax = { 6, 3 };
	m_iSteveAnimStartIndex = { 21, m_iAdditionalAnimIndexMax.second };
	m_iReaperAnimStartIndex = { 36, m_iAdditionalAnimIndexMax.first };
	STATE_PLAYER_IDLE_DESC* pDesc = static_cast<STATE_PLAYER_IDLE_DESC*>(pArg);

	return S_OK;
}

CState_Player_Idle* CState_Player_Idle::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Player_Idle* pInstance = new CState_Player_Idle(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Player_Idle");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Player_Idle::Free()
{
	__super::Free();


}

void CState_Player_Idle::Describe_Entity()
{
}
