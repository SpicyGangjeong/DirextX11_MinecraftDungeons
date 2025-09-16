#include "pch.h"
#include "State_Skeleton_Hurt.h"
#include "ContainerObject.h"
#include "InfoInstance.h"
#include "FSM.h"

CState_Skeleton_Hurt::CState_Skeleton_Hurt(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Skeleton(pDevice, pContext)
{
}

HRESULT CState_Skeleton_Hurt::OnAttacked()
{
	if (m_pGameInstance->Key_Down(DIK_EQUALS)) {
		m_pFSM->ChangeState(Skeleton_STATE::HURT);
	}
	return S_OK;
}

HRESULT CState_Skeleton_Hurt::Await()
{
	return S_OK;
}

HRESULT CState_Skeleton_Hurt::Enter()
{
	Enable_State(Skeleton_STATE::IDLE);
	ChangeAnim();
	return S_OK;
}

HRESULT CState_Skeleton_Hurt::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	if (true == m_pModel->IsFinishedAnim()) {
		m_pFSM->ChangeState(IDLE);
	}
	return S_OK;
}

HRESULT CState_Skeleton_Hurt::Exit()
{
	Disable_State(Skeleton_STATE::HURT);
	return S_OK;
}

HRESULT CState_Skeleton_Hurt::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	_float LerpDuration = { 0.1f };
	LerpDuration = { 0.06f };
	m_iCurrentAnimIndex = { 1 };
	m_bLoopAnim = { true };
	State_Skeleton_Hurt_DESC* pDesc = static_cast<State_Skeleton_Hurt_DESC*>(pArg);

	return S_OK;
}

CState_Skeleton_Hurt* CState_Skeleton_Hurt::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Skeleton_Hurt* pInstance = new CState_Skeleton_Hurt(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Skeleton_Hurt");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Skeleton_Hurt::Free()
{
	__super::Free();


}

void CState_Skeleton_Hurt::Describe_Entity()
{
}

