#include "pch.h"
#include "EffectGroup_Valtan_HammerFall.h"
#include "EffectParts.h"
#include "InfoInstance.h"
#include "HitBox.h"

CEffectGroup_Valtan_HammerFall::CEffectGroup_Valtan_HammerFall(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CEffectGroup{ pDevice, pContext }
{
}

CEffectGroup_Valtan_HammerFall::CEffectGroup_Valtan_HammerFall(const CEffectGroup_Valtan_HammerFall& rhs)
	: CEffectGroup(rhs)
{
}

HRESULT CEffectGroup_Valtan_HammerFall::Initialize_Prototype()
{
	m_iClippingTextureIndex = m_pGameInstance->Get_FileNamesIndex(TEXT("Clipping"), "00Masking.png");
	m_iDisolvingTextureIndex = m_pGameInstance->Get_FileNamesIndex(TEXT("Disolving"), "fx_m_noise_003.png");
	return S_OK;
}
HRESULT CEffectGroup_Valtan_HammerFall::Initialize(void* pArg)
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

HRESULT CEffectGroup_Valtan_HammerFall::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}

	return S_OK;
}

void CEffectGroup_Valtan_HammerFall::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CEffectGroup_Valtan_HammerFall::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);
	{
		CTransform* pTransform = m_pHammerPart->Find_Component<CTransform>("Main_CTransform");
		_vector vHammerPos = pTransform->Get_State(STATE::POSITION);
		_vector vPos = XMVectorSetW(XMVectorLerp(vHammerPos, XMVectorZero(), CMyTools::Saturate(m_fAccumulatedTime * m_fAccumulatedTime * m_fAccumulatedTime / m_fMaximumLifeTime)), 1.f);
		pTransform->Set_State(STATE::POSITION, vPos);
		if (false == m_bHammerImpact && vPos.m128_f32[1] < 3.f) {
			m_bHammerImpact = true;

			_uint iSound = SOUND::SD_KIND::VALTAN_HAMMERFAL00;
			m_pGameInstance->Sound_Play((SOUND::SD_KIND)iSound, SD_CHANNEL_GROUP::EFFECT, false, true);
			Create_HitBox();
		}
	}
}

void CEffectGroup_Valtan_HammerFall::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
}

HRESULT CEffectGroup_Valtan_HammerFall::Ready_PartObjects()
{
	{
		CEffectParts::EFFECT_PARTS_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.vTranslation = { };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.funcOnEnd = nullptr;
		Desc.LoadedDesc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[37]));
		Desc.LoadedDesc.Info.fMaximumTime = 1.f;
		if (FAILED(Add_PartObject<CEffectParts>("Circle", g_iStaticLevel, &m_pCirclePart, &Desc))) {
			return E_FAIL;
		}
		RegisterEffectParts(0.f, Desc.LoadedDesc.Info.fMaximumTime, m_pCirclePart);
	}
	{
		CEffectParts::EFFECT_PARTS_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.vTranslation = { };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.funcOnEnd = nullptr;
		Desc.LoadedDesc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[40]));
		Desc.LoadedDesc.Info.fMaximumTime = 1.f;
		if (FAILED(Add_PartObject<CEffectParts>("Ring", g_iStaticLevel, &m_pRingPart, &Desc))) {
			return E_FAIL;
		}
		RegisterEffectParts(0.f, Desc.LoadedDesc.Info.fMaximumTime, m_pRingPart);
	}
	{
		CEffectParts::EFFECT_PARTS_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.vTranslation = { };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.funcOnEnd = nullptr;
		Desc.LoadedDesc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[38]));
		Desc.LoadedDesc.Info.fMaximumTime = m_fMaximumLifeTime;
		if (FAILED(Add_PartObject<CEffectParts>("Crash", g_iStaticLevel, &m_pCrashPart, &Desc))) {
			return E_FAIL;
		}
		RegisterEffectParts(0.30f, Desc.LoadedDesc.Info.fMaximumTime, m_pCrashPart);
	}
	{
		CEffectParts::EFFECT_PARTS_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		_float fDirection = m_pGameInstance->Random_Float(0.f, XM_2PI);

		Desc.vRadian = { XMConvertToRadians(15.f), fDirection, 0.f };
		_matrix matRot = XMMatrixRotationRollPitchYaw(Desc.vRadian.x, Desc.vRadian.y, Desc.vRadian.z);
		Desc.vScale = { 1.f, 1.f, 1.f };
		XMStoreFloat3(&Desc.vTranslation, matRot.r[1] * m_fHeight);
		m_vInitialHammerPos = Desc.vTranslation;
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.funcOnEnd = nullptr;
		Desc.LoadedDesc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[39]));
		Desc.LoadedDesc.Info.fMaximumTime = m_fMaximumLifeTime;
		if (FAILED(Add_PartObject<CEffectParts>("Hammer", g_iStaticLevel, &m_pHammerPart, &Desc))) {
			return E_FAIL;
		}
		RegisterEffectParts(0.f, Desc.LoadedDesc.Info.fMaximumTime, m_pHammerPart);
	}
	m_StartList.sort(compare_StartList());
	return S_OK;
}

