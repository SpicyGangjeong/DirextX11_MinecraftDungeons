#include "pch.h"
#include "Fiona.h"

#include "GameInstance.h"

CFiona::CFiona(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CFiona::CFiona(const CFiona& rhs)
	: CGameObject(rhs)
{
}

HRESULT CFiona::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CFiona::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Ready_Components(pArg)))
		return E_FAIL;

	return S_OK;
}

void CFiona::Priority_Update(_float fTimeDelta)
{
	int a = 10;
}

void CFiona::Update(_float fTimeDelta)
{

}

void CFiona::Late_Update(_float fTimeDelta)
{

	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this);
}

HRESULT CFiona::Render()
{
	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Begin(0)))
		return E_FAIL;

	if (FAILED(m_pModelCom->Render()))
		return E_FAIL;

	return S_OK;
}

HRESULT CFiona::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}

	/* Com_Model */
	if (FAILED(Add_Component<CModel>(ENUM_CLASS(LEVEL::STATIC),
		&m_pModelCom, 
		m_pGameInstance->Find_Meshes(TEXT("Meshes_Fiona"))))) {
		return E_FAIL;
	}

	/* Com_Texture */
	if (FAILED(Add_Component<CTexture>(ENUM_CLASS(LEVEL::STATIC), 
		&m_pTextureCom,
		m_pGameInstance->Find_Textures(TEXT("fiona_D"))))) {
		return E_FAIL;
	}

	/* Com_Shader */
	if (FAILED(Add_Component<CShader>(ENUM_CLASS(LEVEL::STATIC), 
		&m_pShaderCom,
		m_pGameInstance->Find_Effects(TEXT("FX_MESH"))))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CFiona::Bind_ShaderResources()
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
	if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0))) {
		return E_FAIL;
	}

	return S_OK;
}

CFiona* CFiona::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CFiona* pInstance = new CFiona(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : pGraphic_Device");
		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CFiona::Clone(void* pArg, CGameObject* pOwner)
{
	CFiona* pInstance = new CFiona(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CFiona");
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CFiona::Free()
{
	__super::Free();

	Safe_Release(m_pModelCom);
	Safe_Release(m_pTextureCom);
	Safe_Release(m_pShaderCom);
}

void CFiona::Describe_Entity()
{
}
