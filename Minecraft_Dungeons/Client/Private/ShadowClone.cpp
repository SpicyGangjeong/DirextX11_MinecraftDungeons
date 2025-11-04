#include "pch.h"
#include "ShadowClone.h"
#include "Body_Reaper.h"
#include "Weapon_Reaper.h"
#include "FSMPart.h"
#include "InfoInstance.h"
#include "State_Player.h"
#include "FontObject_Damage.h"
#include "EffectGroup_DanceofFury.h"
#include "EffectGroup_SilentSmasher.h"
#include "EffectGroup_GlowingBrand.h"
#include "EffectGroup_RageSpear.h"
#include "State_ShadowClone.h"
#include "State_ShadowClone_Idle.h"
#include "State_ShadowClone_Run.h"
#include "State_ShadowClone_Attack.h"
#include "HitBox.h"
#include "PlayerInfo.h"


CShadowClone::CShadowClone(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CContainerObject{ pDevice, pContext }
{
}

CShadowClone::CShadowClone(const CShadowClone& Prototype)
	: CContainerObject{ Prototype },
	m_pInfoInstance(CInfoInstance::GetInstance())
{
	SAFE_ADDREF(m_pInfoInstance);
}

HRESULT CShadowClone::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CShadowClone::Initialize(void* pArg)
{
	m_iStateMask = CState_Player::PLAYER_STATE::RUN;
	m_iCollisionID = ENUM_CLASS(COLLIDABLEOBJECT::NPC);
	m_pInfoInstance->Push_PlayerForce(this);

	CTransform::TRANSFORM_DESC Desc{};
	Desc.fRotationPerSec = XMConvertToRadians(180.0f);
	Desc.fSpeedPerSec = 10.f;
	if (FAILED(__super::Initialize(&Desc))) {
		return E_FAIL;
	}

	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_PartObjects())) {
		return E_FAIL;
	}
	if (FAILED(Ready_Subparts())) {
		return E_FAIL;
	}


	return S_OK;
}

HRESULT CShadowClone::Ready_Components(void* pArg)
{
	ShadowClone_DESC* pDesc = static_cast<ShadowClone_DESC*>(pArg);

	m_pTransformCom->Set_WorldMatrix(pDesc->matWorld);
	{

		/* Com_Navigation */
		CNavigation::NAVIGATION_DESC		NavigationDesc{};
		NavigationDesc.iCurrentCellIndex = pDesc->iCurrentCellIndex;
		NavigationDesc.pCells = pDesc->pCells;
		if (FAILED(Add_Component<CNavigation>("Main_CNavigation", g_iStaticLevel, reinterpret_cast<CNavigation**>(&m_pNavigationCom), &NavigationDesc))) {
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
		if (FAILED(Add_Component<CCollider>("Main_CCollider", g_iStaticLevel, reinterpret_cast<CCollider**>(&m_pColliderCom), &OBBDesc))) {
			return E_FAIL;
		}
	}

	return S_OK;
}

void CShadowClone::Priority_Update(_float fTimeDelta)
{
	m_pTransformCom->RewindMomentum();
	__super::Priority_Update(fTimeDelta);
}

void CShadowClone::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);

	_vector vCurrentDir = m_pTransformCom->Get_CurrentMomentum();
	_vector vCurrentPos = m_pTransformCom->Get_State(STATE::POSITION);

	if (SUCCEEDED(m_pNavigationCom->isMove(vCurrentPos, vCurrentDir, vCurrentDir))) {
		m_pTransformCom->Set_State(STATE::POSITION, XMVectorSetW(vCurrentDir + vCurrentPos, 1.f));
	}
	m_pNavigationCom->Compute_Height(m_pTransformCom, fTimeDelta);
	m_pColliderCom->Update(m_pTransformCom->Get_XMWorldMatrix());
}

void CShadowClone::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
	_float4 vPos = {}; XMStoreFloat4(&vPos, m_pTransformCom->Get_State(STATE::POSITION));
	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this, vPos, m_pTransformCom->Get_Radius());
	m_pGameInstance->Add_ColliderGroup(m_iCollisionID, m_pColliderCom);
}

