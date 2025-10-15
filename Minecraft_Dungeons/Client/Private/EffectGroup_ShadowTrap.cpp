#include "pch.h"
#include "EffectGroup_ShadowTrap.h"
#include "EffectParts.h"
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
	return S_OK;
}
HRESULT CEffectGroup_ShadowTrap::Initialize(void* pArg)
{
	CTransform::TRANSFORM_DESC Desc{};
	Desc.fRotationPerSec = XMConvertToRadians(180.0f);
	Desc.fSpeedPerSec = 10.f;

	m_fAccumulatedTime = 0.f;
	m_fMaximumLifeTime = 2.f;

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
		Desc.Desc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[0]));
		if (FAILED(Add_PartObject<CEffectParts>("Circle_Purple", g_iStaticLevel, &m_pCirclePurplePart, &Desc))) {
			return E_FAIL;
		}
		Update_MaximumLifeTime(Desc.Desc.Info.fMaximumTime);
	}
	{
		CEffectParts::EFFECT_PARTS_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.vTranslation = { };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.funcOnEnd = nullptr;
		Desc.Desc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[1]));
		if (FAILED(Add_PartObject<CEffectParts>("Circle_White", g_iStaticLevel, &m_pCircleWhitePart, &Desc))) {
			return E_FAIL;
		}
		Update_MaximumLifeTime(Desc.Desc.Info.fMaximumTime);
	}
	{
		CEffectParts::EFFECT_PARTS_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.vTranslation = { };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.funcOnEnd = nullptr;
		Desc.Desc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[2]));
		if (FAILED(Add_PartObject<CEffectParts>("Dagger", g_iStaticLevel, &m_pDaggerPart, &Desc))) {
			return E_FAIL;
		}
		Update_MaximumLifeTime(Desc.Desc.Info.fMaximumTime);
	}
	{
		_float fRadian = XMConvertToRadians(45.f);
		CEffectParts::EFFECT_PARTS_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { 0.f, fRadian, 0.f };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.funcOnEnd = nullptr;
		Desc.vTranslation = { -4.f * cosf(fRadian), 0.f, -4.f * sinf(fRadian)};
		Desc.Desc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[3]));
		Desc.Desc.Info.fMaximumTime = m_fMaximumLifeTime * 0.15f;
		Desc.Desc.Info.vDeltaTranslation.z = 4.f / Desc.Desc.Info.fMaximumTime;
		if (FAILED(Add_PartObject<CEffectParts>("SHADOW0", g_iStaticLevel, &m_pShadowPart0, &Desc))) {
			return E_FAIL;
		}
		Update_MaximumLifeTime(Desc.Desc.Info.fMaximumTime);
	}
	{
		_float fRadian = XMConvertToRadians(135.f);
		CEffectParts::EFFECT_PARTS_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { 0.f, fRadian, 0.f };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.funcOnEnd = nullptr;
		Desc.vTranslation = { 4.f * cosf(fRadian), 0.f, 4.f * sinf(fRadian) };
		Desc.Desc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[3]));
		Desc.Desc.Info.fMaximumTime = m_fMaximumLifeTime * 0.15f;
		Desc.Desc.Info.vDeltaTranslation.z = 4.f / Desc.Desc.Info.fMaximumTime;
		if (FAILED(Add_PartObject<CEffectParts>("SHADOW1", g_iStaticLevel, &m_pShadowPart1, &Desc))) {
			return E_FAIL;
		}
		Update_MaximumLifeTime(Desc.Desc.Info.fMaximumTime);
	}
	{
		_float fRadian = XMConvertToRadians(225.f);
		CEffectParts::EFFECT_PARTS_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { 0.f, fRadian, 0.f };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.funcOnEnd = nullptr;
		Desc.vTranslation = { -4.f * cosf(fRadian), 0.f, -4.f * sinf(fRadian) };
		Desc.Desc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[3]));
		Desc.Desc.Info.fMaximumTime = m_fMaximumLifeTime * 0.15f;
		Desc.Desc.Info.vDeltaTranslation.z = 4.f / Desc.Desc.Info.fMaximumTime;
		if (FAILED(Add_PartObject<CEffectParts>("SHADOW2", g_iStaticLevel, &m_pShadowPart2, &Desc))) {
			return E_FAIL;
		}
		Update_MaximumLifeTime(Desc.Desc.Info.fMaximumTime);
	}
	{
		_float fRadian = XMConvertToRadians(315.f);
		CEffectParts::EFFECT_PARTS_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { 0.f, fRadian, 0.f };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.funcOnEnd = nullptr;
		Desc.vTranslation = { 4.f * cosf(fRadian), 0.f, 4.f * sinf(fRadian) };
		Desc.Desc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[3]));
		Desc.Desc.Info.fMaximumTime = m_fMaximumLifeTime * 0.15f;
		Desc.Desc.Info.vDeltaTranslation.z = 4.f / Desc.Desc.Info.fMaximumTime;
		if (FAILED(Add_PartObject<CEffectParts>("SHADOW3", g_iStaticLevel, &m_pShadowPart3, &Desc))) {
			return E_FAIL;
		}
		Update_MaximumLifeTime(Desc.Desc.Info.fMaximumTime);
	}
	return S_OK;
}

HRESULT CEffectGroup_ShadowTrap::Ready_Subparts()
{
	return S_OK;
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

	SAFE_RELEASE(m_pDaggerPart);
	SAFE_RELEASE(m_pShadowPart0);
	SAFE_RELEASE(m_pShadowPart1);
	SAFE_RELEASE(m_pShadowPart2);
	SAFE_RELEASE(m_pShadowPart3);
	SAFE_RELEASE(m_pCirclePurplePart);
	SAFE_RELEASE(m_pCircleWhitePart);
}

void CEffectGroup_ShadowTrap::Describe_Entity()
{
}