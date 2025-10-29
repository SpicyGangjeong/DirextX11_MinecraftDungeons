#include "pch.h"
#include "Valtan.h"
#include "Body_Valtan.h"
#include "Weapon_Valtan.h"
#include "State_Valtan_Idle.h"
#include "State_Valtan_Run.h"
#include "State_Valtan_Tackle.h"
#include "State_Valtan_Stackable.h"
#include "Body_CapturePart.h"
#include "State_Valtan_Intro.h"
#include "Attack_TrailObject.h"
#include "FSMPart.h"
#include "HitBox.h"
#include "Marker.h"
#include "Layer.h"
#include "Player.h"
#include "CamPosition_Valtan.h"
#include "CamPosition_Cinematic.h"
#include "Camera_Gaze.h"
#include "InfoInstance.h"
#include "ValtanHPPannel.h"
#include "GamePlayCanvas.h"
#include "EffectGroup_Valtan_Spin.h"
#include "EffectGroup_Valtan_StrikeField.h"
#include "EffectGroup_Valtan_HammerFall.h"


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
	_vector vCorrectedDir = vCurrentDir;

	if (SUCCEEDED(m_pNavigationCom->isMove(vCurrentPos, vCurrentDir, vCorrectedDir))) {
		m_pTransformCom->Set_State(STATE::POSITION, XMVectorSetW(vCorrectedDir + vCurrentPos, 1.f));
	}
	//else {
	//	if (m_pFSMPart->IsEnable(CState_Valtan::VALTAN_STATE::TACKLE)) {
	//		m_pFSMPart->ChangeState(CState_Valtan::VALTAN_STATE::IDLE);
	//	}
	//}

	m_pNavigationCom->Compute_Height(m_pTransformCom, fTimeDelta);
	m_pColliderCom->Update(m_pTransformCom->Get_XMWorldMatrix());
}

void CValtan::Late_Update(_float fTimeDelta)
{
	m_pWeaponCapturePart->Set_Renderable();
	m_pBodyCapturePart->Set_Renderable();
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
	Desc.fSpeedPerSec = 5.f;
	m_fObstacleRadius = { 3.f };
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
	m_pTransformCom->Set_WorldMatrix( // apply
		XMMatrixScalingFromVector(XMLoadFloat3(&pDesc->vScale)) *
		XMMatrixRotationRollPitchYawFromVector(XMLoadFloat3(&pDesc->vRotationRPYVector)) *
		XMMatrixTranslationFromVector(XMLoadFloat3(&pDesc->vTranslation)));

	{ // BossHPBar
		CGamePlayCanvas* pCanvas = m_pGameInstance->Get_Layer(CURRENT_LEVEL, LAYER_UI)->Get_Object<CGamePlayCanvas>();

		_vector vParentUIPos = pCanvas->Get_UIPos();
		CValtanHPPannel::VALTANHPBOARD_DESC UIDesc = {};
		UIDesc.fSizeX = 815.f;
		UIDesc.fSizeY = 36.f;
		UIDesc.fX = 0.f;
		UIDesc.fY = 0.f - (XMVectorGetY(vParentUIPos) * 0.6f);
		UIDesc.strBossName = "Valtan";
		UIDesc.pHpCurrent = &m_iHp;
		UIDesc.pHpMax = &m_iMaxHp;
		UIDesc.fSpeedPerSec = 5.f;
		UIDesc.fRotationPerSec = XMConvertToRadians(60.f);
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CValtanHPPannel>(g_iStaticLevel, NEXT_LEVEL, LAYER_UI, &UIDesc, pCanvas, (CGameObject**)&m_pHPPannel))) {
			return E_FAIL;
		}
	}
	return S_OK;
}


void CValtan::OnCollision(CGameObject* pOther)
{

	if (pOther->GetCollisionID() == ENUM_CLASS(COLLIDABLEOBJECT::ALLY_HITBOX)) {
		CHitBox* pHitBox = static_cast<CHitBox*>(pOther);
		_u64Flag damageType = pHitBox->Get_DamageType();
		_bool bCritical = (0 != (damageType & (CHitBox::DAMAGE_TYPE::CRITICAL)));
		Get_Dammage(pHitBox->Get_Damage(), bCritical);
	}
}

void CValtan::OnHit(CGameObject* pOther, CGameObject* pCaller)
{
}

