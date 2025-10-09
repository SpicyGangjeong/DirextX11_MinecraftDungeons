#include "pch.h"
#include "EffectGroup.h"
#include "EffectParts.h"
#include "Information.h"

CEffectGroup::CEffectGroup(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CContainerObject{ pDevice, pContext }
{
}

CEffectGroup::CEffectGroup(const CEffectGroup& Prototype)
	: CContainerObject{ Prototype }
{
}

HRESULT CEffectGroup::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CEffectGroup::Initialize(void* pArg)
{
	CTransform::TRANSFORM_DESC Desc{};
	Desc.fRotationPerSec = XMConvertToRadians(180.0f);
	Desc.fSpeedPerSec = 10.f;

	m_iCollisionID = ENUM_CLASS(COLLIDABLEOBJECT::NOCOLLIDE);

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

HRESULT CEffectGroup::Ready_Components(void* pArg)
{
	return S_OK;
}

void CEffectGroup::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CEffectGroup::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);
}

void CEffectGroup::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
}

HRESULT CEffectGroup::Render()
{
	return S_OK;
}

void CEffectGroup::OnCollision(CGameObject* pOther)
{
}
void CEffectGroup::OnHit(CGameObject* pOther, CGameObject* pCaller)
{
}

HRESULT CEffectGroup::Ready_PartObjects()
{
	{
		CEffectParts::EffectParts_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.vTranslation = { };
		Desc.pDesc = m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInformation::GetInstance()->m_szEffectVariation[0]));
		if (nullptr == Desc.pDesc) {
			return E_FAIL;
		}
		if (FAILED(Add_PartObject<CEffectParts>("Circle_Purple", g_iStaticLevel, &m_pCirclePurplePart, &Desc))) {
			return E_FAIL;
		}
	}
	{
		CEffectParts::EffectParts_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.vTranslation = { };
		Desc.pDesc = m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInformation::GetInstance()->m_szEffectVariation[1]));
		if (nullptr == Desc.pDesc) {
			return E_FAIL;
		}
		if (FAILED(Add_PartObject<CEffectParts>("Circle_White", g_iStaticLevel, &m_pCircleWhitePart, &Desc))) {
			return E_FAIL;
		}
	}
	{
		CEffectParts::EffectParts_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.vTranslation = { };
		Desc.pDesc = m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInformation::GetInstance()->m_szEffectVariation[2]));
		if (nullptr == Desc.pDesc) {
			return E_FAIL;
		}
		if (FAILED(Add_PartObject<CEffectParts>("Dagger", g_iStaticLevel, &m_pDaggerPart, &Desc))) {
			return E_FAIL;
		}
	}
	{
		CEffectParts::EffectParts_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.vRadian = { };
		Desc.vScale = { 1.f, 1.f, 1.f };
		Desc.vTranslation = { };
		Desc.pDesc = m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInformation::GetInstance()->m_szEffectVariation[3]));
		if (nullptr == Desc.pDesc) {
			return E_FAIL;
		}
		if (FAILED(Add_PartObject<CEffectParts>("SHADOW", g_iStaticLevel, &m_pShadowPart, &Desc))) {
			return E_FAIL;
		}
	}
	return S_OK;
}

HRESULT CEffectGroup::Ready_Subparts()
{
	return S_OK;
}

CEffectGroup* CEffectGroup::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CEffectGroup* pInstance = new CEffectGroup(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CEffectGroup");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CEffectGroup::Clone(void* pArg, CGameObject* pOwner)
{
	CEffectGroup* pInstance = new CEffectGroup(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CEffectGroup");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CEffectGroup::Free()
{
	for (auto& Pair : m_PartObjects) {
		Pair.second->Set_Dead();
	}

	__super::Free();

	SAFE_RELEASE(m_pDaggerPart);
	SAFE_RELEASE(m_pShadowPart);
	SAFE_RELEASE(m_pCirclePurplePart);
	SAFE_RELEASE(m_pCircleWhitePart);
}

HRESULT CEffectGroup::Bind_ShaderResources()
{
	return S_OK;
}

void CEffectGroup::Describe_Entity()
{
}