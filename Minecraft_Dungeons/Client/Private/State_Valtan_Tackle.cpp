#include "pch.h"
#include "State_Valtan_Tackle.h"
#include "ContainerObject.h"
#include "InfoInstance.h"
#include "FSM.h"

CState_Valtan_Tackle::CState_Valtan_Tackle(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Valtan(pDevice, pContext)
{
}

HRESULT CState_Valtan_Tackle::OnAttacked()
{
	return S_OK;
}

HRESULT CState_Valtan_Tackle::Await()
{
	return S_OK;
}

HRESULT CState_Valtan_Tackle::Enter()
{
	Enable_State(VALTAN_STATE::TACKLE);
	ChangeAnim();
	GazeTarget();
	return S_OK;
}

HRESULT CState_Valtan_Tackle::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	m_funcAttackBehavior();
	return S_OK;
}

HRESULT CState_Valtan_Tackle::Exit()
{
	Disable_State(VALTAN_STATE::TACKLE);
	return S_OK;
}

HRESULT CState_Valtan_Tackle::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	State_Valtan_Tackle_DESC* pDesc = static_cast<State_Valtan_Tackle_DESC*>(pArg);
	m_funcAttackBehavior = pDesc->funcAttackBehavior;
	return S_OK;
}

CState_Valtan_Tackle* CState_Valtan_Tackle::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Valtan_Tackle* pInstance = new CState_Valtan_Tackle(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Valtan_Tackle");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Valtan_Tackle::Free()
{
	__super::Free();


}

void CState_Valtan_Tackle::Describe_Entity()
{
}