HRESULT CShadowClone::Render()
{
#ifdef _DEBUG
	m_pColliderCom->Render();
#endif
	return S_OK;
}
void CShadowClone::OnCollision(CGameObject* pOther)
{
	_uint iCollisionID = pOther->GetCollisionID();
	if (iCollisionID == ENUM_CLASS(COLLIDABLEOBJECT::HOSTILE_HITBOX)) {
		CHitBox* pHitBox = static_cast<CHitBox*>(pOther);
		_u64Flag damageType = pHitBox->Get_DamageType();
		_float fDamage = pHitBox->Get_Damage();
		_bool bCritical = (0 != (damageType & (CHitBox::DAMAGE_TYPE::CRITICAL)));
		Get_Dammage(fDamage, bCritical);
	}
}
void CShadowClone::OnHit(CGameObject* pOther, CGameObject* pCaller)
{
}

HRESULT CShadowClone::Ready_PartObjects()
{
	{
		CBody_Reaper::Body_Reaper_DESC Desc{};
		Desc.pParentState = &m_iStateMask;
		Desc.pParentTransform = m_pTransformCom;
		Desc.pStance = &m_eStance;

		/* Part_Body */
		if (FAILED(Add_PartObject<CBody_Reaper>("Body_Reaper", g_iStaticLevel, &m_pBodyReaperPart, &Desc))) {
			return E_FAIL;
		}
	}
	/* Finite_State_Machine */
	{
		CFSMPart::FSM_DESC fsm_Desc = {};
		fsm_Desc.pParentTransform = m_pTransformCom;
		fsm_Desc.pStates = &m_pStates;
		fsm_Desc.stateMask = &m_iStateMask;
		if (FAILED(Add_PartObject<CFSMPart>("FSM", g_iStaticLevel, &m_pFSMPart, &fsm_Desc))) {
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

HRESULT CShadowClone::Ready_Subparts()
{
	{
		CWeapon_Reaper::Weapon_Reaper_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.pSocketMatrix = m_pBodyReaperPart->Find_Component<CModel>("Main_CModel")->Get_BoneMatrixPtr("b_wp_1");
		Desc.pStance = &m_eStance;

		if (FAILED(Add_PartObject<CWeapon_Reaper>("Weapon_Reaper_Dagger", g_iStaticLevel, &m_pWeaponReaperPart, &Desc))) {
			return E_FAIL;
		}
	}
	return S_OK;
}

void CShadowClone::Ready_States()
{
	m_pModel = m_pBodyReaperPart->Find_Component<CModel>("Main_CModel");
	{
		CState_ShadowClone_Idle::State_ShadowClone_Idle_DESC Desc = {};
		Desc.pOwner = this;
		Desc.bLoopAnim = true;
		Desc.eStateType = CState_ShadowClone::IDLE;
		Desc.fAnimLerpDuration = 0.1f;
		Desc.funcIdleBehavior = [this]() { IdleBehavior(); };
		Desc.iAnimStartIndex = 8;
		Desc.pModel = m_pModel;
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		m_pStates.emplace(CState_ShadowClone::SHADOWCLONE_STATE::IDLE, (CState*)CState_ShadowClone_Idle::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_ShadowClone_Run::State_ShadowClone_Run_DESC Desc = {};
		Desc.pOwner = this;
		Desc.bLoopAnim = true;
		Desc.eStateType = CState_ShadowClone::RUN;
		Desc.fAnimLerpDuration = 0.1f;
		Desc.fMinimumApproacingDistance = 1.f;
		Desc.iAnimStartIndex = 15;
		Desc.pModel = m_pModel;
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		m_pStates.emplace(CState_ShadowClone::SHADOWCLONE_STATE::RUN, (CState*)CState_ShadowClone_Run::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_ShadowClone_Attack::State_ShadowClone_Attack_DESC Desc = {};
		Desc.pOwner = this;
		Desc.bLoopAnim = true;
		Desc.eStateType = CState_ShadowClone::DANCEOFFURY;
		Desc.fAnimLerpDuration = 0.1f;
		Desc.funcAttackBehavior = [this]() { DanceOfFuryBehavior(); };
		Desc.funcEffectBehavior = [this]() { Create_EffectDanceofFury(); };
		Desc.iAnimStartIndex = 27;
		Desc.pModel = m_pModel;
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		m_pStates.emplace(CState_ShadowClone::SHADOWCLONE_STATE::DANCEOFFURY, (CState*)CState_ShadowClone_Attack::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_ShadowClone_Attack::State_ShadowClone_Attack_DESC Desc = {};
		Desc.pOwner = this;
		Desc.bLoopAnim = true;
		Desc.eStateType = CState_ShadowClone::RAGESPEAR;
		Desc.fAnimLerpDuration = 0.1f;
		Desc.funcAttackBehavior = [this]() { RageSpearBehavior(); };
		Desc.funcEffectBehavior = [this]() { Create_EffectRageSpear(); };
		Desc.iAnimStartIndex = 17;
		Desc.pModel = m_pModel;
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		m_pStates.emplace(CState_ShadowClone::SHADOWCLONE_STATE::RAGESPEAR, (CState*)CState_ShadowClone_Attack::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_ShadowClone_Attack::State_ShadowClone_Attack_DESC Desc = {};
		Desc.pOwner = this;
		Desc.bLoopAnim = true;
		Desc.eStateType = CState_ShadowClone::GLOWINGBRAND;
		Desc.fAnimLerpDuration = 0.1f;
		Desc.funcAttackBehavior = [this]() { GlowingBrandBehavior(); };
		Desc.funcEffectBehavior = [this]() { Create_EffectGlowingBrand(); };
		Desc.iAnimStartIndex = 18;
		Desc.pModel = m_pModel;
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		m_pStates.emplace(CState_ShadowClone::SHADOWCLONE_STATE::GLOWINGBRAND, (CState*)CState_ShadowClone_Attack::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_ShadowClone_Attack::State_ShadowClone_Attack_DESC Desc = {};
		Desc.pOwner = this;
		Desc.bLoopAnim = true;
		Desc.eStateType = CState_ShadowClone::SILENTSMASHER;
		Desc.fAnimLerpDuration = 0.1f;
		Desc.funcAttackBehavior = [this]() { SilentSmasherBehavior(); };
		Desc.funcEffectBehavior = [this]() { Create_EffectSilentSmasher(); };
		Desc.iAnimStartIndex = 21;
		Desc.pModel = m_pModel;
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		m_pStates.emplace(CState_ShadowClone::SHADOWCLONE_STATE::SILENTSMASHER, (CState*)CState_ShadowClone_Attack::Create(m_pDevice, m_pContext, &Desc));
	}
}

void CShadowClone::LookAtMousePos()
{
	m_pInfoInstance->PickCells(m_pGameInstance->Get_Transform_Matrix(D3DTS::VIEW));
	_vector vDir = XMVectorSetY(XMLoadFloat4(m_pInfoInstance->Get_BeforeMousePickedCellPos()), XMVectorGetY(m_pTransformCom->Get_State(STATE::POSITION)));
	m_pTransformCom->LookAt(XMVectorSetW(vDir, 1.f));
}

void CShadowClone::IdleBehavior()
{

}
void CShadowClone::RageSpearBehavior()
{
	if (true == m_pModel->IsFinishedAnim()) {
		m_pFSMPart->ChangeState(CState_ShadowClone::IDLE);
	}
	else {
		_int iPosition = m_pModel->Get_AnimProgressPostion("b_root");
		switch (iPosition)
		{
		case 8: case 9:
		case 12:case 13:
		case 15:case 16:
		case 19:case 20:
		case 26:case 27:
			if (true == m_bAttackable) {
				m_bAttackable = false;
				Create_RageSpearHitBox();
			}
			break;
		default:
			m_bAttackable = true;
			break;
		}
	}
}

void CShadowClone::DanceOfFuryBehavior()
{
	if (true == m_pModel->IsFinishedAnim()) {
		m_pFSMPart->ChangeState(CState_ShadowClone::IDLE);
	}
	else {
		_int iPosition = m_pModel->Get_AnimProgressPostion("b_root");
		switch (iPosition)
		{
		case 2: case 3:
		case 6: case 7:
		case 10: case 11:
		case 14: case 15:
		case 29:case 30:
			if (true == m_bAttackable) {
				m_bAttackable = false;
				LookAtMousePos();
				Create_DanceOfFuryHitBox();
			}
			break;
		default:
			m_bAttackable = true;
			break;
		}
	}
}

void CShadowClone::GlowingBrandBehavior()
{
	_int iPosition = m_pModel->Get_AnimProgressPostion("b_root");
	if (iPosition < 23) {
		m_pFSMPart->Enable_State(CState_ShadowClone::HOVER);
	}
	if (true == m_pModel->IsFinishedAnim()) {
		m_pFSMPart->ChangeState(CState_ShadowClone::IDLE);
	}
	else {
		_int iPosition = m_pModel->Get_AnimProgressPostion("b_root");
		switch (iPosition)
		{
		case 29: case 30: case 31:
			if (true == m_bAttackable) {
				m_bAttackable = false;
				LookAtMousePos();
				Create_GlowingBrandHitBox();
			}
			break;
		default:
			m_bAttackable = true;
			break;
		}
	}
}

void CShadowClone::SilentSmasherBehavior()
{
	_int iPosition = m_pModel->Get_AnimProgressPostion("b_root");
	if (iPosition < 54) {
		m_pFSMPart->Enable_State(CState_ShadowClone::HOVER);
	}
	if (true == m_pModel->IsFinishedAnim()) {
		m_pFSMPart->ChangeState(CState_ShadowClone::IDLE);
	}
	else {
		_int iPosition = m_pModel->Get_AnimProgressPostion("b_root");
		switch (iPosition)
		{
		case 55: case 56:
			if (true == m_bAttackable) {
				m_bAttackable = false;
				LookAtMousePos();
				Create_SilentSmasherHitBox();
			}
			break;
		default:
			m_bAttackable = true;
			break;
		}
	}
}

void CShadowClone::Create_RageSpearHitBox()
{
	_float fPower = m_pInfoInstance->Get_Stat(ENUM_CLASS(CPlayerInfo::STAT::POWER)) * (0.45f + m_pGameInstance->Random_Float(0.f, 0.03f));
	{
		CHitBox::HITBOX_DESC HitBoxDesc = {};
		HitBoxDesc.pInfo.iColliderGroup = ENUM_CLASS(COLLIDABLEOBJECT::ALLY_HITBOX);
		HitBoxDesc.pInfo.pCaster = m_pOwner;
		HitBoxDesc.pInfo.fDamage = fPower;
		HitBoxDesc.pInfo.fDuration = 1.1f;
		HitBoxDesc.pInfo.fSpeed = 0.f;
		HitBoxDesc.pInfo.vDeltaScale = { 1.0f, 1.0f, 1.0f };
		HitBoxDesc.pInfo.u64DamageType = { CHitBox::DAMAGE_TYPE::NORMAL | CHitBox::DAMAGE_TYPE::KNOCKBACK };
		XMStoreFloat3(&HitBoxDesc.pInfo.vDeltaDirection, XMVector3Normalize(XMVectorSetY(m_pTransformCom->Get_State(STATE::LOOK), 0.f)));
		XMStoreFloat4x4(&HitBoxDesc.pInfo.worldMatrix, m_pTransformCom->Get_XMWorldMatrix());
		CBounding_OBB::BOUNDING_OBB_DESC* pBoundingDesc = new CBounding_OBB::BOUNDING_OBB_DESC();
		pBoundingDesc->eType = COLLIDER::OBB;
		pBoundingDesc->vAngles = { 0.f, 0.f, 0.f };
		pBoundingDesc->vSize = { 3.f, 1.f, 5.f };
		pBoundingDesc->vCenter = { 0.f, 1.f, pBoundingDesc->vSize.z * 0.75f };
		HitBoxDesc.pBoundingDesc = pBoundingDesc;

		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CHitBox>(g_iStaticLevel, CURRENT_LEVEL, LAYER_HITBOX, &HitBoxDesc, m_pOwner, nullptr))) {
			assert(false);
		}
		Safe_Delete(pBoundingDesc);
		HitBoxDesc.pBoundingDesc = nullptr;
	}
}
void CShadowClone::Create_EffectDanceofFury()
{
	CEffectGroup::EFFECTGROUP_DESC Desc = {};
	Desc.vScale = { 2.f, 2.f, 2.f };
	XMStoreFloat3(&Desc.vEulerRadian, m_pTransformCom->Get_RollPitchYawVector());
	XMStoreFloat3(&Desc.vTranslation, m_pTransformCom->Get_State(STATE::POSITION) + 3 * m_pTransformCom->Get_State(STATE::LOOK) + XMVectorSet(0.f, 0.01f, 0.f, 0.f));
	Desc.fMaximumLifeTime = Desc.fAnimDuration = m_pModel->Get_AnimEstimatedDuration();
	Desc.fPlaySpeed = m_pInfoInstance->Get_Stat(ENUM_CLASS(CPlayerInfo::STAT::SPEED));
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_DanceofFury>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc))) {
		assert(false);
	}
}
void CShadowClone::Create_EffectGlowingBrand()
{
	CEffectGroup::EFFECTGROUP_DESC Desc = {};
	Desc.vScale = { 1.f, 1.f, 1.f };
	XMStoreFloat3(&Desc.vEulerRadian, m_pTransformCom->Get_RollPitchYawVector());
	XMStoreFloat3(&Desc.vTranslation, m_pTransformCom->Get_State(STATE::POSITION) + XMVectorSet(0.f, 0.01f, 0.f, 0.f));
	Desc.fMaximumLifeTime = Desc.fAnimDuration = m_pModel->Get_AnimEstimatedDuration();
	Desc.fPlaySpeed = m_pInfoInstance->Get_Stat(ENUM_CLASS(CPlayerInfo::STAT::SPEED));
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_GlowingBrand>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc))) {
		assert(false);
	}
}
void CShadowClone::Create_EffectSilentSmasher()
{
	CEffectGroup::EFFECTGROUP_DESC Desc = {};
	Desc.vScale = { 1.f, 1.f, 1.f };
	XMStoreFloat3(&Desc.vEulerRadian, m_pTransformCom->Get_RollPitchYawVector());
	XMStoreFloat3(&Desc.vTranslation, m_pTransformCom->Get_State(STATE::POSITION) + XMVectorSet(0.f, 0.01f, 0.f, 0.f));
	Desc.fMaximumLifeTime = Desc.fAnimDuration = m_pModel->Get_AnimEstimatedDuration();
	Desc.fPlaySpeed = m_pInfoInstance->Get_Stat(ENUM_CLASS(CPlayerInfo::STAT::SPEED));
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_SilentSmasher>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc))) {
		assert(false);
	}
}
void CShadowClone::Create_EffectRageSpear()
{
	CEffectGroup::EFFECTGROUP_DESC Desc = {};
	Desc.vScale = { 1.f, 1.f, 1.f };
	XMStoreFloat3(&Desc.vEulerRadian, m_pTransformCom->Get_RollPitchYawVector());
	XMStoreFloat3(&Desc.vTranslation, m_pTransformCom->Get_State(STATE::POSITION) + XMVectorSet(0.f, 0.01f, 0.f, 0.f));
	Desc.fMaximumLifeTime = Desc.fAnimDuration = m_pModel->Get_AnimEstimatedDuration();
	Desc.fPlaySpeed = m_pInfoInstance->Get_Stat(ENUM_CLASS(CPlayerInfo::STAT::SPEED));
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_RageSpear>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc))) {
		assert(false);
	}
}
void CShadowClone::Create_DanceOfFuryHitBox()
{
	_float fPower = m_pInfoInstance->Get_Stat(ENUM_CLASS(CPlayerInfo::STAT::POWER)) * (0.25f + m_pGameInstance->Random_Float(0.f, 0.03f));
	{
		CHitBox::HITBOX_DESC HitBoxDesc = {};
		HitBoxDesc.pInfo.iColliderGroup = ENUM_CLASS(COLLIDABLEOBJECT::ALLY_HITBOX);
		HitBoxDesc.pInfo.pCaster = m_pOwner;
		HitBoxDesc.pInfo.fDamage = fPower;
		HitBoxDesc.pInfo.fDuration = 1.1f;
		HitBoxDesc.pInfo.fSpeed = 0.f;
		HitBoxDesc.pInfo.vDeltaScale = { 1.0f, 1.0f, 1.0f };
		HitBoxDesc.pInfo.u64DamageType = { CHitBox::DAMAGE_TYPE::NORMAL };
		XMStoreFloat3(&HitBoxDesc.pInfo.vDeltaDirection, XMVector3Normalize(XMVectorSetY(m_pTransformCom->Get_State(STATE::LOOK), 0.f)));
		XMStoreFloat4x4(&HitBoxDesc.pInfo.worldMatrix, m_pTransformCom->Get_XMWorldMatrix());
		CBounding_Sphere::BOUNDING_SPHERE_DESC* pBoundingDesc = new CBounding_Sphere::BOUNDING_SPHERE_DESC();
		pBoundingDesc->eType = COLLIDER::SPHERE;
		pBoundingDesc->fRadius = { 3.f };
		pBoundingDesc->vCenter = { 0.f, pBoundingDesc->fRadius * 0.7f, 4.f };
		HitBoxDesc.pBoundingDesc = pBoundingDesc;

		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CHitBox>(g_iStaticLevel, CURRENT_LEVEL, LAYER_HITBOX, &HitBoxDesc, m_pOwner, nullptr))) {
			assert(false);
		}
		Safe_Delete(pBoundingDesc);
		HitBoxDesc.pBoundingDesc = nullptr;
	}
}

