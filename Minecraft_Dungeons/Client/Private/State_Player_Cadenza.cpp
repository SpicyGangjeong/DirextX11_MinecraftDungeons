#include "pch.h"
#include "State_Player_Cadenza.h"
#include "Body_Reaper.h"
#include "ContainerObject.h"
#include "FSMPart.h"
#include "InfoInstance.h"
#include "PlayerInfo.h"
#include "EffectGroup_Eclipse_Cadenza.h"
#include "CamPosition_Cinematic.h"
#include "HitBox.h"

CState_Player_Cadenza::CState_Player_Cadenza(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Player(pDevice, pContext)
{
}

HRESULT CState_Player_Cadenza::OnAttacked()
{
	return S_OK;
}
HRESULT CState_Player_Cadenza::Await()
{
	return S_OK;
}

HRESULT CState_Player_Cadenza::Enter()
{
	Enable_State(PLAYER_STATE::CADENZA);
	ChangeAnim();
	LookAtMousePos();
	Cadenza_Cinematic_SequenceZero();
	Create_Effect();
	m_pGameInstance->Bind_Camera(CURRENT_LEVEL, TEXT("CAM_CINEMATIC_PLAYER"), true);
	_uint iSound = SOUND::SD_KIND::SK_CADENZA00 + m_pGameInstance->Random_Int(0, 2);
	m_pGameInstance->Sound_Play((SOUND::SD_KIND)iSound, SD_CHANNEL_GROUP::VOICE, false, true);

	return S_OK;
}

void CState_Player_Cadenza::Cadenza_Cinematic_SequenceZero()
{
	m_iCadenzaSequence = 1;
	CCamPosition_Cinematic::CAMERAPOSITION_CINEMATIC_DESC Desc{};
	Desc.fMaxAccumulateTime = 1.f;
	Desc.NextTargetMatrix = {};
	_float4x4 fMatStart = {};
	_float4x4 fMatEnd = {};
	Desc.NextTargetMatrix = &fMatEnd;
	Desc.StartTargetMatrix = &fMatStart;
	{
		_vector vLook = m_pTransform->Get_State(STATE::LOOK);
		_vector vTilted = -XMVectorLerp(XMVectorSet(0.f, 1.f, 0.f, 0.f), vLook, 1.5f);
		_matrix matStart =
			XMMatrixRotationAxis(m_pTransform->Get_State(STATE::RIGHT), XMConvertToRadians(45.f)) *
			XMMatrixTranslationFromVector(m_pTransform->Get_State(STATE::POSITION) + XMVectorSet(0.f, 5.f, 0.f, 0.f) + vTilted);
		XMStoreFloat4x4(&fMatStart, matStart);
	}
	{
		_matrix matEnd =
			XMMatrixRotationAxis(m_pTransform->Get_State(STATE::RIGHT), XMConvertToRadians(-45.f)) *
			XMMatrixTranslationFromVector(XMVectorSet(0.f, 3.f, 0.f, 0.f) + m_pTransform->Get_State(STATE::POSITION) - m_pTransform->Get_State(STATE::LOOK) * 10.f);
		XMStoreFloat4x4(&fMatEnd, matEnd);
	}

	m_pCamFollowCinematic->Set_NextTargetMatrix(Desc);
}

void CState_Player_Cadenza::Cadenza_Cinematic_SequenceOne()
{
	m_iCadenzaSequence = 2;
	CCamPosition_Cinematic::CAMERAPOSITION_CINEMATIC_DESC Desc{};
	Desc.fMaxAccumulateTime = 0.5f;
	Desc.NextTargetMatrix = {};
	_float4x4 fMatStart = {};
	_float4x4 fMatEnd = {};
	Desc.NextTargetMatrix = &fMatEnd;
	Desc.StartTargetMatrix = &fMatStart;

	_float3 vRot	= { 65.f, 90.f, 0.f };
	{
		_matrix matStart = 
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(vRot.x), XMConvertToRadians(vRot.y), XMConvertToRadians(vRot.z)) *
			XMMatrixTranslationFromVector(m_pTransform->Get_State(STATE::POSITION) + XMVectorSet(0.1f, 1.f, 0.1f, 0.f));
		XMStoreFloat4x4(&fMatStart, matStart);
	}
	{
		_matrix matRot = XMMatrixRotationRollPitchYaw(XMConvertToRadians(vRot.x), XMConvertToRadians(vRot.y), XMConvertToRadians(vRot.z));
		_matrix matEnd = matRot *
			XMMatrixTranslationFromVector(m_pTransform->Get_State(STATE::POSITION) - matRot.r[2] * 10.f);
		XMStoreFloat4x4(&fMatEnd, matEnd);
	}

	m_pCamFollowCinematic->Set_NextTargetMatrix(Desc);
}

