#include "pch.h"
#include "ShadowClone.h"
#include "Body_Reaper.h"
#include "Weapon_Reaper.h"
#include "FSM.h"
#include "InfoInstance.h"
#include "State_Player.h"
#include "FontObject_Damage.h"
#include "State_ShadowClone.h"
#include "State_ShadowClone_Idle.h"
#include "State_ShadowClone_Run.h"
#include "State_ShadowClone_Attack.h"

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
	m_iStateMask = CState_Player::PLAYER_STATE::IDLE;
	m_iCollisionID = ENUM_CLASS(COLLIDABLEOBJECT::PLAYER);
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
		if (FAILED(Add_Component<CNavigation>(g_iStaticLevel, reinterpret_cast<CNavigation**>(&m_pNavigationCom), &NavigationDesc))) {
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
		//CHitBox* pHitBox = static_cast<CHitBox*>(pOther);
		//_u64Flag damageType = pHitBox->Get_DamageType();

		//// 넉백 혹은 그랩 공격이라면
		//if (0 != (damageType & (CHitBox::DAMAGE_TYPE::KNOCKBACK))) {

		//}
		//else if (0 != (damageType & (CHitBox::DAMAGE_TYPE::GRAPPLE))) {

		//}
		//// 다친 상태가 아니라면
		//if (NOT(m_pFSMPart->IsEnable(CState_ShadowClone::ShadowClone_STATE::HURT))) {
		//	m_pFSMPart->ChangeState(CState_ShadowClone::ShadowClone_STATE::HURT);
		//}
		//_float fDamage = pHitBox->Get_Damage();
		//_bool bCritical = (0 != (damageType & (CHitBox::DAMAGE_TYPE::CRITICAL)));
		//Get_Dammage(fDamage, bCritical);
	}
	else if (iCollisionID == ENUM_CLASS(COLLIDABLEOBJECT::NEUTRAL_HITBOX)) {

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

HRESULT CShadowClone::Ready_Subparts()
{
	{
		CWeapon_Reaper::Weapon_Reaper_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.pSocketMatrix = m_pBodyReaperPart->Get_Component<CModel>()->Get_BoneMatrixPtr("b_wp_1");
		Desc.pStance = &m_eStance;

		if (FAILED(Add_PartObject<CWeapon_Reaper>("Weapon_Reaper_Dagger", g_iStaticLevel, &m_pWeaponReaperPart, &Desc))) {
			return E_FAIL;
		}
	}
	return S_OK;
}

void CShadowClone::Ready_States()
{
	CModel* m_pModel = m_pBodyReaperPart->Get_Component<CModel>();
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
		Desc.iAnimStartIndex = 27;
		Desc.pModel = m_pModel;
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		m_pStates.emplace(CState_ShadowClone::SHADOWCLONE_STATE::DANCEOFFURY, (CState*)CState_ShadowClone_Attack::Create(m_pDevice, m_pContext, &Desc));
	}
}

void CShadowClone::IdleBehavior()
{

}
void CShadowClone::RageSpearBehavior()
{
}

_bool CShadowClone::DanceOfFuryBehavior()
{
	return _bool();
}

void CShadowClone::Create_DanceOfFuryHitBox()
{
}

void CShadowClone::Create_RageSpearHitBox()
{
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