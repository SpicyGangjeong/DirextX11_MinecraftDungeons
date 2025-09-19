#include "pch.h"
#include "Valtan.h"
#include "Body_Valtan.h"
#include "State_Valtan_Idle.h"
#include "State_Valtan_Awake.h"
#include "State_Valtan_Catapult.h"
#include "State_Valtan_Down.h"
#include "State_Valtan_Run.h"
#include "State_Valtan_Stun.h"
#include "State_Valtan_Shorkwave.h"
#include "State_Valtan_Shot.h"
#include "State_Valtan_Shotgun.h"
#include "FSM.h"

CValtan::CValtan(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CHostile(pDevice, pContext)
{
}

CValtan::CValtan(const CValtan& rhs)
	:CHostile(rhs)
{
}

void CValtan::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CValtan::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);
}

void CValtan::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
}

HRESULT CValtan::Bind_ShaderResources()
{
	return S_OK;
}

HRESULT CValtan::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CValtan::Initialize(void* pArg)
{
	CTransform::TRANSFORM_DESC Desc{};
	Desc.fRotationPerSec = XMConvertToRadians(180.0f);
	Desc.fSpeedPerSec = 10.f;

	m_iStateMask = CState_Valtan::Valtan_STATE::AWAKE;

	if (FAILED(__super::Initialize(&Desc))) {
		return E_FAIL;
	}

	if (FAILED(Ready_PartObjects())) {
		return E_FAIL;
	}


	m_pTransformCom->Set_State(STATE::POSITION, XMVectorSet(30.f, 0.f, 30.f, 1.f));

	return S_OK;
}

HRESULT CValtan::Render()
{
	return S_OK;
}

HRESULT CValtan::Ready_PartObjects()
{
	{
		CBody_Valtan::Body_Valtan_DESC Desc{};
		Desc.pParentState = &m_iStateMask;
		Desc.pParentTransform = m_pTransformCom;
		/* Part_Body */
		if (FAILED(Add_PartObject<CBody_Valtan>("Body_Valtan", g_iStaticLevel, &m_pBodyPart, &Desc))) {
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

void CValtan::Ready_States()
{
	{
		CState_Valtan_Awake::State_Valtan_Awake_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.fTargetDistance = &m_fTargetDistance;
		Desc.iOwnerHp = &m_iHp;
		m_pStates.emplace(CState_Valtan::Valtan_STATE::AWAKE, (CState*)CState_Valtan_Awake::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Valtan_Catapult::State_Valtan_Catapult_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.fTargetDistance = &m_fTargetDistance;
		Desc.iOwnerHp = &m_iHp;
		m_pStates.emplace(CState_Valtan::Valtan_STATE::CATAPULT, (CState*)CState_Valtan_Catapult::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Valtan_Down::State_Valtan_Down_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.fTargetDistance = &m_fTargetDistance;
		Desc.iOwnerHp = &m_iHp;
		m_pStates.emplace(CState_Valtan::Valtan_STATE::DOWN, (CState*)CState_Valtan_Down::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Valtan_Idle::State_Valtan_Idle_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.fTargetDistance = &m_fTargetDistance;
		Desc.iOwnerHp = &m_iHp;
		m_pStates.emplace(CState_Valtan::Valtan_STATE::IDLE, (CState*)CState_Valtan_Idle::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Valtan_Stun::State_Valtan_Stun_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.fTargetDistance = &m_fTargetDistance;
		Desc.iOwnerHp = &m_iHp;
		m_pStates.emplace(CState_Valtan::Valtan_STATE::STUN, (CState*)CState_Valtan_Stun::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Valtan_Run::State_Valtan_Run_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.fTargetDistance = &m_fTargetDistance;
		Desc.iOwnerHp = &m_iHp;
		m_pStates.emplace(CState_Valtan::Valtan_STATE::RUN, (CState*)CState_Valtan_Run::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Valtan_Shorkwave::State_Valtan_Shorkwave_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.fTargetDistance = &m_fTargetDistance;
		Desc.iOwnerHp = &m_iHp;
		m_pStates.emplace(CState_Valtan::Valtan_STATE::SHORKWAVE, (CState*)CState_Valtan_Shorkwave::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Valtan_Shot::State_Valtan_Shot_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.fTargetDistance = &m_fTargetDistance;
		Desc.iOwnerHp = &m_iHp;
		m_pStates.emplace(CState_Valtan::Valtan_STATE::SHOT, (CState*)CState_Valtan_Shot::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Valtan_Shotgun::tagState_Valtan_Shotgun_Desc Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.fTargetDistance = &m_fTargetDistance;
		Desc.iOwnerHp = &m_iHp;
		m_pStates.emplace(CState_Valtan::Valtan_STATE::SHOTGUN, (CState*)CState_Valtan_Shotgun::Create(m_pDevice, m_pContext, &Desc));
	}
}

CValtan* CValtan::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CValtan* pInstance = new CValtan(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CValtan");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CValtan::Clone(void* pArg, CGameObject* pOwner)
{
	CValtan* pInstance = new CValtan(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CValtan");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
void CValtan::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pFSMPart);
	SAFE_RELEASE(m_pBodyPart);
}

void CValtan::Describe_Entity()
{
}