void CShadowClone::Create_GlowingBrandHitBox()
{
	_float fPower = m_pInfoInstance->Get_Stat(ENUM_CLASS(CPlayerInfo::STAT::POWER)) * (1.25f + m_pGameInstance->Random_Float(0.f, 0.13f));

	{
		CHitBox::HITBOX_DESC HitBoxDesc = {};
		HitBoxDesc.pInfo.iColliderGroup = ENUM_CLASS(COLLIDABLEOBJECT::ALLY_HITBOX);
		HitBoxDesc.pInfo.pCaster = m_pOwner;
		HitBoxDesc.pInfo.fDamage = fPower;
		HitBoxDesc.pInfo.fDuration = 1.1f;
		HitBoxDesc.pInfo.fSpeed = 0.f;
		HitBoxDesc.pInfo.vDeltaScale = { 1.0f, 1.0f, 1.0f };

		HitBoxDesc.pInfo.u64DamageType = { CHitBox::DAMAGE_TYPE::HARD };
		XMStoreFloat3(&HitBoxDesc.pInfo.vDeltaDirection, XMVector3Normalize(XMVectorSetY(m_pTransformCom->Get_State(STATE::LOOK), 0.f)));
		XMStoreFloat4x4(&HitBoxDesc.pInfo.worldMatrix, m_pTransformCom->Get_XMWorldMatrix());
		CBounding_Sphere::BOUNDING_SPHERE_DESC* pBoundingDesc = new CBounding_Sphere::BOUNDING_SPHERE_DESC();
		pBoundingDesc->eType = COLLIDER::SPHERE;
		pBoundingDesc->fRadius = { 3.f };
		pBoundingDesc->vCenter = { 0.f, 0.f, 0.f };
		HitBoxDesc.pBoundingDesc = pBoundingDesc;

		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CHitBox>(g_iStaticLevel, CURRENT_LEVEL, LAYER_HITBOX, &HitBoxDesc, m_pOwner, nullptr))) {
			assert(false);
		}
		Safe_Delete(pBoundingDesc);
		HitBoxDesc.pBoundingDesc = nullptr;
	}
}

