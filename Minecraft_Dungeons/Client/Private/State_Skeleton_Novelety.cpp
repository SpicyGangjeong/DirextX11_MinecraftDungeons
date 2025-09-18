#include "pch.h"
#include "State_Skeleton_Novelety.h"
#include "ContainerObject.h"
#include "InfoInstance.h"
#include "FSM.h"

CState_Skeleton_Novelety::CState_Skeleton_Novelety(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Skeleton(pDevice, pContext)
{
}

HRESULT CState_Skeleton_Novelety::OnAttacked()
{
	if (m_pGameInstance->Key_Down(DIK_EQUALS)) {
		m_pFSM->ChangeState(Skeleton_STATE::HURT);
	}
	return S_OK;
}

HRESULT CState_Skeleton_Novelety::Await()
{
	return S_OK;
}

HRESULT CState_Skeleton_Novelety::Enter()
{
	Enable_State(Skeleton_STATE::NOVELTY);
	ChangeAnim();
	return S_OK;
}

HRESULT CState_Skeleton_Novelety::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	return S_OK;
}
HRESULT CState_Skeleton_Novelety::Exit()
{
	Disable_State(Skeleton_STATE::NOVELTY);
	return S_OK;
}

HRESULT CState_Skeleton_Novelety::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	_float LerpDuration = { 0.1f };
	LerpDuration = { 0.06f };
	m_iCurrentAnimIndex = { 3 };
	m_bLoopAnim = { true };
	State_Skeleton_Novelety_DESC* pDesc = static_cast<State_Skeleton_Novelety_DESC*>(pArg);

	return S_OK;
}

CState_Skeleton_Novelety* CState_Skeleton_Novelety::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Skeleton_Novelety* pInstance = new CState_Skeleton_Novelety(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Skeleton_Novelety");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Skeleton_Novelety::Free()
{
	__super::Free();


}

void CState_Skeleton_Novelety::Describe_Entity()
{
}

