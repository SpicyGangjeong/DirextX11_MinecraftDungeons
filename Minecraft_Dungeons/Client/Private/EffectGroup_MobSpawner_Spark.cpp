#include "pch.h"
#include "EffectGroup_MobSpawner_Spark.h"
#include "EffectParts.h"
#include "ParticlePart.h"
#include "InfoInstance.h"

CEffectGroup_MobSpawner_Spark::CEffectGroup_MobSpawner_Spark(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CEffectGroup{ pDevice, pContext }
{
}

CEffectGroup_MobSpawner_Spark::CEffectGroup_MobSpawner_Spark(const CEffectGroup_MobSpawner_Spark& rhs)
	: CEffectGroup(rhs)
{
}

HRESULT CEffectGroup_MobSpawner_Spark::Initialize_Prototype()
{
	m_iClippingTextureIndex = m_pGameInstance->Get_FileNamesIndex(TEXT("Clipping"), "00Masking.png");
	m_iDisolvingTextureIndex = m_pGameInstance->Get_FileNamesIndex(TEXT("Disolving"), "None.png");
	return S_OK;
}
HRESULT CEffectGroup_MobSpawner_Spark::Initialize(void* pArg)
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

HRESULT CEffectGroup_MobSpawner_Spark::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}

	return S_OK;
}

void CEffectGroup_MobSpawner_Spark::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CEffectGroup_MobSpawner_Spark::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);
}

void CEffectGroup_MobSpawner_Spark::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
}

HRESULT CEffectGroup_MobSpawner_Spark::Ready_PartObjects()
{
	{
		CParticlePart::PARTICLEPART_DESC ParticleDesc{};
		ParticleDesc.pParentTransform = m_pTransformCom;
		ParticleDesc.pParticleDesc = m_pGameInstance->Find_Particle(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szParticleVariation[2]));
		ParticleDesc.vDeltaUV = { 1.f, 1.f };
		ParticleDesc.pIndexU = nullptr;
		ParticleDesc.pIndexV = nullptr;
		if (FAILED(Add_PartObject<CParticlePart>("Spark", g_iStaticLevel, &m_pSparkPart, &ParticleDesc))) {
			return E_FAIL;
		}
	}
	m_StartList.sort(compare_StartList());
	return S_OK;
}

HRESULT CEffectGroup_MobSpawner_Spark::Ready_Subparts()
{
	return S_OK;
}

void CEffectGroup_MobSpawner_Spark::Additional_BlendingShaderResources(CEffectParts* pPart)
{
	CShader* pShader = pPart->Find_Component<CShader>("Main_CShader");
	m_pClippingTextureCom->Bind_ShaderResource(pShader, "g_ClippingTexture", m_iClippingTextureIndex);

	_float2 vClipBoxInfo = { 1.f, 0.25f };
	pShader->Bind_RawValue("g_vClipBoxSize", &vClipBoxInfo, sizeof(_float2));

	vClipBoxInfo = { 0.f, CMyTools::Lerp_f1D(0.f, 0.75f, pPart->Get_ProgressRatio()) };
	pShader->Bind_RawValue("g_vClipBoxLTPos", &vClipBoxInfo, sizeof(_float2));
}

CEffectGroup_MobSpawner_Spark* CEffectGroup_MobSpawner_Spark::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CEffectGroup_MobSpawner_Spark* pInstance = new CEffectGroup_MobSpawner_Spark(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CEffectGroup_MobSpawner_Spark");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CEffectGroup_MobSpawner_Spark::Clone(void* pArg, CGameObject* pOwner)
{
	CEffectGroup_MobSpawner_Spark* pInstance = new CEffectGroup_MobSpawner_Spark(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CEffectGroup_MobSpawner_Spark");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CEffectGroup_MobSpawner_Spark::Free()
{
	for (auto& Pair : m_PartObjects) {
		Pair.second->Set_Dead();
	}

	__super::Free();

	SAFE_RELEASE(m_pSparkPart);
}

void CEffectGroup_MobSpawner_Spark::Describe_Entity()
{
}