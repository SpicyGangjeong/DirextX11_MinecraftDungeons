#include "pch.h"
#include "State_Monster_Idle.h"
#include "ContainerObject.h"
#include "InfoInstance.h"
#include "FSM.h"

CState_Monster_Idle::CState_Monster_Idle(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Monster_Basic(pDevice, pContext)
{
}

HRESULT CState_Monster_Idle::OnAttacked()
{
	if (m_pGameInstance->Key_Down(DIK_EQUALS)) {
		m_pFSM->ChangeState(MONSTER_BASIC_STATE::HURT);
	}
	return S_OK;
}

HRESULT CState_Monster_Idle::Await()
{
	return S_OK;
}

HRESULT CState_Monster_Idle::Enter()
{
	Enable_State(MONSTER_BASIC_STATE::IDLE);
	ChangeAnim();
	return S_OK;
}

HRESULT CState_Monster_Idle::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	IdleBehavior();
	return S_OK;
}

void CState_Monster_Idle::IdleBehavior()
{
	if (m_pModel->IsFinishedAnim()) {
		_uint iRandomBehavior = m_pGameInstance->Random_Int(0, 5);
		if (*m_pTargetDistance < 10.f) {
			if (2 > iRandomBehavior) {
				m_pFSM->ChangeState(SHOT);
			}
			else {
				m_pFSM->ChangeState(RUN);
			}
		}
		else if (*m_pTargetDistance < 30.f) {
			if (2 > iRandomBehavior) {
				m_pFSM->ChangeState(RUN);
			}
			else {
			m_pFSM->ChangeState(SHOT);
			}
		}
		else {
			m_pFSM->ChangeState(RUN);
		}
	}
}

HRESULT CState_Monster_Idle::Exit()
{
	Disable_State(MONSTER_BASIC_STATE::IDLE);
	return S_OK;
}

HRESULT CState_Monster_Idle::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	_float LerpDuration = { 0.1f };
	LerpDuration = { 0.06f };
	m_iCurrentAnimIndex = { 2 };
	m_bLoopAnim = { true };
	State_Skeleton_Idle_DESC* pDesc = static_cast<State_Skeleton_Idle_DESC*>(pArg);

	return S_OK;
}

CState_Monster_Idle* CState_Monster_Idle::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Monster_Idle* pInstance = new CState_Monster_Idle(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Monster_Idle");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Monster_Idle::Free()
{
	__super::Free();


}

void CState_Monster_Idle::Describe_Entity()
{
}

