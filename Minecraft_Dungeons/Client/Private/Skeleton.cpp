#include "pch.h"
#include "Skeleton.h"
#include "State_Monster_Basic.h"
#include "Body_Skeleton.h"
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
#include "HPBoard.h"

CSkeleton::CSkeleton(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CHostile(pDevice, pContext)
{
}

CSkeleton::CSkeleton(const CSkeleton& rhs)
	:CHostile(rhs)
{
}

HRESULT CSkeleton::Bind_ShaderResources()
{
	return S_OK;
}

HRESULT CSkeleton::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CSkeleton::Initialize(void* pArg)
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
	_fmatrix WorldMatrix = XMMatrixAffineTransformation( XMLoadFloat3(&pDesc->vScale),
		XMVectorZero(), XMQuaternionRotationRollPitchYawFromVector
		(XMLoadFloat3(&pDesc->vRotationDegree)), XMLoadFloat3(&pDesc->vTranslation));
	m_pTransformCom->Set_WorldMatrix(WorldMatrix);
	return S_OK;
}

HRESULT CSkeleton::Ready_Components(void* pArg)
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

void CSkeleton::Priority_Update(_float fTimeDelta)
{
	if (m_pFSMPart->IsEnable(CState_Monster_Basic::MONSTER_BASIC_STATE::HOVER)) {
		if (NOT(m_pFSMPart->IsEnable(CState_Monster_Basic::MONSTER_BASIC_STATE::HURT))) {
			m_pFSMPart->Disable_State(CState_Monster_Basic::MONSTER_BASIC_STATE::HOVER);
		}
	}
	__super::Priority_Update(fTimeDelta);
}

void CSkeleton::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);

	_vector vCurrentDir = m_pTransformCom->Get_CurrentMomentum();
	_vector vCurrentPos = m_pTransformCom->Get_State(STATE::POSITION);

	if (true == m_pNavigationCom->isMove(vCurrentPos, vCurrentDir, vCurrentDir)) {
		m_pTransformCom->Set_State(STATE::POSITION, XMVectorSetW(vCurrentDir + vCurrentPos, 1.f));
	}
	m_pNavigationCom->Compute_Height(m_pTransformCom, fTimeDelta, m_pFSMPart->IsEnable(CState_Monster_Basic::MONSTER_BASIC_STATE::HOVER));
	m_pColliderCom->Update(m_pTransformCom->Get_XMWorldMatrix());
}

void CSkeleton::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
	_float4 vPos = {}; XMStoreFloat4(&vPos, m_pTransformCom->Get_State(STATE::POSITION));
	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this, vPos, m_pTransformCom->Get_Radius());
	m_pGameInstance->Add_ColliderGroup(m_iCollisionID, m_pColliderCom);
}
HRESULT CSkeleton::Render()
{
#ifdef _DEBUG
	m_pColliderCom->Render();
#endif
	return S_OK;
}

