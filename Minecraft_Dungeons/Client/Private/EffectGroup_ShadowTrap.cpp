#include "pch.h"
#include "EffectGroup_ShadowTrap.h"
#include "EffectParts.h"
#include "PlayerInfo.h"
#include "HitBox.h"
#include "InfoInstance.h"

CEffectGroup_ShadowTrap::CEffectGroup_ShadowTrap(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CEffectGroup{ pDevice, pContext }
{
}

CEffectGroup_ShadowTrap::CEffectGroup_ShadowTrap(const CEffectGroup_ShadowTrap& rhs)
	: CEffectGroup(rhs)
{
}

HRESULT CEffectGroup_ShadowTrap::Initialize_Prototype()
{
	m_iClippingTextureIndex = m_pGameInstance->Get_FileNamesIndex(TEXT("Clipping"), "00Masking.png");
	m_iDisolvingTextureIndex = m_pGameInstance->Get_FileNamesIndex(TEXT("Disolving"), "None.png");
	return S_OK;
}
HRESULT CEffectGroup_ShadowTrap::Initialize(void* pArg)
{
	CTransform::TRANSFORM_DESC Desc{};
	Desc.fRotationPerSec = XMConvertToRadians(180.0f);
	Desc.fSpeedPerSec = 10.f;

	if (FAILED(__super::Initialize(&Desc))) {
		return E_FAIL;
	}

	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_PartObjects())) {
		return E_FAIL;
	}
	if (FAILED(Ready_Subparts())) {
		return E_FAIL;
	}


	return S_OK;
}

HRESULT CEffectGroup_ShadowTrap::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}

	return S_OK;
}

void CEffectGroup_ShadowTrap::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CEffectGroup_ShadowTrap::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);

	m_vHitBoxTimer.x += fTimeDelta;
	if (m_vHitBoxTimer.y < m_vHitBoxTimer.x) {
		m_vHitBoxTimer.x = 0.f;
		Create_ShadowTrapHitBox();
	}
}

void CEffectGroup_ShadowTrap::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
}

HRESULT CEffectGroup_ShadowTrap::Ready_PartObjects()
{
	{
		CEffectParts::EFFECT_PARTS_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.vTranslation = { };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.funcOnEnd = nullptr;
		Desc.LoadedDesc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[0]));
		if (FAILED(Add_PartObject<CEffectParts>("Circle_Purple", g_iStaticLevel, &m_pCirclePurplePart, &Desc))) {
			return E_FAIL;
		}
		RegisterEffectParts((5.f / 16.f), m_fMaximumLifeTime, m_pCirclePurplePart);
	}
	{
		CEffectParts::EFFECT_PARTS_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.vTranslation = { };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.funcOnEnd = nullptr;
		Desc.LoadedDesc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[1]));
		if (FAILED(Add_PartObject<CEffectParts>("Circle_White", g_iStaticLevel, &m_pCircleWhitePart, &Desc))) {
			return E_FAIL;
		}
		RegisterEffectParts((5.f / 16.f), m_fMaximumLifeTime, m_pCircleWhitePart);
	}
	{
		CEffectParts::EFFECT_PARTS_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.vTranslation = { };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.funcOnEnd = nullptr;
		Desc.LoadedDesc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[2]));
		if (FAILED(Add_PartObject<CEffectParts>("Dagger", g_iStaticLevel, &m_pDaggerPart, &Desc))) {
			return E_FAIL;
		}
		RegisterEffectParts((5.f / 16.f), m_fMaximumLifeTime, m_pDaggerPart);
	}
	for (int i = 0; i < 4; ++i)
	{
		_float fRadian = XM_PIDIV2 * i;
		CEffectParts::EFFECT_PARTS_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { 0.f, fRadian, 0.f };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.funcOnEnd = nullptr;
		Desc.vTranslation = { -4.f * sinf(fRadian), 0.f, -4.f * cosf(fRadian) };
		Desc.LoadedDesc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[3]));
		Desc.LoadedDesc.Info.fMaximumTime = m_fMaximumLifeTime * 0.15f;
		Desc.LoadedDesc.Info.vDeltaTranslation.z = 4.f / Desc.LoadedDesc.Info.fMaximumTime;
		if (FAILED(Add_PartObject<CEffectParts>("SHADOW" + to_string(i), g_iStaticLevel, &m_pShadowParts[i], &Desc))) {
			return E_FAIL;
		}
		RegisterEffectParts((6.f / 16.f), Desc.LoadedDesc.Info.fMaximumTime, m_pShadowParts[i]);
	}
	m_StartList.sort(compare_StartList());
	return S_OK;
}

