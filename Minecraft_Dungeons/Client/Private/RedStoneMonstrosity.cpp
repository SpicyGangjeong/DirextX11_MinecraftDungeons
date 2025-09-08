#include "pch.h"
#include "RedStoneMonstrosity.h"
#include "State_RedStoneMonstrosity.h"
#include "Body_RedStoneMonstrosity.h"
#include "State_RedStoneMonstrosity_Idle.h"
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

	m_iStateMask = CState_RedStoneMonstrosity::REDSTONEMONSTROSITY_STATE::IDLE;

	if (FAILED(__super::Initialize(&Desc))) {
		return E_FAIL;
	}

	if (FAILED(Ready_PartObjects())) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CRedStoneMonstrosity::Render()
{
	return S_OK;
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
		CState_RedStoneMonstrosity::State_RedStoneMonstrosity_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		m_pStates.emplace(CState_RedStoneMonstrosity::REDSTONEMONSTROSITY_STATE::IDLE, (CState*)CState_RedStoneMonstrosity_Idle::Create(m_pDevice, m_pContext, &Desc));
	}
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

	SAFE_RELEASE(m_pFSMPart);
}

void CRedStoneMonstrosity::Describe_Entity()
{
}
