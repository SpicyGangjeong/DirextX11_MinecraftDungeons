#include "pch.h"
#include "Valtan.h"
#include "Body_Valtan.h"
#include "Weapon_Valtan.h"
#include "State_Valtan_Idle.h"
#include "State_Valtan_Run.h"
#include "State_Valtan_Strike.h"
#include "State_Valtan_Tackle.h"
#include "FSM.h"
#include "HitBox.h"
#include "Marker.h"
#include "Layer.h"
#include "Player.h"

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

	_vector vCurrentDir = m_pTransformCom->Get_CurrentMomentum();
	_vector vCurrentPos = m_pTransformCom->Get_State(STATE::POSITION);

	if (true == m_pNavigationCom->isMove(vCurrentPos, vCurrentDir, vCurrentDir)) {
		m_pTransformCom->Set_State(STATE::POSITION, XMVectorSetW(vCurrentDir + vCurrentPos, 1.f));
	}
	m_pNavigationCom->Compute_Height(m_pTransformCom, fTimeDelta);
	m_pColliderCom->Update(m_pTransformCom->Get_XMWorldMatrix());
}

void CValtan::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
	_float4 vPos = {}; XMStoreFloat4(&vPos, m_pTransformCom->Get_State(STATE::POSITION));
	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this, vPos, m_pTransformCom->Get_Radius());
	m_pGameInstance->Add_ColliderGroup(m_iCollisionID, m_pColliderCom);
}

HRESULT CValtan::Render()
{
#ifdef _DEBUG
	m_pColliderCom->Render();
#endif
	return S_OK;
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

	m_iStateMask = CState_Valtan::VALTAN_STATE::IDLE;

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


void CValtan::OnCollision(CGameObject* pOther)
{
	if (pOther->GetCollisionID() == ENUM_CLASS(COLLIDABLEOBJECT::ALLY_HITBOX)) {

	}
}

void CValtan::OnHit(CGameObject* pOther)
{
}

HRESULT CValtan::Ready_Components(void* pArg)
{
	{
		/* Com_Navigation */
		CNavigation::NAVIGATION_DESC* pNavigationDesc = static_cast<CNavigation::NAVIGATION_DESC*>(pArg);
		if (FAILED(Add_Component<CNavigation>(g_iStaticLevel, reinterpret_cast<CNavigation**>(&m_pNavigationCom), pNavigationDesc))) {
			return E_FAIL;
		}
	}
	{
		CBounding_Sphere::BOUNDING_SPHERE_DESC SphereDesc = {};
		SphereDesc.eType = COLLIDER::SPHERE;
		SphereDesc.fRadius = 1.7f;
		SphereDesc.vCenter = { 0.f, SphereDesc.fRadius * 0.5f, 0.f };

		/* Com_OBB */
		if (FAILED(Add_Component<CCollider>(g_iStaticLevel, reinterpret_cast<CCollider**>(&m_pColliderCom), &SphereDesc))) {
			return E_FAIL;
		}
	}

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
	if (FAILED(Ready_SubParts())) {
		return E_FAIL;
	}
	/* States */
	{
		Ready_States();
		m_pFSMPart->ChangeState(m_iStateMask);
	}
	return S_OK;
}

HRESULT CValtan::Ready_SubParts()
{
	{
		CWeapon_Valtan::Weapon_Valtan_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.pSocketMatrix = m_pBodyPart->Get_Component<CModel>()->Get_BoneMatrixPtr("b_wp_r_01");

		if (FAILED(Add_PartObject<CWeapon_Valtan>("Weapon_Valtan", g_iStaticLevel, &m_pWeaponPart, &Desc))) {
			return E_FAIL;
		}
	}
	return S_OK;
}

void CValtan::Ready_States()
{
	m_pModel = m_pBodyPart->Get_Component<CModel>();
	//m_pMeshIndex = m_pWeaponBowPart->Get_MeshIndexPtr();
	{
		CState_Valtan_Idle::State_Valtan_Idle_DESC Desc = {};
		Desc.pModel = m_pModel;
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.pTargetPos = &m_vTargetPos;
		Desc.pTargetDistance = &m_fTargetDistance;
		Desc.iOwnerHp = &m_iHp;
		Desc.fLerpDuration = { 0.06f };
		Desc.iCurrentAnimIndex = { 4 };
		Desc.bLoopAnim = { true };
		Desc.funcIdleBehavior = [this]() { IdleBehavior(); };
		m_pStates.emplace(CState_Valtan::VALTAN_STATE::IDLE, (CState*)CState_Valtan_Idle::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Valtan_Run::State_Valtan_Run_DESC Desc = {};
		Desc.pModel = m_pModel;
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.pTargetPos = &m_vTargetPos;
		Desc.pTargetDistance = &m_fTargetDistance;
		Desc.iOwnerHp = &m_iHp;
		Desc.fLerpDuration = { 0.06f };
		Desc.iCurrentAnimIndex = { 26 };
		Desc.bLoopAnim = { true };
		Desc.fMinimumApproacingDistance = { 12.f };
		m_pStates.emplace(CState_Valtan::VALTAN_STATE::RUN, (CState*)CState_Valtan_Run::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Valtan_Strike::State_Valtan_Strike_DESC Desc = {};
		Desc.pModel = m_pModel;
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.pTargetPos = &m_vTargetPos;
		Desc.pTargetDistance = &m_fTargetDistance;
		Desc.iOwnerHp = &m_iHp;
		Desc.fLerpDuration = { 0.06f };
		Desc.iCurrentAnimIndex = { 12 };
		Desc.bLoopAnim = { true };
		Desc.funcAttackBehavior = [this]() { AttackBehavior(); };
		m_pStates.emplace(CState_Valtan::VALTAN_STATE::JUMPSTRIKE, (CState*)CState_Valtan_Strike::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Valtan_Tackle::State_Valtan_Tackle_DESC Desc = {};
		Desc.pModel = m_pModel;
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.pTargetPos = &m_vTargetPos;
		Desc.pTargetDistance = &m_fTargetDistance;
		Desc.iOwnerHp = &m_iHp;
		Desc.fLerpDuration = { 0.06f };
		Desc.iCurrentAnimIndex = { 22 };
		Desc.bLoopAnim = { true };
		Desc.funcAttackBehavior = [this]() { AttackBehavior(); };
		m_pStates.emplace(CState_Valtan::VALTAN_STATE::TACKLE, (CState*)CState_Valtan_Tackle::Create(m_pDevice, m_pContext, &Desc));
	}
}

void CValtan::IdleBehavior()
{

}
void CValtan::AttackBehavior()
{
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


	SAFE_RELEASE(m_pColliderCom);
	SAFE_RELEASE(m_pFSMPart);
	SAFE_RELEASE(m_pNavigationCom);
	SAFE_RELEASE(m_pWeaponPart);
	SAFE_RELEASE(m_pBodyPart);
}

void CValtan::Describe_Entity()
{
}
