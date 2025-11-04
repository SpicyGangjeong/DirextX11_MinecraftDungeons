#include "pch.h"
#include "State_Valtan_Stackable.h"
#include "ContainerObject.h"
#include "InfoInstance.h"
#include "FSMPart.h"

CState_Valtan_Stackable::CState_Valtan_Stackable(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Valtan(pDevice, pContext)
{
}

HRESULT CState_Valtan_Stackable::OnAttacked()
{
	return S_OK;
}

HRESULT CState_Valtan_Stackable::Await()
{
	return S_OK;
}

HRESULT CState_Valtan_Stackable::Enter()
{
	Enable_State(m_eStateType);
	ChangeAnim();
	GazeTarget();
	m_iCurrentAnimIndex = m_iInitialAnimIndex;
	m_iCurrentStack = m_iMaxStack;
	return S_OK;
}

HRESULT CState_Valtan_Stackable::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	if (true == m_funcAttackBehavior(m_iCurrentStack, m_iCurrentAnimIndex, fDeltaTime)) {
		ChangeAnim();
	}
	return S_OK;
}

HRESULT CState_Valtan_Stackable::Exit()
{
	Disable_State(m_eStateType);
	m_iCurrentAnimIndex = m_iInitialAnimIndex;
	m_iCurrentStack = m_iMaxStack;
	return S_OK;
}

HRESULT CState_Valtan_Stackable::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	STATE_VALTAN_STACKABLE_DESC* pDesc = static_cast<STATE_VALTAN_STACKABLE_DESC*>(pArg);
	m_funcAttackBehavior	= pDesc->funcAttackBehavior;
	m_iInitialAnimIndex		= pDesc->iCurrentAnimIndex;
	m_iCurrentStack			= m_iMaxStack = pDesc->iMaxStack;
	return S_OK;
}

CState_Valtan_Stackable* CState_Valtan_Stackable::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Valtan_Stackable* pInstance = new CState_Valtan_Stackable(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Valtan_Stackable");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Valtan_Stackable::Free()
{
	__super::Free();


}

void CState_Valtan_Stackable::Describe_Entity()
{
}

