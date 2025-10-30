#include "pch.h"
#include "State_Player_Nightmare.h"
#include "Body_Reaper.h"
#include "ContainerObject.h"
#include "FSMPart.h"
#include "InfoInstance.h"
#include "PlayerInfo.h"
#include "HitBox.h"
#include "Player.h"
#include "EffectGroup_Nightmare.h"

CState_Player_Nightmare::CState_Player_Nightmare(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Player(pDevice, pContext)
{
}

HRESULT CState_Player_Nightmare::OnAttacked()
{
	return S_OK;
}
HRESULT CState_Player_Nightmare::Await()
{
	return S_OK;
}

HRESULT CState_Player_Nightmare::Enter()
{
	Enable_State(PLAYER_STATE::NIGHTMARE);
	ChangeAnim();
	_uint iSerialCode = m_pInfoInstance->Get_SkillSerialCode(ENUM_CLASS(CPlayerInfo::SKILLSLOT::REAPER3));
	if (21 == iSerialCode) {
		m_iAdditionalAnimIndexOffset.second = 0;
		LookAtMousePos();
		_uint iSound = SOUND::SD_KIND::SK_Nightmare00 + m_pGameInstance->Random_Int(0, 3);
		m_pGameInstance->Sound_Play((SOUND::SD_KIND)iSound, SD_CHANNEL_GROUP::VOICE, false, true);
	}
	else if (29 == iSerialCode) {
		m_iAdditionalAnimIndexOffset.second = 1;
		static_cast<CPlayer*>(m_pOwner)->BackStep();
		_uint iSound = SOUND::SD_KIND::SK_Nightmare10 + m_pGameInstance->Random_Int(0, 3);
		m_pGameInstance->Sound_Play((SOUND::SD_KIND)iSound, SD_CHANNEL_GROUP::VOICE, false, true);
	}
	_bool m_bAttackable = true;
	return S_OK;
}

HRESULT CState_Player_Nightmare::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	if (true == m_pModels[ENUM_CLASS(*m_pStance)]->IsFinishedAnim()) {
		if (m_iAdditionalAnimIndexOffset.second == 1) {
			CInfoInstance::GetInstance()->Skill_Equip(21, ENUM_CLASS(CPlayerInfo::SKILLSLOT::REAPER3));
		}
		m_pFSM->ChangeState(IDLE);
	}
	else {
		_int iPosition = m_pModels[ENUM_CLASS(STANCE::REAPER)]->Get_AnimProgressPostion("b_root");
		switch (iPosition)
		{
		case 5: case 6:
			if (true == m_bAttackable && m_iAdditionalAnimIndexOffset.second == 1) {
				m_bAttackable = false;
				Create_Nightmare_SecondHitBox(iPosition);
			}
			break;
		case 10: case 11:
			if (true == m_bAttackable && m_iAdditionalAnimIndexOffset.second == 0) {
				m_bAttackable = false;
				Create_NightmareHitBox(iPosition);
			}
			break;
		default:
			m_bAttackable = true;
			break;
		}
	}
	return S_OK;
}

void CState_Player_Nightmare::Key_Input()
{
	if (SUCCEEDED(InputSystem())) {

	}
	else if (SUCCEEDED(InputSkill())) {
		// 연속기를 만들 수 있을려나
	}
	//else if (SUCCEEDED(InputAttack())) {
	//	m_pFSM->ChangeState(PLAYER_STATE::ATTACK);
	//}
	//else if (SUCCEEDED(InputRun())) {
	//	m_pFSM->ChangeState(PLAYER_STATE::RUN);
	//}
	//else {
	//	m_pFSM->ChangeState(PLAYER_STATE::IDLE);
	//}
}

