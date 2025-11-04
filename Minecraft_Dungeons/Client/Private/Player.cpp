#include "pch.h"
#include "Camera_Gaze.h"
#include "Player.h"
#include "Body_Reaper.h"
#include "Weapon_Steve.h"
#include "Body_Steve.h"
#include "Weapon_Reaper.h"
#include "FSMPart.h"
#include "InfoInstance.h"
#include "PlayerInfo.h"
#include "State_Player_Attack.h"
#include "State_Player_Idle.h"
#include "State_Player_Run.h"
#include "State_Player_Roll.h"
#include "State_Player_Hurt.h"
#include "State_Player_SetBlock.h"
#include "State_Player_Drink.h"
#include "Body_CapturePart.h"
#include "State_Player_Transition.h"
#include "State_Player_Distortion.h"
#include "State_Player_DanceofFury.h"
#include "State_Player_Nightmare.h"
#include "State_Player_RageSpear.h"
#include "State_Player_ShadowTrap.h"
#include "State_Player_GlowingBrand.h"
#include "State_Player_SilentSmasher.h"
#include "State_Player_Cadenza.h"
#include "State_Player_ShadowDot.h"
#include "HitBox.h"
#include "Skill_Nightmare_Second.h"
#include "FontObject_Damage.h"
#include "CamPosition_Player.h"
#include "CamPosition_Cinematic.h"
#include "CamPosition_Arm.h"
#include "EffectGroup_Flamed.h"
#include "EffectGroup_Healed.h"
#include "TNT.h"
#include "Light.h"
#include "BuffPart.h"

CPlayer::CPlayer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CContainerObject{ pDevice, pContext }
{
}

CPlayer::CPlayer(const CPlayer& Prototype)
	: CContainerObject{ Prototype },
	m_pInfoInstance(CInfoInstance::GetInstance())
{
	SAFE_ADDREF(m_pInfoInstance);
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
	m_iCollisionID = ENUM_CLASS(COLLIDABLEOBJECT::PLAYER);
	m_pStance = m_pInfoInstance->Get_StancePtr();
	m_pInfoInstance->Push_PlayerForce(this);

	if (FAILED(__super::Initialize(&Desc))){
		return E_FAIL;
	}

	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_PartObjects())){
		return E_FAIL;
	}
	if (FAILED(Ready_Subparts())) {
		return E_FAIL;
	}

	LIGHT_DESC LightDesc = {};
	LightDesc.eType = LIGHT::SPOT;
	LightDesc.fRange = 5.5f;
	XMStoreFloat4(&LightDesc.vPosition, m_pTransformCom->Get_State(STATE::POSITION) + XMVectorSet(0.f, 2.f, 0.f, 0.f));
	LightDesc.vDiffuse = CMyTools::ColorRGBA_HEXtoFLOAT4(0xffffff00);
	LightDesc.vAmbient = CMyTools::ColorRGBA_HEXtoFLOAT4(0xffffff00);
	LightDesc.vSpecular = _float4(0.f, 1.f, 0.f, 0.f);
	LightDesc.vDirection = { 0.f, -1.f, 0.f, 0.f };
	LightDesc.vSpotAngles = { 0.626f, 0.386f };

	if (FAILED(m_pGameInstance->On_Light(NEXT_LEVEL, TEXT("Player_SpotLight"), LightDesc, &m_pPlayerSpotLight))) {
		return E_FAIL;
	}
	SAFE_ADDREF(m_pPlayerSpotLight);

	return S_OK;
}

