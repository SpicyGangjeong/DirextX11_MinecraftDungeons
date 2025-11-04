#include "pch.h"
#include "State_ShadowClone_Attack.h"
#include "ContainerObject.h"
#include "InfoInstance.h"
#include "FSMPart.h"

CState_ShadowClone_Attack::CState_ShadowClone_Attack(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_ShadowClone(pDevice, pContext)
{
}

HRESULT CState_ShadowClone_Attack::OnAttacked()
{
	return S_OK;
}

HRESULT CState_ShadowClone_Attack::Await()
{
	return S_OK;
}

HRESULT CState_ShadowClone_Attack::Enter()
{
	Enable_State(m_eState);
	ChangeAnim();
	LookAtMousePos();
	m_funcEffectBehavior();
	return S_OK;
}

HRESULT CState_ShadowClone_Attack::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	m_funcAttackBehavior();
	return S_OK;
}

HRESULT CState_ShadowClone_Attack::Exit()
{
	Disable_State(m_eState);
	m_pOwner->Set_Dead();
	return S_OK;
}

HRESULT CState_ShadowClone_Attack::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	State_ShadowClone_Attack_DESC* pDesc = static_cast<State_ShadowClone_Attack_DESC*>(pArg);
	m_funcAttackBehavior = pDesc->funcAttackBehavior;
	m_funcEffectBehavior = pDesc->funcEffectBehavior;
	return S_OK;
}

CState_ShadowClone_Attack* CState_ShadowClone_Attack::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_ShadowClone_Attack* pInstance = new CState_ShadowClone_Attack(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_ShadowClone_Attack");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_ShadowClone_Attack::Free()
{
	__super::Free();


}

void CState_ShadowClone_Attack::Describe_Entity()
{
}

