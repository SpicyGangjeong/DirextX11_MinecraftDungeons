#include "pch.h"
#include "MobSpawner.h"
#include "State_Monster_Basic.h"
#include "Body_Spawner.h"
#include "State_Monster_Shot.h"
#include "State_Monster_Hurt.h"
#include "State_Monster_Idle.h"
#include "State_Monster_Novelety.h"
#include "State_Monster_Stun.h"
#include "State_Monster_Run.h"
#include "Weapon_Bow.h"
#include "FSM.h"
#include "HitBox.h"
#include "Marker.h"
#include "Layer.h"
#include "Player.h"

CMobSpawner::CMobSpawner(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CHostile(pDevice, pContext)
{
}

CMobSpawner::CMobSpawner(const CMobSpawner& rhs)
	:CHostile(rhs)
{
}

HRESULT CMobSpawner::Bind_ShaderResources()
{
	return S_OK;
}

HRESULT CMobSpawner::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CMobSpawner::Initialize(void* pArg)
{
	CTransform::TRANSFORM_DESC Desc{};
	Desc.fRotationPerSec = XMConvertToRadians(180.0f);
	Desc.fSpeedPerSec = 10.f;
	Desc.fRadius = 10.f;

	m_iStateMask = CState_Monster_Basic::MONSTER_BASIC_STATE::IDLE;

	CMarker::MARKER_PARSE_DESC* pDesc = static_cast<CMarker::MARKER_PARSE_DESC*>(pArg);
	Set_Target(m_pGameInstance->Get_Layer(NEXT_LEVEL, LAYER_PLAYER)->Get_Object<CPlayer>());

	if (FAILED(__super::Initialize(&Desc))) {
		return E_FAIL;
	}

	if (FAILED(Ready_PartObjects())) {
		return E_FAIL;
	}
	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}
	_fmatrix WorldMatrix = XMMatrixAffineTransformation(XMLoadFloat3(&pDesc->vScale),
		XMVectorZero(), XMQuaternionRotationRollPitchYawFromVector
		(XMLoadFloat3(&pDesc->vRotationDegree)), XMLoadFloat3(&pDesc->vTranslation));
	m_pTransformCom->Set_WorldMatrix(WorldMatrix);
	return S_OK;
}

HRESULT CMobSpawner::Ready_Components(void* pArg)
{
	{
		CBounding_OBB::BOUNDING_OBB_DESC OBBDesc = {};
		OBBDesc.eType = COLLIDER::OBB;
		OBBDesc.vSize = { 1.f, 2.f, 1.f };
		OBBDesc.vCenter = { 0.f, OBBDesc.vSize.y * 0.5f, 0.f };
		OBBDesc.vAngles = { 0.f, 0.f, 0.f };

		/* Com_OBB */
		if (FAILED(Add_Component<CCollider>(g_iStaticLevel, reinterpret_cast<CCollider**>(&m_pColliderCom), &OBBDesc))) {
			return E_FAIL;
		}
	}

	return S_OK;
}

void CMobSpawner::Priority_Update(_float fTimeDelta)
{
	if (m_pFSMCom->IsEnable(CState_Monster_Basic::MONSTER_BASIC_STATE::HOVER)) {
		if (NOT(m_pFSMCom->IsEnable(CState_Monster_Basic::MONSTER_BASIC_STATE::HURT))) {
			m_pFSMCom->Disable_State(CState_Monster_Basic::MONSTER_BASIC_STATE::HOVER);
		}
	}
	__super::Priority_Update(fTimeDelta);
}

void CMobSpawner::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);

	m_pColliderCom->Update(m_pTransformCom->Get_XMWorldMatrix());
}

void CMobSpawner::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
	_float4 vPos = {}; XMStoreFloat4(&vPos, m_pTransformCom->Get_State(STATE::POSITION));
	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this, vPos, m_pTransformCom->Get_Radius());
	m_pGameInstance->Add_ColliderGroup(m_iCollisionID, m_pColliderCom);
}
HRESULT CMobSpawner::Render()
{
#ifdef _DEBUG
	m_pColliderCom->Render();
#endif
	return S_OK;
}