HRESULT CValtan::Ready_Components(void* pArg)
{
	{
		/* Com_Navigation */
		CNavigation::NAVIGATION_DESC* pNavigationDesc = static_cast<CNavigation::NAVIGATION_DESC*>(pArg);
		if (FAILED(Add_Component<CNavigation>("Main_CNavigation", g_iStaticLevel, reinterpret_cast<CNavigation**>(&m_pNavigationCom), pNavigationDesc))) {
			return E_FAIL;
		}
	}
	{
		CBounding_Sphere::BOUNDING_SPHERE_DESC SphereDesc = {};
		SphereDesc.eType = COLLIDER::SPHERE;
		SphereDesc.fRadius = 3.4f;
		SphereDesc.vCenter = { 0.f, SphereDesc.fRadius * 0.5f, 0.f };

		/* Com_OBB */
		if (FAILED(Add_Component<CCollider>("Main_CCollider", g_iStaticLevel, reinterpret_cast<CCollider**>(&m_pColliderCom), &SphereDesc))) {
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
		CFSMPart::FSM_DESC fsm_Desc = {};
		fsm_Desc.pParentTransform = m_pTransformCom;
		fsm_Desc.pStates = &m_pStates;
		fsm_Desc.stateMask = &m_iStateMask;
		if (FAILED(Add_PartObject<CFSMPart>("FSM", g_iStaticLevel, &m_pFSMPart, &fsm_Desc))) {
			return E_FAIL;
		}
	}
	/* States */
	{
		Ready_States();
		m_pFSMPart->ChangeState(m_iStateMask);
	}
	if (FAILED(Ready_SubParts())) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CValtan::Ready_SubParts()
{
	{
		CBody_CapturePart::Body_CapturePart_DESC Desc = {};
		MODEL_DESC* pModelDesc = m_pGameInstance->Find_Model_Desc(TEXT("Desc_Valtan_Weapon"));
		Desc.pMeshes = pModelDesc->pMeshes;
		Desc.iNumBones = static_cast<_uint>(pModelDesc->pBones->size());
		Desc.eType = MODEL::ANIM;
		Desc.pParentTransform = m_pTransformCom;
		Desc.fCaptureLifeTime = 3.f;
		Desc.iMaximumCapture = 15;
		if (FAILED(Add_PartObject<CBody_CapturePart>("Body_Capture_Valtan_Weapon", g_iStaticLevel, &m_pWeaponCapturePart, &Desc))) {
			return E_FAIL;
		}
	}
	{
		CBody_CapturePart::Body_CapturePart_DESC Desc = {};
		MODEL_DESC* pModelDesc = m_pGameInstance->Find_Model_Desc(TEXT("Desc_Valtan"));
		Desc.pMeshes = pModelDesc->pMeshes;
		Desc.iNumBones = static_cast<_uint>(pModelDesc->pBones->size());
		Desc.eType = MODEL::ANIM;
		Desc.pParentTransform = m_pTransformCom;
		Desc.fCaptureLifeTime = 1.f;
		Desc.iMaximumCapture = 15;
		if (FAILED(Add_PartObject<CBody_CapturePart>("Body_Capture_Valtan_Body", g_iStaticLevel, &m_pBodyCapturePart, &Desc))) {
			return E_FAIL;
		}
	}
	{
		CWeapon_Valtan::Weapon_Valtan_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.pSocketMatrix = m_pBodyPart->Find_Component<CModel>("Main_CModel")->Get_BoneMatrixPtr("b_wp_r_01");

		if (FAILED(Add_PartObject<CWeapon_Valtan>("Weapon_Valtan", g_iStaticLevel, &m_pWeaponPart, &Desc))) {
			return E_FAIL;
		}
	}
	{
		CCamPosition_Valtan::CAMERAPOSITION_VALTAN_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.pSocketMatrix = m_pBodyPart->Find_Component<CModel>("Main_CModel")->Get_BoneMatrixPtr("b_cameratarget");
		if (FAILED(Add_PartObject<CCamPosition_Valtan>("Cam_TopDown_Look", g_iStaticLevel, &m_pCamPosition_TopDown_LookPart, &Desc))) {
			return E_FAIL;
		}
	}
	{
		CPartObject::PARTOBJECT_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		if (FAILED(Add_PartObject<CCamPosition_Cinematic>("Cam_Cinematic_Follow", g_iStaticLevel, &m_pCamPosition_Cinematic_FollowPart, &Desc))) {
			return E_FAIL;
		}
		static_cast<CState_Valtan_Intro*>(m_pStates.at(static_cast<size_t>(CState_Valtan_Intro::VALTAN_STATE::INTRO)))->Ready_CameraAnim(m_pCamPosition_Cinematic_FollowPart);
	}
	{
		CCamera_Gaze::CAMERA_GAZE_DESC Desc{};
		Desc.fFovy = XMConvertToRadians(60.0f);
		Desc.fNear = 0.1f;
		Desc.fFar = 100.f;
		Desc.fSpeedPerSec = 5.f;
		Desc.fRotationPerSec = XMConvertToRadians(90.f);
		Desc.bFollowLerp = false;
		Desc.bLookLerp = false;
		Desc.bTransitionLerp = false;
		Desc.pFollowTarget = m_pCamPosition_Cinematic_FollowPart;
		Desc.pLookTarget = m_pCamPosition_TopDown_LookPart;
		Desc.iPriority = 89;

		CCamera_Gaze* pCamera = { nullptr };
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CCamera_Gaze>(g_iStaticLevel, NEXT_LEVEL, LAYER_CAMERA, &Desc, nullptr, (CGameObject**)&pCamera))) {
			return E_FAIL;
		}
		m_pGameInstance->Add_Camera(NEXT_LEVEL, pCamera, TEXT("CAM_CINEMATIC_VALTAN_INTRO"));

	}
	return S_OK;
}

void CValtan::GazeTarget()
{
	_vector vDir = XMVectorSetY(XMLoadFloat4(&m_vTargetPos), XMVectorGetY(m_pTransformCom->Get_State(STATE::POSITION)));
	m_pTransformCom->LookAt(XMVectorSetW(vDir, 1.f));
}

