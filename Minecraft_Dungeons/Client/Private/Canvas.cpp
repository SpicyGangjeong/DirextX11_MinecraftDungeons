#include "pch.h"
#include "Canvas.h"

CCanvas::CCanvas(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CUIObject(pDevice, pContext)
{
}

CCanvas::CCanvas(const CCanvas& rhs)
	: CUIObject(rhs)
{
}

void CCanvas::Priority_Update(_float fTimeDelta)
{
}

void CCanvas::Update(_float fTimeDelta)
{
}

void CCanvas::Late_Update(_float fTimeDelta)
{
}

HRESULT CCanvas::Render()
{
	return S_OK;
}

HRESULT CCanvas::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CCanvas::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CCanvas::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	XMStoreFloat4x4(&m_ViewMatrix, XMMatrixIdentity());
	XMStoreFloat4x4(&m_ProjMatrix, XMMatrixOrthographicLH(m_fViewPortSizeX, m_fViewPortSizeY, 0.f, 1.f));
	return S_OK;
}

void CCanvas::Free()
{
	__super::Free();

}

void CCanvas::Describe_Entity()
{
}