void CMobSpawner::OnCollision(CGameObject* pOther)
{
	if (pOther->GetCollisionID() == ENUM_CLASS(COLLIDABLEOBJECT::ALLY_HITBOX)) {
		Set_Target(pOther);
		CHitBox* pHitBox = static_cast<CHitBox*>(pOther);
		_u64Flag damageType = pHitBox->Get_DamageType();

		// 넉백 혹은 그랩 공격이라면
		if (0 != (damageType & (CHitBox::DAMAGE_TYPE::KNOCKBACK))) {
			m_pFSMCom->Enable_State(CState_Monster_Basic::MONSTER_BASIC_STATE::HOVER | CState_Monster_Basic::MONSTER_BASIC_STATE::KNOCKBACK);
			m_pFSMCom->Disable_State(CState_Monster_Basic::MONSTER_BASIC_STATE::GRAPPLE);
		}
		else if (0 != (damageType & (CHitBox::DAMAGE_TYPE::GRAPPLE))) {
			m_pFSMCom->Enable_State(CState_Monster_Basic::MONSTER_BASIC_STATE::HOVER | CState_Monster_Basic::MONSTER_BASIC_STATE::GRAPPLE);
			m_pFSMCom->Disable_State(CState_Monster_Basic::MONSTER_BASIC_STATE::KNOCKBACK);
		}
		// 스턴상태가 아니고 다친 상태가 아니라면
		if (NOT(m_pFSMCom->IsEnable(CState_Monster_Basic::MONSTER_BASIC_STATE::STUN)) && NOT(m_pFSMCom->IsEnable(CState_Monster_Basic::MONSTER_BASIC_STATE::HURT))) {
			m_pFSMCom->ChangeState(CState_Monster_Basic::MONSTER_BASIC_STATE::HURT);
		}
		if (0 != (damageType & (CHitBox::DAMAGE_TYPE::HARD))) {
			m_pFSMCom->ChangeState(CState_Monster_Basic::MONSTER_BASIC_STATE::STUN);
		}

		_float fDamage = pHitBox->Get_Damage();
		_bool bCritical = (0 != (damageType & (CHitBox::DAMAGE_TYPE::CRITICAL)));
		Get_Dammage(fDamage, bCritical);
	}
}

void CMobSpawner::OnHit(CGameObject* pOther, CGameObject* pCaller)
{
}

HRESULT CMobSpawner::Ready_PartObjects()
{
	{
		CBody_Spawner::Body_Spawner_DESC Desc{};
		Desc.pParentState = &m_iStateMask;
		Desc.pParentTransform = m_pTransformCom;
		/* Part_Body */
		if (FAILED(Add_PartObject<CBody_Spawner>("Body_Spawner", g_iStaticLevel, &m_pBody_Spawner, &Desc))) {
			return E_FAIL;
		}
	}
	/* Finite_State_Machine */
	{
		CFSM::FSM_DESC fsm_Desc = {};
		fsm_Desc.pParentTransform = m_pTransformCom;
		fsm_Desc.pStates = &m_pStates;
		fsm_Desc.stateMask = &m_iStateMask;
		if (FAILED(Add_PartObject<CFSM>("FSM", g_iStaticLevel, &m_pFSMCom, &fsm_Desc))) {
			return E_FAIL;
		}
	}

	/* STates */
	{
		Ready_States();
		m_pFSMCom->ChangeState(m_iStateMask);
	}
	return S_OK;
}
void CMobSpawner::Ready_States()
{
	m_pModel = m_pBody_Spawner->Get_Component<CModel>();
	{
		CState_Monster_Attack::STATE_MONSTER_ATTACK_DESC Desc = {};
		Desc.pModel = m_pModel;
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.pTargetPos = &m_vTargetPos;
		Desc.pTargetDistance = &m_fTargetDistance;
		Desc.iOwnerHp = &m_iHp;
		Desc.fLerpDuration = { 0.06f };
		Desc.iCurrentAnimIndex = { 0 };
		Desc.bLoopAnim = { true };
		Desc.funcAttackBehavior = [this]() { NoveltyBehavior(); };
		m_pStates.emplace(CState_Monster_Attack::MONSTER_BASIC_STATE::ATTACK, (CState*)CState_Monster_Attack::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Monster_Idle::STATE_MONSTER_IDLE_DESC Desc = {};
		Desc.pModel = m_pModel;
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.pTargetPos = &m_vTargetPos;
		Desc.pTargetDistance = &m_fTargetDistance;
		Desc.iOwnerHp = &m_iHp;
		Desc.fLerpDuration = { 0.06f };
		Desc.iCurrentAnimIndex = { 2 };
		Desc.bLoopAnim = { true };
		Desc.funcIdleBehavior = [this]() { IdleBehavior(); };
		m_pStates.emplace(CState_Monster_Idle::MONSTER_BASIC_STATE::IDLE, (CState*)CState_Monster_Idle::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Monster_Novelety::STATE_MONSTER_NOVELTY_DESC Desc = {};
		Desc.pModel = m_pModel;
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.pTargetPos = &m_vTargetPos;
		Desc.pTargetDistance = &m_fTargetDistance;
		Desc.iOwnerHp = &m_iHp;
		Desc.fLerpDuration = { 0.06f };
		Desc.iCurrentAnimIndex = { 3 };
		Desc.bLoopAnim = { true };
		m_pStates.emplace(CState_Monster_Novelety::MONSTER_BASIC_STATE::NOVELTY, (CState*)CState_Monster_Novelety::Create(m_pDevice, m_pContext, &Desc));
	}
}

void CMobSpawner::IdleBehavior()
{
}
void CMobSpawner::NoveltyBehavior()
{
}

CMobSpawner* CMobSpawner::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CMobSpawner* pInstance = new CMobSpawner(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CMobSpawner");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CMobSpawner::Clone(void* pArg, CGameObject* pOwner)
{
	CMobSpawner* pInstance = new CMobSpawner(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CMobSpawner");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
void CMobSpawner::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pColliderCom);
	SAFE_RELEASE(m_pFSMCom);
}

void CMobSpawner::Describe_Entity()
{
}
