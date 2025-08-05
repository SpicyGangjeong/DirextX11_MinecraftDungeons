#include "pch.h"
#include "LogoPannel.h"

CLogoPannel::CLogoPannel(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CPannel(pDevice, pContext)
{
}
CLogoPannel::CLogoPannel(const CLogoPannel& rhs)
	: CPannel(rhs)
{

}

void CLogoPannel::Priority_Update(_float fTimeDelta) 
{

}
void CLogoPannel::Update(_float fTimeDelta) 
{

}
void CLogoPannel::Late_Update(_float fTimeDelta) 
{

}
HRESULT CLogoPannel::Render() 
{
	return S_OK;
}


HRESULT			CLogoPannel::Bind_ShaderResources()
{
	return S_OK;
}
HRESULT			CLogoPannel::Ready_Components(void* pArg)
{
	return S_OK;
}
HRESULT			CLogoPannel::Initialize_Prototype()
{
	return S_OK;
}
HRESULT			CLogoPannel::Initialize(void* pArg)
{
	return S_OK;
}
HRESULT			CLogoPannel::Organize_UI()
{
	return S_OK;
}

CLogoPannel* CLogoPannel::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CLogoPannel* pInstance = new CLogoPannel(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CLogoPannel");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CGameObject* CLogoPannel::Clone(void* pArg, class CGameObject* pOwner)
{
	CLogoPannel* pInstance = new CLogoPannel(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CLogoPannel");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
void CLogoPannel::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pTextureCom);
	SAFE_RELEASE(m_pShaderCom);
	SAFE_RELEASE(m_pVIBufferCom);
}
void CLogoPannel::Describe_Entity()
{

}