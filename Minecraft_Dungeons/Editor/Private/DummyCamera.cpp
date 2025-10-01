#include "pch.h"

#include "DummyCamera.h"

CDummyCamera::CDummyCamera(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CGameObject(pDevice, pContext)
{
}

CDummyCamera::CDummyCamera(const CDummyCamera& rhs)
	:CGameObject(rhs)
{
}

void CDummyCamera::Priority_Update(_float fTimeDelta)
{
}

void CDummyCamera::Update(_float fTimeDelta)
{
}

void CDummyCamera::Late_Update(_float fTimeDelta)
{
}

HRESULT CDummyCamera::Render()
{
	return E_NOTIMPL;
}

HRESULT CDummyCamera::Initialize_Prototype()
{
	return E_NOTIMPL;
}

HRESULT CDummyCamera::Initialize(void* pArg)
{
	return E_NOTIMPL;
}

HRESULT CDummyCamera::Ready_Components(void* pArg)
{
	return E_NOTIMPL;
}

HRESULT CDummyCamera::Bind_ShaderResources()
{
	return E_NOTIMPL;
}

CDummyCamera* CDummyCamera::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CDummyCamera* pInstance = new CDummyCamera(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CDummyCamera");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CGameObject* CDummyCamera::Clone(void* pArg, CGameObject* pOwner)
{
	CDummyCamera* pInstance = new CDummyCamera(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CDummyCamera");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CDummyCamera::Free()
{
	__super::Free();
	SAFE_RELEASE(m_pModelCom);
	SAFE_RELEASE(m_pShaderCom);
}

void CDummyCamera::Describe_Entity()
{
}