void CValtan::Ready_States()
{
	m_pModel = m_pBodyPart->Find_Component<CModel>("Main_CModel");
	{
		CState_Valtan_Idle::State_Valtan_Idle_DESC Desc = {};
		Desc.pModel = m_pModel;
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.pTargetPos = &m_vTargetPos;
		Desc.pTargetDistance = &m_fTargetDistance;
		Desc.iOwnerHp = &m_iHp;
		Desc.fLerpDuration = { 0.06f };
		Desc.eStateType = CState_Valtan::VALTAN_STATE::IDLE;
		Desc.iCurrentAnimIndex = { 3 };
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
		Desc.eStateType = CState_Valtan::VALTAN_STATE::RUN;
		Desc.iCurrentAnimIndex = { 4 };
		Desc.bLoopAnim = { true };
		Desc.fMinimumApproacingDistance = { 150.f };
		m_pStates.emplace(CState_Valtan::VALTAN_STATE::RUN, (CState*)CState_Valtan_Run::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Valtan_Stackable::STATE_VALTAN_STACKABLE_DESC Desc = {};
		Desc.pModel = m_pModel;
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.pTargetPos = &m_vTargetPos;
		Desc.pTargetDistance = &m_fTargetDistance;
		Desc.iOwnerHp = &m_iHp;
		Desc.fLerpDuration = { 0.06f };
		Desc.eStateType = CState_Valtan::VALTAN_STATE::TACKLE;
		Desc.iCurrentAnimIndex = { 43 };
		Desc.bLoopAnim = { true };
		Desc.iMaxStack = 4;
		Desc.funcAttackBehavior = [this](_uint& iCurrentStack, _uint& iAnimIndex, _float fDeltaTime)->_bool { return TackleBehavior(iCurrentStack, iAnimIndex, fDeltaTime); };
		m_pStates.emplace(CState_Valtan::VALTAN_STATE::TACKLE, (CState*)CState_Valtan_Stackable::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Valtan_Stackable::STATE_VALTAN_STACKABLE_DESC Desc = {};
		Desc.pModel = m_pModel;
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.pTargetPos = &m_vTargetPos;
		Desc.pTargetDistance = &m_fTargetDistance;
		Desc.iOwnerHp = &m_iHp;
		Desc.fLerpDuration = { 0.06f };
		Desc.eStateType = CState_Valtan::VALTAN_STATE::FINALSTART;
		Desc.iCurrentAnimIndex = { 8 };
		Desc.bLoopAnim = { true };
		Desc.funcAttackBehavior = [this](_uint& iCurrentStack, _uint& iAnimIndex, _float fDeltaTime)->_bool { return FinalStartBehavior(iCurrentStack, iAnimIndex); };
		Desc.iMaxStack = 4;
		m_pStates.emplace(CState_Valtan::VALTAN_STATE::FINALSTART, (CState*)CState_Valtan_Stackable::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Valtan_Stackable::STATE_VALTAN_STACKABLE_DESC Desc = {};
		Desc.pModel = m_pModel;
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.pTargetPos = &m_vTargetPos;
		Desc.pTargetDistance = &m_fTargetDistance;
		Desc.iOwnerHp = &m_iHp;
		Desc.fLerpDuration = { 0.06f };
		Desc.eStateType = CState_Valtan::VALTAN_STATE::SPIN;
		Desc.iCurrentAnimIndex = { 40 };
		Desc.bLoopAnim = { true };
		Desc.funcAttackBehavior = [this](_uint& iCurrentStack, _uint& iAnimIndex, _float fDeltaTime)->_bool { return SpinBehavior(iCurrentStack, iAnimIndex, fDeltaTime); };
		Desc.iMaxStack = 4;
		m_pStates.emplace(CState_Valtan::VALTAN_STATE::SPIN, (CState*)CState_Valtan_Stackable::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Valtan_Stackable::STATE_VALTAN_STACKABLE_DESC Desc = {};
		Desc.pModel = m_pModel;
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.pTargetPos = &m_vTargetPos;
		Desc.pTargetDistance = &m_fTargetDistance;
		Desc.iOwnerHp = &m_iHp;
		Desc.fLerpDuration = { 0.06f };
		Desc.eStateType = CState_Valtan::VALTAN_STATE::GAZEATTACK;
		Desc.iCurrentAnimIndex = { 13 };
		Desc.bLoopAnim = { true };
		Desc.funcAttackBehavior = [this](_uint& iCurrentStack, _uint& iAnimIndex, _float fDeltaTime)->_bool { return GazeAttackBehavior(iCurrentStack, iAnimIndex); };
		Desc.iMaxStack = 3;
		m_pStates.emplace(CState_Valtan::VALTAN_STATE::GAZEATTACK, (CState*)CState_Valtan_Stackable::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Valtan_Stackable::STATE_VALTAN_STACKABLE_DESC Desc = {};
		Desc.pModel = m_pModel;
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.pTargetPos = &m_vTargetPos;
		Desc.pTargetDistance = &m_fTargetDistance;
		Desc.iOwnerHp = &m_iHp;
		Desc.fLerpDuration = { 0.06f };
		Desc.eStateType = CState_Valtan::VALTAN_STATE::ATTSPIN;
		Desc.iCurrentAnimIndex = { 6 };
		Desc.bLoopAnim = { false };
		Desc.funcAttackBehavior = [this](_uint& iCurrentStack, _uint& iAnimIndex, _float fDeltaTime)->_bool { return AttackSpinBehavior(iCurrentStack, iAnimIndex, fDeltaTime); };
		Desc.iMaxStack = 0;
		m_pStates.emplace(CState_Valtan::VALTAN_STATE::ATTSPIN, (CState*)CState_Valtan_Stackable::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Valtan_Intro::State_Valtan_Intro_DESC Desc = {};
		Desc.pModel = m_pModel;
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.pTargetPos = &m_vTargetPos;
		Desc.pTargetDistance = &m_fTargetDistance;
		Desc.iOwnerHp = &m_iHp;
		Desc.fLerpDuration = { 0.06f };
		Desc.eStateType = CState_Valtan::VALTAN_STATE::INTRO;
		Desc.iCurrentAnimIndex = { 5 };
		Desc.bLoopAnim = { true };
		m_pStates.emplace(CState_Valtan::VALTAN_STATE::INTRO, (CState*)CState_Valtan_Intro::Create(m_pDevice, m_pContext, &Desc));
	}
}

void CValtan::IdleBehavior()
{
	GUI::Begin("Valtan Behavior");
	if (GUI::Button("RUN"))
	{
		m_pFSMPart->ChangeState(CState_Valtan::VALTAN_STATE::RUN);
	}
	if (GUI::Button("TACKLE"))
	{
		m_pFSMPart->ChangeState(CState_Valtan::VALTAN_STATE::TACKLE);
	}
	if (GUI::Button("SPIN"))
	{
		m_pFSMPart->ChangeState(CState_Valtan::VALTAN_STATE::SPIN);
	}
	if (GUI::Button("ATTSPIN"))
	{
		m_pFSMPart->ChangeState(CState_Valtan::VALTAN_STATE::ATTSPIN);
	}
	if (GUI::Button("GAZEATTACK"))
	{
		m_pFSMPart->ChangeState(CState_Valtan::VALTAN_STATE::GAZEATTACK);
	}
	if (GUI::Button("FINALSTART"))
	{
		m_pFSMPart->ChangeState(CState_Valtan::VALTAN_STATE::FINALSTART);
	}
	GUI::End();

	//GUI::Text("ValtanTargetDistance %f", m_fTargetDistance);
	//_uint iRandomBehavior = m_pGameInstance->Random_Int(0, 5);
	//if (300.f <= m_fTargetDistance) {
	//	if (1 < iRandomBehavior) {
	//		m_pFSMPart->ChangeState(CState_Valtan::VALTAN_STATE::RUN);
	//	}
	//	else {
	//		++m_vBodyCaptureInterval.x;
	//		if (m_vBodyCaptureInterval.x >= m_vBodyCaptureInterval.y) {
	//			m_vBodyCaptureInterval.x = 0.f; 
	//			Create_EffectHammerFall();
	//		}
	//		m_pFSMPart->ChangeState(CState_Valtan::VALTAN_STATE::TACKLE);
	//	}
	//}
	//else {
	//	++m_vBodyCaptureInterval.x;
	//	if (m_vBodyCaptureInterval.x >= m_vBodyCaptureInterval.y) {
	//		m_vBodyCaptureInterval.x = 0.f;
	//		Create_EffectHammerFall();
	//	}
	//	switch (iRandomBehavior)
	//	{
	//	case 0:
	//		m_pFSMPart->ChangeState(CState_Valtan::VALTAN_STATE::TACKLE);
	//		break;
	//	//case 1:
	//	//	//m_pFSMPart->ChangeState(CState_Valtan::FINALSTART);
	//	//	break;
	//	//case 2:
	//	//	m_pFSMPart->ChangeState(CState_Valtan::SPIN);
	//	//	break;
	//	//case 3:
	//	//	m_pFSMPart->ChangeState(CState_Valtan::VALTAN_STATE::ATTSPIN);
	//	//	break;
	//	//case 4:
	//	//	m_pFSMPart->ChangeState(CState_Valtan::GAZEATTACK);
	//	//	break;
	//	default:
	//		break;
	//	}
	//}
}
_bool CValtan::TackleBehavior(_uint& iCurrentStack, _uint& iAnimIndex, _float fDeltaTime)
{
	_int iPosition = m_pModel->Get_AnimProgressPostion("b_root");
	switch (iAnimIndex)
	{
	case 43:
	{
		if (true == m_pModel->IsFinishedAnim()) {
			iAnimIndex++;
			m_vBodyCaptureInterval.x = m_vBodyCaptureInterval.y;
			return true;
		}
		if (58 >= iPosition) {
			GazeTarget();
		}
	} break;
	case 44:
	{
		m_vBodyCaptureInterval.x += fDeltaTime;
		if (m_vBodyCaptureInterval.x >= m_vBodyCaptureInterval.y) {
			m_vBodyCaptureInterval.x = 0.f;
			Create_TackleHitBox();
			m_pBodyCapturePart->Capture_Model(m_pBodyPart->Find_Component<CModel>("Main_CModel"), m_pBodyPart->Get_CombinedWorldMatrix());
		}
		if (true == m_pModel->IsFinishedAnim()) {
			iCurrentStack--;
			if (iCurrentStack == 0) {
				iAnimIndex++;
				return true;
			}
			_vector vCurrentDir = m_pTransformCom->Get_State(STATE::LOOK);
			_vector vTargetDir = XMLoadFloat4(&m_vTargetPos) - m_pTransformCom->Get_State(STATE::POSITION);
			_float fDot = XMVectorGetX(XMVector3Dot(vCurrentDir, vTargetDir));
			if (fDot < 0.3f) {
				iCurrentStack = 0;
				iAnimIndex++;
				return true;
			}
			m_pTransformCom->RewindMomentum();
			m_pModel->Play_Animation(fDeltaTime);
			m_pTransformCom->RewindMomentum();

		}
	} break;
	case 45:
	{
		if (true == m_pModel->IsFinishedAnim()) {
			m_pFSMPart->ChangeState(CState_Valtan::VALTAN_STATE::IDLE);
		}
	} break;
	default:
		break;
	}
	return false;
}

_bool CValtan::GazeAttackBehavior(_uint& iCurrentStack, _uint& iAnimIndex)
{
	_int iPosition = m_pModel->Get_AnimProgressPostion("b_chainde_l_01");
	switch (iAnimIndex)
	{
	case 13:
	{
		if (40 >= iPosition) {
			GazeTarget();
			m_pWeaponCapturePart->Capture_Model(m_pWeaponPart->Find_Component<CModel>("Main_CModel"), m_pWeaponPart->Get_CombinedWorldMatrix());
		}
		switch (iPosition)
		{
		case 50: case 51: case 52:
			if (m_bSkillConductor) {
				m_bSkillConductor = false;
				Create_SpreadHitBox(m_pTransformCom->Get_State(STATE::LOOK), 1.f);
			}
			break;
		default:
			m_bSkillConductor = true;
			break;
		}
		if (true == m_pModel->IsFinishedAnim()) {
			iAnimIndex++;
			return true;
		}
	}
		break;
	case 14:
	{
		if (20 >= iPosition) {
			GazeTarget();
		}
		switch (iPosition)
		{
		case 30: case 31: case 32:
			if (m_bSkillConductor) {
				m_bSkillConductor = false;
				Create_SpreadHitBox(m_pTransformCom->Get_State(STATE::LOOK), 1.f);
				iCurrentStack--;
			}
			break;
		default:
			m_bSkillConductor = true;
			break;
		}
		if (true == m_pModel->IsFinishedAnim() && iCurrentStack == 0) {
			iAnimIndex++;
			return true;
		}
	}
		break;
	case 15:
	{
		switch (iPosition)
		{
		case 37: case 38: case 39:
			if (m_bSkillConductor) {
				m_bSkillConductor = false;
				Create_SpreadHitBox(m_pTransformCom->Get_State(STATE::LOOK), 1.6f);
				iCurrentStack--;
			}
			break;
		default:
			m_bSkillConductor = true;
			break;
		}
		if (true == m_pModel->IsFinishedAnim()) {
			m_pFSMPart->ChangeState(CState_Valtan::VALTAN_STATE::IDLE);
		}
	}
		break;
	default:
		break;
	}
	return false;
}

void CValtan::Create_TackleHitBox()
{
	{
		CHitBox::HITBOX_DESC HitBoxDesc = {};
		HitBoxDesc.pInfo.iColliderGroup = ENUM_CLASS(COLLIDABLEOBJECT::HOSTILE_HITBOX);
		HitBoxDesc.pInfo.pCaster = this;
		HitBoxDesc.pInfo.fDamage = 10.f;
		HitBoxDesc.pInfo.fDuration = 1.f;
		HitBoxDesc.pInfo.fSpeed = 0.f;
		HitBoxDesc.pInfo.vDeltaScale = { 1.0f, 1.0f, 1.0f };
		HitBoxDesc.pInfo.u64DamageType = { CHitBox::DAMAGE_TYPE::HARD | CHitBox::DAMAGE_TYPE::KNOCKBACK };
		XMStoreFloat3(&HitBoxDesc.pInfo.vDeltaDirection, XMVector3Normalize(XMVectorSetY(m_pTransformCom->Get_State(STATE::LOOK), 0.f)));
		XMStoreFloat4x4(&HitBoxDesc.pInfo.worldMatrix, m_pTransformCom->Get_XMWorldMatrix());
		CBounding_OBB::BOUNDING_OBB_DESC* pBoundingDesc = new CBounding_OBB::BOUNDING_OBB_DESC();
		pBoundingDesc->eType = COLLIDER::OBB;
		pBoundingDesc->vAngles = { 0.f, 0.f, 0.f };
		pBoundingDesc->vSize = { 4.f, 6.f, 1.5f };
		pBoundingDesc->vCenter = { 0.f, pBoundingDesc->vSize.y * 0.5f, 3.f };
		HitBoxDesc.pBoundingDesc = pBoundingDesc;

		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CHitBox>(g_iStaticLevel, CURRENT_LEVEL, LAYER_HITBOX, &HitBoxDesc, this, nullptr))) {
			assert(false);
		}
		Safe_Delete(pBoundingDesc);
		HitBoxDesc.pBoundingDesc = nullptr;
	}

}

_bool CValtan::SpinBehavior(_uint& iCurrentStack, _uint& iAnimIndex, _float fDeltaTime)
{
	if (iAnimIndex == 41) {
		Push_TrailMatrix();
		/*_int iPosition = m_pModel->Get_AnimProgressPostion("bip001-head");
		switch (iPosition)
		{
		case 5: case 6:
		case 11: case 12:
			if (true == m_bSkillConductor) {
				Create_EffectSpin();
				m_bSkillConductor = false;
				Create_SpinHitBox();
			}
			break;
		default:
			m_pWeaponCapturePart->Capture_Model(m_pWeaponPart->Find_Component<CModel>("Main_CModel"), m_pWeaponPart->Get_CombinedWorldMatrix());
			m_bSkillConductor = true;
			break;
		}
		ApproachToPlayer(fDeltaTime);*/
	}
	if (m_pModel->IsFinishedAnim()) {
		switch (iAnimIndex)
		{
		case 40:
			iAnimIndex++;
			return true;
			break;
		case 41:
			if (iCurrentStack == 0) {
				iAnimIndex++;
				return true;
			}
			else {
				iCurrentStack--;
			}
			break;
		case 42:
			m_pFSMPart->ChangeState(CState_Valtan::VALTAN_STATE::IDLE);
			break;
		default:
			break;
		}
	}
	return false;
}

_bool CValtan::AttackSpinBehavior(_uint& iCurrentStack, _uint& iAnimIndex, _float fDeltaTime)
{
	_int iPosition = m_pModel->Get_AnimProgressPostion("b_root");
	switch (iPosition)
	{
	// HitBox 생성 위치
	case 54:
	case 70:
	case 93:
	case 146:
		if (true == m_bSkillConductor) {
			m_bSkillConductor = false;
			Create_AttSpinHitBox();
		}
	// [49 to 56] // 전방 휘두르기 54에서 히트박스
	case 49: case 50: case 51: case 52: case 53: case 55: case 56:
	// [66 to 73] // 옆으로 휘두르기 70에서 히트박스
	case 66: case 67: case 68: case 69: case 71: case 72: case 73:
	// [89 to 96] // 크게 내려찍기 93에서 히트박스
	case 89: case 90: case 91: case 92: case 94: case 95: case 96:
	/* [132	to 161] */ // 크게 전방 휘두르기, 146에서 히트박스
	case 132: case 133: case 134: case 135: case 136: case 137: case 138: case 139: case 140: case 141: case 142: case 143: case 144: case 145:
		m_pWeaponCapturePart->Capture_Model(m_pWeaponPart->Find_Component<CModel>("Main_CModel"), m_pWeaponPart->Get_CombinedWorldMatrix());
	case 147: case 148: case 149:	case 150: case 151: case 152: case 153: case 154: case 155: case 156: case 157: case 158: case 159: case 160: case 161:
		Push_TrailMatrix();
		break;
	default:
		m_bSkillConductor = true;
		break;
	}
	if (true == m_pModel->IsFinishedAnim()) {
		m_pFSMPart->ChangeState(CState_Valtan::IDLE);
	}
	return false;
}

void CValtan::Create_SpinHitBox()
{
	{
		CHitBox::HITBOX_DESC HitBoxDesc = {};
		HitBoxDesc.pInfo.iColliderGroup = ENUM_CLASS(COLLIDABLEOBJECT::HOSTILE_HITBOX);
		HitBoxDesc.pInfo.pCaster = this;
		HitBoxDesc.pInfo.fDamage = 10.f;
		HitBoxDesc.pInfo.fDuration = 1.f;
		HitBoxDesc.pInfo.fSpeed = 0.f;
		HitBoxDesc.pInfo.vDeltaScale = { 1.0f, 1.0f, 1.0f };
		HitBoxDesc.pInfo.u64DamageType = { CHitBox::DAMAGE_TYPE::HARD | CHitBox::DAMAGE_TYPE::KNOCKBACK };
		XMStoreFloat3(&HitBoxDesc.pInfo.vDeltaDirection, XMVector3Normalize(XMVectorSetY(m_pTransformCom->Get_State(STATE::LOOK), 0.f)));
		XMStoreFloat4x4(&HitBoxDesc.pInfo.worldMatrix, m_pTransformCom->Get_XMWorldMatrix());
		CBounding_Sphere::BOUNDING_SPHERE_DESC* pBoundingDesc = new CBounding_Sphere::BOUNDING_SPHERE_DESC();
		pBoundingDesc->eType = COLLIDER::SPHERE;
		pBoundingDesc->fRadius = 5.5f;
		pBoundingDesc->vCenter = { 0.f, pBoundingDesc->fRadius * 0.5f, 0.f };
		HitBoxDesc.pBoundingDesc = pBoundingDesc;

		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CHitBox>(g_iStaticLevel, CURRENT_LEVEL, LAYER_HITBOX, &HitBoxDesc, this, nullptr))) {
			assert(false);
		}
		Safe_Delete(pBoundingDesc);
		HitBoxDesc.pBoundingDesc = nullptr;
	}
}

void CValtan::Create_AttSpinHitBox()
{
	CHitBox::HITBOX_DESC HitBoxDesc = {};
	HitBoxDesc.pInfo.iColliderGroup = ENUM_CLASS(COLLIDABLEOBJECT::HOSTILE_HITBOX);
	HitBoxDesc.pInfo.pCaster = this;
	HitBoxDesc.pInfo.fDamage = 10.f;
	HitBoxDesc.pInfo.fDuration = 1.f;
	HitBoxDesc.pInfo.fSpeed = 0.f;
	HitBoxDesc.pInfo.vDeltaScale = { 1.0f, 1.0f, 1.0f };
	HitBoxDesc.pInfo.u64DamageType = { CHitBox::DAMAGE_TYPE::HARD | CHitBox::DAMAGE_TYPE::KNOCKBACK };
	XMStoreFloat3(&HitBoxDesc.pInfo.vDeltaDirection, XMVector3Normalize(XMVectorSetY(m_pTransformCom->Get_State(STATE::LOOK), 0.f)));
	XMStoreFloat4x4(&HitBoxDesc.pInfo.worldMatrix, m_pTransformCom->Get_XMWorldMatrix());
	CBounding_Sphere::BOUNDING_SPHERE_DESC* pBoundingDesc = new CBounding_Sphere::BOUNDING_SPHERE_DESC();
	pBoundingDesc->eType = COLLIDER::SPHERE;
	pBoundingDesc->fRadius = 5.5f;
	pBoundingDesc->vCenter = { 0.f, pBoundingDesc->fRadius * 0.5f, 3.f };
	HitBoxDesc.pBoundingDesc = pBoundingDesc;

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CHitBox>(g_iStaticLevel, CURRENT_LEVEL, LAYER_HITBOX, &HitBoxDesc, this, nullptr))) {
		assert(false);
	}
	Safe_Delete(pBoundingDesc);
	HitBoxDesc.pBoundingDesc = nullptr;
}

