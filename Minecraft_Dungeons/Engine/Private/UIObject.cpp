#include "pch.h"
#include "UIObject.h"

CUIObject::CUIObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject(pDevice, pContext)
{
}

CUIObject::CUIObject(const CUIObject& rhs)
	: CGameObject(rhs)
{
}

void CUIObject::Priority_Update(_float fTimeDelta)
{
}
void CUIObject::Update(_float fTimeDelta)
{
}
void CUIObject::Late_Update(_float fTimeDelta)
{
}
HRESULT CUIObject::Render()
{
	return S_OK;
}
HRESULT CUIObject::Bind_ShaderResources()
{
	return S_OK;
}
HRESULT CUIObject::Initialize_Prototype()
{
	return S_OK;
}
HRESULT CUIObject::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	UIOBJECT_DESC* pDesc = static_cast<UIOBJECT_DESC*>(pArg);
	D3D11_VIEWPORT vp{};
	_uint iDestViewPort = 1;

	m_fX = pDesc->fX;
	m_fY = pDesc->fY;
	m_vScale = { pDesc->fSizeX, pDesc->fSizeY, 1.f };
	m_pContext->RSGetViewports(&iDestViewPort, &vp);
	m_fViewPortSizeX = (FLOAT)vp.Width;
	m_fViewPortSizeY = (FLOAT)vp.Height;

	if (m_pOwner != nullptr) {
		if (FAILED(static_cast<CUIObject*>(m_pOwner)->Register_List(this))) {
			return E_FAIL;
		}
	}
	return S_OK;
}


void CUIObject::Update_Transform(class CTransform* pTransform) {
	pTransform->Set_Scale(m_vScale);
	pTransform->Set_State(STATE::POSITION, XMVectorSet(m_fX - m_fViewPortSizeX * 0.5f, -m_fY + m_fViewPortSizeY * 0.5f, m_fZPos, 1.f));
}

RECT CUIObject::Get_UIRect()
{
	return { LONG(m_fX - (m_vScale.x * 0.5f)), LONG(m_fY - (m_vScale.y * 0.5f)) , LONG(m_fX + (m_vScale.x * 0.5f)) , LONG(m_fY + (m_vScale.y * 0.5f)) };
}


HRESULT CUIObject::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}
	return S_OK;
}
void CUIObject::Free()
{
	__super::Free();
}