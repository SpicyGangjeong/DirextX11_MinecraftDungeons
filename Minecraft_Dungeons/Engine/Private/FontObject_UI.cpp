#include "pch.h"
#include "FontObject_UI.h"

CFontObject_UI::CFontObject_UI(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CFontObject(pDevice, pContext)
{
}

CFontObject_UI::CFontObject_UI(const CFontObject_UI& rhs)
	:CFontObject(rhs)
{
}

void CFontObject_UI::Priority_Update(_float fTimeDelta)
{
}

void CFontObject_UI::Update(_float fTimeDelta)
{
}

void CFontObject_UI::Late_Update(_float fTimeDelta)
{
}

HRESULT CFontObject_UI::Render()
{
	__super::Render();
	return S_OK;
}

HRESULT CFontObject_UI::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CFontObject_UI::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}
	FONTOBJECTUI_DESC* pDesc = static_cast<FONTOBJECTUI_DESC*>(pArg);
	m_pTransformCom->Set_State(STATE::POSITION, XMVectorSetW(XMLoadFloat3(&pDesc->vInitialPos), 1.f));
	m_wstrContents = *pDesc->pContents;
	m_vColor = pDesc->vColor;
	m_pVisible = pDesc->pVisible;
	return S_OK;
}

HRESULT CFontObject_UI::Bind_ShaderResources()
{
	return S_OK;
}

HRESULT CFontObject_UI::Ready_Components(void* pArg) 
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}

	return S_OK;
}
CFontObject_UI* CFontObject_UI::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CFontObject_UI* pInstance = new CFontObject_UI(pDevice, pContext);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CFontObject_UI");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CFontObject_UI* CFontObject_UI::Clone(void* pArg, CGameObject* pOwner)
{
	CFontObject_UI* pInstance = new CFontObject_UI(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CFontObject_UI");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
void CFontObject_UI::Free() 
{
	__super::Free();
}
void CFontObject_UI::Describe_Entity()
{
}