void CSkeleton::OnCollision(CGameObject* pOther)
{
	if (pOther->GetCollisionID() == ENUM_CLASS(COLLIDABLEOBJECT::ALLY_HITBOX)) {
		Set_Target(pOther);
		CHitBox* pHitBox = static_cast<CHitBox*>(pOther);
		_u64Flag damageType = pHitBox->Get_DamageType();

		// 넉백 혹은 그랩 공격이라면
		if (0 != (damageType & (CHitBox::DAMAGE_TYPE::KNOCKBACK))) {
			m_pFSMPart->Enable_State(CState_Monster_Basic::MONSTER_BASIC_STATE::HOVER | CState_Monster_Basic::MONSTER_BASIC_STATE::KNOCKBACK);
			m_pFSMPart->Disable_State(CState_Monster_Basic::MONSTER_BASIC_STATE::GRAPPLE);
		}
		else if (0 != (damageType & (CHitBox::DAMAGE_TYPE::GRAPPLE))) {
			m_pFSMPart->Enable_State(CState_Monster_Basic::MONSTER_BASIC_STATE::HOVER | CState_Monster_Basic::MONSTER_BASIC_STATE::GRAPPLE);
			m_pFSMPart->Disable_State(CState_Monster_Basic::MONSTER_BASIC_STATE::KNOCKBACK);
		}
		// 스턴상태가 아니고 다친 상태가 아니라면
		if (NOT(m_pFSMPart->IsEnable(CState_Monster_Basic::MONSTER_BASIC_STATE::STUN)) && NOT(m_pFSMPart->IsEnable(CState_Monster_Basic::MONSTER_BASIC_STATE::HURT))) {
			m_pFSMPart->ChangeState(CState_Monster_Basic::MONSTER_BASIC_STATE::HURT);
		}
		if (0 != (damageType & (CHitBox::DAMAGE_TYPE::HARD))) {
			m_pFSMPart->ChangeState(CState_Monster_Basic::MONSTER_BASIC_STATE::STUN);
		}

		_float fDamage = pHitBox->Get_Damage();
		_bool bCritical = (0 != (damageType & (CHitBox::DAMAGE_TYPE::CRITICAL)));
		Get_Dammage(fDamage, bCritical);
	}
}

void CSkeleton::OnHit(CGameObject* pOther, CGameObject* pCaller)
{
}

