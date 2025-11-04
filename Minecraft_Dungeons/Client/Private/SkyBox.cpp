#include "pch.h"
#include "SkyBox.h"
#include "Item.h"
#include "InfoInstance.h"
#include "Layer.h"
#include "Player.h"
#include "GameInstance.h"

CSkyBox::CSkyBox(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CSkyBox::CSkyBox(const CSkyBox& rhs)
	: CGameObject(rhs)
{
}

HRESULT CSkyBox::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CSkyBox::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}

	return S_OK;
}

void CSkyBox::Priority_Update(_float fTimeDelta)
{

}

void CSkyBox::Update(_float fTimeDelta)
{
}

void CSkyBox::Late_Update(_float fTimeDelta)
{

	//if (GUI::Button("1")) {
	//	m_iIndexSkyTexture = 1;
	//}
	//if (GUI::Button("0")) {
	//	m_iIndexSkyTexture = 0;
	//}
	if (SUCCEEDED(m_pGameInstance->IsBinded_Camera(TEXT("CAM_CINEMATIC_PLAYER"))))
	{
		m_iIndexSkyTexture = 1;
	}
	else
	{
		m_iIndexSkyTexture = 0;
	}

	_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
	m_pGameInstance->Add_RenderGroup(RENDER::PRIORITY, this, *vPos, m_pTransformCom->Get_Radius());
}

HRESULT CSkyBox::Render()
{
	if (FAILED(Bind_ShaderResources())) {
		return E_FAIL;
	}

	if (FAILED(m_pShaderCom->Begin(ENUM_CLASS(SHADER_PASS_MESH::SKYBOX)))) {
		return E_FAIL;
	}

	if (FAILED(m_pModelCom->Render(0))) {
		return E_FAIL;
	}
	return S_OK;
}
void CSkyBox::OnCollision(CGameObject* pOther)
{
}
void CSkyBox::OnHit(CGameObject* pOther, CGameObject* pCaller)
{
}


HRESULT CSkyBox::Ready_Components(void* pArg)
{
	CTransform::TRANSFORM_DESC TransformDesc = {};
	TransformDesc.fRadius = FLT_MAX;
	TransformDesc.fRotationPerSec = XMConvertToRadians(90.f);
	TransformDesc.fSpeedPerSec = 5.f;

	if (FAILED(__super::Ready_Components(&TransformDesc))) {
		return E_FAIL;
	}
	{
		if (FAILED(Add_Component<CShader>("Main_CShader", g_iStaticLevel,
			&m_pShaderCom,
			m_pGameInstance->Find_Shader_Effects(FX_MESH)))) {
			return E_FAIL;
		}
	}
	{
		if (FAILED(Add_Component<CTexture>("Main_CTexture", g_iStaticLevel, &m_pTextureCom,
			m_pGameInstance->Find_Textures(TEXT("SkyBox"))))) {
			return E_FAIL;
		}
	}
	{
		if (FAILED(Add_Component<CModel>("Main_CModel", g_iStaticLevel, &m_pModelCom, m_pGameInstance->Find_Model_Desc(TEXT("Desc_Sky"))))) {
			return E_FAIL;
		}
	}
	return S_OK;
}

HRESULT CSkyBox::Bind_ShaderResources()
{
	m_pTransformCom->Set_State(STATE::POSITION, XMLoadFloat4(m_pGameInstance->Get_CamPosition()));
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
	if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_DiffuseTexture", m_iIndexSkyTexture))) {
		return E_FAIL;
	}
	return S_OK;
}

CSkyBox* CSkyBox::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CSkyBox* pInstance = new CSkyBox(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CSkyBox");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CSkyBox::Clone(void* pArg, CGameObject* pOwner)
{
	CSkyBox* pInstance = new CSkyBox(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CSkyBox");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CSkyBox::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pShaderCom);
	SAFE_RELEASE(m_pTextureCom);
	SAFE_RELEASE(m_pModelCom);
}

void CSkyBox::Describe_Entity()
{
}
