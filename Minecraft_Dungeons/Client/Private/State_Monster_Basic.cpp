#include "pch.h"
#include "State_Monster_Basic.h"
#include "ContainerObject.h"
#include "FSMPart.h"


CState_Monster_Basic::CState_Monster_Basic(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState(pDevice, pContext)
{
}

HRESULT CState_Monster_Basic::Update(_float fTimeDelta)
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

void CState_Monster_Basic::GazeTarget()
{
	_vector vDir = XMVectorSetY(XMLoadFloat4(m_pTargetPos), XMVectorGetY(m_pTransform->Get_State(STATE::POSITION)));
	m_pTransform->LookAt(XMVectorSetW(vDir, 1.f));
}

HRESULT CState_Monster_Basic::OnDamaged()
{
	if (*m_pOwnerHp == 0) {
		m_pFSM->ChangeState(HURT);
		return E_FAIL;
	}
	return S_OK;
}

void CState_Monster_Basic::ChangeAnim()
{
	m_pModel->Change_AnimationIndex(m_iCurrentAnimIndex, m_bLoopAnim, m_LerpDuration);
}

HRESULT CState_Monster_Basic::Initialize(void* pArg)
{
	STATE_MONSTER_BASIC_DESC* pDesc = static_cast<STATE_MONSTER_BASIC_DESC*>(pArg);
	m_pStateMask		= pDesc->stateMask;
	m_pOwner			= pDesc->pOwner;
	m_pTargetDistance	= pDesc->pTargetDistance;
	m_pTargetPos		= pDesc->pTargetPos;
	m_pOwnerHp			= pDesc->iOwnerHp;
	m_pFSM				= m_pOwner->Find_PartObject<CFSMPart>("FSM");
	if (nullptr == m_pFSM) {
		assert(false);
		return E_FAIL;
	}
	m_pModel = pDesc->pModel;
	if (nullptr == m_pFSM){
		assert(false);
		return E_FAIL;
	}
	m_pTransform = m_pOwner->Find_Component<CTransform>("Main_CTransform");
	m_LerpDuration = pDesc->fLerpDuration;
	m_iCurrentAnimIndex = pDesc->iCurrentAnimIndex;
	m_bLoopAnim = pDesc->bLoopAnim;
	return S_OK;
}

void CState_Monster_Basic::Free()
{
	__super::Free();


}

void CState_Monster_Basic::Describe_Entity()
{
}