void CShadowClone::Create_SilentSmasherHitBox()
{
	_float fPower = m_pInfoInstance->Get_Stat(ENUM_CLASS(CPlayerInfo::STAT::POWER)) * (0.85f + m_pGameInstance->Random_Float(0.f, 0.05f));
	{
		CHitBox::HITBOX_DESC HitBoxDesc = {};
		HitBoxDesc.pInfo.iColliderGroup = ENUM_CLASS(COLLIDABLEOBJECT::ALLY_HITBOX);
		HitBoxDesc.pInfo.pCaster = m_pOwner;
		HitBoxDesc.pInfo.fDamage = fPower;
		HitBoxDesc.pInfo.fDuration = 1.1f;
		HitBoxDesc.pInfo.fSpeed = 0.f;
		HitBoxDesc.pInfo.vDeltaScale = { 1.0f, 1.0f, 1.0f };
		HitBoxDesc.pInfo.u64DamageType = { CHitBox::DAMAGE_TYPE::HARD };
		XMStoreFloat3(&HitBoxDesc.pInfo.vDeltaDirection, XMVector3Normalize(XMVectorSetY(m_pTransformCom->Get_State(STATE::LOOK), 0.f)));
		XMStoreFloat4x4(&HitBoxDesc.pInfo.worldMatrix, m_pTransformCom->Get_XMWorldMatrix());
		CBounding_Sphere::BOUNDING_SPHERE_DESC* pBoundingDesc = new CBounding_Sphere::BOUNDING_SPHERE_DESC();
		pBoundingDesc->eType = COLLIDER::SPHERE;
		pBoundingDesc->fRadius = { 3.5f };
		pBoundingDesc->vCenter = { 0.f, 0.f, 1.f };
		HitBoxDesc.pBoundingDesc = pBoundingDesc;

		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CHitBox>(g_iStaticLevel, CURRENT_LEVEL, LAYER_HITBOX, &HitBoxDesc, m_pOwner, nullptr))) {
			assert(false);
		}
		Safe_Delete(pBoundingDesc);
		HitBoxDesc.pBoundingDesc = nullptr;
	}
}