void CValtan::ApproachToPlayer(_float fDeltaTime)
{
	_float fSpeed = m_pTransformCom->Get_Speed() * fDeltaTime;
	_vector vPos = m_pTransformCom->Get_State(STATE::POSITION);
	_vector vDirection = XMLoadFloat4(&m_vTargetPos) - vPos;
	vDirection = fSpeed * XMVector3Normalize(vDirection);

	m_pTransformCom->AccumulateMomentum(vDirection);
}

_bool CValtan::FinalStartBehavior(_uint& iCurrentStack, _uint& iAnimIndex)
{
	GUI::Text("FINALSTART");
	if (m_pModel->IsFinishedAnim()) {
		switch (iAnimIndex)
		{
		case 8: // 사방치기
			iAnimIndex++;
			return true;
		case 9: // 두둥 시작
			iAnimIndex++;
			return true;
		case 10: // 두둥 두둥 두둥 두둥
			if (iCurrentStack == 0) {
				iAnimIndex++;
				return true;
			}
			else {
				iCurrentStack--;
			}
			break;
		case 11: // 쾅
			iAnimIndex++;
			return true;
			break;
		case 12: // 끝
			m_pFSMPart->ChangeState(CState_Valtan::VALTAN_STATE::IDLE);
			break;
		default:
			break;
		}
	}
	else {
		_int iPosition = m_pModel->Get_AnimProgressPostion("b_root");
		switch (iAnimIndex)
		{
		case 8: // 사방치기
		{
			switch (iPosition)
			{
			case 36: case 37: // 전방
				m_pWeaponCapturePart->Capture_Model(m_pWeaponPart->Find_Component<CModel>("Main_CModel"), m_pWeaponPart->Get_CombinedWorldMatrix());
				if (true == m_bSkillConductor) {
					m_bSkillConductor = false;
					Create_SpreadHitBox(m_pTransformCom->Get_State(STATE::LOOK), 3.f);
				}
				break;
			case 68: case 69: // 후방
				m_pWeaponCapturePart->Capture_Model(m_pWeaponPart->Find_Component<CModel>("Main_CModel"), m_pWeaponPart->Get_CombinedWorldMatrix());
				if (true == m_bSkillConductor) {
					m_bSkillConductor = false;
					Create_SpreadHitBox(-m_pTransformCom->Get_State(STATE::LOOK), 3.f);
				}
				break;
			case 97: case 98: // 좌방
				m_pWeaponCapturePart->Capture_Model(m_pWeaponPart->Find_Component<CModel>("Main_CModel"), m_pWeaponPart->Get_CombinedWorldMatrix());
				if (true == m_bSkillConductor) {
					m_bSkillConductor = false;
					Create_SpreadHitBox(-m_pTransformCom->Get_State(STATE::RIGHT), 3.f);
				}
				break;
			case 128: case 129: // 우방
				m_pWeaponCapturePart->Capture_Model(m_pWeaponPart->Find_Component<CModel>("Main_CModel"), m_pWeaponPart->Get_CombinedWorldMatrix());
				if (true == m_bSkillConductor) {
					m_bSkillConductor = false;
					Create_SpreadHitBox(m_pTransformCom->Get_State(STATE::RIGHT), 3.f);
				}
				break;
			default:
				m_bSkillConductor = true;
				break;
			}
		}
			break;
		case 10: //두둥 두둥 두둥 두둥
		{
			switch (iPosition)
			{
			case 7: case 8: case 9: //두
			case 14: case 15: case 16: // 둥
				if (true == m_bSkillConductor) {
					m_bSkillConductor = false;
					Create_FinalStartHitBox();
				}
				break;
			default:
				m_bSkillConductor = true;
				break;
			}
		}
			break;
		case 11: // 쾅
		{
			switch (iPosition)
			{
			case 31: case 32: case 33: // 콰앙
				if (true == m_bSkillConductor) {
					m_bSkillConductor = false;
					Create_FinalStartHitBox();
				}
				break;
			default:
				m_bSkillConductor = true;
				break;
			}
		}
			break;
		case 12:
			break;
		default:
			break;
		}
	}
	return false;
}