void CState_Player_Nightmare::Create_NightmareHitBox(_uint iKeyFrame)
{
	_float fPower = m_pInfoInstance->Get_Stat(ENUM_CLASS(CPlayerInfo::STAT::POWER)) * 0.15f;
	{
		CHitBox::HITBOX_DESC HitBoxDesc = {};
		HitBoxDesc.pInfo.iColliderGroup = ENUM_CLASS(COLLIDABLEOBJECT::ALLY_HITBOX);
		HitBoxDesc.pInfo.pCaster = m_pOwner;
		HitBoxDesc.pInfo.fDamage = fPower;
		HitBoxDesc.pInfo.fDuration = 1.1f;
		HitBoxDesc.pInfo.fSpeed = 0.5f;
		HitBoxDesc.pInfo.vDeltaScale = { 1.0f, 1.0f, 1.0f };
		HitBoxDesc.pInfo.u64DamageType = { CHitBox::DAMAGE_TYPE::NORMAL | CHitBox::DAMAGE_TYPE::NIGHTMARE | CHitBox::DAMAGE_TYPE::ABSORB };
		XMStoreFloat3(&HitBoxDesc.pInfo.vDeltaDirection, XMVector3Normalize(XMVectorSetY(m_pTransform->Get_State(STATE::LOOK), 0.f)));
		XMStoreFloat4x4(&HitBoxDesc.pInfo.worldMatrix, m_pTransform->Get_XMWorldMatrix());
		CBounding_Sphere::BOUNDING_SPHERE_DESC* pBoundingDesc = new CBounding_Sphere::BOUNDING_SPHERE_DESC();
		pBoundingDesc->eType = COLLIDER::SPHERE;
		pBoundingDesc->fRadius = { 1.f };
		pBoundingDesc->vCenter = { 0.f, 1.f, 0.1f };
		HitBoxDesc.pBoundingDesc = pBoundingDesc;

		CHitBox* pHitBox = { nullptr };
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CHitBox>(g_iStaticLevel, CURRENT_LEVEL, LAYER_HITBOX, &HitBoxDesc, m_pOwner, (CGameObject**)&pHitBox))) {
			assert(false);
		}
		Safe_Delete(pBoundingDesc);
		HitBoxDesc.pBoundingDesc = nullptr;
		Create_Effect(pHitBox);
	}
}
void CState_Player_Nightmare::Create_Nightmare_SecondHitBox(_uint iKeyFrame)
{
	_float fPower = m_pInfoInstance->Get_Stat(ENUM_CLASS(CPlayerInfo::STAT::POWER)) * 0.35f;
	{
		CHitBox::HITBOX_DESC HitBoxDesc = {};
		HitBoxDesc.pInfo.iColliderGroup = ENUM_CLASS(COLLIDABLEOBJECT::ALLY_HITBOX);
		HitBoxDesc.pInfo.pCaster = m_pOwner;
		HitBoxDesc.pInfo.fDamage = fPower;
		HitBoxDesc.pInfo.fDuration = 1.1f;
		HitBoxDesc.pInfo.fSpeed = 1.f;
		HitBoxDesc.pInfo.vDeltaScale = { 1.0f, 1.0f, 1.0f };
		HitBoxDesc.pInfo.u64DamageType = { CHitBox::DAMAGE_TYPE::NORMAL };
		HitBoxDesc.pInfo.vDeltaDirection = { 0.f, -1.f, 0.f };
		XMStoreFloat4x4(&HitBoxDesc.pInfo.worldMatrix, m_pTransform->Get_XMWorldMatrix());
		CBounding_Sphere::BOUNDING_SPHERE_DESC* pBoundingDesc = new CBounding_Sphere::BOUNDING_SPHERE_DESC();
		pBoundingDesc->eType = COLLIDER::SPHERE;
		pBoundingDesc->fRadius = { 1.f };
		pBoundingDesc->vCenter = { 0.f, 5.f, 1.1f };
		HitBoxDesc.pBoundingDesc = pBoundingDesc;

		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CHitBox>(g_iStaticLevel, CURRENT_LEVEL, LAYER_HITBOX, &HitBoxDesc, m_pOwner, nullptr))) {
			assert(false);
		}
		Safe_Delete(pBoundingDesc);
		HitBoxDesc.pBoundingDesc = nullptr;
	}
}

HRESULT CState_Player_Nightmare::Exit()
{
	Disable_State(PLAYER_STATE::NIGHTMARE);

	return S_OK;
}
void CState_Player_Nightmare::Create_Effect(class CHitBox* pHitBox)
{
	CEffectGroup::EFFECTGROUP_DESC Desc = {};
	Desc.vScale = { 1.f, 1.f, 1.f };
	XMStoreFloat3(&Desc.vEulerRadian, m_pTransform->Get_RollPitchYawVector());
	XMStoreFloat3(&Desc.vTranslation, m_pTransform->Get_State(STATE::POSITION) + 2 * m_pTransform->Get_State(STATE::LOOK) + XMVectorSet(0.f, 0.01f, 0.f, 0.f));
	Desc.fAnimDuration = m_pModels[ENUM_CLASS(STANCE::REAPER)]->Get_AnimEstimatedDuration();
	Desc.fMaximumLifeTime = FLT_MAX; 
	Desc.fPlaySpeed = m_pInfoInstance->Get_Stat(ENUM_CLASS(CPlayerInfo::STAT::SPEED));

	CEffectGroup_Nightmare* pEffect = nullptr;
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_Nightmare>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, nullptr, (CGameObject**)&pEffect))) {
		assert(false);
	}
	pEffect->Designate_HitBox(pHitBox);
}
HRESULT CState_Player_Nightmare::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	m_fAnimLerpDuration = { 0.2f, 0.2f };
	m_bLoopAnim = { false, false };
	m_iAdditionalAnimIndexMax = { 0, 1 };
	m_iSteveAnimStartIndex = { 21, m_iAdditionalAnimIndexMax.second };
	m_iReaperAnimStartIndex = { 19, m_iAdditionalAnimIndexMax.first };
	State_Player_Nightmare_DESC* pDesc = static_cast<State_Player_Nightmare_DESC*>(pArg);

	return S_OK;
}

CState_Player_Nightmare* CState_Player_Nightmare::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Player_Nightmare* pInstance = new CState_Player_Nightmare(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Player_Nightmare");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Player_Nightmare::Free()
{
	__super::Free();


}

void CState_Player_Nightmare::Describe_Entity()
{
}
