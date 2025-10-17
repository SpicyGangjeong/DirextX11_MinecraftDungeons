#include "pch.h"
#include "EffectGroup_RageSpear.h"
#include "EffectParts.h"
#include "InfoInstance.h"

CEffectGroup_RageSpear::CEffectGroup_RageSpear(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CEffectGroup{ pDevice, pContext }
{
}

CEffectGroup_RageSpear::CEffectGroup_RageSpear(const CEffectGroup_RageSpear& rhs)
	: CEffectGroup(rhs),
	m_iClippingTextureIndex_Screw(rhs.m_iClippingTextureIndex_Screw),
	m_iClippingTextureIndex_Spark(rhs.m_iClippingTextureIndex_Spark)
{
}

HRESULT CEffectGroup_RageSpear::Initialize_Prototype()
{
	m_iClippingTextureIndex = m_pGameInstance->Get_FileNamesIndex(TEXT("Clipping"), "fx_d_atypical_035_1_cl.png");
	m_iDisolvingTextureIndex = m_pGameInstance->Get_FileNamesIndex(TEXT("Disolving"), "fx_d_noise_035.png");
	m_iClippingTextureIndex_Screw = m_pGameInstance->Get_FileNamesIndex(TEXT("Clipping"), "fx_d_atypical_118_ycl (2).png");
	m_iClippingTextureIndex_Spark = m_pGameInstance->Get_FileNamesIndex(TEXT("Clipping"), "fx_e_atypical_018_cl.png");
	return S_OK;
}
HRESULT CEffectGroup_RageSpear::Initialize(void* pArg)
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

HRESULT CEffectGroup_RageSpear::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}
	return S_OK;
}

void CEffectGroup_RageSpear::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CEffectGroup_RageSpear::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);
}

void CEffectGroup_RageSpear::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
}

HRESULT CEffectGroup_RageSpear::Ready_PartObjects()
{
	{
		CEffectParts::EFFECT_PARTS_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.vTranslation = { 0.18f, 0.f, 0.f };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.funcOnEnd = nullptr;
		Desc.LoadedDesc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[14]));
		Desc.LoadedDesc.Info.fMaximumTime = m_fMaximumLifeTime * ((44.f - 29.f) / 63.f);
		if (FAILED(Add_PartObject<CEffectParts>("Wave_Left", g_iStaticLevel, &m_pWavePart_Left, &Desc))) {
			return E_FAIL;
		}
		RegisterEffectParts((26.f / 63.f), Desc.LoadedDesc.Info.fMaximumTime, m_pWavePart_Left);
	}
	{
		CEffectParts::EFFECT_PARTS_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { 0.f, 0.f, XMConvertToRadians(180.f) };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.vTranslation = { -0.18f, 0.f, 0.f };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.funcOnEnd = nullptr;
		Desc.LoadedDesc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[14]));
		Desc.LoadedDesc.Info.fMaximumTime = m_fMaximumLifeTime * ((44.f - 29.f) / 63.f);
		if (FAILED(Add_PartObject<CEffectParts>("Wave_Right", g_iStaticLevel, &m_pWavePart_Right, &Desc))) {
			return E_FAIL;
		}
		RegisterEffectParts((26.f / 63.f), Desc.LoadedDesc.Info.fMaximumTime, m_pWavePart_Right);
	}
	{
		CEffectParts::EFFECT_PARTS_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { 0.f, 0.f, 0.f };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.vTranslation = { 0.f, 0.f, 0.f };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources_Screw(pPart); };
		Desc.funcOnEnd = nullptr;
		Desc.LoadedDesc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[15]));
		Desc.LoadedDesc.Info.fMaximumTime = m_fMaximumLifeTime * ((39.f - 22.f) / 63.f);
		if (FAILED(Add_PartObject<CEffectParts>("Screw", g_iStaticLevel, &m_pScrewPart, &Desc))) {
			return E_FAIL;
		}
		RegisterEffectParts((26.f / 63.f), Desc.LoadedDesc.Info.fMaximumTime, m_pScrewPart);
	}
	{
		CEffectParts::EFFECT_PARTS_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { 0.f, 0.f, 0.f };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.vTranslation = { 0.f, 0.f, 0.f };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources_Spark(pPart); };
		Desc.funcOnEnd = nullptr;
		Desc.LoadedDesc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[16]));
		Desc.LoadedDesc.Info.fMaximumTime = m_fMaximumLifeTime * (22.f / 63.f);
		if (FAILED(Add_PartObject<CEffectParts>("Spark", g_iStaticLevel, &m_pSparkPart, &Desc))) {
			return E_FAIL;
		}
		RegisterEffectParts(0.f, Desc.LoadedDesc.Info.fMaximumTime, m_pSparkPart);
	}
	m_StartList.sort(compare_StartList());
	return S_OK;
}

