#include "pch.h"
#include "State_Monster_Shot.h"
#include "ContainerObject.h"
#include "InfoInstance.h"
#include "FSM.h"

CState_Monster_Attack::CState_Monster_Attack(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Monster_Basic(pDevice, pContext)
{
}

HRESULT CState_Monster_Attack::OnAttacked()
{
	return S_OK;
}

HRESULT CState_Monster_Attack::Await()
{
	return S_OK;
}

HRESULT CState_Monster_Attack::Enter()
{
	Enable_State(SHOT);
	ChangeAnim();
	return S_OK;
}

HRESULT CState_Monster_Attack::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	GazeTarget();
	_int iPosition = m_pModel->Get_AnimProgressPostion("J_R_Hand");
	if (iPosition < 10) {
		*m_pMeshIndex = 2;
	}
	else if (iPosition < 16) { // 시위 당기기 시작
		*m_pMeshIndex = 3;
	}
	else if (iPosition < 22) {
		*m_pMeshIndex = 1;
	}
	else if (iPosition < 28) { // 25: 시위 루프 시작지점
		*m_pMeshIndex = 0;
	}
	else if (iPosition < 41) { // 41 루프 번째 시위 시작지점
		*m_pMeshIndex = 2;
	}
	else if (iPosition < 47) {
		*m_pMeshIndex = 3;
	}
	else if (iPosition < 53) {
		*m_pMeshIndex = 1;
	}
	else if (iPosition < 59) {
		*m_pMeshIndex = 0;
	}
	if (m_pModel->IsFinishedAnim()) {
		m_pModel->Set_AnimProgressPostion("J_R_Hand", 25); // 루프 되돌리기
		*m_pMeshIndex = 0;
		if (*m_pTargetDistance >= 15.f) {
			m_pFSM->ChangeState(IDLE);
		}
	}
	return S_OK;
}

HRESULT CState_Monster_Attack::Exit()
{
	Disable_State(MONSTER_BASIC_STATE::SHOT);
	return S_OK;
}

HRESULT CState_Monster_Attack::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	_float LerpDuration = { 0.1f };
	LerpDuration = { 0.06f };
	m_iCurrentAnimIndex = { 0 };
	m_bLoopAnim = { true };
	State_Skeleton_Shot_DESC* pDesc = static_cast<State_Skeleton_Shot_DESC*>(pArg);
	m_pMeshIndex = pDesc->pMeshIndex;

	return S_OK;
}

CState_Monster_Attack* CState_Monster_Attack::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Monster_Attack* pInstance = new CState_Monster_Attack(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Monster_Attack");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Monster_Attack::Free()
{
	__super::Free();


}

void CState_Monster_Attack::Describe_Entity()
{
}

