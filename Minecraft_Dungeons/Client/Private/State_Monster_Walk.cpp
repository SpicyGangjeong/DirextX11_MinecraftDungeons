#include "pch.h"
#include "State_Monster_Walk.h"
#include "ContainerObject.h"
#include "InfoInstance.h"
#include "FSM.h"

CState_Monster_Walk::CState_Monster_Walk(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Monster_Basic(pDevice, pContext)
{
}

HRESULT CState_Monster_Walk::OnAttacked()
{
	if (m_pGameInstance->Key_Down(DIK_EQUALS)) {
		m_pFSM->ChangeState(MONSTER_BASIC_STATE::HURT);
	}
	return S_OK;
}

HRESULT CState_Monster_Walk::Await()
{
	return S_OK;
}

HRESULT CState_Monster_Walk::Enter()
{
	Enable_State(MONSTER_BASIC_STATE::RUN);
	ChangeAnim();
	return S_OK;
}

HRESULT CState_Monster_Walk::Update(_float fDeltaTime)
{
	Move(fDeltaTime);
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	GazeTarget();
	if (*m_pTargetDistance < 12.f) {
		m_pFSM->ChangeState(IDLE);
	}
	return S_OK;
}

HRESULT CState_Monster_Walk::Exit()
{
	Disable_State(MONSTER_BASIC_STATE::RUN);
	return S_OK;
}

HRESULT CState_Monster_Walk::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	_float LerpDuration = { 0.1f };
	LerpDuration = { 0.06f };
	m_iCurrentAnimIndex = { 5 };
	m_bLoopAnim = { true };
	State_Skeleton_Walk_DESC* pDesc = static_cast<State_Skeleton_Walk_DESC*>(pArg);

	return S_OK;
}

void CState_Monster_Walk::Move(_float fDeltaTime)
{
	_float fSpeed = m_pTransform->Get_Speed() * fDeltaTime;
	_vector vPos = m_pTransform->Get_State(STATE::POSITION);
	_vector vDirection = XMLoadFloat4(m_pTargetPos) - vPos;
	vDirection = fSpeed * XMVector3Normalize(vDirection);

	m_pTransform->AccumulateMomentum(vDirection);
}
CState_Monster_Walk* CState_Monster_Walk::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Monster_Walk* pInstance = new CState_Monster_Walk(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Monster_Walk");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Monster_Walk::Free()
{
	__super::Free();


}

void CState_Monster_Walk::Describe_Entity()
{
}

