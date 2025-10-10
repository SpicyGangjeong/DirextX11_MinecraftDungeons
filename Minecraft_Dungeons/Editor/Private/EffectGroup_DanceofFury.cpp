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

HRESULT CEffectGroup_DanceofFury::Initialize(void* pArg)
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

HRESULT CEffectGroup_DanceofFury::Ready_Components(void* pArg)
{
	return S_OK;
}

void CEffectGroup_DanceofFury::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CEffectGroup_DanceofFury::Update(_float fTimeDelta)
{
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
		Desc.pDesc = m_pGameInstance->Find_GamePlay_Effect(CMyTools::ToWstring(CInformation::GetInstance()->m_szEffectVariation[11]));
		if (nullptr == Desc.pDesc) {
			return E_FAIL;
		}
		if (FAILED(Add_PartObject<CEffectParts>("Trail", g_iStaticLevel, &m_pTrailPart, &Desc))) {
			return E_FAIL;
		}
		if (Desc.pDesc->Info.fMaximumTime > m_fMaximumLifeTime) {
			m_fMaximumLifeTime = Desc.pDesc->Info.fMaximumTime;
		}
	}
	return S_OK;
}

HRESULT CEffectGroup_DanceofFury::Ready_Subparts()
{
	return S_OK;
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

	SAFE_RELEASE(m_pTrailPart);
}

void CEffectGroup_DanceofFury::Describe_Entity()
{
}