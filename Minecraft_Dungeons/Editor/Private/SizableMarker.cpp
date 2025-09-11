#include "pch.h"
#include "SizableMarker.h"

CSizableMarker::CSizableMarker(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CGameObject(pDevice, pContext)
{
}

CSizableMarker::CSizableMarker(const CSizableMarker& rhs)
	:CGameObject(rhs)
{
}

void CSizableMarker::Priority_Update(_float fTimeDelta)
{
}

void CSizableMarker::Update(_float fTimeDelta)
{

}

void CSizableMarker::Late_Update(_float fTimeDelta)
{

	_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this, *vPos, m_pTransformCom->Get_Radius());
}

HRESULT CSizableMarker::Render()
{
	if (FAILED(Bind_ShaderResources())) {
		return E_FAIL;
	}


	_uint		iNumMeshes = m_pModelCom->Get_NumMeshes();

	for (_uint i = 0; i < iNumMeshes; i++)
	{
		if (m_pModelCom->Get_Type() == MODEL::ANIM) {
			if (FAILED(m_pModelCom->Bind_BoneMatrices(i, m_pShaderCom, "g_BoneMatrices"))) {
				return E_FAIL;
			}
		}

		if (FAILED(m_pModelCom->Bind_Material(i, m_pShaderCom, "g_DiffuseTexture", aiTextureType_DIFFUSE, 0))) {
			return E_FAIL;
		}

		if (FAILED(m_pShaderCom->Begin(0))) {
			return E_FAIL;
		}

		if (FAILED(m_pModelCom->Render(i))) {
			return E_FAIL;
		}
	}



	return S_OK;
}

HRESULT CSizableMarker::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CSizableMarker::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CSizableMarker::Bind_ShaderResources()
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

HRESULT CSizableMarker::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}

	return S_OK;
}

CSizableMarker* CSizableMarker::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CSizableMarker* pInstance = new CSizableMarker(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CSizableMarker");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CSizableMarker* CSizableMarker::Clone(void* pArg, CGameObject* pOwner)
{
	CSizableMarker* pInstance = new CSizableMarker(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CSizableMarker");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CSizableMarker::Free()
{
	__super::Free();


	SAFE_RELEASE(m_pModelCom);
	SAFE_RELEASE(m_pShaderCom);
}

void CSizableMarker::Describe_Entity()
{
}