void CValtan::Create_FinalStartHitBox()
{
	{ // 발탄 손바닥
		CHitBox::HITBOX_DESC HitBoxDesc = {};
		HitBoxDesc.pInfo.iColliderGroup = ENUM_CLASS(COLLIDABLEOBJECT::HOSTILE_HITBOX);
		HitBoxDesc.pInfo.pCaster = this;
		HitBoxDesc.pInfo.fDamage = 10.f;
		HitBoxDesc.pInfo.fDuration = 1.f;
		HitBoxDesc.pInfo.fSpeed = 0.f;
		HitBoxDesc.pInfo.vDeltaScale = { 1.0f, 1.0f, 1.0f };
		HitBoxDesc.pInfo.u64DamageType = { CHitBox::DAMAGE_TYPE::HARD | CHitBox::DAMAGE_TYPE::KNOCKBACK };
		XMStoreFloat3(&HitBoxDesc.pInfo.vDeltaDirection, XMVector3Normalize(XMVectorSetY(m_pTransformCom->Get_State(STATE::LOOK), 0.f)));
		XMStoreFloat4x4(&HitBoxDesc.pInfo.worldMatrix, m_pTransformCom->Get_XMWorldMatrix());
		CBounding_Sphere::BOUNDING_SPHERE_DESC* pBoundingDesc = new CBounding_Sphere::BOUNDING_SPHERE_DESC();
		pBoundingDesc->eType = COLLIDER::SPHERE;
		pBoundingDesc->fRadius = 3.2f;
		pBoundingDesc->vCenter = { 0.f, pBoundingDesc->fRadius * 0.5f, 3.f };
		HitBoxDesc.pBoundingDesc = pBoundingDesc;
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CHitBox>(g_iStaticLevel, CURRENT_LEVEL, LAYER_HITBOX, &HitBoxDesc, this, nullptr))) {
			assert(false);
		}
		Safe_Delete(pBoundingDesc);
		HitBoxDesc.pBoundingDesc = nullptr;
	}
	{ // 플레이어 발밑
		CHitBox::HITBOX_DESC HitBoxDesc = {};
		HitBoxDesc.pInfo.iColliderGroup = ENUM_CLASS(COLLIDABLEOBJECT::HOSTILE_HITBOX);
		HitBoxDesc.pInfo.pCaster = this;
		HitBoxDesc.pInfo.fDamage = 10.f;
		HitBoxDesc.pInfo.fDuration = 2.f;
		HitBoxDesc.pInfo.fSpeed = 0.5f;
		HitBoxDesc.pInfo.vDeltaScale = { 1.0f, 1.0f, 1.0f };
		HitBoxDesc.pInfo.u64DamageType = { CHitBox::DAMAGE_TYPE::HARD | CHitBox::DAMAGE_TYPE::KNOCKBACK };
		HitBoxDesc.pInfo.vDeltaDirection = { 0.f, 1.f, 0.f };
		XMStoreFloat4x4(&HitBoxDesc.pInfo.worldMatrix, XMMatrixIdentity());
		CBounding_Sphere::BOUNDING_SPHERE_DESC* pBoundingDesc = new CBounding_Sphere::BOUNDING_SPHERE_DESC();
		pBoundingDesc->eType = COLLIDER::SPHERE;
		pBoundingDesc->fRadius = 1.5f;
		pBoundingDesc->vCenter = { m_vTargetPos.x, m_vTargetPos.y - 10.f, m_vTargetPos.z }; // 발밑에서 생겨서 y스케일링하면 두둥이랑 같이 등장함
		HitBoxDesc.pBoundingDesc = pBoundingDesc;
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CHitBox>(g_iStaticLevel, CURRENT_LEVEL, LAYER_HITBOX, &HitBoxDesc, this, nullptr))) {
			assert(false);
		}
		Safe_Delete(pBoundingDesc);
		HitBoxDesc.pBoundingDesc = nullptr;
	}
}

