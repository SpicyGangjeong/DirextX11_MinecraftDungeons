#include "pch.h"
#include "State_Player_Attack.h"
#include "Body_Reaper.h"
#include "FSMPart.h"
#include "ContainerObject.h"
#include "InfoInstance.h"
#include "PlayerInfo.h"
#include "HitBox.h"
#include "Attack_TrailObject.h"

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
				ReleaseEffect(0);
				ReleaseEffect(1);
				if (true == m_bAttackable) {
					m_bAttackable = false;
					_uint iSound = SOUND::SD_KIND::SK_Melee00 + m_pGameInstance->Random_Int(0, 9);
					m_pGameInstance->Sound_Play((SOUND::SD_KIND)iSound, SD_CHANNEL_GROUP::VOICE, false, true);

					LookAtMousePos();
					Create_AttackHitBox();
				}
				break;
			case 24: case 25: case 26: case 27: case 28: case 29: case 30: case 31: case 32: case 33: case 34: case 35: case 36: case 37:
			case 49: case 50: case 51: case 52: case 53: case 54: case 55: case 56: case 57: case 58: case 59:
				ReleaseEffect(0);
				ReleaseEffect(1);
				break;
			default:
				Push_EffectMatrix(2);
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
				ReleaseEffect(0);
				ReleaseEffect(1);
				if (true == m_bAttackable) {
					m_bAttackable = false;
					_uint iSound = SOUND::SD_KIND::DAGGER_UNIQUE3SWING00 + m_pGameInstance->Random_Int(0, 3);
					m_pGameInstance->Sound_Play((SOUND::SD_KIND)iSound, SD_CHANNEL_GROUP::VOICE, false, true);
					LookAtMousePos();
					Create_AttackHitBox();
				}
				break;
			default:
				Push_EffectMatrix(0);
				Push_EffectMatrix(1);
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

void CState_Player_Attack::Push_EffectMatrix(_int iIndex) // 이미 죽은 이펙트 오브젝트거나 빈 자리였으면 생성함
{
	if (nullptr == m_pEffects[iIndex]) {
		Create_Effect(iIndex);

	} else if (true == m_pEffects[iIndex]->isDead()) {
		SAFE_RELEASE(m_pEffects[iIndex]);
		Create_Effect(iIndex);
	}

	m_pEffects[iIndex]->Push_NextMatrix(XMLoadFloat4x4(m_pWeaponParts[iIndex]->Get_CombinedWorldMatrix()));
}

void CState_Player_Attack::Create_Effect(_int iIndex)
{
	CAttack_TrailObject::TRAILDESC Desc{};
	XMStoreFloat3(&Desc.vPos, m_pTransform->Get_State(STATE::POSITION));
	Desc.iIndexMaskingTexture = 2;
	Desc.vTrailHigh = { 0.f, -1.f, 0.f, 1.f };
	Desc.vTrailLow = { 0.f, 0.f, 0.f, 1.f };
	if ((*m_pStance) == STANCE::STEVE) {
		Desc.iIndexDiffuseTexture = 1;
	}
	else {
		Desc.iIndexDiffuseTexture = 0;
	}
	m_pGameInstance->Add_GameObject_ToLayer<CAttack_TrailObject>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, nullptr, (CGameObject**)&m_pEffects[iIndex]);
	SAFE_ADDREF(m_pEffects[iIndex]);
}
void CState_Player_Attack::ReleaseEffect(_int iIndex)
{
	SAFE_RELEASE(m_pEffects[iIndex]);
}
void CState_Player_Attack::Create_AttackHitBox()
{
	_float fPower = m_pInfoInstance->Get_Stat(ENUM_CLASS(CPlayerInfo::STAT::POWER)) * (0.15f + m_pGameInstance->Random_Float(0.f, 0.01f));
	{
		CHitBox::HITBOX_DESC HitBoxDesc = {};
		HitBoxDesc.pInfo.iColliderGroup = ENUM_CLASS(COLLIDABLEOBJECT::ALLY_HITBOX);
		HitBoxDesc.pInfo.pCaster = m_pOwner;
		HitBoxDesc.pInfo.fDamage = fPower;
		HitBoxDesc.pInfo.fDuration = 2.f;
		HitBoxDesc.pInfo.fSpeed = 0.f;
		HitBoxDesc.pInfo.vDeltaScale = { 1.0f, 1.0f, 1.0f };
		HitBoxDesc.pInfo.u64DamageType = { CHitBox::DAMAGE_TYPE::NORMAL };
		XMStoreFloat3(&HitBoxDesc.pInfo.vDeltaDirection, XMVector3Normalize(XMVectorSetY(m_pTransform->Get_State(STATE::LOOK), 0.f)));
		XMStoreFloat4x4(&HitBoxDesc.pInfo.worldMatrix, m_pTransform->Get_XMWorldMatrix());
		CBounding_Sphere::BOUNDING_SPHERE_DESC* pSphereDesc = new CBounding_Sphere::BOUNDING_SPHERE_DESC();
		pSphereDesc->eType = COLLIDER::SPHERE;
		pSphereDesc->fRadius = 2.f;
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
	
	for (int i = 0; i < 3; ++i) {
		SAFE_RELEASE(m_pEffects[i]);
	}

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

	m_pWeaponParts[0] = pDesc->pWeaponPart[0]; // Desc.pWeaponPart[0] = { m_pWeaponStevePart_L };
	m_pWeaponParts[1] = pDesc->pWeaponPart[1]; // Desc.pWeaponPart[1] = { m_pWeaponStevePart_R };
	m_pWeaponParts[2] = pDesc->pWeaponPart[2]; // Desc.pWeaponPart[2] = { m_pWeaponReaperPart };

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

	for (int i = 0; i < 3; ++i) {
		SAFE_RELEASE(m_pEffects[i]);
	}
}

void CState_Player_Attack::Describe_Entity()
{
}
