#include "pch.h"
#include "DummyCube.h"

#include "GameInstance.h"

CDummyCube::CDummyCube(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CDummyCube::CDummyCube(const CDummyCube& rhs)
	: CGameObject(rhs)
{
}

HRESULT CDummyCube::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CDummyCube::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Ready_Components(pArg)))
		return E_FAIL;

	return S_OK;
}

void CDummyCube::Priority_Update(_float fTimeDelta)
{
	int a = 10;
}

void CDummyCube::Update(_float fTimeDelta)
{

}

void CDummyCube::Late_Update(_float fTimeDelta)
{

	_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this, *vPos, m_pTransformCom->Get_Radius());
}

HRESULT CDummyCube::Render()
{
	ID3D11RasterizerState* pRsOld = {};
	m_pContext->RSGetState(&pRsOld);
	m_pGameInstance->Set_RenderState(RENDERSTATE::RASTERIZE, TEXT("RS_NOCULL"));

	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;


	_uint		iNumMeshes = m_pModelCom->Get_NumMeshes();

	for (size_t i = 0; i < iNumMeshes; i++)
	{
		if (FAILED(m_pModelCom->Bind_Material((_uint)i, m_pShaderCom, "g_DiffuseTexture", 1, 0))) {
			return E_FAIL;
		}
		//if (FAILED(m_pModelCom->Bind_Material(i, m_pShaderCom, "g_DiffuseTexture", aiTextureType_DIFFUSE, 0))){
		//	return E_FAIL;
		//}

		if (FAILED(m_pShaderCom->Begin(0))) {
			return E_FAIL;
		}


		if (FAILED(m_pModelCom->Render((_uint)i))) {
			return E_FAIL;
		}
	}



	m_pContext->RSSetState(pRsOld);
	SAFE_RELEASE(pRsOld);


	return S_OK;
}

HRESULT CDummyCube::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}
	_float3 vScale = { 0.01f, 0.01f, 0.01f };
	m_pTransformCom->Set_Scale(vScale);

	/* Com_Model */
	if (FAILED(Add_Component<CModel>(g_iStaticLevel,
		&m_pModelCom,
		m_pGameInstance->Find_Model_Desc(TEXT("Desc_Box"))))) {
		return E_FAIL;
	}

	/* Com_Shader */
	if (FAILED(Add_Component<CShader>(g_iStaticLevel,
		&m_pShaderCom,
		m_pGameInstance->Find_Effects(TEXT("FX_MESH"))))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CDummyCube::Bind_ShaderResources()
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
	return S_OK;
}

CDummyCube* CDummyCube::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CDummyCube* pInstance = new CDummyCube(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CDummyCube");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CDummyCube::Clone(void* pArg, CGameObject* pOwner)
{
	CDummyCube* pInstance = new CDummyCube(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CDummyCube");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CDummyCube::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pModelCom);
	SAFE_RELEASE(m_pShaderCom);
}

void CDummyCube::Describe_Entity()
{
}
