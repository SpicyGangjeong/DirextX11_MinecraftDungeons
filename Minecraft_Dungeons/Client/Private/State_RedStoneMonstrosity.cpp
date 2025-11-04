#include "pch.h"
#include "State_RedStoneMonstrosity.h"
#include "Body_RedStoneMonstrosity.h"
#include "RedStoneMonstrosity.h"
#include "ContainerObject.h"
#include "FSMPart.h"


CState_RedStoneMonstrosity::CState_RedStoneMonstrosity(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState(pDevice, pContext)
{
}

HRESULT CState_RedStoneMonstrosity::Update(_float fTimeDelta)
{
	//DAMAGE
	if (FAILED(OnDead())) {
		return E_FAIL;
	}
	//KEY
	if (FAILED(OnAttacked())) {
		return E_FAIL;
	}
	//
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity::OnDead()
{
	if (*m_pOwnerHp == 0) {
		m_pFSM->ChangeState(DOWN);
		return E_FAIL;
	}
	return S_OK;
}

void CState_RedStoneMonstrosity::ChangeAnim()
{
	m_pModel->Change_AnimationIndex(m_iCurrentAnimIndex, m_bLoopAnim, m_LerpDuration);
}

HRESULT CState_RedStoneMonstrosity::Initialize(void* pArg)
{
	State_RedStoneMonstrosity_DESC* pDesc = static_cast<State_RedStoneMonstrosity_DESC*>(pArg);
	m_pStateMask = pDesc->stateMask;
	m_pOwner = pDesc->pOwner;
	m_pTargetDistance = pDesc->fTargetDistance;
	m_pOwnerHp = pDesc->iOwnerHp;
	m_pFSM = m_pOwner->Find_PartObject<CFSMPart>("FSM");
	{
		CBody_RedStoneMonstrosity* m_pBody_RedStoneMonstrosity = m_pOwner->Find_PartObject<CBody_RedStoneMonstrosity>("Body_RedStoneMonstrosity");
		m_pModel = m_pBody_RedStoneMonstrosity->Find_Component<CModel>("Main_CModel");
	}
	m_pTransform = m_pOwner->Find_Component<CTransform>("Main_CTransform");
	return S_OK;
}

void CState_RedStoneMonstrosity::Free()
{
	__super::Free();


}