HRESULT CPlayer::Ready_Components(void* pArg)
{
	PLAYER_DESC* pDesc = static_cast<PLAYER_DESC*>(pArg);

	_fmatrix WorldMatrix = XMMatrixAffineTransformation(XMLoadFloat3(&pDesc->vScale), XMVectorZero(), XMQuaternionRotationRollPitchYawFromVector(XMLoadFloat3(&pDesc->vRotationDegree)), XMLoadFloat3(&pDesc->vTranslation));
	m_pTransformCom->Set_WorldMatrix(WorldMatrix);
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

void CPlayer::Priority_Update(_float fTimeDelta)
{
	m_pTransformCom->RewindMomentum();
	m_pFSMPart->Disable_State(CState_Player::HOVER);
	__super::Priority_Update(fTimeDelta);
}

void CPlayer::Update(_float fTimeDelta)
{
	{ // 특수스킬 처리
		if (nullptr != m_pTNT) {
			if (m_pTNT->isDead()) {
				SAFE_RELEASE(m_pTNT);
				m_pFSMPart->Disable_State(CState_Player::PLAYER_STATE::TNT);
			}
		}
		if (nullptr != m_pNightmareTarget) {
			if (true == m_pNightmareTarget->isDead() || (m_pInfoInstance->Get_SkillSerialCode(ENUM_CLASS(CPlayerInfo::SKILLSLOT::REAPER3)) == 21)) {
				m_pNightmareTarget = nullptr;
			}
		}
	}

	{ // 디버그 입력
		if (m_pGameInstance->Key_Up(DIK_1)) {
			m_pGameInstance->Bind_Camera(CURRENT_LEVEL, TEXT("CAM_TOPVIEW"), true);
		}
		if (m_pGameInstance->Key_Up(DIK_2)) {
			m_pGameInstance->Bind_Camera(CURRENT_LEVEL, TEXT("CAM_HEAD_PLAYER"), true);
		}
		if (m_pGameInstance->Key_Up(DIK_3)) {
			m_pInfoInstance->Modify_Stat(ENUM_CLASS(CPlayerInfo::STAT::RAGE), 26.f);
		}
	}


	__super::Update(fTimeDelta);

	{ // 이동 처리
		_vector vCurrentDir = m_pTransformCom->Get_CurrentMomentum();
		_vector vCurrentPos = m_pTransformCom->Get_State(STATE::POSITION);

		if (SUCCEEDED(m_pNavigationCom->isMove(vCurrentPos, vCurrentDir, vCurrentDir))) {
			m_pTransformCom->Set_State(STATE::POSITION, XMVectorSetW(vCurrentDir + vCurrentPos, 1.f));
			if (m_pFSMPart->IsEnable(CState_Player::RUN)) {
				m_vMoveDistance.x += XMVectorGetX(XMVector3Length(vCurrentDir));
				if (m_vMoveDistance.y < m_vMoveDistance.x) {
					m_vMoveDistance.x = 0.f;

					_uint iSound = SOUND::SD_KIND::PLAYER_STEPSTONE00 + m_pGameInstance->Random_Int(0, 6);
					m_pGameInstance->Sound_Play((SOUND::SD_KIND)iSound, SD_CHANNEL_GROUP::EFFECT, false, false);
				}
			}
		}
		m_pNavigationCom->Compute_Height(m_pTransformCom, fTimeDelta, m_pFSMPart->IsEnable(CState_Player::HOVER));
		m_pColliderCom->Update(m_pTransformCom->Get_XMWorldMatrix());
	}

	{ // 용암 셀 체크
		_ubyte ubyteCellInfo = m_pNavigationCom->Get_CellAttribute();
		if ((ubyteCellInfo & (_ubyte)CELL_ATTRIBUTE::DAMMAGABLE) > 0) {
			m_pBuffPart->Push_Buff(CBuffPart::BUFFID::FIRE);
		}
	}
	
}

void CPlayer::Late_Update(_float fTimeDelta)
{
	m_pReaperCapturePart->Set_Renderable();
	m_pSteveCapturePart->Set_Renderable();
	//if (*m_pStance == STANCE::REAPER) {
	//	m_fReaperCaptureInterval.x -= fTimeDelta;
	//	if (0.f >= m_fReaperCaptureInterval.x) {
	//		m_fReaperCaptureInterval.x = m_fReaperCaptureInterval.y;
	//		m_pReaperCapturePart->Capture_Model(m_pBodyReaperPart->Find_Component<CModel>("Main_CModel"), m_pBodyReaperPart->Get_CombinedWorldMatrix());
	//	}
	//}
	//else if (*m_pStance == STANCE::STEVE) {
	//	m_fSteveCaptureInterval.x -= fTimeDelta;
	//	if (0.f >= m_fSteveCaptureInterval.x) {
	//		m_fSteveCaptureInterval.x = m_fSteveCaptureInterval.y;
	//		m_pSteveCapturePart->Capture_Model(m_pBodyStevePart->Find_Component<CModel>("Main_CModel"), m_pBodyStevePart->Get_CombinedWorldMatrix());
	//	}
	//}
	m_pPlayerSpotLight->Replace_LightTo(m_pTransformCom->Get_State(STATE::POSITION) + XMVectorSet(0.f, 2.f, 0.f, 0.f));
	__super::Late_Update(fTimeDelta);
	_float4 vPos = {}; XMStoreFloat4(&vPos, m_pTransformCom->Get_State(STATE::POSITION));
	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this, vPos, m_pTransformCom->Get_Radius());
	m_pGameInstance->Add_ColliderGroup(m_iCollisionID, m_pColliderCom);
}