HRESULT CEffectGroup_Valtan_HammerFall::Ready_Subparts()
{
	return S_OK;
}

void CEffectGroup_Valtan_HammerFall::Create_HitBox()
{
	{ // 플레이어 발밑
		CHitBox::HITBOX_DESC HitBoxDesc = {};
		HitBoxDesc.pInfo.iColliderGroup = ENUM_CLASS(COLLIDABLEOBJECT::HOSTILE_HITBOX);
		HitBoxDesc.pInfo.pCaster = this;
		HitBoxDesc.pInfo.fDamage = 10.f;
		HitBoxDesc.pInfo.fDuration = 2.f;
		HitBoxDesc.pInfo.fSpeed = 0.f;
		HitBoxDesc.pInfo.vDeltaScale = { 1.0f, 1.0f, 1.0f };
		HitBoxDesc.pInfo.u64DamageType = { CHitBox::DAMAGE_TYPE::HARD };
		HitBoxDesc.pInfo.vDeltaDirection = { 0.f, 1.f, 0.f };
		HitBoxDesc.pInfo.worldMatrix = *m_pTransformCom->Get_WorldMatrixPtr();
		CBounding_Sphere::BOUNDING_SPHERE_DESC* pBoundingDesc = new CBounding_Sphere::BOUNDING_SPHERE_DESC();
		pBoundingDesc->eType = COLLIDER::SPHERE;
		pBoundingDesc->fRadius = 3.5f;
		pBoundingDesc->vCenter = { 0.f, 0.f, 0.f };
		HitBoxDesc.pBoundingDesc = pBoundingDesc;

		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CHitBox>(g_iStaticLevel, CURRENT_LEVEL, LAYER_HITBOX, &HitBoxDesc, this, nullptr))) {
			assert(false);
		}

		Safe_Delete(pBoundingDesc);
		HitBoxDesc.pBoundingDesc = nullptr;
	}
}

void CEffectGroup_Valtan_HammerFall::Additional_BlendingShaderResources(CEffectParts* pPart)
{
	CShader* pShader = pPart->Find_Component<CShader>("Main_CShader");
	m_pClippingTextureCom->Bind_ShaderResource(pShader, "g_ClippingTexture", m_iClippingTextureIndex);

	_float2 vClipBoxInfo = { 1.f, 0.25f };
	pShader->Bind_RawValue("g_vClipBoxSize", &vClipBoxInfo, sizeof(_float2));

	vClipBoxInfo = { 0.f, CMyTools::Lerp_f1D(0.f, 0.75f, pPart->Get_ProgressRatio()) };
	pShader->Bind_RawValue("g_vClipBoxLTPos", &vClipBoxInfo, sizeof(_float2));
}

CEffectGroup_Valtan_HammerFall* CEffectGroup_Valtan_HammerFall::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CEffectGroup_Valtan_HammerFall* pInstance = new CEffectGroup_Valtan_HammerFall(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CEffectGroup_Valtan_HammerFall");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CEffectGroup_Valtan_HammerFall::Clone(void* pArg, CGameObject* pOwner)
{
	CEffectGroup_Valtan_HammerFall* pInstance = new CEffectGroup_Valtan_HammerFall(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CEffectGroup_Valtan_HammerFall");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CEffectGroup_Valtan_HammerFall::Free()
{
	for (auto& Pair : m_PartObjects) {
		Pair.second->Set_Dead();
	}

	__super::Free();

	SAFE_RELEASE(m_pCirclePart);
	SAFE_RELEASE(m_pRingPart);
	SAFE_RELEASE(m_pHammerPart);
	SAFE_RELEASE(m_pCrashPart);
}

void CEffectGroup_Valtan_HammerFall::Describe_Entity()
{
}