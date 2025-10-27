#include "pch.h"
#include "EffectGroup_Flamed.h"
#include "EffectParts.h"
#include "ParticlePart.h"
#include "InfoInstance.h"

CEffectGroup_Flamed::CEffectGroup_Flamed(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CEffectGroup{ pDevice, pContext }
{
}

CEffectGroup_Flamed::CEffectGroup_Flamed(const CEffectGroup_Flamed& rhs)
	: CEffectGroup(rhs)
{
}

HRESULT CEffectGroup_Flamed::Initialize_Prototype()
{
	m_iClippingTextureIndex = m_pGameInstance->Get_FileNamesIndex(TEXT("Clipping"), "00Masking.png");
	m_iDisolvingTextureIndex = m_pGameInstance->Get_FileNamesIndex(TEXT("Disolving"), "None.png");
	return S_OK;
}
HRESULT CEffectGroup_Flamed::Initialize(void* pArg)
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

HRESULT CEffectGroup_Flamed::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}

	return S_OK;
}

void CEffectGroup_Flamed::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CEffectGroup_Flamed::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);
}

void CEffectGroup_Flamed::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
}

HRESULT CEffectGroup_Flamed::Ready_PartObjects()
{
	{
		CEffectParts::EFFECT_PARTS_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.vTranslation = { };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.funcOnEnd = nullptr;
		Desc.LoadedDesc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[31]));
		Desc.LoadedDesc.Info.fMaximumTime = 1.f;
		if (FAILED(Add_PartObject<CEffectParts>("Circle", g_iStaticLevel, &m_pCirclePart, &Desc))) {
			return E_FAIL;
		}
		RegisterEffectParts(0.f, Desc.LoadedDesc.Info.fMaximumTime, m_pCirclePart);
	}
	{
		CParticlePart::PARTICLEPART_DESC ParticleDesc{};
		ParticleDesc.pParentTransform = m_pTransformCom;
		ParticleDesc.pParticleDesc = m_pGameInstance->Find_Particle(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szParticleVariation[0]));
		ParticleDesc.vDeltaUV = { 1.f, 1.f };
		ParticleDesc.pIndexU = nullptr;
		ParticleDesc.pIndexV = nullptr;
		if (FAILED(Add_PartObject<CParticlePart>("Flame", g_iStaticLevel, &m_pFlamedPart, &ParticleDesc))) {
			return E_FAIL;
		}
	}
	m_StartList.sort(compare_StartList());
	return S_OK;
}

HRESULT CEffectGroup_Flamed::Ready_Subparts()
{
	return S_OK;
}

void CEffectGroup_Flamed::Additional_BlendingShaderResources(CEffectParts* pPart)
{
	CShader* pShader = pPart->Find_Component<CShader>("Main_CShader");
	m_pClippingTextureCom->Bind_ShaderResource(pShader, "g_ClippingTexture", m_iClippingTextureIndex);

	_float2 vClipBoxInfo = { 1.f, 0.25f };
	pShader->Bind_RawValue("g_vClipBoxSize", &vClipBoxInfo, sizeof(_float2));

	vClipBoxInfo = { 0.f, CMyTools::Lerp_f1D(0.f, 0.75f, pPart->Get_ProgressRatio()) };
	pShader->Bind_RawValue("g_vClipBoxLTPos", &vClipBoxInfo, sizeof(_float2));
}

CEffectGroup_Flamed* CEffectGroup_Flamed::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CEffectGroup_Flamed* pInstance = new CEffectGroup_Flamed(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CEffectGroup_Flamed");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CEffectGroup_Flamed::Clone(void* pArg, CGameObject* pOwner)
{
	CEffectGroup_Flamed* pInstance = new CEffectGroup_Flamed(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CEffectGroup_Flamed");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CEffectGroup_Flamed::Free()
{
	for (auto& Pair : m_PartObjects) {
		Pair.second->Set_Dead();
	}

	__super::Free();

	SAFE_RELEASE(m_pCirclePart);
	SAFE_RELEASE(m_pFlamedPart);
}

void CEffectGroup_Flamed::Describe_Entity()
{
}