void CState_Player_Cadenza::Cadenza_Cinematic_SequenceTwo()
{
	m_iCadenzaSequence = 0;
	CCamPosition_Cinematic::CAMERAPOSITION_CINEMATIC_DESC Desc{};
	Desc.fMaxAccumulateTime = 0.5f;
	Desc.NextTargetMatrix = {};
	_float4x4 fMatStart = {};
	_float4x4 fMatEnd = {};
	Desc.NextTargetMatrix = &fMatEnd;
	Desc.StartTargetMatrix = &fMatStart;
	_float3 vRot = { 65.f, 90.f, 0.f };
	{
		_matrix matRot = XMMatrixRotationRollPitchYaw(XMConvertToRadians(vRot.x), XMConvertToRadians(vRot.y), XMConvertToRadians(vRot.z));
		_matrix matStart = matRot *
			XMMatrixTranslationFromVector(m_pTransform->Get_State(STATE::POSITION) - matRot.r[2] * 10.f);
		XMStoreFloat4x4(&fMatStart, matStart);
	}
	{
		_matrix matRot = XMMatrixRotationRollPitchYaw(XMConvertToRadians(45.f), 0.f, 0.f);
		_matrix matEnd = matRot *
			XMMatrixTranslationFromVector(m_pTransform->Get_State(STATE::POSITION) - matRot.r[2] * 10.f);
		XMStoreFloat4x4(&fMatEnd, matEnd);
	}

	m_pCamFollowCinematic->Set_NextTargetMatrix(Desc);
}

HRESULT CState_Player_Cadenza::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	_int iPosition = m_pModels[ENUM_CLASS(STANCE::REAPER)]->Get_AnimProgressPostion("b_root");
	m_pFSM->Enable_State(HOVER);
	if (true == m_pCamFollowCinematic->IsFinishedLerp()) {
		switch (m_iCadenzaSequence)
		{
		case 1:
			Cadenza_Cinematic_SequenceOne();
			break;
		case 2:
			Cadenza_Cinematic_SequenceTwo();
			break;
		default:
			break;
		}
	}
	if (true == m_pModels[ENUM_CLASS(*m_pStance)]->IsFinishedAnim()) {
		m_pFSM->ChangeState(IDLE);
	}
	else {
		_int iPosition = m_pModels[ENUM_CLASS(STANCE::REAPER)]->Get_AnimProgressPostion("bip001-pelvis");
		switch (iPosition)
		{
		case 61: case 62: 
		case 64: case 65: 
		case 67: case 68: 
		case 70: case 71: 
		case 73: case 74: 
		case 76: case 77: 
		case 79: case 80: 
		case 82: case 83: 
			if (true == m_bAttackable) {
				m_bAttackable = false;
				LookAtMousePos();
				Create_Cadenza_SpreadingHitBox(iPosition);
			}
			break;
		default:
			m_bAttackable = true;
			break;
		}
	}
	return S_OK;
}

void CState_Player_Cadenza::Key_Input()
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