HRESULT CEffectGroup_RageSpear::Ready_Subparts()
{
	return S_OK;
}

void CEffectGroup_RageSpear::Additional_BlendingShaderResources(CEffectParts* pEndedPart)
{
	CShader* pShader = pEndedPart->Find_Component<CShader>("Main_CShader");
	m_pClippingTextureCom->Bind_ShaderResource(pShader, "g_ClippingTexture", m_iClippingTextureIndex);

	_float2 vClipBoxInfo = { 0.125f, 0.125f };
	pShader->Bind_RawValue("g_vClipBoxSize", &vClipBoxInfo, sizeof(_float2));

	vClipBoxInfo = { 0.5f, CMyTools::Lerp_f1D(0.f, 0.875f, pEndedPart->Get_ProgressRatio()) };
	pShader->Bind_RawValue("g_vClipBoxLTPos", &vClipBoxInfo, sizeof(_float2));
}

void CEffectGroup_RageSpear::Additional_BlendingShaderResources_Screw(CEffectParts* pEndedPart)
{
	CShader* pShader = pEndedPart->Find_Component<CShader>("Main_CShader");
	m_pClippingTextureCom->Bind_ShaderResource(pShader, "g_ClippingTexture", m_iClippingTextureIndex_Screw);

	_float2 vClipBoxInfo = { 1.f, 0.25f };
	pShader->Bind_RawValue("g_vClipBoxSize", &vClipBoxInfo, sizeof(_float2));

	vClipBoxInfo = { 0.f, CMyTools::Lerp_f1D(0.75f, 0.f, pEndedPart->Get_ProgressRatio()) };
	pShader->Bind_RawValue("g_vClipBoxLTPos", &vClipBoxInfo, sizeof(_float2));
}

void CEffectGroup_RageSpear::Additional_BlendingShaderResources_Spark(CEffectParts* pEndedPart)
{
	CShader* pShader = pEndedPart->Find_Component<CShader>("Main_CShader");
	m_pClippingTextureCom->Bind_ShaderResource(pShader, "g_ClippingTexture", m_iClippingTextureIndex_Spark);

	_float2 vClipBoxInfo = { 1.f, 0.125f };
	pShader->Bind_RawValue("g_vClipBoxSize", &vClipBoxInfo, sizeof(_float2));
	_float fRatio = pEndedPart->Get_ProgressRatio() * 1.5f;
	if (fRatio > 0.875f) {
		fRatio = 0.875f;
	}
	vClipBoxInfo = { 0.f, CMyTools::Lerp_f1D(0.5f, 0.875f, fRatio) };
	pShader->Bind_RawValue("g_vClipBoxLTPos", &vClipBoxInfo, sizeof(_float2));
}

CEffectGroup_RageSpear* CEffectGroup_RageSpear::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CEffectGroup_RageSpear* pInstance = new CEffectGroup_RageSpear(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CEffectGroup_RageSpear");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CEffectGroup_RageSpear::Clone(void* pArg, CGameObject* pOwner)
{
	CEffectGroup_RageSpear* pInstance = new CEffectGroup_RageSpear(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CEffectGroup_RageSpear");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CEffectGroup_RageSpear::Free()
{
	for (auto& Pair : m_PartObjects) {
		Pair.second->Set_Dead();
	}

	__super::Free();

	SAFE_RELEASE(m_pSparkPart);
	SAFE_RELEASE(m_pScrewPart);
	SAFE_RELEASE(m_pWavePart_Left);
	SAFE_RELEASE(m_pWavePart_Right);
}

void CEffectGroup_RageSpear::Describe_Entity()
{
}