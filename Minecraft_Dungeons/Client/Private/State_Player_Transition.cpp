#include "pch.h"
#include "State_Player_Transition.h"
#include "Body_Reaper.h"
#include "ContainerObject.h"
#include "FSMPart.h"
#include "InfoInstance.h"


CState_Player_Transition::CState_Player_Transition(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Player(pDevice, pContext)
{
}

HRESULT CState_Player_Transition::OnAttacked()
{
	return S_OK;
}
HRESULT CState_Player_Transition::Await()
{
	return S_OK;
}

HRESULT CState_Player_Transition::Enter()
{
	Enable_State(PLAYER_STATE::TRANSITION);
	ChangeAnim();

	_uint iSound = SOUND::SD_KIND::PORTAL_DENIED02;
	m_pGameInstance->Sound_Play((SOUND::SD_KIND)iSound, SD_CHANNEL_GROUP::EFFECT, false, false);
	return S_OK;
}

HRESULT CState_Player_Transition::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	if (true == m_pModels[ENUM_CLASS(*m_pStance)]->IsFinishedAnim()) {
		m_pFSM->ChangeState(IDLE);
	}

	return S_OK;
}

void CState_Player_Transition::Key_Input()
{
	if (SUCCEEDED(InputSystem())) {

	}
	//else if (SUCCEEDED(InputSkill())) {
	//	if (true == (m_pModels[ENUM_CLASS(*m_pStance)]->IsFinishedAnim())) {
	//		m_pModels[ENUM_CLASS(*m_pStance)]->RefreshAnim();
	//		IncreaseAnimIndexOffset();
	//		ChangeAnim();
	//	}
	//}
	//else if (true == (m_pModels[ENUM_CLASS(*m_pStance)]->IsFinishedAnim())) {
	//	if (SUCCEEDED(InputAttack())) {
	//		m_pFSM->ChangeState(PLAYER_STATE::ATTACK);
	//	}
	//	else if (SUCCEEDED(InputRun())) {
	//		m_pFSM->ChangeState(PLAYER_STATE::RUN);
	//	}
	//	else {
	//		m_pFSM->ChangeState(PLAYER_STATE::IDLE);
	//	}
	//}
}

HRESULT CState_Player_Transition::Exit()
{
	Disable_State(PLAYER_STATE::TRANSITION);
	m_pInfoInstance->Change_Stance();
	m_iAdditionalAnimIndexOffset.first = 0;
	m_iAdditionalAnimIndexOffset.second = 0;
	return S_OK;
}

HRESULT CState_Player_Transition::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	m_fAnimLerpDuration = { 0.2f, 0.2f };
	m_bLoopAnim = { false, false };
	m_iAdditionalAnimIndexMax = { 0, 0 };
	m_iSteveAnimStartIndex = { 24, m_iAdditionalAnimIndexMax.second };
	m_iReaperAnimStartIndex = { 14, m_iAdditionalAnimIndexMax.first };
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
