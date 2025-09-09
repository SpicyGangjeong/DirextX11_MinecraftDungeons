#include "pch.h"
#include "RedStoneMonstrosity.h"
#include "Body_RedStoneMonstrosity.h"
#include "State_RedStoneMonstrosity_Idle.h"
#include "State_RedStoneMonstrosity_Awake.h"
#include "State_RedStoneMonstrosity_Catapult.h"
#include "State_RedStoneMonstrosity_Down.h"
#include "State_RedStoneMonstrosity_Run.h"
#include "State_RedStoneMonstrosity_Stun.h"
#include "State_RedStoneMonstrosity_Shorkwave.h"
#include "State_RedStoneMonstrosity_Shot.h"
#include "State_RedStoneMonstrosity_Shotgun.h"
#include "FSM.h"

CRedStoneMonstrosity::CRedStoneMonstrosity(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CContainerObject(pDevice, pContext)
{
}

CRedStoneMonstrosity::CRedStoneMonstrosity(const CRedStoneMonstrosity& rhs)
	:CContainerObject(rhs)
{
}

void CRedStoneMonstrosity::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta * 1.3f);
}

void CRedStoneMonstrosity::Update(_float fTimeDelta)
{
	m_fTargetDistance = XMVectorGetZ(Get_TargetDistance());

	GUI::Text("Distance : %f", m_fTargetDistance);
	__super::Update(fTimeDelta);
}

void CRedStoneMonstrosity::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
}

HRESULT CRedStoneMonstrosity::Bind_ShaderResources()
{
	return S_OK;
}

HRESULT CRedStoneMonstrosity::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CRedStoneMonstrosity::Initialize(void* pArg)
{
	CTransform::TRANSFORM_DESC Desc{};
	Desc.fRotationPerSec = XMConvertToRadians(180.0f);
	Desc.fSpeedPerSec = 10.f;

	m_iStateMask = CState_RedStoneMonstrosity::REDSTONEMONSTROSITY_STATE::AWAKE;

	if (FAILED(__super::Initialize(&Desc))) {
		return E_FAIL;
	}

	if (FAILED(Ready_PartObjects())) {
		return E_FAIL;
	}


	m_pTransformCom->Set_State(STATE::POSITION, XMVectorSet(30.f, 0.f, 30.f, 1.f));

	return S_OK;
}

HRESULT CRedStoneMonstrosity::Render()
{
	return S_OK;
}

void CRedStoneMonstrosity::Set_Target(CGameObject* pTarget)
{
	SAFE_RELEASE(m_pTarget);
	m_pTarget = pTarget;
	SAFE_ADDREF(m_pTarget);
}

HRESULT CRedStoneMonstrosity::Ready_PartObjects()
{
	{
		CBody_RedStoneMonstrosity::Body_RedStoneMonstrosity_DESC Desc{};
		Desc.pParentState = &m_iStateMask;
		Desc.pParentTransform = m_pTransformCom;
		/* Part_Body */
		if (FAILED(Add_PartObject<CBody_RedStoneMonstrosity>("Body_RedStoneMonstrosity", g_iStaticLevel, &m_pBodyPart, &Desc))) {
			return E_FAIL;
		}
	}
	/* Finite_State_Machine */
	{
		CFSM::FSM_DESC fsm_Desc = {};
		fsm_Desc.pParentTransform = m_pTransformCom;
		fsm_Desc.pStates = &m_pStates;
		fsm_Desc.stateMask = &m_iStateMask;
		if (FAILED(Add_PartObject<CFSM>("FSM", g_iStaticLevel, &m_pFSMPart, &fsm_Desc))) {
			return E_FAIL;
		}
	}
	/* STates */
	{
		Ready_States();
		m_pFSMPart->ChangeState(m_iStateMask);
	}
	return S_OK;
}

