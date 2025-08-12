#include "pch.h"
#include "UIProgressBar.h"

CUIProgressBar::CUIProgressBar(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CComponent(pDevice, pContext)
{
}

CUIProgressBar::CUIProgressBar(const CUIProgressBar& rhs)
	:CComponent(rhs)
{
}

_float CUIProgressBar::Get_Ratio(_float fValue)
{
	m_fValue = fValue;
	_float fOut = (m_fValue - m_fMin) / (m_fMax - m_fMin);
	if (fOut <= 0.f) {
		return 0.f;
	}
	else {
		return fOut;
	}
}

HRESULT CUIProgressBar::Initialize_Prototype()
{
    return S_OK;
}

HRESULT CUIProgressBar::Initialize(void* pArg)
{
	PROGRESSBARDESC* pDesc = static_cast<PROGRESSBARDESC*>(pArg);
	m_fMax = pDesc->fMax;
	m_fMin = pDesc->fMin;
	m_fValue = pDesc->fValue;
	assert(m_fMax != 0.f);
    return S_OK;
}

CUIProgressBar* CUIProgressBar::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CUIProgressBar* pInstance = new CUIProgressBar(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CUIProgressBar");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CComponent* CUIProgressBar::Clone(void* pArg, CGameObject* pOwner)
{
	CUIProgressBar* pInstance = new CUIProgressBar(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CUIProgressBar");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CUIProgressBar::Free()
{
	__super::Free();
}

void CUIProgressBar::Describe_Entity()
{

}
