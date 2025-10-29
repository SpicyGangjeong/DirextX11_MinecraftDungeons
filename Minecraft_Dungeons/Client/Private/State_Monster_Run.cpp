#include "pch.h"
#include "State_Monster_Run.h"
#include "ContainerObject.h"
#include "InfoInstance.h"
#include "FSMPart.h"

CState_Monster_Run::CState_Monster_Run(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Monster_Basic(pDevice, pContext)
{
}

HRESULT CState_Monster_Run::OnAttacked()
{
	if (m_pGameInstance->Key_Down(DIK_EQUALS)) {
		m_pFSM->ChangeState(MONSTER_BASIC_STATE::HURT);
	}
	return S_OK;
}

HRESULT CState_Monster_Run::Await()
{
	return S_OK;
}

HRESULT CState_Monster_Run::Enter()
{
	Enable_State(MONSTER_BASIC_STATE::RUN);
	ChangeAnim();
	return S_OK;
}

HRESULT CState_Monster_Run::Update(_float fDeltaTime)
{
	Move(fDeltaTime);
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	GazeTarget();
	if (*m_pTargetDistance < m_fMinimumApproacingDistance) {
		m_pFSM->ChangeState(IDLE);
	}
	return S_OK;
}

HRESULT CState_Monster_Run::Exit()
{
	Disable_State(MONSTER_BASIC_STATE::RUN);
	return S_OK;
}

HRESULT CState_Monster_Run::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	STATE_MONSTER_RUN_DESC* pDesc = static_cast<STATE_MONSTER_RUN_DESC*>(pArg);
	m_fMinimumApproacingDistance = pDesc->fMinimumApproacingDistance;

	return S_OK;
}

void CState_Monster_Run::Move(_float fDeltaTime)
{
	_float fSpeed = m_pTransform->Get_Speed() * fDeltaTime;
	_vector vPos = m_pTransform->Get_State(STATE::POSITION);
	_vector vDirection = XMLoadFloat4(m_pTargetPos) - vPos;
	vDirection = fSpeed * XMVector3Normalize(vDirection);

	m_pTransform->AccumulateMomentum(vDirection);
}
CState_Monster_Run* CState_Monster_Run::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Monster_Run* pInstance = new CState_Monster_Run(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Monster_Run");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Monster_Run::Free()
{
	__super::Free();


}

void CState_Monster_Run::Describe_Entity()
{
}

