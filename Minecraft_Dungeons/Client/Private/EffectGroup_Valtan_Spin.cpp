#include "pch.h"
#include "EffectGroup_Valtan_Spin.h"
#include "EffectParts.h"
#include "InfoInstance.h"

CEffectGroup_Valtan_Spin::CEffectGroup_Valtan_Spin(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CEffectGroup{ pDevice, pContext }
{
}

CEffectGroup_Valtan_Spin::CEffectGroup_Valtan_Spin(const CEffectGroup_Valtan_Spin& rhs)
	: CEffectGroup(rhs)
{
}

HRESULT CEffectGroup_Valtan_Spin::Initialize_Prototype()
{
	m_iClippingTextureIndex = m_pGameInstance->Get_FileNamesIndex(TEXT("Clipping"), "00Masking.png");
	m_iDisolvingTextureIndex = m_pGameInstance->Get_FileNamesIndex(TEXT("Disolving"), "None.png");
	return S_OK;
}
HRESULT CEffectGroup_Valtan_Spin::Initialize(void* pArg)
{
	SAFE_ADDREF(m_pOwner);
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

HRESULT CEffectGroup_Valtan_Spin::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}
	return S_OK;
}

void CEffectGroup_Valtan_Spin::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CEffectGroup_Valtan_Spin::Update(_float fTimeDelta)
{
	m_pTransformCom->Set_State(STATE::POSITION, m_pOwner->Find_Component<CTransform>("Main_CTransform")->Get_State(STATE::POSITION) + XMVectorSet(0.f, 3.f, 0.f, 0.f));
	__super::Update(fTimeDelta);
}

void CEffectGroup_Valtan_Spin::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
}

HRESULT CEffectGroup_Valtan_Spin::Ready_PartObjects()
{
	{
		CEffectParts::EFFECT_PARTS_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.vTranslation = { };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.funcOnEnd = nullptr;
		Desc.LoadedDesc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[29]));
		Desc.LoadedDesc.Info.fMaximumTime = m_fAnimDuration;
		if (FAILED(Add_PartObject<CEffectParts>("Trail", g_iStaticLevel, &m_pTrailPart, &Desc))) {
			return E_FAIL;
		}
		RegisterEffectParts(0.f, Desc.LoadedDesc.Info.fMaximumTime, m_pTrailPart);
	}
	m_StartList.sort(compare_StartList());
	return S_OK;
}

HRESULT CEffectGroup_Valtan_Spin::Ready_Subparts()
{
	return S_OK;
}

CEffectGroup_Valtan_Spin* CEffectGroup_Valtan_Spin::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CEffectGroup_Valtan_Spin* pInstance = new CEffectGroup_Valtan_Spin(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CEffectGroup_Valtan_Spin");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CEffectGroup_Valtan_Spin::Clone(void* pArg, CGameObject* pOwner)
{
	CEffectGroup_Valtan_Spin* pInstance = new CEffectGroup_Valtan_Spin(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CEffectGroup_Valtan_Spin");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CEffectGroup_Valtan_Spin::Free()
{
	for (auto& Pair : m_PartObjects) {
		Pair.second->Set_Dead();
	}

	__super::Free();

	SAFE_RELEASE(m_pOwner);
	SAFE_RELEASE(m_pTrailPart);
}

void CEffectGroup_Valtan_Spin::Describe_Entity()
{
}