#include "pch.h"
#include "State_Player_Nightmare.h"
#include "Body_Reaper.h"
#include "ContainerObject.h"
#include "FSM.h"

CState_Player_Nightmare::CState_Player_Nightmare(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Player(pDevice, pContext)
{
}

HRESULT CState_Player_Nightmare::OnAttacked()
{
	return S_OK;
}
HRESULT CState_Player_Nightmare::Await()
{
	return S_OK;
}

HRESULT CState_Player_Nightmare::Enter()
{
	Enable_State(PLAYER_STATE::NIGHTMARE);
	ChangeAnim();
	if (0 == m_iAdditionalAnimIndexOffset.second) {
		LookAtMousePos();
	}
	return S_OK;
}

HRESULT CState_Player_Nightmare::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	if (true == m_pModels[ENUM_CLASS(*m_pStance)]->IsFinishedAnim()) { 
		if (m_iAdditionalAnimIndexOffset.second + 1 >= m_iAdditionalAnimIndexMax.second) {
			m_pFSM->ChangeState(IDLE);
		}
		else {
			m_pModels[ENUM_CLASS(*m_pStance)]->RefreshAnim();
			IncreaseAnimIndexOffset();
			ChangeAnim();
		}

	}
	return S_OK;
}

void CState_Player_Nightmare::Key_Input()
{
	if (SUCCEEDED(InputSystem())) {

	}
	else if (SUCCEEDED(InputSkill())) {
		// 연속기를 만들 수 있을려나
	}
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

HRESULT CState_Player_Nightmare::Exit()
{
	Disable_State(PLAYER_STATE::NIGHTMARE);
	m_iAdditionalAnimIndexOffset.first = 0;
	m_iAdditionalAnimIndexOffset.second = 0;

	return S_OK;
}

HRESULT CState_Player_Nightmare::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	m_fAnimLerpDuration = { 0.2f, 0.2f };
	m_bLoopAnim = { false, false };
	m_iAdditionalAnimIndexMax = { 0, 1 };
	m_iSteveAnimStartIndex = { 21, m_iAdditionalAnimIndexMax.second };
	m_iReaperAnimStartIndex = { 19, m_iAdditionalAnimIndexMax.first };
	State_Player_Nightmare_DESC* pDesc = static_cast<State_Player_Nightmare_DESC*>(pArg);

	return S_OK;
}

CState_Player_Nightmare* CState_Player_Nightmare::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Player_Nightmare* pInstance = new CState_Player_Nightmare(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Player_Nightmare");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Player_Nightmare::Free()
{
	__super::Free();


}

void CState_Player_Nightmare::Describe_Entity()
{
}
