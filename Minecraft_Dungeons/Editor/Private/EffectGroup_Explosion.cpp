#include "pch.h"
#include "EffectGroup_Explosion.h"
#include "EffectParts.h"
#include "InfoInstance.h"
#include "ParticlePart.h"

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
	m_iClippingTextureIndex = m_pGameInstance->Get_FileNamesIndex(TEXT("Clipping"), "00Masking.dds");
	m_iDisolvingTextureIndex = m_pGameInstance->Get_FileNamesIndex(TEXT("Disolving"), "fx_d_noise_012.dds");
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

	m_fAccumulatedTime += fTimeDelta;

	for (int i = 0; i < 10; ++i) {
		_vector vDir = XMLoadFloat3(&m_vInitialDirection[i]) * (m_fMaximumLifeTime - m_fAccumulatedTime);
		CTransform* pTransform = m_pDebris[i]->Find_Component<CTransform>("Main_CTransform");
		pTransform->Set_State(STATE::POSITION, pTransform->Get_State(STATE::POSITION) + vDir);
	}
}

void CEffectGroup_Explosion::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
}

HRESULT CEffectGroup_Explosion::Ready_PartObjects()
{
	_float fUpY = 0.8f;
	for (int i = 0; i < 10; ++i) {
		_float theta = XM_2PI * (_float)i / (_float)10;
		_float fSin, fCos; XMScalarSinCos(&fSin, &fCos, theta);

		XMVECTOR dir = XMVector3Normalize(XMVectorSet(fCos, fUpY, fSin, 0.f));
		XMStoreFloat3(&m_vInitialDirection[i], dir);
	}
	for (int i = 0; i < 10; ++i)
	{
		CEffectParts::EFFECT_PARTS_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { m_pGameInstance->Random_Float(0.f, XM_2PI),m_pGameInstance->Random_Float(0.f, XM_2PI),m_pGameInstance->Random_Float(0.f, XM_2PI) };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.vTranslation = { };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.funcOnEnd = nullptr;
		Desc.LoadedDesc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[27]));
		
		Desc.LoadedDesc.Info.fMaximumTime = (XM_2PI / m_pTransformCom->Get_RotationSpeed()) / m_fMaximumLifeTime;
		Desc.LoadedDesc.Info.fAccumulatedTime = m_pGameInstance->Random_Float(0.f, Desc.LoadedDesc.Info.fMaximumTime);

		if (FAILED(Add_PartObject<CEffectParts>("debris" + to_string(i), g_iStaticLevel, &m_pDebris[i], &Desc))) {
			return E_FAIL;
		}

		RegisterEffectParts(0.f, Desc.LoadedDesc.Info.fMaximumTime, m_pDebris[i]);
	}
	{
		CEffectParts::EFFECT_PARTS_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.vTranslation = { };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.funcOnEnd = nullptr;
		Desc.LoadedDesc.Info.fMaximumTime = m_fMaximumLifeTime;
		Desc.LoadedDesc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[28]));
		if (FAILED(Add_PartObject<CEffectParts>("SPHERE", g_iStaticLevel, &m_pBlurCircle, &Desc))) {
			return E_FAIL;
		}
		RegisterEffectParts(0.f, Desc.LoadedDesc.Info.fMaximumTime, m_pBlurCircle);
	}
	{
		CParticlePart::PARTICLEPART_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.pParticleDesc = m_pGameInstance->Find_Particle(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szParticleVariation[9]));
		Desc.vDeltaUV = { 1.f, 1.f };
		Desc.pIndexU = nullptr;
		Desc.pIndexV = nullptr;
		if (FAILED(Add_PartObject<CParticlePart>("Gas", g_iStaticLevel, &m_pGasPart, &Desc))) {
			return E_FAIL;
		}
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

	if (nullptr != m_pDebris[0]) {
		for (int i = 0; i < 10; ++i) {
			SAFE_RELEASE(m_pDebris[i]);
		}
	}
	SAFE_RELEASE(m_pGasPart);
	SAFE_RELEASE(m_pBlurCircle);
}

void CEffectGroup_Explosion::Describe_Entity()
{
}