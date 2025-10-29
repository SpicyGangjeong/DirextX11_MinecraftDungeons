#include "pch.h"
#include "State_Monster_Shot.h"
#include "ContainerObject.h"
#include "InfoInstance.h"
#include "FSMPart.h"

CState_Monster_Attack::CState_Monster_Attack(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Monster_Basic(pDevice, pContext)
{
}

HRESULT CState_Monster_Attack::OnAttacked()
{
	return S_OK;
}

HRESULT CState_Monster_Attack::Await()
{
	return S_OK;
}

HRESULT CState_Monster_Attack::Enter()
{
	Enable_State(ATTACK);
	ChangeAnim();
	return S_OK;
}

HRESULT CState_Monster_Attack::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	GazeTarget();
	m_funcAttackBehavior();
	return S_OK;
}

HRESULT CState_Monster_Attack::Exit()
{
	Disable_State(MONSTER_BASIC_STATE::ATTACK);
	return S_OK;
}

HRESULT CState_Monster_Attack::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	STATE_MONSTER_ATTACK_DESC* pDesc = static_cast<STATE_MONSTER_ATTACK_DESC*>(pArg);
	m_funcAttackBehavior = pDesc->funcAttackBehavior;
	return S_OK;
}

CState_Monster_Attack* CState_Monster_Attack::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Monster_Attack* pInstance = new CState_Monster_Attack(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Monster_Attack");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Monster_Attack::Free()
{
	__super::Free();


}

void CState_Monster_Attack::Describe_Entity()
{
}