void CValtan::Create_SpreadHitBox(_fvector vDir, _float fScale)
{
	{
		CHitBox::HITBOX_DESC HitBoxDesc = {};
		HitBoxDesc.pInfo.iColliderGroup = ENUM_CLASS(COLLIDABLEOBJECT::HOSTILE_HITBOX);
		HitBoxDesc.pInfo.pCaster = this;
		HitBoxDesc.pInfo.fDamage = 10.f;
		HitBoxDesc.pInfo.fDuration = 0.5f;
		HitBoxDesc.pInfo.fSpeed = 1.f;
		HitBoxDesc.pInfo.vDeltaScale = { 1.0f, 1.0f, 1.0f };
		HitBoxDesc.pInfo.u64DamageType = { CHitBox::DAMAGE_TYPE::HARD | CHitBox::DAMAGE_TYPE::KNOCKBACK };
		//HitBoxDesc.pInfo.vDeltaDirection = { 0.f, 0.f, 0.f };
		HitBoxDesc.pInfo.vDeltaDirection = { 0.f, -2.f, 0.f };
		XMStoreFloat4x4(&HitBoxDesc.pInfo.worldMatrix, XMMatrixIdentity());
		HitBoxDesc.pInfo.worldMatrix._42 += 10.f;
		CBounding_OBB::BOUNDING_OBB_DESC* pBoundingDesc = new CBounding_OBB::BOUNDING_OBB_DESC();
		pBoundingDesc->eType = COLLIDER::OBB;
		pBoundingDesc->vSize = { 10.f * fScale, 1.f, 10.f * fScale};
		{
			// HitBox 크기
			float fHalfDepth = pBoundingDesc->vSize.z * 0.67f; // 앞 방향 절반만큼 이동

			// Look 방향 (XZ 평면에서 정규화)
			_vector vDirNoY = XMVector3Normalize(XMVectorSetY(vDir, 0.f));
			
			// 중심 위치 = 캐릭터 위치 + (회전된 Look * 절반 길이)
			_vector vPos = m_pTransformCom->Get_State(STATE::POSITION)+ vDirNoY * fHalfDepth;
			XMStoreFloat3(&pBoundingDesc->vCenter, vPos);

			Create_EffectStrike(vPos, fScale);
		}
		{
			// 현재 Look 벡터 (보통 Transform에서 뽑음)
			_vector vLook = m_pTransformCom->Get_State(STATE::LOOK);

			// XZ 평면에 투영 + 정규화
			_float3 vLook3;
			XMStoreFloat3(&vLook3, XMVector3Normalize(XMVectorSetY(vLook, 0.f)));

			// atan2(x, z) = Yaw 각도 (라디안)
			float fYawRadian = atan2f(vLook3.x, vLook3.z);
			pBoundingDesc->vAngles = { 0.f, fYawRadian + XMConvertToRadians(45), 0.f};
		}
		HitBoxDesc.pBoundingDesc = pBoundingDesc;
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CHitBox>(g_iStaticLevel, CURRENT_LEVEL, LAYER_HITBOX, &HitBoxDesc, this, nullptr))) {
			assert(false);
		}
		Safe_Delete(pBoundingDesc);
		HitBoxDesc.pBoundingDesc = nullptr;
	}
}

