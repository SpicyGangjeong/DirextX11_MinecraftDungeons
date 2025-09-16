#include "pch.h"
#include "State_Player_DanceofFury.h"
#include "Body_Reaper.h"
#include "ContainerObject.h"
#include "FSM.h"

CState_Player_DanceofFury::CState_Player_DanceofFury(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Player(pDevice, pContext)
{
}

HRESULT CState_Player_DanceofFury::OnAttacked()
{
	return S_OK;
}
HRESULT CState_Player_DanceofFury::Await()
{
	return S_OK;
}

HRESULT CState_Player_DanceofFury::Enter()
{
	Enable_State(PLAYER_STATE::DANCEOFFURY);
	ChangeAnim();
	LookAtMousePos();
	return S_OK;
}

HRESULT CState_Player_DanceofFury::Update(_float fDeltaTime)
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

void CState_Player_DanceofFury::Key_Input()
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

HRESULT CState_Player_DanceofFury::Exit()
{
	Disable_State(PLAYER_STATE::DANCEOFFURY);
	m_iAdditionalAnimIndexOffset.first = 0;
	m_iAdditionalAnimIndexOffset.second = 0;

	return S_OK;
}

HRESULT CState_Player_DanceofFury::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	m_fAnimLerpDuration = { 0.2f, 0.2f };
	m_bLoopAnim = { false, false };
	m_iAdditionalAnimIndexMax = { 0, 0 };
	m_iSteveAnimStartIndex = { 21, m_iAdditionalAnimIndexMax.second };
	m_iReaperAnimStartIndex = { 16, m_iAdditionalAnimIndexMax.first };
	State_Player_DanceofFury_DESC* pDesc = static_cast<State_Player_DanceofFury_DESC*>(pArg);

	return S_OK;
}

CState_Player_DanceofFury* CState_Player_DanceofFury::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Player_DanceofFury* pInstance = new CState_Player_DanceofFury(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Player_DanceofFury");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Player_DanceofFury::Free()
{
	__super::Free();


}

void CState_Player_DanceofFury::Describe_Entity()
{
}
