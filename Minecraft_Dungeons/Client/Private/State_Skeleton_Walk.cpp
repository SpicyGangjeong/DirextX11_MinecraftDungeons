#include "pch.h"
#include "State_Skeleton_Walk.h"
#include "ContainerObject.h"
#include "InfoInstance.h"
#include "FSM.h"

CState_Skeleton_Walk::CState_Skeleton_Walk(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Skeleton(pDevice, pContext)
{
}

HRESULT CState_Skeleton_Walk::OnAttacked()
{
	if (m_pGameInstance->Key_Down(DIK_EQUALS)) {
		m_pFSM->ChangeState(Skeleton_STATE::HURT);
	}
	return S_OK;
}

HRESULT CState_Skeleton_Walk::Await()
{
	return S_OK;
}

HRESULT CState_Skeleton_Walk::Enter()
{
	Enable_State(Skeleton_STATE::WALK);
	ChangeAnim();
	return S_OK;
}

HRESULT CState_Skeleton_Walk::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CState_Skeleton_Walk::Exit()
{
	Disable_State(Skeleton_STATE::WALK);
	return S_OK;
}

HRESULT CState_Skeleton_Walk::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	_float LerpDuration = { 0.1f };
	LerpDuration = { 0.06f };
	m_iCurrentAnimIndex = { 2 };
	m_bLoopAnim = { true };
	State_Skeleton_Walk_DESC* pDesc = static_cast<State_Skeleton_Walk_DESC*>(pArg);

	return S_OK;
}

CState_Skeleton_Walk* CState_Skeleton_Walk::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Skeleton_Walk* pInstance = new CState_Skeleton_Walk(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Skeleton_Walk");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Skeleton_Walk::Free()
{
	__super::Free();


}

void CState_Skeleton_Walk::Describe_Entity()
{
}

