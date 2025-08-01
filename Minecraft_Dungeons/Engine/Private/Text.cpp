#include "pch.h"
#include "Text.h"

CText::CText(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CUIComponent(pDevice, pContext)
{
}

CText::CText(const CText& rhs)
	:CUIComponent(rhs)
{
}

HRESULT CText::Initialize_Prototype()
{
	return S_OK;;
}

HRESULT CText::Initialize(void* pArg)
{
	return S_OK;
}

CText* CText::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext) {
	CText* pInstance = new CText(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CText");
		Safe_Release(pInstance);
	}

	return pInstance;
}

CText* CText::Clone(void* pArg, CGameObject* pOwner)
{
	CText* pInstance = new CText(*this);
	pInstance->m_pOwner = pOwner;

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CText");
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CText::Free()
{
	__super::Free();

}

void CText::Describe_Entity()
{
}