HRESULT CEffectGroup_ShadowTrap::Ready_Subparts()
{
	return S_OK;
}
void CEffectGroup_ShadowTrap::Create_ShadowTrapHitBox()
{
	_float fPower = CInfoInstance::GetInstance()->Get_Stat(ENUM_CLASS(CPlayerInfo::STAT::POWER));
	{
		CHitBox::HITBOX_DESC HitBoxDesc = {};
		HitBoxDesc.pInfo.iColliderGroup = ENUM_CLASS(COLLIDABLEOBJECT::ALLY_HITBOX);
		HitBoxDesc.pInfo.pCaster = m_pOwner;
		HitBoxDesc.pInfo.fDamage = fPower;
		HitBoxDesc.pInfo.fDuration = 1.1f;
		HitBoxDesc.pInfo.fSpeed = 0.f;
		HitBoxDesc.pInfo.vDeltaScale = { 1.0f, 1.0f, 1.0f };
		HitBoxDesc.pInfo.u64DamageType = { CHitBox::DAMAGE_TYPE::NORMAL | CHitBox::DAMAGE_TYPE::GRAPPLE | CHitBox::DAMAGE_TYPE::ABSORB };
		XMStoreFloat3(&HitBoxDesc.pInfo.vDeltaDirection, XMVector3Normalize(XMVectorSetY(m_pTransformCom->Get_State(STATE::LOOK), 0.f)));
		XMStoreFloat4x4(&HitBoxDesc.pInfo.worldMatrix, m_pTransformCom->Get_XMWorldMatrix());
		CBounding_Sphere::BOUNDING_SPHERE_DESC* pBoundingDesc = new CBounding_Sphere::BOUNDING_SPHERE_DESC();
		pBoundingDesc->eType = COLLIDER::SPHERE;
		pBoundingDesc->fRadius = { 3.5f };
		pBoundingDesc->vCenter = { 0.f, 1.f, 2.1f };
		HitBoxDesc.pBoundingDesc = pBoundingDesc;

		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CHitBox>(g_iStaticLevel, CURRENT_LEVEL, LAYER_HITBOX, &HitBoxDesc, m_pOwner, nullptr))) {
			assert(false);
		}
		Safe_Delete(pBoundingDesc);
		HitBoxDesc.pBoundingDesc = nullptr;
	}
}

CEffectGroup_ShadowTrap* CEffectGroup_ShadowTrap::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CEffectGroup_ShadowTrap* pInstance = new CEffectGroup_ShadowTrap(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CEffectGroup_ShadowTrap");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CEffectGroup_ShadowTrap::Clone(void* pArg, CGameObject* pOwner)
{
	CEffectGroup_ShadowTrap* pInstance = new CEffectGroup_ShadowTrap(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CEffectGroup_ShadowTrap");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CEffectGroup_ShadowTrap::Free()
{
	for (auto& Pair : m_PartObjects) {
		Pair.second->Set_Dead();
	}

	__super::Free();

	for (int i = 0; i < 4; ++i) {
		SAFE_RELEASE(m_pShadowParts[i]);
	}

	SAFE_RELEASE(m_pDaggerPart);
	SAFE_RELEASE(m_pCirclePurplePart);
	SAFE_RELEASE(m_pCircleWhitePart);
}

void CEffectGroup_ShadowTrap::Describe_Entity()
{
}