HRESULT CPlayer::Render()
{
#ifdef _DEBUG
	m_pColliderCom->Render();
#endif
	return S_OK;
}
void CPlayer::OnCollision(CGameObject* pOther) 
{
	_uint iCollisionID = pOther->GetCollisionID();
	if (iCollisionID == ENUM_CLASS(COLLIDABLEOBJECT::HOSTILE_HITBOX)) {
		CHitBox* pHitBox = static_cast<CHitBox*>(pOther);
		_u64Flag damageType = pHitBox->Get_DamageType();

		if (m_pFSMPart->IsEnable(CState_Player::PLAYER_STATE::IDLE | CState_Player::PLAYER_STATE::ATTACK | CState_Player::PLAYER_STATE::RUN | CState_Player::PLAYER_STATE::HURT))
		{
			// 경직면역상태(스킬사용중이아님)가 아니고 다친 상태가 아니라면
			// 치트상태도 아니라면
			if (800.f > m_pInfoInstance->Get_Stat(ENUM_CLASS(CPlayerInfo::STAT::POWER))) {
				if ((pHitBox->Get_DamageType() & CHitBox::HARD) > 0) {
					m_pFSMPart->ChangeState(CState_Player::PLAYER_STATE::HURT);
				}
			}
		}
		_float fDamage = pHitBox->Get_Damage();
		_bool bCritical = (0 != (damageType & (CHitBox::DAMAGE_TYPE::CRITICAL)));
		Get_Dammage(fDamage, bCritical);
	}
	else if (iCollisionID == ENUM_CLASS(COLLIDABLEOBJECT::NEUTRAL_HITBOX)) {

	}
}
void CPlayer::OnHit(CGameObject* pOther, CGameObject* pCaller)
{
	if (pCaller == nullptr) {

	}
	else {
		CHitBox* pHitBox = static_cast<CHitBox*>(pCaller);

		_u64Flag damageType = pHitBox->Get_DamageType();
		if (0 != (damageType & CHitBox::DAMAGE_TYPE::ABSORB)) {
			m_pInfoInstance->Modify_Stat(ENUM_CLASS(CPlayerInfo::STAT::RAGE), 36.f);
		}


		if (0 != (damageType & CHitBox::DAMAGE_TYPE::NIGHTMARE)) { // 나이트메어 스킬이었으면
			CSkill_Nightmare_Second::Skill_Nightmare_Second_DESC Desc = {};
			Desc.pTarget = pOther;
			m_pInfoInstance->Skill_Equip(29, ENUM_CLASS(CPlayerInfo::SKILLSLOT::REAPER3));
			m_pInfoInstance->Skill_Initialize(29, &Desc);

			m_pNightmareTarget = pOther;
			// 스킬 인포가 레퍼런스 카운터를 관리해주므로 여기서 들고있으면 안됨.
			// 왜냐하면 레벨 이동할 때 얘가 쥐고 있으면 상호참조 때문에 관리가 안됨
			// 심지어 스킬 인포가 이 변수(m_pNightmareTarget) 사용을 제어하기 때문에 댕글링이 날 이유도 없음
		}
	}
}

void CPlayer::BackStep()
{
	CTransform* pTargetTransform = m_pNightmareTarget->Find_Component<CTransform>("Main_CTransform");
	CNavigation* pTargetNavigation = m_pNightmareTarget->Find_Component<CNavigation>("Main_CNavigation");

	_vector vCurrentPos = m_pTransformCom->Get_State(STATE::POSITION);
	_vector vTargetPos = pTargetTransform->Get_State(STATE::POSITION);

	_vector vDir = XMVector3Normalize(XMVectorSetY(vTargetPos - vCurrentPos, 0.f));
	_vector vNewPos = XMVectorSetW(vTargetPos + (vDir * 2.f), 1.f);
	m_pTransformCom->Set_State(STATE::POSITION, vNewPos);
	m_pTransformCom->LookAt(vTargetPos);
	m_pNavigationCom->Set_CurrentCellIndex(pTargetNavigation->Get_CurrentCellIndex());
}

