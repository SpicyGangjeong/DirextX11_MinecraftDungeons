#include "pch.h"
#include "State_Player.h"
#include "Body_Player.h"
#include "ContainerObject.h"
#include "FSM.h"

CState_Player::CState_Player(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState(pDevice, pContext)
{
}

HRESULT CState_Player::Update(_float fTimeDelta)
{
	Key_Input();
	return S_OK;
}

void CState_Player::Key_Input()
{
	if (IsEnable(IDLE)) {
		if (FAILED(InputAttack())) {
			InputRun();
		}
	}
	else if (IsEnable(RUN)) {
		if (FAILED(InputAttack())) {
			if (FAILED(InputRun())) {
				m_pFSM->ChangeState(IDLE);
			}
		}
	}
	else if (IsEnable(ATTACK)) {

	}
}

HRESULT CState_Player::InputRun()
{
	if (m_pGameInstance->Key_Pressing(DIK_W)
		|| m_pGameInstance->Key_Pressing(DIK_A)
		|| m_pGameInstance->Key_Pressing(DIK_S)
		|| m_pGameInstance->Key_Pressing(DIK_D))
	{
		m_pFSM->ChangeState(RUN);
		return S_OK;
	}
	return E_FAIL;
}

HRESULT CState_Player::InputAttack()
{
	if (m_pGameInstance->Mouse_Pressing(DIM_LBUTTON))
	{
		m_pFSM->ChangeState(ATTACK);
		return S_OK;
	}
	return E_FAIL;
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
	SAFE_ADDREF(m_pFSM);
	SAFE_ADDREF(m_pOwner);
	SAFE_ADDREF(m_pBody);
	SAFE_ADDREF(m_pModel);
	SAFE_ADDREF(m_pTransform);
	return S_OK;
}

void CState_Player::Free()
{
	__super::Free();


	SAFE_RELEASE(m_pBody);
}
