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
#include "FSMPart.h"
#include "HitBox.h"
#include "HPBoard.h"
#include "EffectGroup_MobSpawner_Spark.h"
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

	m_pTransformCom->Set_WorldMatrix( // apply
		XMMatrixScalingFromVector(XMLoadFloat3(&pDesc->vScale)) *
		XMMatrixRotationRollPitchYawFromVector(XMLoadFloat3(&pDesc->vRotationRPYVector)) *
		XMMatrixTranslationFromVector(XMLoadFloat3(&pDesc->vTranslation)));

	MOBSPAWNER_DESC* pSpawnerDesc = static_cast<MOBSPAWNER_DESC*>(pArg);
	m_iCellIndex = pSpawnerDesc->iCellIndex;

	// Light
	LIGHT_DESC LightDesc = {};
	LightDesc.eType = LIGHT::POINT;
	LightDesc.fRange = 3.f;
	LightDesc.vPosition = { pDesc->vTranslation.x, pDesc->vTranslation.y + 0.3f, pDesc->vTranslation.z, 1.f };
	LightDesc.vDiffuse = CMyTools::ColorRGBA_HEXtoFLOAT4(0x31c1e700);
	LightDesc.vAmbient = CMyTools::ColorRGBA_HEXtoFLOAT4(0x31c1e700);
	LightDesc.vSpecular = CMyTools::ColorRGBA_HEXtoFLOAT4(0xe7c13100); // 31c1e7

	if (FAILED(m_pGameInstance->On_Light(NEXT_LEVEL, TEXT("MOB_SPAWNER_LIGHT_") + to_wstring(m_iCellIndex), LightDesc, nullptr))) {
		return E_FAIL;
	}

	_uint iSound = SOUND::SD_KIND::MOBSPAWNER_CAGESCATTERER00 + m_pGameInstance->Random_Int(0, 3);
	m_pGameInstance->Sound_Play((SOUND::SD_KIND)iSound, SD_CHANNEL_GROUP::VOICE, false, true);

	return S_OK;
}

HRESULT CMobSpawner::Ready_Components(void* pArg)
{
	{
		/* Com_Navigation */
		CNavigation::NAVIGATION_DESC* pNavigationDesc = static_cast<CNavigation::NAVIGATION_DESC*>(pArg);
		if (FAILED(Add_Component<CNavigation>("Main_CNavigation", g_iStaticLevel, reinterpret_cast<CNavigation**>(&m_pNavigationCom), pNavigationDesc))) {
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

void CMobSpawner::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CMobSpawner::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);
	//GUI::Text("%f, %f", m_vSpawnTimer.x, m_fTargetDistance);
	_float fMultiplier = 0.f;
	if (m_fTargetDistance < m_vSpawnTimerMultiplier.x) {
		fMultiplier = m_vSpawnTimerMultiplier.z;
	}
	else if (m_fTargetDistance > m_vSpawnTimerMultiplier.y) {
		fMultiplier = 0.f;
	}
	else {
		fMultiplier = (m_vSpawnTimerMultiplier.y - m_fTargetDistance) / (m_vSpawnTimerMultiplier.y - m_vSpawnTimerMultiplier.x);
	}
	m_vSpawnTimer.x += fTimeDelta * fMultiplier;
	m_pColliderCom->Update(m_pTransformCom->Get_XMWorldMatrix());
}

void CMobSpawner::Late_Update(_float fTimeDelta)
{
	m_pEffectPart->Find_Component<CTransform>("Main_CTransform")->Set_State(STATE::POSITION, m_pTransformCom->Get_State(STATE::POSITION));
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
		CHitBox* pHitBox = static_cast<CHitBox*>(pOther);
		_u64Flag damageType = pHitBox->Get_DamageType();

		_float fDamage = pHitBox->Get_Damage();
		_bool bCritical = (0 != (damageType & (CHitBox::DAMAGE_TYPE::CRITICAL)));
		Get_Dammage(fDamage, bCritical);
	}
	else if (pOther->GetCollisionID() == ENUM_CLASS(COLLIDABLEOBJECT::NEUTRAL_HITBOX)) {
		CHitBox* pHitBox = static_cast<CHitBox*>(pOther);
		_u64Flag damageType = pHitBox->Get_DamageType();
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
		CFSMPart::FSM_DESC fsm_Desc = {};
		fsm_Desc.pParentTransform = m_pTransformCom;
		fsm_Desc.pStates = &m_pStates;
		fsm_Desc.stateMask = &m_iStateMask;
		if (FAILED(Add_PartObject<CFSMPart>("FSM", g_iStaticLevel, &m_pFSMCom, &fsm_Desc))) {
			return E_FAIL;
		}
	}

	/* STates */
	{
		Ready_States();
		m_pFSMCom->ChangeState(m_iStateMask);
	}
	{
		CHPBoard::HPBoard_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.pSocketMatrix = m_pBody_Spawner->Find_Component<CModel>("Main_CModel")->Get_BoneMatrixPtr("J_Body");
		Desc.iHpMax = &m_iMaxHp;
		Desc.iHpCurrent = &m_iHp;
		Desc.fRatioX = (100.f / 110.f);
		Desc.fRatioY = (13.f / 23.f);
		if (FAILED(Add_PartObject<CHPBoard>("HPBoard", g_iStaticLevel, &m_pHPBoardPart, &Desc))) {
			return E_FAIL;
		}
	}
	{
		CEffectGroup::EFFECTGROUP_DESC Desc = {};
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.vEulerRadian = { 0.f, 0.f, 0.f };
		XMStoreFloat3(&Desc.vTranslation, m_pTransformCom->Get_State(STATE::POSITION));
		Desc.fMaximumLifeTime = Desc.fAnimDuration = FLT_MAX;
		Desc.fPlaySpeed = 1.f;
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_MobSpawner_Spark>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, nullptr, (CGameObject**)&m_pEffectPart))) {
			assert(false);
		}
		SAFE_ADDREF(m_pEffectPart);
	}
	return S_OK;
}
void CMobSpawner::Ready_States()
{
	m_pModel = m_pBody_Spawner->Find_Component<CModel>("Main_CModel");
	{
		CState_Monster_Attack::STATE_MONSTER_ATTACK_DESC Desc = {};
		Desc.pModel = m_pModel;
		Desc.pOwner = this;
		Desc.stateMask = &m_iStateMask;
		Desc.pTargetPos = &m_vTargetPos;
		Desc.pTargetDistance = &m_fTargetDistance;
		Desc.iOwnerHp = &m_iHp;
		Desc.fLerpDuration = { 0.06f };
		Desc.iCurrentAnimIndex = { 2 };
		Desc.bLoopAnim = { true };
		Desc.funcAttackBehavior = [this]() { AttackBehavior(); };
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
		Desc.iCurrentAnimIndex = { 0 };
		Desc.bLoopAnim = { true };
		Desc.funcIdleBehavior = [this]() { IdleBehavior(); };
		m_pStates.emplace(CState_Monster_Idle::MONSTER_BASIC_STATE::IDLE, (CState*)CState_Monster_Idle::Create(m_pDevice, m_pContext, &Desc));
	}
}

