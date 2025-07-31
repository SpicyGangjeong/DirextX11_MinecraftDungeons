#include "pch.h"
#include "VIBuffer_Rect.h"

CVIBuffer_Rect::CVIBuffer_Rect(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    : CVIBuffer(pDevice, pContext)
{
}

CVIBuffer_Rect::CVIBuffer_Rect(const CComponent& rhs)
    : CVIBuffer(rhs)
{
}

HRESULT CVIBuffer_Rect::Initialize_Prototype()
{
    return S_OK;
}

HRESULT CVIBuffer_Rect::Initialize(void* pArg)
{
    return S_OK;
}

CVIBuffer_Rect* CVIBuffer_Rect::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CVIBuffer_Rect* pInstance = new CVIBuffer_Rect(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CVIBuffer_Rect");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CVIBuffer_Rect* CVIBuffer_Rect::Clone(void* pArg, CGameObject* pOwner)
{
	CVIBuffer_Rect* pInstance = new CVIBuffer_Rect(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CVIBuffer_Rect");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CVIBuffer_Rect::Free()
{
    __super::Free();


}

void CVIBuffer_Rect::Describe_Entity()
{
}
