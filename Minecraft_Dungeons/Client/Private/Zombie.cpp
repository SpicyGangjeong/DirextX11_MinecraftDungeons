#include "pch.h"
#include "Zombie.h"
#include "HitBox.h"
#include "State_Zombie_Hurt.h"
#include "State_Zombie_Idle.h"
#include "State_Zombie_Novelty.h"
#include "State_Zombie_Shot.h"
#include "State_Zombie_Stun.h"
#include "State_Zombie_Walk.h"

CZombie::CZombie(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CHostile(pDevice, pContext)
{
}

CZombie::CZombie(const CZombie& rhs)
	:CHostile(rhs)
{
}

HRESULT CZombie::Bind_ShaderResources()
{
	return S_OK;
}

HRESULT CZombie::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CZombie::Initialize(void* pArg)
{
	CTransform::TRANSFORM_DESC Desc{};
	Desc.fRotationPerSec = XMConvertToRadians(180.0f);
	Desc.fSpeedPerSec = 10.f;
	Desc.fRadius = 10.f;

	m_iStateMask = CState_Zombie::Zombie_STATE::IDLE;

	if (FAILED(__super::Initialize(&Desc))) {
		return E_FAIL;
	}

	if (FAILED(Ready_PartObjects())) {
		return E_FAIL;
	}
	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CZombie::Ready_Components(void* pArg)
{
	{
		/* Com_Navigation */
		CNavigation::NAVIGATION_DESC* pNavigationDesc = static_cast<CNavigation::NAVIGATION_DESC*>(pArg);
		if (FAILED(Add_Component<CNavigation>(g_iStaticLevel, reinterpret_cast<CNavigation**>(&m_pNavigationCom), pNavigationDesc))) {
			return E_FAIL;
		}
	}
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

void CZombie::Priority_Update(_float fTimeDelta)
{
	if (m_pFSMPart->IsEnable(CState_Zombie::Zombie_STATE::HOVER)) {
		if (NOT(m_pFSMPart->IsEnable(CState_Zombie::Zombie_STATE::HURT))) {
			m_pFSMPart->Disable_State(CState_Zombie::Zombie_STATE::HOVER);
		}
	}
	__super::Priority_Update(fTimeDelta);
}

void CZombie::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);

	_vector vCurrentDir = m_pTransformCom->Get_CurrentMomentum();
	_vector vCurrentPos = m_pTransformCom->Get_State(STATE::POSITION);

	if (true == m_pNavigationCom->isMove(vCurrentPos, vCurrentDir, vCurrentDir)) {
		m_pTransformCom->Set_State(STATE::POSITION, XMVectorSetW(vCurrentDir + vCurrentPos, 1.f));
	}
	m_pNavigationCom->Compute_Height(m_pTransformCom, fTimeDelta, m_pFSMPart->IsEnable(CState_Zombie::Zombie_STATE::HOVER));
	m_pColliderCom->Update(m_pTransformCom->Get_XMWorldMatrix());
}

void CZombie::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
	_float4 vPos = {}; XMStoreFloat4(&vPos, m_pTransformCom->Get_State(STATE::POSITION));
	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this, vPos, m_pTransformCom->Get_Radius());
	m_pGameInstance->Add_ColliderGroup(m_iCollisionID, m_pColliderCom);
}
HRESULT CZombie::Render()
{
#ifdef _DEBUG
	m_pColliderCom->Render();
#endif
	return S_OK;
}

void CZombie::OnCollision(CGameObject* pOther)
{
	if (pOther->GetCollisionID() == ENUM_CLASS(COLLIDABLEOBJECT::ALLY_HITBOX)) {
		Set_Target(pOther);
		CHitBox* pHitBox = static_cast<CHitBox*>(pOther);
		_ubyte damageType = pHitBox->Get_DamageType();

		// 넉백 혹은 그랩 공격이라면
		if (0 != (damageType & (CHitBox::DAMAGE_TYPE::KNOCKBACK))) {
			m_pFSMPart->Enable_State(CState_Zombie::Zombie_STATE::HOVER | CState_Zombie::Zombie_STATE::KNOCKBACK);
			m_pFSMPart->Disable_State(CState_Zombie::Zombie_STATE::GRAPPLE);
		}
		else if (0 != (damageType & (CHitBox::DAMAGE_TYPE::GRAPPLE))) {
			m_pFSMPart->Enable_State(CState_Zombie::Zombie_STATE::HOVER | CState_Zombie::Zombie_STATE::GRAPPLE);
			m_pFSMPart->Disable_State(CState_Zombie::Zombie_STATE::KNOCKBACK);
		}
		// 스턴상태가 아니고 다친 상태가 아니라면
		if (NOT(m_pFSMPart->IsEnable(CState_Zombie::Zombie_STATE::STUN)) && NOT(m_pFSMPart->IsEnable(CState_Zombie::Zombie_STATE::HURT))) {
			m_pFSMPart->ChangeState(CState_Zombie::Zombie_STATE::HURT);
		}
		if (0 != (damageType & (CHitBox::DAMAGE_TYPE::HARD))) {
			m_pFSMPart->ChangeState(CState_Zombie::Zombie_STATE::STUN);
		}

		_float fDamage = pHitBox->Get_Damage();
		_bool bCritical = (0 != (damageType & (CHitBox::DAMAGE_TYPE::CRITICAL)));
		Get_Dammage(fDamage, bCritical);
	}
}

