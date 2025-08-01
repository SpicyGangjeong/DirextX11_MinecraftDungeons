#include "pch.h"
#include "Panel.h"

CPanel::CPanel(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CUIComponent(pDevice, pContext)
{
}

CPanel::CPanel(const CPanel& rhs)
	:CUIComponent(rhs)
{
}

HRESULT CPanel::Initialize_Prototype()
{
	return S_OK;;
}

HRESULT CPanel::Initialize(void* pArg)
{
	return S_OK;
}

CPanel* CPanel::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext) {
	CPanel* pInstance = new CPanel(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CPanel");
		Safe_Release(pInstance);
	}

	return pInstance;
}

CPanel* CPanel::Clone(void* pArg, CGameObject* pOwner)
{
	CPanel* pInstance = new CPanel(*this);
	pInstance->m_pOwner = pOwner;

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CPanel");
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CPanel::Free()
{
	__super::Free();

}

void CPanel::Describe_Entity()
{
}
