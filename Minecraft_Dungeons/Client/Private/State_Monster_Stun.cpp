#include "pch.h"
#include "State_Monster_Stun.h"
#include "ContainerObject.h"
#include "InfoInstance.h"
#include "FSM.h"

CState_Monster_Stun::CState_Monster_Stun(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Monster_Basic(pDevice, pContext)
{
}

HRESULT CState_Monster_Stun::OnAttacked()
{
	if (m_pGameInstance->Key_Down(DIK_EQUALS)) {
		m_pFSM->ChangeState(MONSTER_BASIC_STATE::HURT);
	}
	return S_OK;
}

HRESULT CState_Monster_Stun::Await()
{
	return S_OK;
}

HRESULT CState_Monster_Stun::Enter()
{
	Enable_State(MONSTER_BASIC_STATE::STUN);
	ChangeAnim();
	return S_OK;
}

HRESULT CState_Monster_Stun::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	if (true == m_pModel->IsFinishedAnim()) {
		m_pFSM->ChangeState(IDLE);
	}
	return S_OK;
}

HRESULT CState_Monster_Stun::Exit()
{
	Disable_State(MONSTER_BASIC_STATE::STUN);
	return S_OK;
}

HRESULT CState_Monster_Stun::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	_float LerpDuration = { 0.1f };
	LerpDuration = { 0.06f };
	m_iCurrentAnimIndex = { 4 };
	m_bLoopAnim = { true };
	State_Skeleton_Stun_DESC* pDesc = static_cast<State_Skeleton_Stun_DESC*>(pArg);

	return S_OK;
}

CState_Monster_Stun* CState_Monster_Stun::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Monster_Stun* pInstance = new CState_Monster_Stun(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Monster_Stun");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Monster_Stun::Free()
{
	__super::Free();


}

void CState_Monster_Stun::Describe_Entity()
{
}

