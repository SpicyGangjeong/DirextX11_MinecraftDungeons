#include "pch.h"
#include "EffectGroup_DanceofFury.h"
#include "EffectParts.h"
#include "Information.h"

CEffectGroup_DanceofFury::CEffectGroup_DanceofFury(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CEffectGroup{ pDevice, pContext }
{
}

CEffectGroup_DanceofFury::CEffectGroup_DanceofFury(const CEffectGroup_DanceofFury& rhs)
	: CEffectGroup(rhs)
{
}

HRESULT CEffectGroup_DanceofFury::Initialize_Prototype()
{
	m_iClippingTextureIndex = m_pGameInstance->Get_FileNamesIndex(TEXT("Clipping"), "00Masking.png");
	return S_OK;
}
HRESULT CEffectGroup_DanceofFury::Initialize(void* pArg)
{
	CTransform::TRANSFORM_DESC Desc{};
	Desc.fRotationPerSec = XMConvertToRadians(180.0f);
	Desc.fSpeedPerSec = 10.f;

	m_fAccumulatedTime = 0.f;
	m_fMaximumLifeTime = 0.f;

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

HRESULT CEffectGroup_DanceofFury::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}
	return S_OK;
}

void CEffectGroup_DanceofFury::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CEffectGroup_DanceofFury::Update(_float fTimeDelta)
{
	for (int i = 0; i < 4; ++i) {
		CTransform* pTransform = m_pTrailParts[i]->Find_Component<CTransform>("Main_CTransform");
		pTransform->Turn(pTransform->Get_State(STATE::UP), fTimeDelta * 15.f);
	}
	if ((m_fAccumulatedTime / m_fMaximumLifeTime) >= 0.85f) {
		for (int i = 0; i < 3; ++i) {
			m_pTraceParts[i]->Set_Visible(true);
		}
	}
	__super::Update(fTimeDelta);
}

void CEffectGroup_DanceofFury::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
}

HRESULT CEffectGroup_DanceofFury::Ready_PartObjects()
{
	{
		CEffectParts::EffectParts_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.vTranslation = { };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.Desc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInformation::GetInstance()->m_szEffectVariation[12]));
		if (FAILED(Add_PartObject<CEffectParts>("Sphere", g_iStaticLevel, &m_pSphereParts, &Desc))) {
			return E_FAIL;
		}
		Update_MaximumLifeTime(Desc.Desc.Info.fMaximumTime);
	}
	for (int i =0; i< 4; ++i)
	{
		CEffectParts::EffectParts_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { m_pGameInstance->Random_Float(0.f, XM_2PI), m_pGameInstance->Random_Float(0.f, XM_2PI), m_pGameInstance->Random_Float(0.f, XM_2PI) };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.vTranslation = { };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.Desc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInformation::GetInstance()->m_szEffectVariation[11]));
		Desc.Desc.Info.fMaximumTime = (XM_2PI / m_pTransformCom->Get_RotationSpeed()) / m_fMaximumLifeTime;
		if (FAILED(Add_PartObject<CEffectParts>("Trail" + to_string(i), g_iStaticLevel, &m_pTrailParts[i], &Desc))) {
			return E_FAIL;
		}
		m_pTrailParts[i]->Set_Visible(true);
		m_pTrailParts[i]->Set_AccumulatedTime(m_pGameInstance->Random_Float(0.f, Desc.Desc.Info.fMaximumTime));
		m_pTrailParts[i]->Set_EndEvent([this](CEffectParts* pPart) { TrailReappearEvent(pPart); });
		Update_MaximumLifeTime(Desc.Desc.Info.fMaximumTime);
	}
	for (int i =0; i< 3; ++i)
	{
		CEffectParts::EffectParts_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		_float fDistance = 0.75f;
		Desc.vTranslation = { m_pGameInstance->Random_Float(-fDistance, fDistance), m_pGameInstance->Random_Float(-fDistance, fDistance), m_pGameInstance->Random_Float(-fDistance, fDistance) };
		Desc.vRadian = { m_pGameInstance->Random_Float(-XM_1DIV2PI, XM_1DIV2PI), m_pGameInstance->Random_Float(-XM_PI, XM_PI), m_pGameInstance->Random_Float(-XM_1DIV2PI, XM_1DIV2PI) };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.Desc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInformation::GetInstance()->m_szEffectVariation[13]));
		Desc.Desc.Info.fMaximumTime = (XM_PIDIV4 / m_pTransformCom->Get_RotationSpeed()) / m_fMaximumLifeTime;
		if (FAILED(Add_PartObject<CEffectParts>("Trace" + to_string(i), g_iStaticLevel, &m_pTraceParts[i], &Desc))) {
			return E_FAIL;
		}
		m_pTraceParts[i]->Set_Visible(true);
		m_pTraceParts[i]->Set_AccumulatedTime(m_pGameInstance->Random_Float(0.f, Desc.Desc.Info.fMaximumTime));
		m_pTraceParts[i]->Set_EndEvent([this](CEffectParts* pPart) { TraceReappearEvent(pPart); });
		Update_MaximumLifeTime(Desc.Desc.Info.fMaximumTime);
	}
	return S_OK;
}

