#include "pch.h"
#include "State_Player_ShadowDot.h"
#include "Body_Reaper.h"
#include "ContainerObject.h"
#include "FSMPart.h"
#include "InfoInstance.h"
#include "PlayerInfo.h"
#include "HitBox.h"
#include "EffectGroup_ShadowDot.h"

CState_Player_ShadowDot::CState_Player_ShadowDot(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Player(pDevice, pContext)
{
}

HRESULT CState_Player_ShadowDot::OnAttacked()
{
	return S_OK;
}
HRESULT CState_Player_ShadowDot::Await()
{
	return S_OK;
}

HRESULT CState_Player_ShadowDot::Enter()
{
	Enable_State(PLAYER_STATE::SHADOWDOT);
	ChangeAnim();
	LookAtMousePos();
	return S_OK;
}

HRESULT CState_Player_ShadowDot::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	if (true == m_pModels[ENUM_CLASS(*m_pStance)]->IsFinishedAnim()) {
		m_pFSM->ChangeState(IDLE);
	}
	else {
		_int iPosition = m_pModels[ENUM_CLASS(STANCE::REAPER)]->Get_AnimProgressPostion("b_root");
		switch (iPosition)
		{
		case 14: case 15:
		case 37:case 38:
		case 65:case 66:
		case 80:case 81:
			if (true == m_bAttackable) {
				_uint iSound = SOUND::SD_KIND::SK_ShadowDot00 + m_pGameInstance->Random_Int(0, 3);
				m_pGameInstance->Sound_Play((SOUND::SD_KIND)iSound, SD_CHANNEL_GROUP::VOICE, false, true);
				m_bAttackable = false;
				LookAtMousePos();
				m_pInfoInstance->ReduceRageSkillCoolTime();
				Create_ShadowDotHitBox(iPosition);
				Create_Effect();
			}
			break;
		default:
			m_bAttackable = true;
			break;
		}
	}
	return S_OK;
}

void CState_Player_ShadowDot::Key_Input()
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

void CState_Player_ShadowDot::Create_ShadowDotHitBox(_uint iKeyFrame)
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
		HitBoxDesc.pInfo.u64DamageType = { CHitBox::DAMAGE_TYPE::NORMAL | CHitBox::DAMAGE_TYPE::ABSORB };
		XMStoreFloat3(&HitBoxDesc.pInfo.vDeltaDirection, XMVector3Normalize(XMVectorSetY(m_pTransform->Get_State(STATE::LOOK), 0.f)));
		XMStoreFloat4x4(&HitBoxDesc.pInfo.worldMatrix, m_pTransform->Get_XMWorldMatrix());
		CBounding_Sphere::BOUNDING_SPHERE_DESC* pBoundingDesc = new CBounding_Sphere::BOUNDING_SPHERE_DESC();
		pBoundingDesc->eType = COLLIDER::SPHERE;
		pBoundingDesc->fRadius = { 2.5f };
		pBoundingDesc->vCenter = { 0.f, 1.f, 1.4f };
		HitBoxDesc.pBoundingDesc = pBoundingDesc;

		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CHitBox>(g_iStaticLevel, CURRENT_LEVEL, LAYER_HITBOX, &HitBoxDesc, m_pOwner, nullptr))) {
			assert(false);
		}
		Safe_Delete(pBoundingDesc);
		HitBoxDesc.pBoundingDesc = nullptr;
	}
}

HRESULT CState_Player_ShadowDot::Exit()
{
	Disable_State(PLAYER_STATE::SHADOWDOT);
	m_iAdditionalAnimIndexOffset.first = 0;
	m_iAdditionalAnimIndexOffset.second = 0;

	return S_OK;
}

void CState_Player_ShadowDot::Create_Effect()
{
	CEffectGroup::EFFECTGROUP_DESC Desc = {};
	Desc.vScale = { 1.f, 1.f, 1.f };
	XMStoreFloat3(&Desc.vEulerRadian, m_pTransform->Get_RollPitchYawVector());
	XMStoreFloat3(&Desc.vTranslation, m_pTransform->Get_State(STATE::POSITION) + XMVectorSet(0.f, 0.01f, 0.f, 0.f));
	Desc.fAnimDuration = m_pModels[ENUM_CLASS(STANCE::REAPER)]->Get_AnimEstimatedDuration();
	Desc.fMaximumLifeTime = 0.5f;
	Desc.fPlaySpeed = m_pInfoInstance->Get_Stat(ENUM_CLASS(CPlayerInfo::STAT::SPEED));
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_ShadowDot>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc))) {
		assert(false);
	}
}
HRESULT CState_Player_ShadowDot::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	m_fAnimLerpDuration = { 0.2f, 0.2f };
	m_bLoopAnim = { false, false };
	m_iAdditionalAnimIndexMax = { 0, 0 };
	m_iSteveAnimStartIndex = { 21, m_iAdditionalAnimIndexMax.second };
	m_iReaperAnimStartIndex = { 22, m_iAdditionalAnimIndexMax.first };
	State_Player_ShadowDot_DESC* pDesc = static_cast<State_Player_ShadowDot_DESC*>(pArg);

	return S_OK;
}

CState_Player_ShadowDot* CState_Player_ShadowDot::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Player_ShadowDot* pInstance = new CState_Player_ShadowDot(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Player_ShadowDot");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Player_ShadowDot::Free()
{
	__super::Free();


}

void CState_Player_ShadowDot::Describe_Entity()
{
}
