#include "pch.h"
#include "State_Player.h"
#include "InfoInstance.h"
#include "Body_Player.h"
#include "ContainerObject.h"
#include "FSM.h"

CState_Player::CState_Player(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState(pDevice, pContext)
{
}

HRESULT CState_Player::Update(_float fTimeDelta)
{
	//DAMAGE
	//KEY
	Key_Input();
	//
	return S_OK;
}

HRESULT CState_Player::InputSystem()
{
	if (m_pGameInstance->Key_Down(DIK_1)
		|| m_pGameInstance->Key_Down(DIK_2)
		|| m_pGameInstance->Key_Down(DIK_3)
		|| m_pGameInstance->Key_Down(DIK_4)
		|| m_pGameInstance->Key_Down(DIK_5)
		|| m_pGameInstance->Key_Down(DIK_6)) 
	{
		return S_OK;
	}
	return E_FAIL;
}

HRESULT CState_Player::InputSkill()
{
	if (m_pGameInstance->Key_Down(DIK_Q)
		|| m_pGameInstance->Key_Down(DIK_E)
		|| m_pGameInstance->Key_Down(DIK_R)
		|| m_pGameInstance->Key_Down(DIK_F)
		|| m_pGameInstance->Key_Down(DIK_Z)
		|| m_pGameInstance->Key_Down(DIK_X)
		|| m_pGameInstance->Key_Down(DIK_C)
		|| m_pGameInstance->Key_Down(DIK_V)
		|| m_pGameInstance->Key_Down(DIK_T))
	{
		return S_OK;
	}
	return E_FAIL;
}

HRESULT CState_Player::InputAttack()
{
	if (m_pGameInstance->Mouse_Pressing(DIM_LBUTTON))
	{
		return S_OK;
	}
	return E_FAIL;
}

HRESULT CState_Player::InputRun()
{
	if (m_pGameInstance->Key_Pressing(DIK_W)
		|| m_pGameInstance->Key_Pressing(DIK_A)
		|| m_pGameInstance->Key_Pressing(DIK_S)
		|| m_pGameInstance->Key_Pressing(DIK_D))
	{
		return S_OK;
	}
	return E_FAIL;
}

void CState_Player::IncreaseAnimIndexOffset()
{
	if (++m_iAdditionalAnimIndexOffset.first == m_iAdditionalAnimIndexMax.first) {
		m_iAdditionalAnimIndexOffset.first = 0;
	}
	if (++m_iAdditionalAnimIndexOffset.second == m_iAdditionalAnimIndexMax.second) {
		m_iAdditionalAnimIndexOffset.second = 0;
	}
}

void CState_Player::ChangeAnim()
{
	switch (CInfoInstance::GetInstance()->Get_Stance())
	{
	case STANCE::STEVE:
		m_pModel->Change_AnimationIndex(m_iSteveAnimStartIndex.first + m_iAdditionalAnimIndexOffset.first, true, m_fAnimLerpDuration.first);
		break;
	case STANCE::REAPER:
		m_pModel->Change_AnimationIndex(m_iReaperAnimStartIndex.first + m_iAdditionalAnimIndexOffset.second, true, m_fAnimLerpDuration.second);
		break;
	default:
		break;
	}
}

HRESULT CState_Player::Initialize(void* pArg)
{
	STATE_PLAYER_DESC* pDesc = static_cast<STATE_PLAYER_DESC*>(pArg);
	m_pStateMask = pDesc->stateMask;
	m_pOwner = pDesc->pOwner;
	m_pFSM = m_pOwner->Find_PartObject<CFSM>("FSM");
	m_pBody = m_pOwner->Find_PartObject<CBody_Player>("Body");
	m_pModel = m_pBody->Get_Component<CModel>();
	m_pTransform = m_pOwner->Get_Component<CTransform>();
	return S_OK;
}

void CState_Player::Free()
{
	__super::Free();


}