void CZombie::OnHit(CGameObject* pOther)
{
}

HRESULT CZombie::Ready_PartObjects()
{
	{
		CBody_Zombie::Body_Zombie_DESC Desc{};
		Desc.pParentState = &m_iStateMask;
		Desc.pParentTransform = m_pTransformCom;
		/* Part_Body */
		if (FAILED(Add_PartObject<CBody_Zombie>("Body_Zombie", g_iStaticLevel, &m_pBodyPart, &Desc))) {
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

	if (FAILED(Ready_SubParts())) {
		return E_FAIL;
	}

	/* STates */
	{
		Ready_States();
		m_pFSMPart->ChangeState(m_iStateMask);
	}
	return S_OK;
}

HRESULT CZombie::Ready_SubParts()
{
	{
		CWeapon_Bow::Weapon_Bow_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.pSocketMatrix = m_pBodyPart->Get_Component<CModel>()->Get_BoneMatrixPtr("J_L_Weapon");

		if (FAILED(Add_PartObject<CWeapon_Bow>("Weapon_Bow", g_iStaticLevel, &m_pWeaponBowPart, &Desc))) {
			return E_FAIL;
		}
	}
	return S_OK;
}

void CZombie::Ready_States()
{
	{
		CState_Zombie_Shot::State_Zombie_Shot_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.pTargetPos = &m_vTargetPos;
		Desc.pTargetDistance = &m_fTargetDistance;
		Desc.iOwnerHp = &m_iHp;
		Desc.pMeshIndex = m_pWeaponBowPart->Get_MeshIndexPtr();
		m_pStates.emplace(CState_Zombie_Shot::Zombie_STATE::SHOT, (CState*)CState_Zombie_Shot::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Zombie_Hurt::State_Zombie_Hurt_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.pTargetPos = &m_vTargetPos;
		Desc.pTargetDistance = &m_fTargetDistance;
		Desc.iOwnerHp = &m_iHp;
		m_pStates.emplace(CState_Zombie_Hurt::Zombie_STATE::HURT, (CState*)CState_Zombie_Hurt::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Zombie_Idle::State_Zombie_Idle_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.pTargetPos = &m_vTargetPos;
		Desc.pTargetDistance = &m_fTargetDistance;
		Desc.iOwnerHp = &m_iHp;
		m_pStates.emplace(CState_Zombie_Idle::Zombie_STATE::IDLE, (CState*)CState_Zombie_Idle::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Zombie_Novelety::State_Zombie_Novelety_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.pTargetPos = &m_vTargetPos;
		Desc.pTargetDistance = &m_fTargetDistance;
		Desc.iOwnerHp = &m_iHp;
		m_pStates.emplace(CState_Zombie_Novelety::Zombie_STATE::NOVELTY, (CState*)CState_Zombie_Novelety::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Zombie_Stun::State_Zombie_Stun_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.pTargetPos = &m_vTargetPos;
		Desc.pTargetDistance = &m_fTargetDistance;
		Desc.iOwnerHp = &m_iHp;
		m_pStates.emplace(CState_Zombie_Stun::Zombie_STATE::STUN, (CState*)CState_Zombie_Stun::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Zombie_Walk::State_Zombie_Walk_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.pTargetPos = &m_vTargetPos;
		Desc.pTargetDistance = &m_fTargetDistance;
		Desc.iOwnerHp = &m_iHp;
		m_pStates.emplace(CState_Zombie_Walk::Zombie_STATE::RUN, (CState*)CState_Zombie_Walk::Create(m_pDevice, m_pContext, &Desc));
	}
}

CZombie* CZombie::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CZombie* pInstance = new CZombie(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CZombie");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CZombie::Clone(void* pArg, CGameObject* pOwner)
{
	CZombie* pInstance = new CZombie(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CZombie");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
void CZombie::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pColliderCom);
	SAFE_RELEASE(m_pFSMPart);
	SAFE_RELEASE(m_pNavigationCom);
	SAFE_RELEASE(m_pWeaponBowPart);
	SAFE_RELEASE(m_pBodyPart);
}

void CZombie::Describe_Entity()
{
}
