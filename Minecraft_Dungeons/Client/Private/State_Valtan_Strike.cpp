#include "pch.h"
#include "State_Valtan_Strike.h"
#include "ContainerObject.h"
#include "InfoInstance.h"
#include "FSM.h"

CState_Valtan_Strike::CState_Valtan_Strike(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Valtan(pDevice, pContext)
{
}

HRESULT CState_Valtan_Strike::OnAttacked()
{
	return S_OK;
}

HRESULT CState_Valtan_Strike::Await()
{
	return S_OK;
}

HRESULT CState_Valtan_Strike::Enter()
{
	Enable_State(VALTAN_STATE::FRONTSTRIKE);
	ChangeAnim();
	return S_OK;
}

HRESULT CState_Valtan_Strike::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	GazeTarget();
	m_funcAttackBehavior();
	return S_OK;
}

HRESULT CState_Valtan_Strike::Exit()
{
	Disable_State(VALTAN_STATE::FRONTSTRIKE);
	return S_OK;
}

HRESULT CState_Valtan_Strike::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	State_Valtan_Strike_DESC* pDesc = static_cast<State_Valtan_Strike_DESC*>(pArg);
	m_funcAttackBehavior = pDesc->funcAttackBehavior;
	return S_OK;
}

CState_Valtan_Strike* CState_Valtan_Strike::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Valtan_Strike* pInstance = new CState_Valtan_Strike(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Valtan_Strike");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Valtan_Strike::Free()
{
	__super::Free();


}

void CState_Valtan_Strike::Describe_Entity()
{
}

