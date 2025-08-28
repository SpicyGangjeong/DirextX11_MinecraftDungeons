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
}

void CDummyCube::Update(_float fTimeDelta)
{

}

void CDummyCube::Late_Update(_float fTimeDelta)
{

	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this);
}

HRESULT CDummyCube::Render()
{
	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;


	_uint		iNumMeshes = m_pModelCom->Get_NumMeshes();

	if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_DiffuseTexture", m_iCubeID))) {
		return E_FAIL;
	}
	//if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_DiffuseTexture", m_Info.BlockID))) {
	//	return E_FAIL;
	//}

	//if (FAILED(m_pModelCom->Bind_Material(i, m_pShaderCom, "g_DiffuseTexture", aiTextureType_DIFFUSE, 0)))
	//	return E_FAIL;

	if (FAILED(m_pShaderCom->Begin(0)))
		return E_FAIL;

	for (int j = 0; j < 6; ++j) {
		//if (0 < (m_Info.BlockRenderSpace & (1 << j))) {
		//	if (FAILED(m_pModelCom->Render_Indexed(0, 6, (j * 6), 0))) {
		//		return E_FAIL;
		//	}
		//}
		if (FAILED(m_pModelCom->Render_Indexed(0, 6, (j * 6), 0))) {
			return E_FAIL;
		}
	}

	return S_OK;
}

HRESULT CDummyCube::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}

	/* Com_Model */
	if (FAILED(Add_Component<CModel>(ENUM_CLASS(LEVEL::STATIC),
		&m_pModelCom,
		m_pGameInstance->Find_Model_Desc(TEXT("Desc_Box"))))) {
		return E_FAIL;
	}

	/* Com_Texture */
	if (FAILED(Add_Component<CTexture>(ENUM_CLASS(LEVEL::STATIC),
		&m_pTextureCom,
		m_pGameInstance->Find_Textures(TEXT("Block"))))) {
		return E_FAIL;
	}

	/* Com_Shader */
	if (FAILED(Add_Component<CShader>(ENUM_CLASS(LEVEL::STATIC),
		&m_pShaderCom,
		m_pGameInstance->Find_Effects(FX_MESH)))) {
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
	SAFE_RELEASE(m_pTextureCom);
}

void CDummyCube::Describe_Entity()
{
}
