#include "pch.h"
#include "State_Player_ShadowDot.h"
#include "Body_Reaper.h"
#include "ContainerObject.h"
#include "FSM.h"

CState_Player_ShadowDot::CState_Player_ShadowDot(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Player(pDevice, pContext)
{
}

HRESULT CState_Player_ShadowDot::OnAttacked()
{
	return S_OK;
}
HRESULT CState_Player_ShadowDot::Await()
{
	return S_OK;
}

HRESULT CState_Player_ShadowDot::Enter()
{
	Enable_State(PLAYER_STATE::SHADOWDOT);
	ChangeAnim();
	LookAtMousePos();
	return S_OK;
}

HRESULT CState_Player_ShadowDot::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	if (true == m_pModels[ENUM_CLASS(*m_pStance)]->IsFinishedAnim()) {
			m_pFSM->ChangeState(IDLE);
	}

	if (*m_pStance == STANCE::REAPER) {
		_int iPosition = m_pModels[ENUM_CLASS(STANCE::REAPER)]->Get_AnimProgressPostion("b_root");
		if (iPosition == 30) {
			LookAtMousePos();
		}
		else if (iPosition == 53) {
			LookAtMousePos();
		}
	}
	return S_OK;
}

void CState_Player_ShadowDot::Key_Input()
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

HRESULT CState_Player_ShadowDot::Exit()
{
	Disable_State(PLAYER_STATE::SHADOWDOT);
	m_iAdditionalAnimIndexOffset.first = 0;
	m_iAdditionalAnimIndexOffset.second = 0;

	return S_OK;
}

HRESULT CState_Player_ShadowDot::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	m_fAnimLerpDuration = { 0.2f, 0.2f };
	m_bLoopAnim = { false, false };
	m_iAdditionalAnimIndexMax = { 0, 0 };
	m_iSteveAnimStartIndex = { 21, m_iAdditionalAnimIndexMax.second };
	m_iReaperAnimStartIndex = { 22, m_iAdditionalAnimIndexMax.first };
	State_Player_ShadowDot_DESC* pDesc = static_cast<State_Player_ShadowDot_DESC*>(pArg);

	return S_OK;
}

CState_Player_ShadowDot* CState_Player_ShadowDot::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Player_ShadowDot* pInstance = new CState_Player_ShadowDot(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Player_ShadowDot");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Player_ShadowDot::Free()
{
	__super::Free();


}

void CState_Player_ShadowDot::Describe_Entity()
{
}
