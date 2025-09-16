#include "pch.h"
#include "State_Player_ShadowTrap.h"
#include "Body_Reaper.h"
#include "ContainerObject.h"
#include "FSM.h"

CState_Player_ShadowTrap::CState_Player_ShadowTrap(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Player(pDevice, pContext)
{
}

HRESULT CState_Player_ShadowTrap::OnAttacked()
{
	return S_OK;
}
HRESULT CState_Player_ShadowTrap::Await()
{
	return S_OK;
}

HRESULT CState_Player_ShadowTrap::Enter()
{
	Enable_State(PLAYER_STATE::SHADOWTRAP);
	ChangeAnim();
	LookAtMousePos();
	return S_OK;
}

HRESULT CState_Player_ShadowTrap::Update(_float fDeltaTime)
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

void CState_Player_ShadowTrap::Key_Input()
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

HRESULT CState_Player_ShadowTrap::Exit()
{
	Disable_State(PLAYER_STATE::SHADOWTRAP);
	m_iAdditionalAnimIndexOffset.first = 0;
	m_iAdditionalAnimIndexOffset.second = 0;

	return S_OK;
}

HRESULT CState_Player_ShadowTrap::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	m_fAnimLerpDuration = { 0.2f, 0.2f };
	m_bLoopAnim = { false, false };
	m_iAdditionalAnimIndexMax = { 0, 0 };
	m_iSteveAnimStartIndex = { 21, m_iAdditionalAnimIndexMax.second };
	m_iReaperAnimStartIndex = { 23, m_iAdditionalAnimIndexMax.first };
	State_Player_ShadowTrap_DESC* pDesc = static_cast<State_Player_ShadowTrap_DESC*>(pArg);

	return S_OK;
}

CState_Player_ShadowTrap* CState_Player_ShadowTrap::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Player_ShadowTrap* pInstance = new CState_Player_ShadowTrap(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Player_ShadowTrap");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Player_ShadowTrap::Free()
{
	__super::Free();


}

void CState_Player_ShadowTrap::Describe_Entity()
{
}