void CState_Player_Cadenza::Create_Cadenza_SpreadingHitBox(_uint iKeyFrame)
{
	_float fPower = m_pInfoInstance->Get_Stat(ENUM_CLASS(CPlayerInfo::STAT::POWER)) * (0.25f + m_pGameInstance->Random_Float(0.f, 0.04f));
	{
		CHitBox::HITBOX_DESC HitBoxDesc = {};
		HitBoxDesc.pInfo.iColliderGroup = ENUM_CLASS(COLLIDABLEOBJECT::ALLY_HITBOX);
		HitBoxDesc.pInfo.pCaster = m_pOwner;
		HitBoxDesc.pInfo.fDamage = fPower;
		HitBoxDesc.pInfo.fDuration = 1.1f;
		HitBoxDesc.pInfo.fSpeed = 0.f;
		HitBoxDesc.pInfo.vDeltaScale = { 1.0f, 1.0f, 1.0f };

		HitBoxDesc.pInfo.u64DamageType = { CHitBox::DAMAGE_TYPE::HARD | CHitBox::DAMAGE_TYPE::CRITICAL | CHitBox::DAMAGE_TYPE::GRAPPLE | CHitBox::DAMAGE_TYPE::ABSORB };
		XMStoreFloat3(&HitBoxDesc.pInfo.vDeltaDirection, XMVector3Normalize(XMVectorSetY(m_pTransform->Get_State(STATE::LOOK), 0.f)));
		XMStoreFloat4x4(&HitBoxDesc.pInfo.worldMatrix, m_pTransform->Get_XMWorldMatrix());
		CBounding_Sphere::BOUNDING_SPHERE_DESC* pBoundingDesc = new CBounding_Sphere::BOUNDING_SPHERE_DESC();
		pBoundingDesc->eType = COLLIDER::SPHERE;
		pBoundingDesc->fRadius = { 7.f };
		pBoundingDesc->vCenter = { 0.f, 0.f, 0.f };
		HitBoxDesc.pBoundingDesc = pBoundingDesc;

		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CHitBox>(g_iStaticLevel, CURRENT_LEVEL, LAYER_HITBOX, &HitBoxDesc, m_pOwner, nullptr))) {
			assert(false);
		}
		Safe_Delete(pBoundingDesc);
		HitBoxDesc.pBoundingDesc = nullptr;
	}
}

HRESULT CState_Player_Cadenza::Exit()
{
	Disable_State(PLAYER_STATE::CADENZA);
	m_iAdditionalAnimIndexOffset.first = 0;
	m_iAdditionalAnimIndexOffset.second = 0;
	m_pGameInstance->Bind_Camera(CURRENT_LEVEL, TEXT("CAM_TOPVIEW"), true);

	return S_OK;
}

void CState_Player_Cadenza::Create_Effect()
{
	CEffectGroup::EFFECTGROUP_DESC Desc = {};
	Desc.vScale = { 1.f, 1.f, 1.f };
	XMStoreFloat3(&Desc.vEulerRadian, m_pTransform->Get_RollPitchYawVector());
	XMStoreFloat3(&Desc.vTranslation, m_pTransform->Get_State(STATE::POSITION) + XMVectorSet(0.f, 0.01f, 0.f, 0.f));
	Desc.fMaximumLifeTime = Desc.fAnimDuration = m_pModels[ENUM_CLASS(STANCE::REAPER)]->Get_AnimEstimatedDuration();
	Desc.fPlaySpeed = m_pInfoInstance->Get_Stat(ENUM_CLASS(CPlayerInfo::STAT::SPEED));
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_Eclipse_Cadenza>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc))) {
		assert(false);
	}
}
void CState_Player_Cadenza::Ready_CameraAnim(CCamPosition_Cinematic* pCamFollowCinematic)
{
	m_pCamFollowCinematic = pCamFollowCinematic;

}

HRESULT CState_Player_Cadenza::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	m_fAnimLerpDuration = { 0.2f, 0.2f };
	m_bLoopAnim = { false, false };
	m_iAdditionalAnimIndexMax = { 0, 0 };
	m_iSteveAnimStartIndex = { 21, m_iAdditionalAnimIndexMax.second };
	m_iReaperAnimStartIndex = { 26, m_iAdditionalAnimIndexMax.first };
	State_Player_Cadenza_DESC* pDesc = static_cast<State_Player_Cadenza_DESC*>(pArg);

	return S_OK;
}

CState_Player_Cadenza* CState_Player_Cadenza::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Player_Cadenza* pInstance = new CState_Player_Cadenza(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Player_Cadenza");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Player_Cadenza::Free()
{
	__super::Free();


}

void CState_Player_Cadenza::Describe_Entity()
{
}
