#include "pch.h"
#include "State_Player_DanceofFury.h"
#include "Body_Reaper.h"
#include "ContainerObject.h"
#include "FSMPart.h"
#include "InfoInstance.h"
#include "EffectGroup_DanceofFury.h"
#include "PlayerInfo.h"
#include "HitBox.h"

CState_Player_DanceofFury::CState_Player_DanceofFury(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Player(pDevice, pContext)
{
}

HRESULT CState_Player_DanceofFury::OnAttacked()
{
	return S_OK;
}
HRESULT CState_Player_DanceofFury::Await()
{
	return S_OK;
}

HRESULT CState_Player_DanceofFury::Enter()
{
	Enable_State(PLAYER_STATE::DANCEOFFURY);
	ChangeAnim();
	LookAtMousePos();
	Create_Effect();
	_bool m_bAttackable = true;
	_uint iSound = SOUND::SD_KIND::SK_DanceOfFury00 + m_pGameInstance->Random_Int(0, 4);
	m_pGameInstance->Sound_Play((SOUND::SD_KIND)iSound, SD_CHANNEL_GROUP::VOICE, false, false);
	return S_OK;
}

HRESULT CState_Player_DanceofFury::Update(_float fDeltaTime)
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
		case 2: case 3: 
		case 6: case 7: 
		case 10: case 11: 
		case 14: case 15: 
		case 29:case 30:
			if (true == m_bAttackable) {
				m_bAttackable = false;
				LookAtMousePos();
				Create_DanceofFuryHitBox(iPosition);
			}
			break;
		default:
			m_bAttackable = true;
			break;
		}
	}
	return S_OK;
}

void CState_Player_DanceofFury::Key_Input()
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

void CState_Player_DanceofFury::Create_DanceofFuryHitBox(_uint iKeyFrame)
{
	_float fPower = m_pInfoInstance->Get_Stat(ENUM_CLASS(CPlayerInfo::STAT::POWER)) * (0.25f + m_pGameInstance->Random_Float(0.f, 0.03f));
	if (iKeyFrame < 20) {
		fPower *= 0.5f;
	}
	{
		CHitBox::HITBOX_DESC HitBoxDesc = {};
		HitBoxDesc.pInfo.iColliderGroup = ENUM_CLASS(COLLIDABLEOBJECT::ALLY_HITBOX);
		HitBoxDesc.pInfo.pCaster = m_pOwner;
		HitBoxDesc.pInfo.fDamage = fPower;
		HitBoxDesc.pInfo.fDuration = 1.1f;
		HitBoxDesc.pInfo.fSpeed = 0.f;
		HitBoxDesc.pInfo.vDeltaScale = { 1.0f, 1.0f, 1.0f };
		HitBoxDesc.pInfo.u64DamageType = { CHitBox::DAMAGE_TYPE::NORMAL };
		XMStoreFloat3(&HitBoxDesc.pInfo.vDeltaDirection, XMVector3Normalize(XMVectorSetY(m_pTransform->Get_State(STATE::LOOK), 0.f)));
		XMStoreFloat4x4(&HitBoxDesc.pInfo.worldMatrix, m_pTransform->Get_XMWorldMatrix());
		CBounding_Sphere::BOUNDING_SPHERE_DESC* pBoundingDesc = new CBounding_Sphere::BOUNDING_SPHERE_DESC();
		pBoundingDesc->eType = COLLIDER::SPHERE;
		pBoundingDesc->fRadius = { 3.f };
		pBoundingDesc->vCenter = { 0.f, pBoundingDesc->fRadius * 0.7f, 4.f};
		HitBoxDesc.pBoundingDesc = pBoundingDesc;

		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CHitBox>(g_iStaticLevel, CURRENT_LEVEL, LAYER_HITBOX, &HitBoxDesc, m_pOwner, nullptr))) {
			assert(false);
		}
		Safe_Delete(pBoundingDesc);
		HitBoxDesc.pBoundingDesc = nullptr;
	}
}

HRESULT CState_Player_DanceofFury::Exit()
{
	Disable_State(PLAYER_STATE::DANCEOFFURY);

	return S_OK;
}
void CState_Player_DanceofFury::Create_Effect()
{
	CEffectGroup::EFFECTGROUP_DESC Desc = {};
	Desc.vScale = { 2.f, 2.f, 2.f };
	XMStoreFloat3(&Desc.vEulerRadian, m_pTransform->Get_RollPitchYawVector());
	XMStoreFloat3(&Desc.vTranslation, m_pTransform->Get_State(STATE::POSITION) + 3 * m_pTransform->Get_State(STATE::LOOK) + XMVectorSet(0.f, 0.01f, 0.f, 0.f));
	Desc.fMaximumLifeTime = Desc.fAnimDuration = m_pModels[ENUM_CLASS(STANCE::REAPER)]->Get_AnimEstimatedDuration();
	Desc.fPlaySpeed = m_pInfoInstance->Get_Stat(ENUM_CLASS(CPlayerInfo::STAT::SPEED));
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_DanceofFury>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc))) {
		assert(false);
	}
}
HRESULT CState_Player_DanceofFury::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	m_fAnimLerpDuration = { 0.2f, 0.0f };
	m_bLoopAnim = { false, false };
	m_iAdditionalAnimIndexMax = { 0, 0 };
	m_iSteveAnimStartIndex = { 21, m_iAdditionalAnimIndexMax.second };
	m_iReaperAnimStartIndex = { 27, m_iAdditionalAnimIndexMax.first };
	State_Player_DanceofFury_DESC* pDesc = static_cast<State_Player_DanceofFury_DESC*>(pArg);

	return S_OK;
}

CState_Player_DanceofFury* CState_Player_DanceofFury::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Player_DanceofFury* pInstance = new CState_Player_DanceofFury(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Player_DanceofFury");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Player_DanceofFury::Free()
{
	__super::Free();


}

void CState_Player_DanceofFury::Describe_Entity()
{
}