void CValtan::Create_EffectSpin()
{
	CEffectGroup::EFFECTGROUP_DESC Desc = {};
	Desc.vScale = { 2.5f, 1.f, 2.5f };
	Desc.vEulerRadian = { 0.f, 0.f, 0.f };
	XMStoreFloat3(&Desc.vTranslation, m_pTransformCom->Get_State(STATE::POSITION) + XMVectorSet(0.f, 3.f, 0.f, 0.f));
	Desc.fMaximumLifeTime = Desc.fAnimDuration = m_pModel->Get_AnimEstimatedDuration();
	Desc.fPlaySpeed = 1.f;
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_Valtan_Spin>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, this))) {
		assert(false);
	}
}

void CValtan::Create_WeaponTrail()
{
	CAttack_TrailObject::TRAILDESC Desc{};
	XMStoreFloat3(&Desc.vPos, m_pTransformCom->Get_State(STATE::POSITION));
	Desc.iIndexMaskingTexture = 18;
	Desc.iIndexDiffuseTexture = 13;
	Desc.vTrailHigh = { 3.f, 0.f, 0.f, 1.f };
	Desc.vTrailLow = { -1.f, 0.f, 0.f, 1.f };
	m_pGameInstance->Add_GameObject_ToLayer<CAttack_TrailObject>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, nullptr, (CGameObject**)&m_pTrail_AttSpin);
	SAFE_ADDREF(m_pTrail_AttSpin);

}

