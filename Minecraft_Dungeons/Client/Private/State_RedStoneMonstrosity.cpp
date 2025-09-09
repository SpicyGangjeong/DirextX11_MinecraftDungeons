#include "pch.h"
#include "State_RedStoneMonstrosity.h"
#include "Body_RedStoneMonstrosity.h"
#include "RedStoneMonstrosity.h"
#include "ContainerObject.h"
#include "FSM.h"


CState_RedStoneMonstrosity::CState_RedStoneMonstrosity(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState(pDevice, pContext)
{
}

HRESULT CState_RedStoneMonstrosity::Update(_float fTimeDelta)
{
	//DAMAGE
	//KEY
	if (FAILED(OnAttacked())) {
		return E_FAIL;
	}
	//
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
	m_pFSM = m_pOwner->Find_PartObject<CFSM>("FSM");
	{
		CBody_RedStoneMonstrosity* m_pBody_RedStoneMonstrosity = m_pOwner->Find_PartObject<CBody_RedStoneMonstrosity>("Body_RedStoneMonstrosity");
		m_pModel = m_pBody_RedStoneMonstrosity->Get_Component<CModel>();
	}
	m_pTransform = m_pOwner->Get_Component<CTransform>();
	return S_OK;
}

void CState_RedStoneMonstrosity::Free()
{
	__super::Free();


}