void CShadowClone::Get_Dammage(_float fDamage, _bool bCritical)
{
	fDamage += (fDamage * bCritical);
	_wstring wstrContents = to_wstring(fDamage);
	_wstring wstrFontKey = TEXT("HYHL");
	CFontObject_Damage::FONTOBJECTDAMAGE_DESC FontDesc = {};
	XMStoreFloat3(&FontDesc.vInitialPos, m_pTransformCom->Get_State(STATE::POSITION));
	FontDesc.vInitialPos.y += m_pTransformCom->Get_Scale().y + 1.5f;
	FontDesc.fSpeedPerSec = 0.075f;
	FontDesc.fMaxDuration = 0.75f;
	FontDesc.fRotationPerSec = 0.f;
	FontDesc.fRadius = 10.f;
	FontDesc.bCritical = bCritical;
	FontDesc.pContents = &wstrContents;
	FontDesc.pFontKey = &wstrFontKey;
	{ // DAMAGE vInitialDirection
		_vector vDir = -m_pTransformCom->Get_State(STATE::LOOK);
		_vector vUp = { 0.f, 1.f, 0.f, 0.f };
		_vector vTilted = XMVector3Normalize(XMVectorLerp(vDir, vUp, 0.78f));
		XMStoreFloat3(&FontDesc.vInitialDirection, vTilted);
	}
	if (true == bCritical) {
		FontDesc.vColor = CMyTools::ColorRGBA_HEXtoFLOAT4(0xef5050ff);
	}
	else {
		FontDesc.vColor = CMyTools::ColorRGBA_HEXtoFLOAT4(0xd0703cff);;
	}
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CFontObject_Damage>(g_iStaticLevel, CURRENT_LEVEL, LAYER_FONT, &FontDesc))) {
		assert(false);
	}
}

CShadowClone* CShadowClone::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CShadowClone* pInstance = new CShadowClone(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CShadowClone");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CShadowClone::Clone(void* pArg, CGameObject* pOwner)
{
	CShadowClone* pInstance = new CShadowClone(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CShadowClone");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CShadowClone::Free()
{
	for (auto& Pair : m_PartObjects) {
		Pair.second->Set_Dead();
	}

	__super::Free();

	SAFE_RELEASE(m_pColliderCom);
	SAFE_RELEASE(m_pNavigationCom);
	SAFE_RELEASE(m_pWeaponReaperPart);
	SAFE_RELEASE(m_pBodyReaperPart);
	SAFE_RELEASE(m_pFSMPart);
	SAFE_RELEASE(m_pInfoInstance);
}

HRESULT CShadowClone::Bind_ShaderResources()
{
	return S_OK;
}

void CShadowClone::Describe_Entity()
{
}