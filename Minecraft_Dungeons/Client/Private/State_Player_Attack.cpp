#include "pch.h"
#include "State_Player_Attack.h"
#include "Body_Reaper.h"
#include "FSM.h"
#include "ContainerObject.h"
#include "InfoInstance.h"
#include "PlayerInfo.h"
#include "HitBox.h"

CState_Player_Attack::CState_Player_Attack(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Player(pDevice, pContext)
{
}

HRESULT CState_Player_Attack::OnAttacked()
{
	return S_OK;
}
HRESULT CState_Player_Attack::Await()
{
	return S_OK;
}

HRESULT CState_Player_Attack::Enter()
{
	Enable_State(PLAYER_STATE::ATTACK);
	ChangeAnim();
	LookAtMousePos();
	return S_OK;
}

HRESULT CState_Player_Attack::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	

	return S_OK;
}

void CState_Player_Attack::Key_Input()
{
	if (SUCCEEDED(InputSystem())) {

	}
	else if (SUCCEEDED(InputSkill())) {
		ProcessSkill();
	}
	else if (SUCCEEDED(InputAttack())) {
		if (*m_pStance == STANCE::REAPER) {
			_int iPosition = m_pModels[ENUM_CLASS(STANCE::REAPER)]->Get_AnimProgressPostion("b_root");
			switch (iPosition)
			{
			case 8: case 9:
			case 22: case 23:
			case 44: case 45:
				if (true == m_bAttackable) {
					m_bAttackable = false;
					LookAtMousePos();
					Create_AttackHitBox();
				}
				break;
			default:
				m_bAttackable = true;
				break;
			}
		}
		else {
			_int iPosition = m_pModels[ENUM_CLASS(STANCE::STEVE)]->Get_AnimProgressPostion("J_Neck");
			switch (iPosition)
			{
			case 4: case 5:
			case 18: case 19:
			case 33: case 34:
			case 48: case 49:
			case 59: case 60:
			case 75: case 76:
				if (true == m_bAttackable) {
					m_bAttackable = false;
					LookAtMousePos();
					Create_AttackHitBox();
				}
				break;
			default:
				m_bAttackable = true;
				break;
			}
		}
	}
	else {
		if (SUCCEEDED(InputRun())) {
			m_pFSM->ChangeState(PLAYER_STATE::RUN);
		} else {
			m_pFSM->ChangeState(PLAYER_STATE::IDLE);
		}
	}
	
}

void CState_Player_Attack::Create_AttackHitBox()
{
	_float fPower = m_pInfoInstance->Modify_Status(ENUM_CLASS(CPlayerInfo::STAT::POWER));
	{
		CHitBox::HITBOX_DESC HitBoxDesc = {};
		HitBoxDesc.pInfo.iColliderGroup = ENUM_CLASS(COLLIDABLEOBJECT::ALLY_HITBOX);
		HitBoxDesc.pInfo.pCaster = m_pOwner;
		HitBoxDesc.pInfo.fDamage = fPower;
		HitBoxDesc.pInfo.fDuration = 2.f;
		HitBoxDesc.pInfo.fSpeed = 0.f;
		HitBoxDesc.pInfo.vDeltaScale = {1.0f, 1.0f, 1.0f };
		HitBoxDesc.pInfo.u64DamageType = { CHitBox::DAMAGE_TYPE::NORMAL };
		XMStoreFloat3(&HitBoxDesc.pInfo.vDeltaDirection, XMVector3Normalize(XMVectorSetY(m_pTransform->Get_State(STATE::LOOK), 0.f)));
		XMStoreFloat4x4(&HitBoxDesc.pInfo.worldMatrix, m_pTransform->Get_XMWorldMatrix());
		CBounding_Sphere::BOUNDING_SPHERE_DESC* pSphereDesc = new CBounding_Sphere::BOUNDING_SPHERE_DESC();
		pSphereDesc->eType = COLLIDER::SPHERE;
		pSphereDesc->fRadius = 1.f;
		pSphereDesc->vCenter = { 0.f, 0.f, 2.f };
		HitBoxDesc.pBoundingDesc = pSphereDesc;

		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CHitBox>(g_iStaticLevel, CURRENT_LEVEL, LAYER_HITBOX, &HitBoxDesc, m_pOwner, nullptr))) {
			assert(false);
		}
		Safe_Delete(pSphereDesc);
		HitBoxDesc.pBoundingDesc = nullptr;
	}
}

HRESULT CState_Player_Attack::Exit()
{
	Disable_State(PLAYER_STATE::ATTACK);
	m_iAdditionalAnimIndexOffset.first = 0;
	m_iAdditionalAnimIndexOffset.second = 0;
	m_bAttackable = true;
	return S_OK;
}

HRESULT CState_Player_Attack::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	m_fAnimLerpDuration = { 0.2f, 0.2f };
	m_iAdditionalAnimIndexMax = { 0, 0 };
	m_bLoopAnim = { true, true };
	m_iSteveAnimStartIndex = { 1, m_iAdditionalAnimIndexMax.first };
	m_iReaperAnimStartIndex = { 0, m_iAdditionalAnimIndexMax .second };
	STATE_PLAYER_ATTACK_DESC* pDesc = static_cast<STATE_PLAYER_ATTACK_DESC*>(pArg);

	return S_OK;
}

CState_Player_Attack* CState_Player_Attack::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Player_Attack* pInstance = new CState_Player_Attack(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Player_Attack");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Player_Attack::Free()
{
	__super::Free();


}

void CState_Player_Attack::Describe_Entity()
{
}
