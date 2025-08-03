#include "pch.h"
#include "Button.h"

CButton::CButton(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CUIComponent(pDevice, pContext)
{
}

CButton::CButton(const CButton& rhs)
	:CUIComponent(rhs)
{
}

HRESULT CButton::Initialize_Prototype()
{
	return S_OK;;
}

HRESULT CButton::Initialize(void* pArg)
{
	return S_OK;
}

CButton* CButton::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext) {
	CButton* pInstance = new CButton(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CButton");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CButton* CButton::Clone(void* pArg, CGameObject* pOwner)
{
	CButton* pInstance = new CButton(*this);
	pInstance->m_pOwner = pOwner;

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CButton");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CButton::Free()
{
	__super::Free();

}

void CButton::Describe_Entity()
{
}
