#include "pch.h"
#include "State_ShadowClone_Idle.h"
#include "ContainerObject.h"
#include "InfoInstance.h"
#include "FSMPart.h"

CState_ShadowClone_Idle::CState_ShadowClone_Idle(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_ShadowClone(pDevice, pContext)
{
}

HRESULT CState_ShadowClone_Idle::OnAttacked()
{
	return S_OK;
}

HRESULT CState_ShadowClone_Idle::Await()
{
	return S_OK;
}

HRESULT CState_ShadowClone_Idle::Enter()
{
	Enable_State(m_eState);
	ChangeAnim();
	return S_OK;
}

HRESULT CState_ShadowClone_Idle::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	LookAtMousePos();
	KeyInput();
	m_funcIdleBehavior();
	return S_OK;
}


HRESULT CState_ShadowClone_Idle::Exit()
{
	Disable_State(m_eState);
	return S_OK;
}

HRESULT CState_ShadowClone_Idle::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	State_ShadowClone_Idle_DESC* pDesc = static_cast<State_ShadowClone_Idle_DESC*>(pArg);
	m_funcIdleBehavior = pDesc->funcIdleBehavior;
	return S_OK;
}

CState_ShadowClone_Idle* CState_ShadowClone_Idle::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_ShadowClone_Idle* pInstance = new CState_ShadowClone_Idle(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_ShadowClone_Idle");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_ShadowClone_Idle::Free()
{
	__super::Free();


}

void CState_ShadowClone_Idle::Describe_Entity()
{
}

