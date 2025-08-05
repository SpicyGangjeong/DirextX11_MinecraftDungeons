#include "pch.h"
#include "Canvas.h"
#include "Pannel.h"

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

HRESULT CCanvas::Add_Pannel(class CPannel* pPannel)
{
	m_PannelList.push_back(pPannel);
	return S_OK;
}

HRESULT CCanvas::SortUI()
{
	m_pUIProjectionList = new list<CUIObject*>();
	m_pUIProjectionList->push_front(this);
	for (list<CPannel*>::iterator iter = m_PannelList.begin(); iter != m_PannelList.end(); iter++) {
		(*iter)->Add_UIToShow(m_pUIProjectionList);
	}
	_uint iSize = (_uint)m_pUIProjectionList->size();
	_float fZPos = 1.f;
	for (list<CUIObject*>::iterator iter = m_pUIProjectionList->begin(); iter != m_pUIProjectionList->end(); iter++) {
		(*iter)->Set_ZPos(fZPos / iSize);
		fZPos++;
	}
	Safe_Delete(m_pUIProjectionList);
	return S_OK;
}

HRESULT CCanvas::Erase_Pannel(class CPannel* pPannel)
{
	m_PannelList.remove(pPannel);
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

HRESULT CCanvas::Register_List(CUIObject* pObject)
{
	CPannel* pPannel = dynamic_cast<CPannel*>(pObject);
	if (nullptr != pPannel) {
		m_PannelList.push_front(pPannel);
	}
	return S_OK;
}


void CCanvas::Free()
{
	__super::Free();

}

void CCanvas::Describe_Entity()
{
}
