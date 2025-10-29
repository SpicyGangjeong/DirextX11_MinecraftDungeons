#include "pch.h"
#include "EffectGroup_Valtan_StrikeField.h"
#include "EffectParts.h"
#include "InfoInstance.h"

CEffectGroup_Valtan_StrikeField::CEffectGroup_Valtan_StrikeField(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CEffectGroup{ pDevice, pContext }
{
}

CEffectGroup_Valtan_StrikeField::CEffectGroup_Valtan_StrikeField(const CEffectGroup_Valtan_StrikeField& rhs)
	: CEffectGroup(rhs),
	m_iClippingTextureIndex_Crash(rhs.m_iClippingTextureIndex_Crash)
{
}

HRESULT CEffectGroup_Valtan_StrikeField::Initialize_Prototype()
{
	m_iClippingTextureIndex = m_pGameInstance->Get_FileNamesIndex(TEXT("Clipping"), "00Masking.png");
	m_iClippingTextureIndex_Crash = m_pGameInstance->Get_FileNamesIndex(TEXT("Clipping"), "fx_b_atypical_010_ycl.png");
	m_iDisolvingTextureIndex = m_pGameInstance->Get_FileNamesIndex(TEXT("Disolving"), "None.png");
	return S_OK;
}
HRESULT CEffectGroup_Valtan_StrikeField::Initialize(void* pArg)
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

HRESULT CEffectGroup_Valtan_StrikeField::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}

	return S_OK;
}

void CEffectGroup_Valtan_StrikeField::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CEffectGroup_Valtan_StrikeField::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);
}

void CEffectGroup_Valtan_StrikeField::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
}

HRESULT CEffectGroup_Valtan_StrikeField::Ready_PartObjects()
{
	{
		CEffectParts::EFFECT_PARTS_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.vTranslation = { };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.funcOnEnd = nullptr;
		Desc.LoadedDesc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[30]));
		if (FAILED(Add_PartObject<CEffectParts>("Circle_Purple", g_iStaticLevel, &m_pCirclePurplePart, &Desc))) {
			return E_FAIL;
		}
		RegisterEffectParts(0.f, m_fMaximumLifeTime, m_pCirclePurplePart);
	}
	{
		CEffectParts::EFFECT_PARTS_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.vTranslation = { };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources_Crash(pPart); };
		Desc.funcOnEnd = nullptr;
		Desc.LoadedDesc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[32]));
		if (FAILED(Add_PartObject<CEffectParts>("Crash", g_iStaticLevel, &m_pCrashPart, &Desc))) {
			return E_FAIL;
		}
		RegisterEffectParts(0.f, m_fMaximumLifeTime, m_pCrashPart);
	}
	m_StartList.sort(compare_StartList());
	return S_OK;
}

HRESULT CEffectGroup_Valtan_StrikeField::Ready_Subparts()
{
	return S_OK;
}

void CEffectGroup_Valtan_StrikeField::Additional_BlendingShaderResources(CEffectParts* pPart)
{
	CShader* pShader = pPart->Find_Component<CShader>("Main_CShader");
	m_pClippingTextureCom->Bind_ShaderResource(pShader, "g_ClippingTexture", m_iClippingTextureIndex);

	_float2 vClipBoxInfo = { 1.f, 0.25f };
	pShader->Bind_RawValue("g_vClipBoxSize", &vClipBoxInfo, sizeof(_float2));

	vClipBoxInfo = { 0.f, CMyTools::Lerp_f1D(0.f, 0.75f, pPart->Get_ProgressRatio()) };
	pShader->Bind_RawValue("g_vClipBoxLTPos", &vClipBoxInfo, sizeof(_float2));
}

void CEffectGroup_Valtan_StrikeField::Additional_BlendingShaderResources_Crash(CEffectParts* pPart)
{
	CShader* pShader = pPart->Find_Component<CShader>("Main_CShader");
	m_pClippingTextureCom->Bind_ShaderResource(pShader, "g_ClippingTexture", m_iClippingTextureIndex_Crash);

	_float2 vClipBoxInfo = { 1.f, 0.25f };
	pShader->Bind_RawValue("g_vClipBoxSize", &vClipBoxInfo, sizeof(_float2));

	vClipBoxInfo = { 0.f, CMyTools::Lerp_f1D(0.f, 0.75f, pPart->Get_ProgressRatio()) };
	pShader->Bind_RawValue("g_vClipBoxLTPos", &vClipBoxInfo, sizeof(_float2));
}

CEffectGroup_Valtan_StrikeField* CEffectGroup_Valtan_StrikeField::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CEffectGroup_Valtan_StrikeField* pInstance = new CEffectGroup_Valtan_StrikeField(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CEffectGroup_Valtan_StrikeField");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CEffectGroup_Valtan_StrikeField::Clone(void* pArg, CGameObject* pOwner)
{
	CEffectGroup_Valtan_StrikeField* pInstance = new CEffectGroup_Valtan_StrikeField(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CEffectGroup_Valtan_StrikeField");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CEffectGroup_Valtan_StrikeField::Free()
{
	for (auto& Pair : m_PartObjects) {
		Pair.second->Set_Dead();
	}

	__super::Free();

	for (int i = 0; i < 4; ++i) {
		SAFE_RELEASE(m_pDebrisPart[i]);
	}

	SAFE_RELEASE(m_pCrashPart);
	SAFE_RELEASE(m_pCirclePurplePart);
}

void CEffectGroup_Valtan_StrikeField::Describe_Entity()
{
}