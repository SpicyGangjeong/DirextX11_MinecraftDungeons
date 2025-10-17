#include "pch.h"
#include "EffectGroup_Nightmare.h"
#include "EffectParts.h"
#include "HitBox.h"
#include "InfoInstance.h"

CEffectGroup_Nightmare::CEffectGroup_Nightmare(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CEffectGroup{ pDevice, pContext }
{
}

CEffectGroup_Nightmare::CEffectGroup_Nightmare(const CEffectGroup_Nightmare& rhs)
	: CEffectGroup(rhs)
{
}

HRESULT CEffectGroup_Nightmare::Initialize_Prototype()
{
	m_iClippingTextureIndex = m_pGameInstance->Get_FileNamesIndex(TEXT("Clipping"), "00Masking.png");
	m_iDisolvingTextureIndex = m_pGameInstance->Get_FileNamesIndex(TEXT("Disolving"), "None.png");
	return S_OK;
}
HRESULT CEffectGroup_Nightmare::Initialize(void* pArg)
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

HRESULT CEffectGroup_Nightmare::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}
	return S_OK;
}

void CEffectGroup_Nightmare::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CEffectGroup_Nightmare::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);
}

void CEffectGroup_Nightmare::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
	if (nullptr != m_pHitBox) {
		if (true == m_pHitBox->isDead()) {
			m_bDead = true;
			SAFE_RELEASE(m_pHitBox);
		}
		else {
			m_pTransformCom->Set_State(STATE::POSITION, m_pHitBox->Find_Component<CTransform>("Main_CTransform")->Get_State(STATE::POSITION));
		}
	}
}

void CEffectGroup_Nightmare::Designate_HitBox(CHitBox* pHitBox)
{
	m_pHitBox = pHitBox;
	SAFE_ADDREF(m_pHitBox);
}

HRESULT CEffectGroup_Nightmare::Ready_PartObjects()
{
	{
		CEffectParts::EFFECT_PARTS_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.vTranslation = { };
		Desc.funcAdditionalBidingResources_AlphaBlend = [this](CEffectParts* pPart) { Additional_BlendingShaderResources(pPart); };
		Desc.funcOnEnd = nullptr;
		Desc.LoadedDesc = *m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[10]));
		Desc.LoadedDesc.Info.fMaximumTime = m_fMaximumLifeTime;
		if (FAILED(Add_PartObject<CEffectParts>("Dagger", g_iStaticLevel, &m_pDaggerPart, &Desc))) {
			return E_FAIL;
		}
		RegisterEffectParts((12.f / 23.f), Desc.LoadedDesc.Info.fMaximumTime, m_pDaggerPart);
	}
	m_StartList.sort(compare_StartList());
	return S_OK;
}

HRESULT CEffectGroup_Nightmare::Ready_Subparts()
{
	return S_OK;
}

CEffectGroup_Nightmare* CEffectGroup_Nightmare::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CEffectGroup_Nightmare* pInstance = new CEffectGroup_Nightmare(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CEffectGroup_Nightmare");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CEffectGroup_Nightmare::Clone(void* pArg, CGameObject* pOwner)
{
	CEffectGroup_Nightmare* pInstance = new CEffectGroup_Nightmare(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CEffectGroup_Nightmare");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CEffectGroup_Nightmare::Free()
{
	for (auto& Pair : m_PartObjects) {
		Pair.second->Set_Dead();
	}

	__super::Free();

	SAFE_RELEASE(m_pHitBox);
	SAFE_RELEASE(m_pDaggerPart);
}

void CEffectGroup_Nightmare::Describe_Entity()
{
}