HRESULT CEffectGroup_DanceofFury::Ready_Subparts()
{
	return S_OK;
}

void CEffectGroup_DanceofFury::TrailReappearEvent(class CEffectParts* pEndedPart)
{
	pEndedPart->InitializeEffectPart();
	CTransform* pTransform = pEndedPart->Find_Component<CTransform>("Main_CTransform");
	pTransform->Rotation(m_pGameInstance->Random_Float(0, XM_2PI), m_pGameInstance->Random_Float(0, XM_2PI), m_pGameInstance->Random_Float(0, XM_2PI));
}

void CEffectGroup_DanceofFury::TraceReappearEvent(CEffectParts* pEndedPart)
{
	_float fRatio = (m_fAccumulatedTime / m_fMaximumLifeTime);
	if (fRatio < 0.5f || fRatio >= 0.85f) {
		pEndedPart->InitializeEffectPart();
		CTransform* pTransform = pEndedPart->Find_Component<CTransform>("Main_CTransform");
		_float fDistance = 0.75f;
		_float3 vPosition = { m_pGameInstance->Random_Float(-fDistance, fDistance), m_pGameInstance->Random_Float(-fDistance, fDistance), m_pGameInstance->Random_Float(-fDistance, fDistance) };
		pTransform->Rotation(m_pGameInstance->Random_Float(-XM_1DIV2PI, XM_1DIV2PI), m_pGameInstance->Random_Float(-XM_PI, XM_PI), m_pGameInstance->Random_Float(-XM_1DIV2PI, XM_1DIV2PI));
		pTransform->Set_State(STATE::POSITION, m_pTransformCom->Get_State(STATE::POSITION) + XMLoadFloat3(&vPosition));
	}
}

CEffectGroup_DanceofFury* CEffectGroup_DanceofFury::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CEffectGroup_DanceofFury* pInstance = new CEffectGroup_DanceofFury(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CEffectGroup_DanceofFury");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CEffectGroup_DanceofFury::Clone(void* pArg, CGameObject* pOwner)
{
	CEffectGroup_DanceofFury* pInstance = new CEffectGroup_DanceofFury(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CEffectGroup_DanceofFury");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CEffectGroup_DanceofFury::Free()
{
	for (auto& Pair : m_PartObjects) {
		Pair.second->Set_Dead();
	}

	__super::Free();
	for (int i = 0; i < 4; ++i) {
		SAFE_RELEASE(m_pTrailParts[i]);
	}
	for (int i = 0; i < 3; ++i) {
		SAFE_RELEASE(m_pTraceParts[i]);
	}
	SAFE_RELEASE(m_pSphereParts);
}

void CEffectGroup_DanceofFury::Describe_Entity()
{
}