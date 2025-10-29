#include "pch.h"
#include "EffectGroup_FireBlock.h"
#include "EffectParts.h"
#include "ParticlePart.h"
#include "InfoInstance.h"

CEffectGroup_FireBlock::CEffectGroup_FireBlock(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CEffectGroup_FireBlock::CEffectGroup_FireBlock(const CEffectGroup_FireBlock& rhs)
	: CGameObject(rhs)
{
}

HRESULT CEffectGroup_FireBlock::Initialize_Prototype()
{
	return S_OK;
}
HRESULT CEffectGroup_FireBlock::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(nullptr))) {
		return E_FAIL;
	}

	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}
	m_fDeltaU = 0.f;
	m_fDeltaV = 0.03125f;
	return S_OK;
}

HRESULT CEffectGroup_FireBlock::Ready_Components(void* pArg)
{
	CTransform::TRANSFORM_DESC Desc{};
	Desc.fRotationPerSec = XMConvertToRadians(180.0f);
	Desc.fSpeedPerSec = 10.f;
	Desc.fRadius = 30.f;

	if (FAILED(__super::Ready_Components(&Desc))) {
		return E_FAIL;
	}

	/* Com_Shader */
	if (FAILED(Add_Component<CShader>("Main_CShader", g_iStaticLevel,
		&m_pShaderCom,
		m_pGameInstance->Find_Shader_Effects(FX_MESH)))) {
		return E_FAIL;
	}
	/* Com_Model */
	if (FAILED(Add_Component<CModel>("Main_CModel", g_iStaticLevel,
		&m_pModelCom,
		m_pGameInstance->Find_Model_Desc(TEXT("Desc_FireBlock_Delexe"))))) {
		return E_FAIL;
	}

	m_pGameInstance->Load_SRV("../Bin/Resources/Models/FireMesh/T_FireBlock1x1.png", &m_pFireTextureCom);
	return S_OK;
}

void CEffectGroup_FireBlock::Priority_Update(_float fTimeDelta)
{
}

void CEffectGroup_FireBlock::Update(_float fTimeDelta)
{
}

void CEffectGroup_FireBlock::Late_Update(_float fTimeDelta)
{
	_float4 vPos = {};
	XMStoreFloat4(&vPos, m_pTransformCom->Get_State(STATE::POSITION));
	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this, vPos, m_pTransformCom->Get_Radius());
}

HRESULT CEffectGroup_FireBlock::Render()
{
	if (FAILED(Bind_ShaderResources())) {
		return E_FAIL;
	}
	if(FAILED(m_pShaderCom->Bind_SRV("g_DiffuseTexture", m_pFireTextureCom)))
	{
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Begin(ENUM_CLASS(SHADER_PASS_MESH::EFFECT_ALPHABLEND_UVMOVE)))) {
		return E_FAIL;
	}
	if (FAILED(m_pModelCom->Render(0))) {
		return E_FAIL;
	}

	m_iIndexV++;
	if (m_iIndexV >= 32)
	{
		m_iIndexV = 0;
	}

	return S_OK;
}

HRESULT CEffectGroup_FireBlock::Render_Blur()
{
	Render();
	return S_OK;
}

CEffectGroup_FireBlock* CEffectGroup_FireBlock::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CEffectGroup_FireBlock* pInstance = new CEffectGroup_FireBlock(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CEffectGroup_FireBlock");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CEffectGroup_FireBlock::Clone(void* pArg, CGameObject* pOwner)
{
	CEffectGroup_FireBlock* pInstance = new CEffectGroup_FireBlock(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CEffectGroup_FireBlock");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CEffectGroup_FireBlock::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pModelCom);
	SAFE_RELEASE(m_pShaderCom);
}

void CEffectGroup_FireBlock::Describe_Entity()
{
}

HRESULT CEffectGroup_FireBlock::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_matWorld")))
	{
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_Matrix("g_matView", m_pGameInstance->Get_Transform_Float4x4(D3DTS::VIEW))))
	{
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_Matrix("g_matProj", m_pGameInstance->Get_Transform_Float4x4(D3DTS::PROJ))))
	{
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fDeltaU", &m_fDeltaU, sizeof(_float))))
	{
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fDeltaV", &m_fDeltaV, sizeof(_float))))
	{
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_iIndexU", &m_iIndexU, sizeof(_uint))))
	{
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_iIndexV", &m_iIndexV, sizeof(_uint))))
	{
		return E_FAIL;
	}
	return S_OK;
}
