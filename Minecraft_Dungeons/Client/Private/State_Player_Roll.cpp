#include "pch.h"
#include "State_Player_Roll.h"
#include "Body_Reaper.h"
#include "ContainerObject.h"
#include "FSMPart.h"

CState_Player_Roll::CState_Player_Roll(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Player(pDevice, pContext)
{
}

HRESULT CState_Player_Roll::OnAttacked()
{
	return S_OK;
}
HRESULT CState_Player_Roll::Await()
{
	return S_OK;
}

HRESULT CState_Player_Roll::Enter()
{
	Enable_State(PLAYER_STATE::ROLL);
	ChangeAnim();
	LookAtMousePos();
	_uint iSound = {};
	if (*m_pStance == STANCE::STEVE) {
		iSound = SOUND::SD_KIND::SK_DASH00 + m_pGameInstance->Random_Int(0, 2);
	} else {
		iSound = SOUND::SD_KIND::SK_DASH10 + m_pGameInstance->Random_Int(0, 4);
	}
	m_pGameInstance->Sound_Play((SOUND::SD_KIND)iSound, SD_CHANNEL_GROUP::EFFECT, false, true);
	return S_OK;
}

HRESULT CState_Player_Roll::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	if (true == m_pModels[ENUM_CLASS(*m_pStance)]->IsFinishedAnim()) {
		m_pFSM->ChangeState(IDLE);
	}
	return S_OK;
}

void CState_Player_Roll::Key_Input()
{
	if (SUCCEEDED(InputSystem())) {

	}
	//else if (SUCCEEDED(InputSkill())) {

	//}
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

HRESULT CState_Player_Roll::Exit()
{
	Disable_State(PLAYER_STATE::ROLL);
	m_iAdditionalAnimIndexOffset.first = 0;
	m_iAdditionalAnimIndexOffset.second = 0;

	return S_OK;
}

HRESULT CState_Player_Roll::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	m_fAnimLerpDuration = { 0.01f, 0.01f };
	m_bLoopAnim = { false, false };
	m_iAdditionalAnimIndexMax = { 0, 0 };
	m_iSteveAnimStartIndex = { 2, m_iAdditionalAnimIndexMax.second };
	m_iReaperAnimStartIndex = { 2, m_iAdditionalAnimIndexMax.first };
	State_Player_Roll_DESC* pDesc = static_cast<State_Player_Roll_DESC*>(pArg);

	return S_OK;
}

CState_Player_Roll* CState_Player_Roll::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Player_Roll* pInstance = new CState_Player_Roll(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Player_Roll");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Player_Roll::Free()
{
	__super::Free();


}

void CState_Player_Roll::Describe_Entity()
{
}
