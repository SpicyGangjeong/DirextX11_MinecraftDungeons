#include "pch.h"
#include "State_Skeleton_Shot.h"
#include "ContainerObject.h"
#include "InfoInstance.h"
#include "FSM.h"

CState_Skeleton_Shot::CState_Skeleton_Shot(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Skeleton(pDevice, pContext)
{
}

HRESULT CState_Skeleton_Shot::OnAttacked()
{
	return S_OK;
}

HRESULT CState_Skeleton_Shot::Await()
{
	return S_OK;
}

HRESULT CState_Skeleton_Shot::Enter()
{
	Enable_State(SHOT);
	ChangeAnim();
	return S_OK;
}

HRESULT CState_Skeleton_Shot::Update(_float fDeltaTime)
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

HRESULT CState_Skeleton_Shot::Exit()
{
	Disable_State(Skeleton_STATE::SHOT);
	return S_OK;
}

HRESULT CState_Skeleton_Shot::Initialize(void* pArg)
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

CState_Skeleton_Shot* CState_Skeleton_Shot::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Skeleton_Shot* pInstance = new CState_Skeleton_Shot(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Skeleton_Shot");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Skeleton_Shot::Free()
{
	__super::Free();


}

void CState_Skeleton_Shot::Describe_Entity()
{
}

