#include "pch.h"
#include "EffectGroup_SilentSmasher.h"
#include "EffectParts.h"
#include "InfoInstance.h"

CEffectGroup_SilentSmasher::CEffectGroup_SilentSmasher(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CEffectGroup{ pDevice, pContext }
{
}

CEffectGroup_SilentSmasher::CEffectGroup_SilentSmasher(const CEffectGroup_SilentSmasher& rhs)
	: CEffectGroup(rhs)
{
}

HRESULT CEffectGroup_SilentSmasher::Initialize_Prototype()
{
	m_iClippingTextureIndex = m_pGameInstance->Get_FileNamesIndex(TEXT("Clipping"), "00Masking.png");
	return S_OK;
}
HRESULT CEffectGroup_SilentSmasher::Initialize(void* pArg)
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

HRESULT CEffectGroup_SilentSmasher::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}
	return S_OK;
}

void CEffectGroup_SilentSmasher::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CEffectGroup_SilentSmasher::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);
}

void CEffectGroup_SilentSmasher::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
}

HRESULT CEffectGroup_SilentSmasher::Ready_PartObjects()
{
	{
		CEffectParts::EFFECT_PARTS_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.vTranslation = { };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.funcOnEnd = nullptr;
		Desc.LoadedDesc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[17]));
		Desc.LoadedDesc.Info.fMaximumTime = m_fMaximumLifeTime;
		if (FAILED(Add_PartObject<CEffectParts>("Trail", g_iStaticLevel, &m_pTrailPart, &Desc))) {
			return E_FAIL;
		}
		RegisterEffectParts(0.f, Desc.LoadedDesc.Info.fMaximumTime, m_pTrailPart);
	}
	m_StartList.sort(compare_StartList());
	return S_OK;
}

HRESULT CEffectGroup_SilentSmasher::Ready_Subparts()
{
	return S_OK;
}


CEffectGroup_SilentSmasher* CEffectGroup_SilentSmasher::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CEffectGroup_SilentSmasher* pInstance = new CEffectGroup_SilentSmasher(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CEffectGroup_SilentSmasher");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CEffectGroup_SilentSmasher::Clone(void* pArg, CGameObject* pOwner)
{
	CEffectGroup_SilentSmasher* pInstance = new CEffectGroup_SilentSmasher(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CEffectGroup_SilentSmasher");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CEffectGroup_SilentSmasher::Free()
{
	for (auto& Pair : m_PartObjects) {
		Pair.second->Set_Dead();
	}

	__super::Free();

	SAFE_RELEASE(m_pTrailPart);
}

void CEffectGroup_SilentSmasher::Describe_Entity()
{
}