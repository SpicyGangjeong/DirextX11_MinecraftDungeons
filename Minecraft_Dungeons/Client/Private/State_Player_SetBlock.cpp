#include "pch.h"
#include "InfoInstance.h"
#include "State_Player_SetBlock.h"
#include "Body_Player.h"
#include "ContainerObject.h"
#include "FSM.h"

CState_Player_SetBlock::CState_Player_SetBlock(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Player(pDevice, pContext)
{
}

HRESULT CState_Player_SetBlock::Await()
{
	return S_OK;
}

HRESULT CState_Player_SetBlock::Enter()
{
	Enable_State(PLAYER_STATE::SETBLOCK);
	switch (CInfoInstance::GetInstance()->Get_Stance())
	{
	case STANCE::STEVE:
		m_pModel->Change_AnimationIndex(m_iSteveSetBlockIndex.first + m_iAdditionalAnimIndexOffset.first, true, 0.5f);
		break;
	case STANCE::REAPER:
		m_pModel->Change_AnimationIndex(m_iReaperSetBlockIndex.first + m_iAdditionalAnimIndexOffset.second, true, 0.2f);
		break;
	default:
		break;
	}
	return S_OK;
}

HRESULT CState_Player_SetBlock::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	return S_OK;
}

void CState_Player_SetBlock::Key_Input()
{
	if (SUCCEEDED(InputSystem())) {

	}
	else if (SUCCEEDED(InputSkill())) {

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

HRESULT CState_Player_SetBlock::Exit()
{
	Disable_State(PLAYER_STATE::SETBLOCK);
	m_iAdditionalAnimIndexOffset.first = 0;
	m_iAdditionalAnimIndexOffset.second = 0;
	return S_OK;
}

HRESULT CState_Player_SetBlock::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	m_iAdditionalAnimIndexMax = { 0, 0 };
	m_iSteveSetBlockIndex = { 21, 6 };
	m_iReaperSetBlockIndex = { 36, 3 };
	STATE_PLAYER_SETBLOCK_DESC* pDesc = static_cast<STATE_PLAYER_SETBLOCK_DESC*>(pArg);

	return S_OK;
}

CState_Player_SetBlock* CState_Player_SetBlock::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Player_SetBlock* pInstance = new CState_Player_SetBlock(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Player_SetBlock");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Player_SetBlock::Free()
{
	__super::Free();


}

void CState_Player_SetBlock::Describe_Entity()
{
}
