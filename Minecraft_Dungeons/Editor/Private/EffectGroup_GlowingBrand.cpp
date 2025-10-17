#include "pch.h"
#include "EffectGroup_GlowingBrand.h"
#include "EffectParts.h"
#include "InfoInstance.h"

CEffectGroup_GlowingBrand::CEffectGroup_GlowingBrand(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CEffectGroup{ pDevice, pContext }
{
}

CEffectGroup_GlowingBrand::CEffectGroup_GlowingBrand(const CEffectGroup_GlowingBrand& rhs)
	: CEffectGroup(rhs)
{
}

HRESULT CEffectGroup_GlowingBrand::Initialize_Prototype()
{
	m_iClippingTextureIndex = m_pGameInstance->Get_FileNamesIndex(TEXT("Clipping"), "00Masking.png");
	m_iDisolvingTextureIndex = m_pGameInstance->Get_FileNamesIndex(TEXT("Disolving"), "None.png");
	return S_OK;
}
HRESULT CEffectGroup_GlowingBrand::Initialize(void* pArg)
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

HRESULT CEffectGroup_GlowingBrand::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}
	return S_OK;
}

void CEffectGroup_GlowingBrand::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CEffectGroup_GlowingBrand::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);
}

void CEffectGroup_GlowingBrand::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
}

HRESULT CEffectGroup_GlowingBrand::Ready_PartObjects()
{
	{
		CEffectParts::EFFECT_PARTS_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.vTranslation = { 0.f, 0.f, 6.f };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.funcOnEnd = nullptr;
		Desc.LoadedDesc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[4]));
		if (FAILED(Add_PartObject<CEffectParts>("Stamp", g_iStaticLevel, &m_pStampPart, &Desc))) {
			return E_FAIL;
		}
		RegisterEffectParts((29.f / 52.f), m_fMaximumLifeTime, m_pStampPart);
	}
	{
		CEffectParts::EFFECT_PARTS_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.vTranslation = { 0.f, 0.f, 6.f };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.funcOnEnd = nullptr;
		Desc.LoadedDesc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[8]));
		if (FAILED(Add_PartObject<CEffectParts>("Circle", g_iStaticLevel, &m_pCirclePart, &Desc))) {
			return E_FAIL;
		}
		RegisterEffectParts((29.f / 52.f), m_fMaximumLifeTime, m_pCirclePart);
	}
	{
		CEffectParts::EFFECT_PARTS_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.vTranslation = { 0.f, 0.f, 6.f };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.funcOnEnd = nullptr;
		Desc.LoadedDesc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[9]));
		Desc.LoadedDesc.Info.fMaximumTime = m_fMaximumLifeTime * 0.20f;
		Desc.LoadedDesc.Info.vDeltaScale.x = 8.f / Desc.LoadedDesc.Info.fMaximumTime;
		Desc.LoadedDesc.Info.vDeltaScale.y = -(0.5f / Desc.LoadedDesc.Info.fMaximumTime);
		Desc.LoadedDesc.Info.vDeltaScale.z = 8.f / Desc.LoadedDesc.Info.fMaximumTime;
		if (FAILED(Add_PartObject<CEffectParts>("Smoke", g_iStaticLevel, &m_pSmokePart, &Desc))) {
			return E_FAIL;
		}
		RegisterEffectParts((32.f / 52.f), Desc.LoadedDesc.Info.fMaximumTime, m_pSmokePart);
		m_fIncreaseTime = m_fMaximumLifeTime * (32.f / 52.f) + m_fMaximumLifeTime * 0.20f;
	}
	for (int i = 0; i < 3; ++i) {
		CEffectParts::EFFECT_PARTS_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { 0.f, 0.f, 0.f };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.vTranslation = { 0.f, 0.f, 6.f };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.funcOnEnd = [this](CEffectParts* pPart) { ReappearEvent(pPart); };
		Desc.LoadedDesc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[5 + i]));
		Desc.LoadedDesc.Info.fMaximumTime = m_fMaximumLifeTime * 0.02f;
		Desc.LoadedDesc.Info.fAccumulatedTime = m_pGameInstance->Random_Float(0.f, Desc.LoadedDesc.Info.fMaximumTime);
		if (FAILED(Add_PartObject<CEffectParts>("Lightning" + to_string(i), g_iStaticLevel, &m_pLightnings[i], &Desc))) {
			return E_FAIL;
		}
		RegisterEffectParts((32.f / 52.f), Desc.LoadedDesc.Info.fMaximumTime, m_pLightnings[i]);
	}
	m_StartList.sort(compare_StartList());
	return S_OK;
}

HRESULT CEffectGroup_GlowingBrand::Ready_Subparts()
{
	return S_OK;
}

void CEffectGroup_GlowingBrand::ReappearEvent(class CEffectParts* pEndedPart)
{
	if (m_fAccumulatedTime < m_fIncreaseTime) {
		pEndedPart->InitializeEffectPart();
		CTransform* pTransform = pEndedPart->Find_Component<CTransform>("Main_CTransform");
		_float fStartIncreaseTime = m_fMaximumLifeTime * (32.f / 52.f);
		_float fDistance = CMyTools::Lerp_f1D(0.f, m_fMaxDistance, ((m_fAccumulatedTime - fStartIncreaseTime) / (m_fIncreaseTime - fStartIncreaseTime)));
		_float fRadian = XMConvertToRadians(m_pGameInstance->Random_Float(0.f, 360.f));
		pTransform->Rotation(0.f, fRadian, 0.f);
		pTransform->Set_State(STATE::POSITION, pTransform->Get_State(STATE::POSITION) +  XMVectorSet(fDistance * sinf(fRadian), 0.f, fDistance * cosf(fRadian), 0.f));
	}
}

CEffectGroup_GlowingBrand* CEffectGroup_GlowingBrand::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CEffectGroup_GlowingBrand* pInstance = new CEffectGroup_GlowingBrand(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CEffectGroup_GlowingBrand");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CEffectGroup_GlowingBrand::Clone(void* pArg, CGameObject* pOwner)
{
	CEffectGroup_GlowingBrand* pInstance = new CEffectGroup_GlowingBrand(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CEffectGroup_GlowingBrand");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CEffectGroup_GlowingBrand::Free()
{
	for (auto& Pair : m_PartObjects) {
		Pair.second->Set_Dead();
	}

	__super::Free();

	for (int i = 0; i < 3; ++i) {
		SAFE_RELEASE(m_pLightnings[i]);
	}
	SAFE_RELEASE(m_pStampPart);
	SAFE_RELEASE(m_pCirclePart);
	SAFE_RELEASE(m_pSmokePart);
}				 

void CEffectGroup_GlowingBrand::Describe_Entity()
{
}