HRESULT CPlayer::ThrowTNT()
{
	if (nullptr == m_pTNT) {
		return E_FAIL;
	}

	_float3 vDirection = {};
	{
		_vector vDir = m_pTransformCom->Get_State(STATE::LOOK);
		_vector vUp = { 0.f, 1.f, 0.f, 0.f };
		XMVECTOR vTilted = XMVector3Normalize(
			XMVectorLerp(vDir, vUp, 0.28f)
		);
		XMStoreFloat3(&vDirection, vTilted);
	}
	m_pTNT->Throw(vDirection, m_pNavigationCom->Get_CurrentCellIndex(), m_pNavigationCom->Get_CellPtr());
	SAFE_RELEASE(m_pTNT);
	m_pFSMPart->Disable_State(CState_Player::PLAYER_STATE::TNT);
	return S_OK;
}

void CPlayer::EquipTNT()
{
	if (nullptr != m_pTNT) {
		return;
	}
	m_pGameInstance->Add_GameObject_ToLayer<CTNT>(g_iStaticLevel, CURRENT_LEVEL, LAYER_PROJECTILE, nullptr, this, (CGameObject**) & m_pTNT);
	SAFE_ADDREF(m_pTNT);
}

HRESULT CPlayer::Ready_PartObjects()
{
	{
		CBody_CapturePart::Body_CapturePart_DESC Desc = {};
		MODEL_DESC* pModelDesc = m_pGameInstance->Find_Model_Desc(TEXT("Desc_Reaper"));
		Desc.pMeshes = pModelDesc->pMeshes;
		Desc.iNumBones = static_cast<_uint>(pModelDesc->pBones->size());
		Desc.eType = MODEL::ANIM;
		Desc.pParentTransform = m_pTransformCom;
		Desc.fCaptureLifeTime = 3.f;
		Desc.iMaximumCapture = 10;

		if (FAILED(Add_PartObject<CBody_CapturePart>("Body_Capture_Reaper", g_iStaticLevel, &m_pReaperCapturePart, &Desc))) {
			return E_FAIL;
		}
	}
	{
		CBody_CapturePart::Body_CapturePart_DESC Desc = {};
		MODEL_DESC* pModelDesc = m_pGameInstance->Find_Model_Desc(TEXT("Desc_Player"));
		Desc.pMeshes = pModelDesc->pMeshes;
		Desc.iNumBones = static_cast<_uint>(pModelDesc->pBones->size());
		Desc.eType = MODEL::ANIM;
		Desc.pParentTransform = m_pTransformCom;
		Desc.fCaptureLifeTime = 3.f;
		Desc.iMaximumCapture = 10;
		if (FAILED(Add_PartObject<CBody_CapturePart>("Body_Capture_Steve", g_iStaticLevel, &m_pSteveCapturePart, &Desc))) {
			return E_FAIL;
		}
	}
	{
		CBody_Reaper::Body_Reaper_DESC Desc{};
		Desc.pParentState = &m_iStateMask;
		Desc.pParentTransform = m_pTransformCom;
		Desc.pStance = m_pStance;

		/* Part_Body */
		if (FAILED(Add_PartObject<CBody_Reaper>("Body_Reaper", g_iStaticLevel, &m_pBodyReaperPart, &Desc))) {
			return E_FAIL;
		}
	}
	{
		CBody_Steve::Body_Steve_DESC Desc{};
		Desc.pParentState = &m_iStateMask;
		Desc.pParentTransform = m_pTransformCom;
		Desc.pStance = m_pStance;

		/* Part_Body */
		if (FAILED(Add_PartObject<CBody_Steve>("Body_Steve", g_iStaticLevel, &m_pBodyStevePart, &Desc))) {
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
	/* BuffPart */
	{
		CBuffPart::BUFFEFFECTS BuffEffects = {};
		BuffEffects.pParentTransform = m_pTransformCom;
		BuffEffects.funcEnterEvent[ENUM_CLASS(CBuffPart::BUFFID::FIRE)] = [this]() {
				if (nullptr != m_pFlameEffect) {
					m_pFlameEffect->Set_Dead();
					SAFE_RELEASE(m_pFlameEffect);
					assert(false);
				}
				CEffectGroup::EFFECTGROUP_DESC Desc = {};
				Desc.vScale = { 1.f, 1.f, 1.f };
				Desc.vEulerRadian = { 0.f, 0.f, 0.f };
				XMStoreFloat3(&Desc.vTranslation, m_pTransformCom->Get_State(STATE::POSITION));
				Desc.fMaximumLifeTime = Desc.fAnimDuration = FLT_MAX;
				Desc.fPlaySpeed = 1.f;
				if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_Flamed>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, nullptr, (CGameObject**)&m_pFlameEffect))) {
					assert(false);
				}
				_uint iSound = SOUND::SD_KIND::ENV_Burn;
				m_pGameInstance->Sound_Play((SOUND::SD_KIND)iSound, SD_CHANNEL_GROUP::EFFECT, false, true);
				SAFE_ADDREF(m_pFlameEffect);
			};
		BuffEffects.funcActiveEvent[ENUM_CLASS(CBuffPart::BUFFID::FIRE)] = [this](_float fStrength) {  Get_Dammage(fStrength, false); };
		BuffEffects.funcPassiveEvent[ENUM_CLASS(CBuffPart::BUFFID::FIRE)] = [this]() { m_pFlameEffect->Find_Component<CTransform>("Main_CTransform")->Set_State(STATE::POSITION, m_pTransformCom->Get_State(STATE::POSITION)); };
		BuffEffects.funcEndEvent[ENUM_CLASS(CBuffPart::BUFFID::FIRE)] = [this]() { m_pFlameEffect->Set_Dead(); SAFE_RELEASE(m_pFlameEffect); };

		BuffEffects.funcEnterEvent[ENUM_CLASS(CBuffPart::BUFFID::REGENERATION)] = [this]() {
				if (nullptr != m_pHealEffect) {
					m_pHealEffect->Set_Dead();
					SAFE_RELEASE(m_pHealEffect);
					assert(false);
				}
				CEffectGroup::EFFECTGROUP_DESC Desc = {};
				Desc.vScale = { 1.f, 1.f, 1.f };
				Desc.vEulerRadian = { 0.f, 0.f, 0.f };
				XMStoreFloat3(&Desc.vTranslation, m_pTransformCom->Get_State(STATE::POSITION));
				Desc.fMaximumLifeTime = Desc.fAnimDuration = FLT_MAX;
				Desc.fPlaySpeed = 1.f;
				if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_Healed>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, nullptr, (CGameObject**)&m_pHealEffect))) {
					assert(false);
				}
				SAFE_ADDREF(m_pHealEffect);
			};
		BuffEffects.funcActiveEvent[ENUM_CLASS(CBuffPart::BUFFID::REGENERATION)] = [this](_float fStrength) {  m_pInfoInstance->Modify_Stat(ENUM_CLASS(CPlayerInfo::STAT::HP), fStrength); };
		BuffEffects.funcPassiveEvent[ENUM_CLASS(CBuffPart::BUFFID::REGENERATION)] = [this]() { m_pHealEffect->Find_Component<CTransform>("Main_CTransform")->Set_State(STATE::POSITION, m_pTransformCom->Get_State(STATE::POSITION)); };
		BuffEffects.funcEndEvent[ENUM_CLASS(CBuffPart::BUFFID::REGENERATION)] = [this]() { m_pHealEffect->Set_Dead(); SAFE_RELEASE(m_pHealEffect); };

		if (FAILED(Add_PartObject<CBuffPart>("BUFF", g_iStaticLevel, &m_pBuffPart, &BuffEffects))) {
			return E_FAIL;
		}
	}
	{/* CWeapon_Steve */
		CWeapon_Steve::Weapon_Steve_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.pSocketMatrix = m_pBodyStevePart->Find_Component<CModel>("Main_CModel")->Get_BoneMatrixPtr("J_L_Weapon");
		Desc.pStance = m_pStance;

		if (FAILED(Add_PartObject<CWeapon_Steve>("Weapon_Steve_Dagger_L", g_iStaticLevel, &m_pWeaponStevePart_L, &Desc))) {
			return E_FAIL;
		}
	}
	{/* CWeapon_Steve */
		CWeapon_Steve::Weapon_Steve_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.pSocketMatrix = m_pBodyStevePart->Find_Component<CModel>("Main_CModel")->Get_BoneMatrixPtr("J_R_Weapon");
		Desc.pStance = m_pStance;

		if (FAILED(Add_PartObject<CWeapon_Steve>("Weapon_Steve_Dagger_R", g_iStaticLevel, &m_pWeaponStevePart_R, &Desc))) {
			return E_FAIL;
		}
	}
	{/* CWeapon_Reaper */
		CWeapon_Reaper::Weapon_Reaper_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.pSocketMatrix = m_pBodyReaperPart->Find_Component<CModel>("Main_CModel")->Get_BoneMatrixPtr("b_wp_1");
		Desc.pStance = m_pStance;

		if (FAILED(Add_PartObject<CWeapon_Reaper>("Weapon_Reaper_Dagger", g_iStaticLevel, &m_pWeaponReaperPart, &Desc))) {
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

HRESULT CPlayer::Ready_Subparts()
{
	{
		CCamPosition_Player::CAMERAPOSITION_PLAYER_DESC Desc{};
		Desc.pStance = m_pStance;
		Desc.pParentTransform = m_pTransformCom;
		Desc.pSocketMatrices = { m_pBodyReaperPart->Find_Component<CModel>("Main_CModel")->Get_BoneMatrixPtr("b_cameratarget"),
			m_pBodyStevePart->Find_Component<CModel>("Main_CModel")->Get_BoneMatrixPtr("b_cameratarget") 
		};

		if (FAILED(Add_PartObject<CCamPosition_Player>("Cam_TopDown_Look", g_iStaticLevel, &m_pCamPosition_TopDown_LookPart, &Desc))) {
			return E_FAIL;
		}
	}
	{
		CCamPosition_Arm::CameraArm_DESC Desc{};
		XMStoreFloat3(&Desc.fAt, m_pTransformCom->Get_State(STATE::POSITION));
		Desc.pParentTransform = m_pTransformCom;
		Desc.fEye = { 0.f, 20.f, -10.f };
		Desc.fMouseSensor = 0.4f;
		Desc.fDistance = 20.f;
		Desc.pParentTransform = m_pTransformCom;

		if (FAILED(Add_PartObject<CCamPosition_Arm>("Cam_TopDown_Follow", g_iStaticLevel, &m_pCamPosition_TopDown_FollowPart, &Desc))) {
			return E_FAIL;
		}
	}
	{
		CCamPosition_Player::CAMERAPOSITION_PLAYER_DESC Desc{};
		Desc.pStance = m_pStance;
		Desc.pParentTransform = m_pTransformCom;
		Desc.pSocketMatrices = { m_pBodyReaperPart->Find_Component<CModel>("Main_CModel")->Get_BoneMatrixPtr("b_cameratHead"),
			m_pBodyStevePart->Find_Component<CModel>("Main_CModel")->Get_BoneMatrixPtr("b_cameratHead") 
		};

		if (FAILED(Add_PartObject<CCamPosition_Player>("Cam_Head_Follow", g_iStaticLevel, &m_pCamPosition_Head_FollowPart, &Desc))) {
			return E_FAIL;
		}
	}
	{
		CPartObject::PARTOBJECT_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		if (FAILED(Add_PartObject<CCamPosition_Cinematic>("Cam_Cinematic_Follow", g_iStaticLevel, &m_pCamPosition_Cinematic_FollowPart, &Desc))) {
			return E_FAIL;
		}
		static_cast<CState_Player_Cadenza*>(m_pStates.at(static_cast<size_t>(CState_Player::PLAYER_STATE::CADENZA)))->Ready_CameraAnim(m_pCamPosition_Cinematic_FollowPart);
		
	}
	{
		CCamPosition_Player::CAMERAPOSITION_PLAYER_DESC Desc{};
		Desc.pStance = m_pStance;
		Desc.pParentTransform = m_pTransformCom;
		Desc.pSocketMatrices = { m_pBodyReaperPart->Find_Component<CModel>("Main_CModel")->Get_BoneMatrixPtr("b_fc_root"),
			m_pBodyStevePart->Find_Component<CModel>("Main_CModel")->Get_BoneMatrixPtr("J_Head") 
		};

		if (FAILED(Add_PartObject<CCamPosition_Player>("Cam_Head_Look", g_iStaticLevel, &m_pCamPosition_Head_LookPart, &Desc))) {
			return E_FAIL;
		}
	}
	{
		CCamera_Gaze::CAMERA_GAZE_DESC Desc{};
		Desc.fFovy = XMConvertToRadians(60.0f);
		Desc.fNear = 0.1f;
		Desc.fFar = 300.f;
		Desc.fSpeedPerSec = 5.f;
		Desc.fRotationPerSec = XMConvertToRadians(90.f);
		Desc.bFollowLerp = false;
		Desc.bLookLerp = false;
		Desc.bTransitionLerp = false;
		Desc.pFollowTarget = m_pCamPosition_TopDown_FollowPart;
		Desc.pLookTarget = m_pCamPosition_TopDown_LookPart;
		Desc.iPriority = 51;

		CCamera_Gaze* pCamera = { nullptr };
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CCamera_Gaze>(g_iStaticLevel, NEXT_LEVEL, LAYER_CAMERA, &Desc, nullptr, (CGameObject**)&pCamera))) {
			return E_FAIL;
		}
		m_pGameInstance->Add_Camera(NEXT_LEVEL, pCamera, TEXT("CAM_TOPVIEW"));
	}
	{
		CCamera_Gaze::CAMERA_GAZE_DESC Desc{};
		Desc.fFovy = XMConvertToRadians(60.0f);
		Desc.fNear = 0.1f;
		Desc.fFar = 5.f;
		Desc.fSpeedPerSec = 5.f;
		Desc.fRotationPerSec = XMConvertToRadians(90.f);
		Desc.bFollowLerp = false;
		Desc.bLookLerp = false;
		Desc.bTransitionLerp = false;
		Desc.pFollowTarget = m_pCamPosition_Head_FollowPart;
		Desc.pLookTarget = m_pCamPosition_Head_LookPart;
		Desc.iPriority = 99;

		CCamera_Gaze* pCamera = { nullptr };
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CCamera_Gaze>(g_iStaticLevel, NEXT_LEVEL, LAYER_CAMERA, &Desc, nullptr, (CGameObject**)&pCamera))) {
			return E_FAIL;
		}
		m_pGameInstance->Add_Camera(NEXT_LEVEL, pCamera, TEXT("CAM_HEAD_PLAYER"));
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
		Desc.iPriority = 88;

		CCamera_Gaze* pCamera = { nullptr };
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CCamera_Gaze>(g_iStaticLevel, NEXT_LEVEL, LAYER_CAMERA, &Desc, nullptr, (CGameObject**)&pCamera))) {
			return E_FAIL;
		}
		m_pGameInstance->Add_Camera(NEXT_LEVEL, pCamera, TEXT("CAM_CINEMATIC_PLAYER"));
		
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
		Desc.pWeaponPart[0] = { m_pWeaponStevePart_L };
		Desc.pWeaponPart[1] = { m_pWeaponStevePart_R };
		Desc.pWeaponPart[2] = { m_pWeaponReaperPart };
		m_pStates.emplace(CState_Player::PLAYER_STATE::ATTACK, (CState*)CState_Player_Attack::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Player_Roll::State_Player_Roll_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		m_pStates.emplace(CState_Player::PLAYER_STATE::ROLL, (CState*)CState_Player_Roll::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Player_Hurt::State_Player_Hurt_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		m_pStates.emplace(CState_Player::PLAYER_STATE::HURT, (CState*)CState_Player_Hurt::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Player_SetBlock::STATE_PLAYER_SETBLOCK_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		m_pStates.emplace(CState_Player::PLAYER_STATE::SETBLOCK, (CState*)CState_Player_SetBlock::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Player_Transition::STATE_PLAYER_TRANSITION_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		m_pStates.emplace(CState_Player::PLAYER_STATE::TRANSITION, (CState*)CState_Player_Transition::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Player_Distortion::STATE_PLAYER_DISTORTION_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.pBodyPart = m_pReaperCapturePart;
		m_pStates.emplace(CState_Player::PLAYER_STATE::DISTORTION, (CState*)CState_Player_Distortion::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Player_DanceofFury::State_Player_DanceofFury_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		m_pStates.emplace(CState_Player::PLAYER_STATE::DANCEOFFURY, (CState*)CState_Player_DanceofFury::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Player_Nightmare::State_Player_Nightmare_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		m_pStates.emplace(CState_Player::PLAYER_STATE::NIGHTMARE, (CState*)CState_Player_Nightmare::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Player_RageSpear::State_Player_RageSpear_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		m_pStates.emplace(CState_Player::PLAYER_STATE::RAGESPEAR, (CState*)CState_Player_RageSpear::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Player_ShadowTrap::State_Player_ShadowTrap_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		m_pStates.emplace(CState_Player::PLAYER_STATE::SHADOWTRAP, (CState*)CState_Player_ShadowTrap::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Player_ShadowDot::State_Player_ShadowDot_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		m_pStates.emplace(CState_Player::PLAYER_STATE::SHADOWDOT, (CState*)CState_Player_ShadowDot::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Player_GlowingBrand::State_Player_GlowingBrand_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		m_pStates.emplace(CState_Player::PLAYER_STATE::GLOWINGBRAND, (CState*)CState_Player_GlowingBrand::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Player_SilentSmasher::State_Player_SilentSmasher_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		m_pStates.emplace(CState_Player::PLAYER_STATE::SILENTSMASHER, (CState*)CState_Player_SilentSmasher::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Player_Cadenza::State_Player_Cadenza_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		m_pStates.emplace(CState_Player::PLAYER_STATE::CADENZA, (CState*)CState_Player_Cadenza::Create(m_pDevice, m_pContext, &Desc));
	}
	{
		CState_Player_Drink::State_Player_Drink_DESC Desc = {};
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		m_pStates.emplace(CState_Player::PLAYER_STATE::DRINK, (CState*)CState_Player_Drink::Create(m_pDevice, m_pContext, &Desc));
	}
}

void CPlayer::Get_Dammage(_float fDamage, _bool bCritical)
{
	fDamage += (fDamage * bCritical);
	_float fHp = m_pInfoInstance->Modify_Stat(ENUM_CLASS(CPlayerInfo::STAT::HP), -fDamage);
	_wstring wstrContents = to_wstring((_uint)fDamage);
	_wstring wstrFontKey = TEXT("HYHL");
	if (fHp <= 0.f) {
		_uint iSound = SOUND::SD_KIND::PLAYER_DEAD00;
		m_pGameInstance->Sound_Play((SOUND::SD_KIND)iSound, SD_CHANNEL_GROUP::VOICE, false, false);
		m_bDead = true;
	}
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
		_vector vTilted = XMVector3Normalize( XMVectorLerp(vDir, vUp, 0.78f) );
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

void CPlayer::Push_RunState(_float3& vDestination)
{
	if (m_pFSMPart->IsEnable(CState_Player::IDLE | CState_Player::RUN | CState_Player::ATTACK)) {
		m_pFSMPart->ChangeState(CState_Player::RUN);
		static_cast<CState_Player_Run*>(m_pStates.at(static_cast<size_t>(CState_Player::PLAYER_STATE::RUN)))->Set_Destination(vDestination);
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
	for (auto& Pair : m_PartObjects) {
		Pair.second->Set_Dead();
	}

	__super::Free();


	SAFE_RELEASE(m_pPlayerSpotLight);
	SAFE_RELEASE(m_pHealEffect);
	SAFE_RELEASE(m_pFlameEffect);
	SAFE_RELEASE(m_pTNT);
	SAFE_RELEASE(m_pBuffPart);
	SAFE_RELEASE(m_pCamPosition_Cinematic_FollowPart);
	SAFE_RELEASE(m_pCamPosition_TopDown_LookPart);
	SAFE_RELEASE(m_pCamPosition_TopDown_FollowPart);
	SAFE_RELEASE(m_pCamPosition_Head_LookPart);
	SAFE_RELEASE(m_pCamPosition_Head_FollowPart);
	SAFE_RELEASE(m_pColliderCom);
	SAFE_RELEASE(m_pNavigationCom);
	SAFE_RELEASE(m_pWeaponReaperPart);
	SAFE_RELEASE(m_pWeaponStevePart_L );
	SAFE_RELEASE(m_pWeaponStevePart_R );
	SAFE_RELEASE(m_pBodyReaperPart);
	SAFE_RELEASE(m_pBodyStevePart);
	SAFE_RELEASE(m_pSteveCapturePart);
	SAFE_RELEASE(m_pReaperCapturePart);
	SAFE_RELEASE(m_pFSMPart);
	SAFE_RELEASE(m_pInfoInstance);
}

HRESULT CPlayer::Bind_ShaderResources()
{
	return S_OK;
}

void CPlayer::Describe_Entity()
{
}