HRESULT CSkeleton::Ready_PartObjects()
{
	{
		CBody_Skeleton::Body_Skeleton_DESC Desc{};
		Desc.pParentState = &m_iStateMask;
		Desc.pParentTransform = m_pTransformCom;
		/* Part_Body */
		if (FAILED(Add_PartObject<CBody_Skeleton>("Body_Skeleton", g_iStaticLevel, &m_pBodyPart, &Desc))) {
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

HRESULT CSkeleton::Ready_SubParts()
{
	{
		CWeapon_Bow::Weapon_Bow_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.pSocketMatrix = m_pBodyPart->Get_Component<CModel>()->Get_BoneMatrixPtr("J_L_Weapon");

		if (FAILED(Add_PartObject<CWeapon_Bow>("Weapon_Bow", g_iStaticLevel, &m_pWeaponBowPart, &Desc))) {
			return E_FAIL;
		}
	}
	{
		CHPBoard::HPBoard_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.pSocketMatrix = m_pBodyPart->Get_Component<CModel>()->Get_BoneMatrixPtr("Head");
		Desc.iHpMax = &m_MaxHp;
		Desc.iHpCurrent = &m_iHp;
		Desc.fRatioX = (100.f / 110.f);
		Desc.fRatioY = (13.f / 23.f);
		if (FAILED(Add_PartObject<CHPBoard>("HPBoard", g_iStaticLevel, &m_pHPBoardPart, &Desc))) {
			return E_FAIL;
		}
	}
	return S_OK;
}

void CSkeleton::Ready_States()
{
	m_pModel = m_pBodyPart->Get_Component<CModel>();
	m_pMeshIndex = m_pWeaponBowPart->Get_MeshIndexPtr();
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
		Desc.funcAttackBehavior = [this]() { AttackBehavior(); };
		m_pStates.emplace(CState_Monster_Attack::MONSTER_BASIC_STATE::ATTACK, (CState*)CState_Monster_Attack::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Monster_Hurt::STATE_MONSTER_HURT_DESC Desc = {};
		Desc.pModel = m_pModel;
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.pTargetPos = &m_vTargetPos;
		Desc.pTargetDistance = &m_fTargetDistance;
		Desc.iOwnerHp = &m_iHp;
		Desc.fLerpDuration = { 0.06f };
		Desc.iCurrentAnimIndex = { 1 };
		Desc.bLoopAnim = { false };
		m_pStates.emplace(CState_Monster_Hurt::MONSTER_BASIC_STATE::HURT, (CState*)CState_Monster_Hurt::Create(m_pDevice, m_pContext, &Desc));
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
	{
		CState_Monster_Stun::STATE_MONSTER_STUN_DESC Desc = {};
		Desc.pModel = m_pModel;
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.pTargetPos = &m_vTargetPos;
		Desc.pTargetDistance = &m_fTargetDistance;
		Desc.iOwnerHp = &m_iHp;
		Desc.fLerpDuration = { 0.06f };
		Desc.iCurrentAnimIndex = { 4 };
		Desc.bLoopAnim = { true };
		m_pStates.emplace(CState_Monster_Stun::MONSTER_BASIC_STATE::STUN, (CState*)CState_Monster_Stun::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Monster_Run::STATE_MONSTER_RUN_DESC Desc = {};
		Desc.pModel = m_pModel;
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.pTargetPos = &m_vTargetPos;
		Desc.pTargetDistance = &m_fTargetDistance;
		Desc.iOwnerHp = &m_iHp;
		Desc.fLerpDuration = { 0.06f };
		Desc.iCurrentAnimIndex = { 5 };
		Desc.bLoopAnim = { true };
		Desc.fMinimumApproacingDistance = { 12.f };
		m_pStates.emplace(CState_Monster_Run::MONSTER_BASIC_STATE::RUN, (CState*)CState_Monster_Run::Create(m_pDevice, m_pContext, &Desc));
	}
}

void CSkeleton::IdleBehavior()
{
	if (m_pModel->IsFinishedAnim()) {
		_uint iRandomBehavior = m_pGameInstance->Random_Int(0, 5);
		if (m_fTargetDistance < 10.f) {
			if (2 > iRandomBehavior) {
				m_pFSMPart->ChangeState(CState_Monster_Basic::ATTACK);
			}
			else {
				m_pFSMPart->ChangeState(CState_Monster_Basic::RUN);
			}
		}
		else if (m_fTargetDistance < 30.f) {
			if (2 > iRandomBehavior) {
				m_pFSMPart->ChangeState(CState_Monster_Basic::RUN);
			}
			else {
				m_pFSMPart->ChangeState(CState_Monster_Basic::ATTACK);
			}
		}
		else {
			m_pFSMPart->ChangeState(CState_Monster_Basic::RUN);
		}
	}
}
void CSkeleton::AttackBehavior()
{
	_int iPosition = m_pModel->Get_AnimProgressPostion("J_R_Hand");
	
	if (iPosition < 10) {
		*m_pMeshIndex = 2;
	}
	else if (iPosition < 16) { // 시위 당기기 시작
		*m_pMeshIndex = 3;
	}
	else if (iPosition < 22) {
		*m_pMeshIndex = 1;
	}
	else if (iPosition < 28) { // 25: 시위 루프 시작지점
		*m_pMeshIndex = 0;
	}
	else if (iPosition < 41) { // 41 루프 번째 시위 시작지점
		*m_pMeshIndex = 2;
	}
	else if (iPosition < 47) {
		*m_pMeshIndex = 3;
	}
	else if (iPosition < 53) {
		*m_pMeshIndex = 1;
	}
	else if (iPosition < 59) {
		*m_pMeshIndex = 0;
	}
	if (m_pModel->IsFinishedAnim()) {
		m_pModel->Set_AnimProgressPostion("J_R_Hand", 25); // 루프 되돌리기
		*m_pMeshIndex = 0;
		if (m_fTargetDistance >= 15.f) {
			m_pFSMPart->ChangeState(CState_Monster_Basic::IDLE);
		}
	}
}

CSkeleton* CSkeleton::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CSkeleton* pInstance = new CSkeleton(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CSkeleton");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CSkeleton::Clone(void* pArg, CGameObject* pOwner)
{
	CSkeleton* pInstance = new CSkeleton(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CSkeleton");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
void CSkeleton::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pHPBoardPart);
	SAFE_RELEASE(m_pColliderCom);
	SAFE_RELEASE(m_pFSMPart);
	SAFE_RELEASE(m_pNavigationCom);
	SAFE_RELEASE(m_pWeaponBowPart);
	SAFE_RELEASE(m_pBodyPart);
}

void CSkeleton::Describe_Entity()
{
}
