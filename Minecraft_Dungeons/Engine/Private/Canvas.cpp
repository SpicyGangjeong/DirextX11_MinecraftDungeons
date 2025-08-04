#include "pch.h"
#include "Canvas.h"
#include "Transform.h"

CCanvas::CCanvas(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CUIComponent(pDevice, pContext)
{
}

CCanvas::CCanvas(const CCanvas& rhs)
	:CUIComponent(rhs)
{
}

HRESULT CCanvas::Initialize_Prototype()
{
	return S_OK;;
}

HRESULT CCanvas::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	XMStoreFloat4x4(&m_ProjMatrix, XMMatrixOrthographicLH(m_fViewPortSizeX, m_fViewPortSizeY, 0.f, 1.f));

	return S_OK;
}

CCanvas* CCanvas::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext) {
	CCanvas* pInstance = new CCanvas(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CCanvas");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CCanvas* CCanvas::Clone(void* pArg, CGameObject* pOwner)
{
	CCanvas* pInstance = new CCanvas(*this);
	pInstance->m_pOwner = pOwner;

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CCanvas");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CCanvas::Free()
{
	__super::Free();

}

void CCanvas::Describe_Entity()
{
}
