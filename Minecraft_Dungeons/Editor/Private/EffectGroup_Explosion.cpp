#include "pch.h"
#include "EffectGroup_Explosion.h"
#include "EffectParts.h"
#include "InfoInstance.h"

CEffectGroup_Explosion::CEffectGroup_Explosion(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CEffectGroup{ pDevice, pContext }
{
}

CEffectGroup_Explosion::CEffectGroup_Explosion(const CEffectGroup_Explosion& rhs)
	: CEffectGroup(rhs)
{
}

HRESULT CEffectGroup_Explosion::Initialize_Prototype()
{
	m_iClippingTextureIndex = m_pGameInstance->Get_FileNamesIndex(TEXT("Clipping"), "00Masking.png");
	m_iDisolvingTextureIndex = m_pGameInstance->Get_FileNamesIndex(TEXT("Disolving"), "fx_d_noise_012.png");
	return S_OK;
}
HRESULT CEffectGroup_Explosion::Initialize(void* pArg)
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

HRESULT CEffectGroup_Explosion::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}
	return S_OK;
}

void CEffectGroup_Explosion::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CEffectGroup_Explosion::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);
}

void CEffectGroup_Explosion::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
}

HRESULT CEffectGroup_Explosion::Ready_PartObjects()
{
	{
		CEffectParts::EFFECT_PARTS_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.vTranslation = { };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.funcOnEnd = nullptr;
		Desc.LoadedDesc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[28]));
		Desc.LoadedDesc.Info.fMaximumTime = m_fMaximumLifeTime;
		if (FAILED(Add_PartObject<CEffectParts>("Sphere", g_iStaticLevel, &m_pSphereParts, &Desc))) {
			return E_FAIL;
		}
		RegisterEffectParts(0.f, Desc.LoadedDesc.Info.fMaximumTime, m_pSphereParts);
	}
	{
		CEffectParts::EFFECT_PARTS_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.vTranslation = { };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.funcOnEnd = nullptr;
		Desc.LoadedDesc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[27]));
		Desc.LoadedDesc.Info.fMaximumTime = (XM_2PI / m_pTransformCom->Get_RotationSpeed()) / m_fMaximumLifeTime;
		Desc.LoadedDesc.Info.fAccumulatedTime = m_pGameInstance->Random_Float(0.f, Desc.LoadedDesc.Info.fMaximumTime);
		if (FAILED(Add_PartObject<CEffectParts>("Cube", g_iStaticLevel, &m_pCubePart, &Desc))) {
			return E_FAIL;
		}
		RegisterEffectParts(0.f, Desc.LoadedDesc.Info.fMaximumTime, m_pCubePart);
	}
	m_StartList.sort(compare_StartList());
	return S_OK;
}

HRESULT CEffectGroup_Explosion::Ready_Subparts()
{
	return S_OK;
}

void CEffectGroup_Explosion::TrailReappearEvent(class CEffectParts* pEndedPart)
{
	pEndedPart->InitializeEffectPart();
	CTransform* pTransform = pEndedPart->Find_Component<CTransform>("Main_CTransform");
	pTransform->Rotation(m_pGameInstance->Random_Float(0, XM_2PI), m_pGameInstance->Random_Float(0, XM_2PI), m_pGameInstance->Random_Float(0, XM_2PI));
}

void CEffectGroup_Explosion::TraceReappearEvent(CEffectParts* pEndedPart)
{
	if (m_fRatio < (18.f / 42.f) || (m_fRatio >= (26.f / 42.f) && m_fRatio <= (38.f / 42.f))) {
		pEndedPart->InitializeEffectPart();
		CTransform* pTransform = pEndedPart->Find_Component<CTransform>("Main_CTransform");
		_float fDistance = 0.75f;
		_float4 vPosition = { m_pGameInstance->Random_Float(-fDistance, fDistance), m_pGameInstance->Random_Float(-fDistance, fDistance), m_pGameInstance->Random_Float(-fDistance, fDistance), 1.f };
		pTransform->Rotation(m_pGameInstance->Random_Float(-XM_1DIV2PI, XM_1DIV2PI), m_pGameInstance->Random_Float(-XM_PI, XM_PI), m_pGameInstance->Random_Float(-XM_1DIV2PI, XM_1DIV2PI));
		pTransform->Set_State(STATE::POSITION, XMLoadFloat4(&vPosition));
	}
}

CEffectGroup_Explosion* CEffectGroup_Explosion::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CEffectGroup_Explosion* pInstance = new CEffectGroup_Explosion(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CEffectGroup_Explosion");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CEffectGroup_Explosion::Clone(void* pArg, CGameObject* pOwner)
{
	CEffectGroup_Explosion* pInstance = new CEffectGroup_Explosion(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CEffectGroup_Explosion");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CEffectGroup_Explosion::Free()
{
	for (auto& Pair : m_PartObjects) {
		Pair.second->Set_Dead();
	}

	__super::Free();

	SAFE_RELEASE(m_pCubePart);
	SAFE_RELEASE(m_pSphereParts);
}

void CEffectGroup_Explosion::Describe_Entity()
{
}