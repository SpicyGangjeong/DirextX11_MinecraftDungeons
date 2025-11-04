#include "pch.h"
#include "EffectGroup_Razer.h"
#include "EffectParts.h"
#include "InfoInstance.h"

CEffectGroup_Razer::CEffectGroup_Razer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CEffectGroup{ pDevice, pContext }
{
}

CEffectGroup_Razer::CEffectGroup_Razer(const CEffectGroup_Razer& rhs)
	: CEffectGroup(rhs)
{
}

HRESULT CEffectGroup_Razer::Initialize_Prototype()
{
	m_iClippingTextureIndex = m_pGameInstance->Get_FileNamesIndex(TEXT("Clipping"), "fx_d_atypical_118_1_ycl.dds");
	m_iDisolvingTextureIndex = m_pGameInstance->Get_FileNamesIndex(TEXT("Disolving"), "None.dds");
	return S_OK;
}
HRESULT CEffectGroup_Razer::Initialize(void* pArg)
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

HRESULT CEffectGroup_Razer::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}
	return S_OK;
}

void CEffectGroup_Razer::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CEffectGroup_Razer::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);
}

void CEffectGroup_Razer::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
}

HRESULT CEffectGroup_Razer::Ready_PartObjects()
{
	{
		CEffectParts::EFFECT_PARTS_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.vTranslation = { };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.funcOnEnd = nullptr;
		Desc.LoadedDesc.Info.fMaximumTime = m_fMaximumLifeTime;
		Desc.LoadedDesc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[41]));
		if (FAILED(Add_PartObject<CEffectParts>("Trail", g_iStaticLevel, &m_pPillarPart, &Desc))) {
			return E_FAIL;
		}
		RegisterEffectParts(0.f, Desc.LoadedDesc.Info.fMaximumTime, m_pPillarPart);
	}
	m_StartList.sort(compare_StartList());
	return S_OK;
}

HRESULT CEffectGroup_Razer::Ready_Subparts()
{
	return S_OK;
}

void CEffectGroup_Razer::Additional_BlendingShaderResources(CEffectParts* pEndedPart)
{
	CShader* pShader = pEndedPart->Find_Component<CShader>("Main_CShader");
	m_pClippingTextureCom->Bind_ShaderResource(pShader, "g_ClippingTexture", m_iClippingTextureIndex);

	_float2 vClipBoxInfo = { 1.f, 0.125f };
	pShader->Bind_RawValue("g_vClipBoxSize", &vClipBoxInfo, sizeof(_float2));

	vClipBoxInfo = { 0.f, CMyTools::Lerp_f1D(0.25f, 0.875f, pEndedPart->Get_ProgressRatio()) };
	pShader->Bind_RawValue("g_vClipBoxLTPos", &vClipBoxInfo, sizeof(_float2));
}

CEffectGroup_Razer* CEffectGroup_Razer::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CEffectGroup_Razer* pInstance = new CEffectGroup_Razer(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CEffectGroup_Razer");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CEffectGroup_Razer::Clone(void* pArg, CGameObject* pOwner)
{
	CEffectGroup_Razer* pInstance = new CEffectGroup_Razer(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CEffectGroup_Razer");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CEffectGroup_Razer::Free()
{
	for (auto& Pair : m_PartObjects) {
		Pair.second->Set_Dead();
	}

	__super::Free();
	SAFE_RELEASE(m_pPillarPart);
}

void CEffectGroup_Razer::Describe_Entity()
{
}