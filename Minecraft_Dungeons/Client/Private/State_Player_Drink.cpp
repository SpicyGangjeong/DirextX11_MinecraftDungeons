#include "pch.h"
#include "State_Player_Drink.h"
#include "Body_Reaper.h"
#include "ContainerObject.h"
#include "FSMPart.h"
#include "BuffPart.h"

CState_Player_Drink::CState_Player_Drink(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Player(pDevice, pContext)
{
}

HRESULT CState_Player_Drink::OnAttacked()
{
	return S_OK;
}
HRESULT CState_Player_Drink::Await()
{
	return S_OK;
}

HRESULT CState_Player_Drink::Enter()
{
	Enable_State(PLAYER_STATE::DRINK);
	ChangeAnim();
	LookAtMousePos();
	_uint iSound = SOUND::SD_KIND::PLAYER_HEALINGRAY00 + m_pGameInstance->Random_Int(0, 0);
	m_pGameInstance->Sound_Play((SOUND::SD_KIND)iSound, SD_CHANNEL_GROUP::VOICE, false, false);
	return S_OK;
}

HRESULT CState_Player_Drink::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	if (true == m_pModels[ENUM_CLASS(*m_pStance)]->IsFinishedAnim()) {
		m_pBuffPart->Push_Buff(CBuffPart::BUFFID::REGENERATION);
		m_pFSM->ChangeState(IDLE);
	}
	return S_OK;
}

void CState_Player_Drink::Key_Input()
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

HRESULT CState_Player_Drink::Exit()
{
	Disable_State(PLAYER_STATE::DRINK);
	m_iAdditionalAnimIndexOffset.first = 0;
	m_iAdditionalAnimIndexOffset.second = 0;
	return S_OK;
}

HRESULT CState_Player_Drink::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	m_fAnimLerpDuration = { 0.2f, 0.2f };
	m_bLoopAnim = { false, false };
	m_iAdditionalAnimIndexMax = { 0, 0 };
	m_iSteveAnimStartIndex = { 4, m_iAdditionalAnimIndexMax.second };
	m_iReaperAnimStartIndex = { 36, m_iAdditionalAnimIndexMax.first };
	State_Player_Drink_DESC* pDesc = static_cast<State_Player_Drink_DESC*>(pArg);
	m_pBuffPart = m_pOwner->Find_PartObject<CBuffPart>("BUFF");

	return S_OK;
}

CState_Player_Drink* CState_Player_Drink::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Player_Drink* pInstance = new CState_Player_Drink(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Player_Drink");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Player_Drink::Free()
{
	__super::Free();


}

void CState_Player_Drink::Describe_Entity()
{
}
