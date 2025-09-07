#include "pch.h"
#include "Camera_Player.h"
#include "Player.h"
#include "Body_Player.h"
#include "Collider_Player.h"
#include "Layer.h"
#include "FSM.h"

#include "State_Player_Attack.h"
#include "State_Player_Idle.h"
#include "State_Player_Run.h"

CPlayer::CPlayer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CContainerObject{ pDevice, pContext }
{
}

CPlayer::CPlayer(const CPlayer& Prototype)
	: CContainerObject{ Prototype }
{
}

HRESULT CPlayer::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CPlayer::Initialize(void* pArg)
{
	CTransform::TRANSFORM_DESC Desc{};
	Desc.fRotationPerSec = XMConvertToRadians(180.0f);
	Desc.fSpeedPerSec = 10.f;

	m_iStateMask = CState_Player::PLAYER_STATE::IDLE;

	if (FAILED(__super::Initialize(&Desc))){
		return E_FAIL;
	}

	if (FAILED(Ready_PartObjects())){
		return E_FAIL;
	}



	return S_OK;
}

void CPlayer::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);

}

void CPlayer::Update(_float fTimeDelta)
{

	__super::Update(fTimeDelta);
}

void CPlayer::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
}

HRESULT CPlayer::Render()
{
	return S_OK;
}

HRESULT CPlayer::Ready_PartObjects()
{
	{
		CBody_Player::BODY_PLAYER_DESC Desc{};
		Desc.pParentState = &m_iStateMask;
		Desc.pParentTransform = m_pTransformCom;

		/* Part_Body */
		if (FAILED(Add_PartObject<CBody_Player>("Body", g_iStaticLevel, &m_pBodyPart, &Desc))) {
			return E_FAIL;
		}
	}
	{
		CCollider_Player::Collider_Player_DESC Desc{};
		Desc.pParentState = &m_iStateMask;
		Desc.pParentTransform = m_pTransformCom;

		/* Part_Body */
		if (FAILED(Add_PartObject<CCollider_Player>("Collider", g_iStaticLevel, &m_pColliderPart, &Desc))) {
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

void CPlayer::Ready_States()
{
	{
		CState_Player_Idle::STATE_PLAYER_IDLE_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		m_pStates.emplace(CState_Player::PLAYER_STATE::IDLE, (CState*)CState_Player_Idle::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Player_Run::STATE_PLAYER_RUN_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		m_pStates.emplace(CState_Player::PLAYER_STATE::RUN, (CState*)CState_Player_Run::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Player_Attack::STATE_PLAYER_ATTACK_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		m_pStates.emplace(CState_Player::PLAYER_STATE::ATTACK, (CState*)CState_Player_Attack::Create(m_pDevice, m_pContext, &Desc));
	}
}

CPlayer* CPlayer::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CPlayer* pInstance = new CPlayer(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CPlayer");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CPlayer::Clone(void* pArg, CGameObject* pOwner)
{
	CPlayer* pInstance = new CPlayer(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CPlayer");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CPlayer::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pColliderPart);
	SAFE_RELEASE(m_pBodyPart);
	SAFE_RELEASE(m_pFSMPart);
}

HRESULT CPlayer::Bind_ShaderResources()
{
	return S_OK;
}

void CPlayer::Describe_Entity()
{
}