void CValtan::Push_TrailMatrix()
{
	if (nullptr == m_pTrail_AttSpin) {
		Create_WeaponTrail();
	}
	else if (true == m_pTrail_AttSpin->isDead()) {
		SAFE_RELEASE(m_pTrail_AttSpin);
		Create_WeaponTrail();
	}

	m_pTrail_AttSpin->Push_NextMatrix(XMLoadFloat4x4(m_pWeaponPart->Get_CombinedWorldMatrix()));
}

void CValtan::Create_EffectStrike(_fvector vPos, _float fScale)
{
	CEffectGroup::EFFECTGROUP_DESC Desc = {};
	Desc.vScale = { fScale, fScale, fScale };
	Desc.vEulerRadian = { 0.f, 0.f, 0.f };
	XMStoreFloat3(&Desc.vTranslation, vPos);
	Desc.fMaximumLifeTime = Desc.fAnimDuration = m_pModel->Get_AnimEstimatedDuration();
	Desc.fPlaySpeed = 2.f;
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_Valtan_StrikeField>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, this))) {
		assert(false);
	}
}

void CValtan::Create_EffectHammerFall()
{
	CEffectGroup::EFFECTGROUP_DESC Desc = {};
	Desc.vScale = { 1.f, 1.f, 1.f };
	Desc.vEulerRadian = { 0.f, 0.f, 0.f };
	Desc.vTranslation = { m_vTargetPos.x, m_vTargetPos.y, m_vTargetPos.z };
	Desc.fMaximumLifeTime = Desc.fAnimDuration = m_pModel->Get_AnimEstimatedDuration();
	Desc.fPlaySpeed = 1.f;
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_Valtan_HammerFall>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, this))) {
		assert(false);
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

	if (nullptr != m_pHPPannel) {
		m_pHPPannel->m_bVisible = false;
	}

	SAFE_RELEASE(m_pTrail_AttSpin);
	SAFE_RELEASE(m_pBodyCapturePart);
	SAFE_RELEASE(m_pWeaponCapturePart);
	SAFE_RELEASE(m_pCamPosition_Cinematic_FollowPart);
	SAFE_RELEASE(m_pCamPosition_TopDown_LookPart);
	SAFE_RELEASE(m_pColliderCom);
	SAFE_RELEASE(m_pFSMPart);
	SAFE_RELEASE(m_pWeaponPart);
	SAFE_RELEASE(m_pBodyPart);
}

void CValtan::Describe_Entity()
{
}
