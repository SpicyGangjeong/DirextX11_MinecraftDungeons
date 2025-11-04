#include "pch.h"
#include "EffectGroup_Valtan_BackBoneGas.h"
#include "EffectParts.h"
#include "ParticlePart.h"
#include "InfoInstance.h"

CEffectGroup_Valtan_BackBoneGas::CEffectGroup_Valtan_BackBoneGas(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CEffectGroup{ pDevice, pContext }
{
}

CEffectGroup_Valtan_BackBoneGas::CEffectGroup_Valtan_BackBoneGas(const CEffectGroup_Valtan_BackBoneGas& rhs)
	: CEffectGroup(rhs)
{
}

HRESULT CEffectGroup_Valtan_BackBoneGas::Initialize_Prototype()
{
	m_iClippingTextureIndex = m_pGameInstance->Get_FileNamesIndex(TEXT("Clipping"), "00Masking.dds");
	m_iDisolvingTextureIndex = m_pGameInstance->Get_FileNamesIndex(TEXT("Disolving"), "None.dds");
	return S_OK;
}
HRESULT CEffectGroup_Valtan_BackBoneGas::Initialize(void* pArg)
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


	return S_OK;
}

HRESULT CEffectGroup_Valtan_BackBoneGas::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}

	return S_OK;
}

void CEffectGroup_Valtan_BackBoneGas::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CEffectGroup_Valtan_BackBoneGas::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);
}

void CEffectGroup_Valtan_BackBoneGas::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
}

HRESULT CEffectGroup_Valtan_BackBoneGas::Ready_PartObjects()
{
	{
		CParticlePart::PARTICLEPART_DESC ParticleDesc{};
		ParticleDesc.pParentTransform = m_pTransformCom;
		ParticleDesc.pParticleDesc = m_pGameInstance->Find_Particle(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szParticleVariation[6]));
		ParticleDesc.vDeltaUV = { 1.f, 1.f };
		ParticleDesc.pIndexU = nullptr;
		ParticleDesc.pIndexV = nullptr;
		if (FAILED(Add_PartObject<CParticlePart>("Gas", g_iStaticLevel, &m_pGasPart, &ParticleDesc))) {
			return E_FAIL;
		}
	}
	{
		CParticlePart::PARTICLEPART_DESC ParticleDesc{};
		ParticleDesc.pParentTransform = m_pTransformCom;
		ParticleDesc.pParticleDesc = m_pGameInstance->Find_Particle(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szParticleVariation[7]));
		ParticleDesc.vDeltaUV = { 1.f, 1.f };
		ParticleDesc.pIndexU = nullptr;
		ParticleDesc.pIndexV = nullptr;
		if (FAILED(Add_PartObject<CParticlePart>("Light", g_iStaticLevel, &m_pLightPart, &ParticleDesc))) {
			return E_FAIL;
		}
	}
	m_StartList.sort(compare_StartList());
	return S_OK;
}

void CEffectGroup_Valtan_BackBoneGas::Additional_BlendingShaderResources(CEffectParts* pPart)
{
	CShader* pShader = pPart->Find_Component<CShader>("Main_CShader");
	m_pClippingTextureCom->Bind_ShaderResource(pShader, "g_ClippingTexture", m_iClippingTextureIndex);

	_float2 vClipBoxInfo = { 1.f, 0.25f };
	pShader->Bind_RawValue("g_vClipBoxSize", &vClipBoxInfo, sizeof(_float2));

	vClipBoxInfo = { 0.f, CMyTools::Lerp_f1D(0.f, 0.75f, pPart->Get_ProgressRatio()) };
	pShader->Bind_RawValue("g_vClipBoxLTPos", &vClipBoxInfo, sizeof(_float2));
}

CEffectGroup_Valtan_BackBoneGas* CEffectGroup_Valtan_BackBoneGas::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CEffectGroup_Valtan_BackBoneGas* pInstance = new CEffectGroup_Valtan_BackBoneGas(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CEffectGroup_Valtan_BackBoneGas");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CEffectGroup_Valtan_BackBoneGas::Clone(void* pArg, CGameObject* pOwner)
{
	CEffectGroup_Valtan_BackBoneGas* pInstance = new CEffectGroup_Valtan_BackBoneGas(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CEffectGroup_Valtan_BackBoneGas");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CEffectGroup_Valtan_BackBoneGas::Free()
{
	for (auto& Pair : m_PartObjects) {
		Pair.second->Set_Dead();
	}

	__super::Free();

	SAFE_RELEASE(m_pGasPart);
	SAFE_RELEASE(m_pLightPart);
}

void CEffectGroup_Valtan_BackBoneGas::Describe_Entity()
{
}