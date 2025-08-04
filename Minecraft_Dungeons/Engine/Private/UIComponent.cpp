#include "pch.h"
#include "UIComponent.h"
#include "Transform.h"

CUIComponent::CUIComponent(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CComponent(pDevice, pContext)
{
}

CUIComponent::CUIComponent(const CUIComponent& rhs)
	: CComponent(rhs)
{
}

HRESULT CUIComponent::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CUIComponent::Initialize(void* pArg)
{
    UIOBJECT_DESC* pDesc = static_cast<UIOBJECT_DESC*>(pArg);

    m_fX = pDesc->fX;
    m_fY = pDesc->fY;
    m_vScale = { pDesc->fSizeX, pDesc->fSizeY, 1.f };
    m_iRenderOrderAsc = pDesc->iRenderOrderAsc;

    D3D11_VIEWPORT vp{};
    _uint iDestViewPort = 1;
    m_pContext->RSGetViewports(&iDestViewPort, &vp);

    m_fViewPortSizeX = (FLOAT)vp.Width;
    m_fViewPortSizeY = (FLOAT)vp.Height;

    return S_OK;
}

void CUIComponent::Update_Transform(CTransform* pTransform)
{
    pTransform->Set_Scale(m_vScale);
    pTransform->Set_State(STATE::POSITION, 
        XMVectorSet(m_fX - m_fViewPortSizeX * 0.5f,
            -m_fY + m_fViewPortSizeY * 0.5f, 
            m_iRenderOrderAsc / 10.f, 1.f));
}

void CUIComponent::Free()
{
	__super::Free();


}
