#include "pch.h"
#include "State_Valtan_Idle.h"
#include "ContainerObject.h"
#include "InfoInstance.h"
#include "FSMPart.h"

CState_Valtan_Idle::CState_Valtan_Idle(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Valtan(pDevice, pContext)
{
}

HRESULT CState_Valtan_Idle::OnAttacked()
{
	if (m_pGameInstance->Key_Down(DIK_EQUALS)) {
		m_pFSM->ChangeState(VALTAN_STATE::HURT);
	}
	return S_OK;
}

HRESULT CState_Valtan_Idle::Await()
{
	return S_OK;
}

HRESULT CState_Valtan_Idle::Enter()
{
	Enable_State(m_eStateType);
	ChangeAnim();
	return S_OK;
}

HRESULT CState_Valtan_Idle::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	m_funcIdleBehavior(fDeltaTime);
	return S_OK;
}


HRESULT CState_Valtan_Idle::Exit()
{
	Disable_State(m_eStateType);
	return S_OK;
}

HRESULT CState_Valtan_Idle::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	State_Valtan_Idle_DESC* pDesc = static_cast<State_Valtan_Idle_DESC*>(pArg);
	m_funcIdleBehavior = pDesc->funcIdleBehavior;
	return S_OK;
}

CState_Valtan_Idle* CState_Valtan_Idle::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Valtan_Idle* pInstance = new CState_Valtan_Idle(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Valtan_Idle");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Valtan_Idle::Free()
{
	__super::Free();


}

void CState_Valtan_Idle::Describe_Entity()
{
}

