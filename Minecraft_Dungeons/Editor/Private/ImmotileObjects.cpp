#include "pch.h"
#include "ImmotileObjects.h"

#include "GameInstance.h"


CImmotileObjects::CImmotileObjects(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CImmotileObjects::CImmotileObjects(const CImmotileObjects& rhs)
	: CGameObject(rhs)
{
}

HRESULT CImmotileObjects::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CImmotileObjects::Initialize(void* pArg)
{
	IMMOTILE_DESC* pDesc = static_cast<IMMOTILE_DESC*>(pArg);
	m_strDescName = pDesc->strModelDesc;

	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Ready_Components(pArg)))
		return E_FAIL;

	return S_OK;
}

void CImmotileObjects::Priority_Update(_float fTimeDelta)
{
}

void CImmotileObjects::Update(_float fTimeDelta)
{

}

void CImmotileObjects::Late_Update(_float fTimeDelta)
{

	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this);
}

HRESULT CImmotileObjects::Render()
{
	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;


	_uint		iNumMeshes = m_pModelCom->Get_NumMeshes();

	for (_uint i = 0; i < iNumMeshes; i++)
	{
		if (FAILED(m_pModelCom->Bind_Material(i, m_pShaderCom, "g_DiffuseTexture", aiTextureType_DIFFUSE, 0)))
			return E_FAIL;

		if (FAILED(m_pShaderCom->Begin(0)))
			return E_FAIL;


		if (FAILED(m_pModelCom->Render(i)))
			return E_FAIL;
	}

	return S_OK;
}

HRESULT CImmotileObjects::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}

	/* Com_Model */
	if (FAILED(Add_Component<CModel>(ENUM_CLASS(LEVEL::STATIC),
		&m_pModelCom,
		m_pGameInstance->Find_Model_Desc(CMyTools::ToWstring(m_strDescName))))) {
		return E_FAIL;
	}

	/* Com_Shader */
	if (FAILED(Add_Component<CShader>(ENUM_CLASS(LEVEL::STATIC),
		&m_pShaderCom,
		m_pGameInstance->Find_Effects(FX_ANIMMESH)))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CImmotileObjects::Bind_ShaderResources()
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

CImmotileObjects* CImmotileObjects::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CImmotileObjects* pInstance = new CImmotileObjects(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CImmotileObjects");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CImmotileObjects::Clone(void* pArg, CGameObject* pOwner)
{
	CImmotileObjects* pInstance = new CImmotileObjects(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CImmotileObjects");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CImmotileObjects::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pModelCom);
	SAFE_RELEASE(m_pShaderCom);
}

void CImmotileObjects::Describe_Entity()
{
}