void CMobSpawner::IdleBehavior()
{
	if (m_vSpawnTimer.x >= m_vSpawnTimer.y) {
		_uint iSound = SOUND::SD_KIND::MOBSPAWNER_IDLE00 + m_pGameInstance->Random_Int(0, 5);
		m_pGameInstance->Sound_Play((SOUND::SD_KIND)iSound, SD_CHANNEL_GROUP::VOICE, false, false);

		m_vSpawnTimer.x = 0.f;
		m_pFSMCom->ChangeState(CState_Monster_Attack::MONSTER_BASIC_STATE::ATTACK);
	}
}
void CMobSpawner::AttackBehavior()
{
	_uint iSound = SOUND::SD_KIND::MOBSPAWNER_SPAWN00 + m_pGameInstance->Random_Int(0, 2);
	m_pGameInstance->Sound_Play((SOUND::SD_KIND)iSound, SD_CHANNEL_GROUP::VOICE, false, false);
	m_vSpawnTimer.x = 0.f;
	if (m_pModel->IsFinishedAnim()) {
		_vector vDestPos = {};
		_int iDestCell = {};
		_uint iSpawnCounter = m_pGameInstance->Random_Int(2, 5);
		CMarker* pMarker = { nullptr };
		while (iSpawnCounter > 0) {
			vDestPos = Get_RandomPos();
			if (SUCCEEDED(m_pNavigationCom->Get_NearCell(vDestPos, iDestCell))) {
				iSpawnCounter--;
				pMarker = CMarker::Create();
				pMarker->CreateMonster(vDestPos, m_pNavigationCom->Get_CellPtr(), iDestCell, m_pGameInstance->Random_Int(0, 2));
			}
		}
		m_pFSMCom->ChangeState(CState_Monster_Idle::MONSTER_BASIC_STATE::IDLE);
	}
}

_vector CMobSpawner::Get_RandomPos()
{
	_vector vPos = m_pTransformCom->Get_State(STATE::POSITION);
	vPos += { m_pGameInstance->Random_Float(-3.f, 3.f), 0.f, m_pGameInstance->Random_Float(-3.f, 3.f), 0.f};
	return vPos;
}

void CMobSpawner::Dead()
{
	_uint iSound = SOUND::SD_KIND::MOBSPAWNER_DEATH00 + m_pGameInstance->Random_Int(0, 2);
	m_pGameInstance->Sound_Play((SOUND::SD_KIND)iSound, SD_CHANNEL_GROUP::VOICE, false, true);
}

void CMobSpawner::Dammage()
{
	_uint iSound = SOUND::SD_KIND::MOBSPAWNER_HURT00 + m_pGameInstance->Random_Int(0, 3);
	m_pGameInstance->Sound_Play((SOUND::SD_KIND)iSound, SD_CHANNEL_GROUP::VOICE, false, false);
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
	if (true == m_bDead) {
		m_pGameInstance->Off_Light(CURRENT_LEVEL, TEXT("MOB_SPAWNER_LIGHT_") + to_wstring(m_iCellIndex));
	}

	__super::Free();



	if (nullptr != m_pEffectPart) {
		m_pEffectPart->Set_Dead();
		SAFE_RELEASE(m_pEffectPart);
	}
	SAFE_RELEASE(m_pBody_Spawner);
	SAFE_RELEASE(m_pHPBoardPart);
	SAFE_RELEASE(m_pColliderCom);
	SAFE_RELEASE(m_pFSMCom);
}

void CMobSpawner::Describe_Entity()
{
}
