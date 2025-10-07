#include "pch.h"
#include "EffectObject.h"
#include "GameInstance.h"

CEffectObject::CEffectObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CGameObject(pDevice, pContext)
{

}
CEffectObject::CEffectObject(const CEffectObject& rhs)
	:CGameObject(rhs)
{

}

void CEffectObject::Priority_Update(_float fTimeDelta)
{

}
void CEffectObject::Update(_float fTimeDelta)
{
	m_fAccumulatedTIme += fTimeDelta;
}
void CEffectObject::Late_Update(_float fTimeDelta)
{
	Describe_Entity();
	_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
	m_pGameInstance->Add_RenderGroup(RENDER::BLEND, this, *vPos, m_pTransformCom->Get_Radius());
}
HRESULT CEffectObject::Render()
{
	if (FAILED(Bind_ShaderResources())) {
		return E_FAIL;
	}
	if (FAILED(m_pDiffuseTextureCom->Bind_ShaderResource(m_pShaderCom, "g_DiffuseTexture", 4))) {
		return E_FAIL;
	}
	if (FAILED(m_pDiffuseTextureCom->Bind_ShaderResource(m_pShaderCom, "g_MaskingTexture", 5))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Begin(4))) {
		return E_FAIL;
	}
	if (FAILED(m_pMeshCom->Bind_Resources())) {
		return E_FAIL;
	}
	if (FAILED(m_pMeshCom->Render())) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CEffectObject::Initialize_Prototype()
{
	return S_OK;
}
HRESULT CEffectObject::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}

	return S_OK;
}
HRESULT CEffectObject::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_matWorld"))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_Matrix("g_matView", m_pGameInstance->Get_Transform_Float4x4(D3DTS::VIEW)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_Matrix("g_matProj", m_pGameInstance->Get_Transform_Float4x4(D3DTS::PROJ)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fFar", m_pGameInstance->Get_CurrentCameraFar(), sizeof(_float)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fTime", &m_fAccumulatedTIme, sizeof(_float)))) {
		return E_FAIL;
	}
	return S_OK;
}
HRESULT CEffectObject::Ready_Components(void* pArg)
{
	{
		CTransform::TRANSFORM_DESC Desc{};
		Desc.fRadius = 5.f;
		Desc.fRotationPerSec = XMConvertToRadians(60.f);
		Desc.fSpeedPerSec = 10.f;
		if (FAILED(__super::Ready_Components(pArg))) {
			return E_FAIL;
		}
	}
	{
		/* Com_Shader */
		if (FAILED(Add_Component<CShader>("Main_CShader", g_iStaticLevel, &m_pShaderCom,
			m_pGameInstance->Find_Effects(FX_MESH)))) {
			return E_FAIL;
		}
	}
	{
		if (FAILED(Add_Component<CTexture>("Main_CTexture", g_iStaticLevel,
			&m_pDiffuseTextureCom,
			m_pGameInstance->Find_Textures(TEXT("ShadowDot"))))) {
			return E_FAIL;
		}
	}
	//{
	//	if (FAILED(Add_Component<CTexture>("Main_CTexture",g_iStaticLevel,
	//		&m_pMaskingTextureCom,
	//		m_pGameInstance->Find_Textures(TEXT("Trail_tex_03"))))) {
	//		return E_FAIL;
	//	}
	//}
	EFFECT_DESC* pDesc = static_cast<EFFECT_DESC*>(pArg);
	m_pMeshCom = pDesc->pMeshCom;
	return S_OK;
}

CEffectObject* CEffectObject::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CEffectObject* pInstance = new CEffectObject(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CEffectObject");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CEffectObject* CEffectObject::Clone(void* pArg, CGameObject* pOwner)
{
	CEffectObject* pInstance = new CEffectObject(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CEffectObject");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CEffectObject::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pMaskingTextureCom);
	SAFE_RELEASE(m_pDiffuseTextureCom);
	SAFE_RELEASE(m_pMeshCom);
	SAFE_RELEASE(m_pShaderCom);
}

void CEffectObject::Describe_Entity()
{
	GUI::DragFloat3("vPosition", reinterpret_cast<_float*>(&m_vTranslation), 1.f, 0.f, 0.f, "%.1f");
	GUI::DragFloat3("vDegrees", reinterpret_cast<_float*>(&m_vDegrees), 1.f, 0.f, 0.f, "%.1f");
	GUI::DragFloat3("vScale", reinterpret_cast<_float*>(&m_vScale), 0.2f, 0.2f, 0.f, "%.1f");
	//m_vDegrees.z -= 1.f;
	if (GUI::Button("Modify")) {
		m_pTransformCom->Set_WorldMatrix( // apply
			XMMatrixScaling(m_vScale.x, m_vScale.y, m_vScale.z) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(m_vDegrees.x), XMConvertToRadians(m_vDegrees.y), XMConvertToRadians(m_vDegrees.z)) *
			XMMatrixTranslation(m_vTranslation.x, m_vTranslation.y, m_vTranslation.z)
		);
	}
}