void CRedStoneMonstrosity::Ready_States()
{
	{
		CState_RedStoneMonstrosity_Awake::State_RedStoneMonstrosity_Awake_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.fTargetDistance = &m_fTargetDistance;
		m_pStates.emplace(CState_RedStoneMonstrosity::REDSTONEMONSTROSITY_STATE::AWAKE, (CState*)CState_RedStoneMonstrosity_Awake::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_RedStoneMonstrosity_Catapult::State_RedStoneMonstrosity_Catapult_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.fTargetDistance = &m_fTargetDistance;
		m_pStates.emplace(CState_RedStoneMonstrosity::REDSTONEMONSTROSITY_STATE::CATAPULT, (CState*)CState_RedStoneMonstrosity_Catapult::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_RedStoneMonstrosity_Down::State_RedStoneMonstrosity_Down_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.fTargetDistance = &m_fTargetDistance;
		m_pStates.emplace(CState_RedStoneMonstrosity::REDSTONEMONSTROSITY_STATE::DOWN, (CState*)CState_RedStoneMonstrosity_Down::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_RedStoneMonstrosity_Idle::State_RedStoneMonstrosity_Idle_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.fTargetDistance = &m_fTargetDistance;
		m_pStates.emplace(CState_RedStoneMonstrosity::REDSTONEMONSTROSITY_STATE::IDLE, (CState*)CState_RedStoneMonstrosity_Idle::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_RedStoneMonstrosity_Stun::State_RedStoneMonstrosity_Stun_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.fTargetDistance = &m_fTargetDistance;
		m_pStates.emplace(CState_RedStoneMonstrosity::REDSTONEMONSTROSITY_STATE::STUN, (CState*)CState_RedStoneMonstrosity_Stun::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_RedStoneMonstrosity_Run::State_RedStoneMonstrosity_Run_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.fTargetDistance = &m_fTargetDistance;
		m_pStates.emplace(CState_RedStoneMonstrosity::REDSTONEMONSTROSITY_STATE::RUN, (CState*)CState_RedStoneMonstrosity_Run::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_RedStoneMonstrosity_Shorkwave::State_RedStoneMonstrosity_Shorkwave_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.fTargetDistance = &m_fTargetDistance;
		m_pStates.emplace(CState_RedStoneMonstrosity::REDSTONEMONSTROSITY_STATE::SHORKWAVE, (CState*)CState_RedStoneMonstrosity_Shorkwave::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_RedStoneMonstrosity_Shot::State_RedStoneMonstrosity_Shot_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.fTargetDistance = &m_fTargetDistance;
		m_pStates.emplace(CState_RedStoneMonstrosity::REDSTONEMONSTROSITY_STATE::SHOT, (CState*)CState_RedStoneMonstrosity_Shot::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_RedStoneMonstrosity_Shotgun::tagState_RedStoneMonstrosity_Shotgun_Desc Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.fTargetDistance = &m_fTargetDistance;
		m_pStates.emplace(CState_RedStoneMonstrosity::REDSTONEMONSTROSITY_STATE::SHOTGUN, (CState*)CState_RedStoneMonstrosity_Shotgun::Create(m_pDevice, m_pContext, &Desc));
	}
}

_vector CRedStoneMonstrosity::Get_TargetDistance()
{
	return XMVector3Length(m_pTarget->Get_Component<CTransform>()->Get_State(STATE::POSITION) - m_pTransformCom->Get_State(STATE::POSITION));
}

CRedStoneMonstrosity* CRedStoneMonstrosity::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CRedStoneMonstrosity* pInstance = new CRedStoneMonstrosity(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CRedStoneMonstrosity");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CRedStoneMonstrosity::Clone(void* pArg, CGameObject* pOwner)
{
	CRedStoneMonstrosity* pInstance = new CRedStoneMonstrosity(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CRedStoneMonstrosity");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
void CRedStoneMonstrosity::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pTarget);
	SAFE_RELEASE(m_pFSMPart);
	SAFE_RELEASE(m_pBodyPart);
}

void CRedStoneMonstrosity::Describe_Entity()
{
}
