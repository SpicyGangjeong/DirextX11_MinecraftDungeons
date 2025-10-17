#include "pch.h"
#include "EffectGroup_Eclipse_Cadenza.h"
#include "EffectParts.h"
#include "InfoInstance.h"

CEffectGroup_Eclipse_Cadenza::CEffectGroup_Eclipse_Cadenza(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CEffectGroup{ pDevice, pContext }
{
}

CEffectGroup_Eclipse_Cadenza::CEffectGroup_Eclipse_Cadenza(const CEffectGroup_Eclipse_Cadenza& rhs)
	: CEffectGroup(rhs)
{
}

HRESULT CEffectGroup_Eclipse_Cadenza::Initialize_Prototype()
{
	m_iClippingTextureIndex = m_pGameInstance->Get_FileNamesIndex(TEXT("Clipping"), "00Masking.png");
	m_iDisolvingTextureIndex = m_pGameInstance->Get_FileNamesIndex(TEXT("Disolving"), "None.png");
	return S_OK;
}
HRESULT CEffectGroup_Eclipse_Cadenza::Initialize(void* pArg)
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

HRESULT CEffectGroup_Eclipse_Cadenza::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}
	return S_OK;
}

void CEffectGroup_Eclipse_Cadenza::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CEffectGroup_Eclipse_Cadenza::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);
}

void CEffectGroup_Eclipse_Cadenza::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
}

HRESULT CEffectGroup_Eclipse_Cadenza::Ready_PartObjects()
{
	{
		CEffectParts::EFFECT_PARTS_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.vTranslation = { };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.funcOnEnd = nullptr;
		Desc.LoadedDesc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[22]));
		Desc.LoadedDesc.Info.fMaximumTime = m_fAnimDuration * (62.f / 166.f);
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
		Desc.vTranslation = { 0.f, 0.01f, 0.f };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.funcOnEnd = nullptr;
		Desc.LoadedDesc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[23]));
		Desc.LoadedDesc.Info.fMaximumTime = m_fAnimDuration;
		if (FAILED(Add_PartObject<CEffectParts>("Ring", g_iStaticLevel, &m_pRingPart, &Desc))) {
			return E_FAIL;
		}
		RegisterEffectParts(0.f, Desc.LoadedDesc.Info.fMaximumTime, m_pRingPart);
	}
	for (int i = 0; i < 8; ++i)
	{
		_float fRadian = i * (XM_2PI) / 8.f;

		CEffectParts::EFFECT_PARTS_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { 0.f, (fRadian), 0.f };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.funcOnEnd = [this](CEffectParts* pPart) { StatueEndEvent(pPart); };
		Desc.vTranslation = { -4.f * sinf(fRadian), 0.f, -4.f * cosf(fRadian) };

		Desc.LoadedDesc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[24]));
		Desc.LoadedDesc.Info.fMaximumTime = /*m_fMaximumLifeTime * (62.f / 166.f) + */(m_fMaximumLifeTime * ((85.f - 62.f) / 166.f) * (_float)(i) / 8.f);
		if (FAILED(Add_PartObject<CEffectParts>("statue" + to_string(i), g_iStaticLevel, &m_pStatueParts[i], &Desc))) {
			return E_FAIL;
		}
		RegisterEffectParts((62.f / 166.f), Desc.LoadedDesc.Info.fMaximumTime, m_pStatueParts[i]);

		Desc.LoadedDesc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[03]));
		Desc.funcOnEnd = nullptr;
		if (FAILED(Add_PartObject<CEffectParts>("dash" + to_string(i), g_iStaticLevel, &m_pDashParts[i], &Desc))) {
			return E_FAIL;
		}
		_float fStartTimeRatio = CMyTools::Lerp_f1D((62.f / 166.f), (85.f / 166.f), (_float)i / 8.f);
		RegisterEffectParts(fStartTimeRatio, Desc.LoadedDesc.Info.fMaximumTime, m_pDashParts[i]);
	}
	m_StartList.sort(compare_StartList());
	return S_OK;
}

HRESULT CEffectGroup_Eclipse_Cadenza::Ready_Subparts()
{
	return S_OK;
}

void CEffectGroup_Eclipse_Cadenza::StatueEndEvent(CEffectParts* pPart)
{
	//m_pDashParts[m_iNextStatue]->InitializeEffectPart();
	//m_iNextStatue++;
}

CEffectGroup_Eclipse_Cadenza* CEffectGroup_Eclipse_Cadenza::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CEffectGroup_Eclipse_Cadenza* pInstance = new CEffectGroup_Eclipse_Cadenza(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CEffectGroup_Eclipse_Cadenza");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CEffectGroup_Eclipse_Cadenza::Clone(void* pArg, CGameObject* pOwner)
{
	CEffectGroup_Eclipse_Cadenza* pInstance = new CEffectGroup_Eclipse_Cadenza(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CEffectGroup_Eclipse_Cadenza");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CEffectGroup_Eclipse_Cadenza::Free()
{
	for (auto& Pair : m_PartObjects) {
		Pair.second->Set_Dead();
	}

	__super::Free();

	SAFE_RELEASE(m_pCirclePart);
	SAFE_RELEASE(m_pRingPart);
	for (int i = 0; i < 8; ++i) {
		SAFE_RELEASE(m_pStatueParts[i]);
		SAFE_RELEASE(m_pDashParts[i]);
	}
}

void CEffectGroup_Eclipse_Cadenza::Describe_Entity()
{
}