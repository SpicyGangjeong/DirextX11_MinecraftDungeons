#include "pch.h"
#include "EffectGroup_Valtan_FirePillar.h"
#include "EffectParts.h"
#include "ParticlePart.h"
#include "InfoInstance.h"

CEffectGroup_Valtan_FirePillar::CEffectGroup_Valtan_FirePillar(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CEffectGroup{ pDevice, pContext }
{
}

CEffectGroup_Valtan_FirePillar::CEffectGroup_Valtan_FirePillar(const CEffectGroup_Valtan_FirePillar& rhs)
	: CEffectGroup(rhs)
{
}

HRESULT CEffectGroup_Valtan_FirePillar::Initialize_Prototype()
{
	m_iClippingTextureIndex = m_pGameInstance->Get_FileNamesIndex(TEXT("Clipping"), "00Masking.png");
	m_iDisolvingTextureIndex = m_pGameInstance->Get_FileNamesIndex(TEXT("Disolving"), "00Masking.png");
	return S_OK;
}
HRESULT CEffectGroup_Valtan_FirePillar::Initialize(void* pArg)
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

HRESULT CEffectGroup_Valtan_FirePillar::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}

	return S_OK;
}

void CEffectGroup_Valtan_FirePillar::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CEffectGroup_Valtan_FirePillar::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);
}

void CEffectGroup_Valtan_FirePillar::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
}

HRESULT CEffectGroup_Valtan_FirePillar::Ready_PartObjects()
{
	{
		CEffectParts::EFFECT_PARTS_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.vTranslation = { };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.funcOnEnd = nullptr;
		Desc.LoadedDesc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[43]));
		Desc.LoadedDesc.Info.fMaximumTime = m_fMaximumLifeTime * 0.25f;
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
		Desc.LoadedDesc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[44]));
		Desc.LoadedDesc.Info.fMaximumTime = 1.f;
		if (FAILED(Add_PartObject<CEffectParts>("Pillar", g_iStaticLevel, &m_pPillarPart, &Desc))) {
			return E_FAIL;
		}
		RegisterEffectParts(0.25f, Desc.LoadedDesc.Info.fMaximumTime, m_pPillarPart);
	}
	{
		CParticlePart::PARTICLEPART_DESC ParticleDesc{};
		ParticleDesc.pParentTransform = m_pTransformCom;
		ParticleDesc.pParticleDesc = m_pGameInstance->Find_Particle(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szParticleVariation[8]));
		ParticleDesc.vDeltaUV = { 1.f, 1.f };
		ParticleDesc.pIndexU = nullptr;
		ParticleDesc.pIndexV = nullptr;
		if (FAILED(Add_PartObject<CParticlePart>("Particle", g_iStaticLevel, &m_pParticlePart, &ParticleDesc))) {
			return E_FAIL;
		}
	}
	m_StartList.sort(compare_StartList());
	return S_OK;
}

HRESULT CEffectGroup_Valtan_FirePillar::Ready_Subparts()
{
	return S_OK;
}

void CEffectGroup_Valtan_FirePillar::Additional_BlendingShaderResources(CEffectParts* pPart)
{
	CShader* pShader = pPart->Find_Component<CShader>("Main_CShader");
	m_pClippingTextureCom->Bind_ShaderResource(pShader, "g_ClippingTexture", m_iClippingTextureIndex);

	_float2 vClipBoxInfo = { 1.f, 0.25f };
	pShader->Bind_RawValue("g_vClipBoxSize", &vClipBoxInfo, sizeof(_float2));

	vClipBoxInfo = { 0.f, CMyTools::Lerp_f1D(0.f, 0.75f, pPart->Get_ProgressRatio()) };
	pShader->Bind_RawValue("g_vClipBoxLTPos", &vClipBoxInfo, sizeof(_float2));
}

CEffectGroup_Valtan_FirePillar* CEffectGroup_Valtan_FirePillar::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CEffectGroup_Valtan_FirePillar* pInstance = new CEffectGroup_Valtan_FirePillar(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CEffectGroup_Valtan_FirePillar");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CEffectGroup_Valtan_FirePillar::Clone(void* pArg, CGameObject* pOwner)
{
	CEffectGroup_Valtan_FirePillar* pInstance = new CEffectGroup_Valtan_FirePillar(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CEffectGroup_Valtan_FirePillar");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CEffectGroup_Valtan_FirePillar::Free()
{
	for (auto& Pair : m_PartObjects) {
		Pair.second->Set_Dead();
	}

	__super::Free();

	SAFE_RELEASE(m_pCirclePart);
	SAFE_RELEASE(m_pPillarPart);
	SAFE_RELEASE(m_pParticlePart);
}

void CEffectGroup_Valtan_FirePillar::Describe_Entity()
{
}