#include "pch.h"
#include "State_ShadowClone.h"
#include "ContainerObject.h"
#include "FSM.h"


CState_ShadowClone::CState_ShadowClone(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState(pDevice, pContext)
{
}

HRESULT CState_ShadowClone::Update(_float fTimeDelta)
{
	//DAMAGE
	if (FAILED(OnDamaged())) {
		return E_FAIL;
	}
	//KEY
	if (FAILED(OnAttacked())) {
		return E_FAIL;
	}
	//
	return S_OK;
}

HRESULT CState_ShadowClone::OnDead()
{
	return S_OK;
}
HRESULT CState_ShadowClone::OnDamaged()
{
	return S_OK;
}

void CState_ShadowClone::ChangeAnim()
{
	m_pModel->Change_AnimationIndex(m_iAnimStartIndex, m_bLoopAnim, m_fAnimLerpDuration);
}

HRESULT CState_ShadowClone::Initialize(void* pArg)
{
	State_ShadowClone_DESC* pDesc = static_cast<State_ShadowClone_DESC*>(pArg);
	m_pStateMask = pDesc->stateMask;
	m_pOwner = pDesc->pOwner;
	m_fAnimLerpDuration = pDesc->fAnimLerpDuration;
	m_iAnimStartIndex = pDesc->iAnimStartIndex;
	m_bLoopAnim = pDesc->bLoopAnim;
	m_pModel = pDesc->pModel;
	m_eState = pDesc->eStateType;
	return S_OK;
}

void CState_ShadowClone::Free()
{
	__super::Free();


}

void CState_ShadowClone::Describe_Entity()
{
}
