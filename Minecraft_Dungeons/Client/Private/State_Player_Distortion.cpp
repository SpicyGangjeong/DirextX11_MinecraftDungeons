#include "pch.h"
#include "State_Player_Distortion.h"
#include "Body_Reaper.h"
#include "ContainerObject.h"
#include "FSMPart.h"
#include "InfoInstance.h"
#include "PlayerInfo.h"
#include "Body_CapturePart.h"
#include "Body_Reaper.h"
#include "HitBox.h"

CState_Player_Distortion::CState_Player_Distortion(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Player(pDevice, pContext)
{
}

HRESULT CState_Player_Distortion::OnAttacked()
{
	return S_OK;
}
HRESULT CState_Player_Distortion::Await()
{
	return S_OK;
}

HRESULT CState_Player_Distortion::Enter()
{
	Enable_State(PLAYER_STATE::DISTORTION);
	ChangeAnim();
	LookAtMousePos();
	m_bAttackable = true;
	_uint iSound = SOUND::SD_KIND::SK_Distortion00 + m_pGameInstance->Random_Int(0, 4);
	m_pGameInstance->Sound_Play((SOUND::SD_KIND)iSound, SD_CHANNEL_GROUP::VOICE, false, true);
	return S_OK;
}

HRESULT CState_Player_Distortion::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	if (true == m_pModels[ENUM_CLASS(*m_pStance)]->IsFinishedAnim()) {
		m_pFSM->ChangeState(IDLE);
	}
	else {
		_int iPosition = m_pModels[ENUM_CLASS(STANCE::REAPER)]->Get_AnimProgressPostion("b_root");
		if (20 <= iPosition && iPosition < 27) {
			m_pCapturePart->Capture_Model(m_pModels[ENUM_CLASS(*m_pStance)], m_pBodyPart->Get_CombinedWorldMatrix());
		}
		switch (iPosition)
		{
		case 18: case 19: case 22:case 23:
			if (true == m_bAttackable) {
				m_bAttackable = false;
				LookAtMousePos();
				Create_DistortionHitBox();
			}
			break;
		default:
			m_bAttackable = true;
			break;
		}
	}
	return S_OK;
}

void CState_Player_Distortion::Create_DistortionHitBox()
{
	_float fPower = m_pInfoInstance->Get_Stat(ENUM_CLASS(CPlayerInfo::STAT::POWER)) * (0.35f + m_pGameInstance->Random_Float(0.f, 0.03f));
	{
		CHitBox::HITBOX_DESC HitBoxDesc = {};
		HitBoxDesc.pInfo.iColliderGroup = ENUM_CLASS(COLLIDABLEOBJECT::ALLY_HITBOX);
		HitBoxDesc.pInfo.pCaster = m_pOwner;
		HitBoxDesc.pInfo.fDamage = fPower;
		HitBoxDesc.pInfo.fDuration = 1.1f;
		HitBoxDesc.pInfo.fSpeed = 0.f;
		HitBoxDesc.pInfo.vDeltaScale = { 1.0f, 1.0f, 1.0f };
		HitBoxDesc.pInfo.u64DamageType = { CHitBox::DAMAGE_TYPE::NORMAL | CHitBox::DAMAGE_TYPE::KNOCKBACK | CHitBox::DAMAGE_TYPE::ABSORB };
		XMStoreFloat3(&HitBoxDesc.pInfo.vDeltaDirection, XMVector3Normalize(XMVectorSetY(m_pTransform->Get_State(STATE::LOOK), 0.f)));
		XMStoreFloat4x4(&HitBoxDesc.pInfo.worldMatrix, m_pTransform->Get_XMWorldMatrix());
		CBounding_OBB::BOUNDING_OBB_DESC* pBoundingDesc = new CBounding_OBB::BOUNDING_OBB_DESC();
		pBoundingDesc->eType = COLLIDER::OBB;
		pBoundingDesc->vAngles = { 0.f, 0.f, 0.f };
		pBoundingDesc->vSize = { 2.f, 1.f, 6.f };
		pBoundingDesc->vCenter = { 0.f, 1.f, pBoundingDesc->vSize.z * 0.7f };
		HitBoxDesc.pBoundingDesc = pBoundingDesc;

		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CHitBox>(g_iStaticLevel, CURRENT_LEVEL, LAYER_HITBOX, &HitBoxDesc, m_pOwner, nullptr))) {
			assert(false);
		}
		Safe_Delete(pBoundingDesc);
		HitBoxDesc.pBoundingDesc = nullptr;
	}
}

void CState_Player_Distortion::Key_Input()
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

HRESULT CState_Player_Distortion::Exit()
{
	Disable_State(PLAYER_STATE::DISTORTION);
	m_iAdditionalAnimIndexOffset.first = 0;
	m_iAdditionalAnimIndexOffset.second = 0;

	return S_OK;
}

HRESULT CState_Player_Distortion::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	m_fAnimLerpDuration = { 0.2f, 0.2f };
	m_bLoopAnim = { false, false };
	m_iAdditionalAnimIndexMax = { 0, 0 };
	m_iSteveAnimStartIndex = { 21, m_iAdditionalAnimIndexMax.second };
	m_iReaperAnimStartIndex = { 16, m_iAdditionalAnimIndexMax.first };
	STATE_PLAYER_DISTORTION_DESC* pDesc = static_cast<STATE_PLAYER_DISTORTION_DESC*>(pArg);
	m_pCapturePart = pDesc->pBodyPart;
	m_pBodyPart = m_pOwner->Find_PartObject<CBody_Reaper>("Body_Reaper");
	return S_OK;
}

CState_Player_Distortion* CState_Player_Distortion::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Player_Distortion* pInstance = new CState_Player_Distortion(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Player_Distortion");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Player_Distortion::Free()
{
	__super::Free();


}

void CState_Player_Distortion::Describe_Entity()
{
}
