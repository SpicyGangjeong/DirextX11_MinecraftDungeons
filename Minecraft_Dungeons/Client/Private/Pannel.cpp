#include "pch.h"
#include "Pannel.h"

CPannel::CPannel(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    : CUIObject(pDevice, pContext)
{
}

CPannel::CPannel(const CPannel& rhs)
    :CUIObject(rhs)
{
}

void CPannel::UI_Priority_Update(_float fTimeDelta)
{
    list<CPannel*> TempPannelList = m_SubUIList;
    for (auto& iter : TempPannelList) {
        iter->UI_Priority_Update(fTimeDelta);
    }
}

void CPannel::UI_Update(_float fTimeDelta)
{
    if (false == m_bVisible) {
        return;
    }
    list<CPannel*> TempPannelList = m_SubUIList;
    for (auto& iter : TempPannelList) {
        iter->UI_Update(fTimeDelta);
    }
}

void CPannel::UI_Late_Update(_float fTimeDelta)
{
    list<CPannel*> TempPannelList = m_SubUIList;
    for (auto& iter : TempPannelList) {
        iter->UI_Late_Update(fTimeDelta);
    }
}

HRESULT CPannel::Render()
{
    return S_OK;
}

void CPannel::Add_UIToShow(list<CUIObject*>* pDestList)
{
    if (m_bVisible) {
        pDestList->push_front(this);
        for (list<CPannel*>::iterator iter = m_SubUIList.begin(); iter != m_SubUIList.end(); iter++) {
            (*iter)->Add_UIToShow(pDestList);
        }
    }
}
HRESULT CPannel::ReorderPannel_Front(CPannel* pObject)
{
    m_SubUIList.remove(pObject);
    m_SubUIList.push_front(pObject);
    return S_OK;
}

HRESULT CPannel::ReorderPannel_Back(CPannel* pObject)
{
    m_SubUIList.remove(pObject);
    m_SubUIList.push_back(pObject);
    return S_OK;
}
HRESULT CPannel::Ready_Components(void* pArg)
{
    if (FAILED(__super::Ready_Components(pArg))) {
        return E_FAIL;
    }
    return S_OK;
}


HRESULT CPannel::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg))) {
        return E_FAIL;
    }
    return S_OK;
}

HRESULT CPannel::Register_List(CUIObject* pObject)
{
    m_SubUIList.push_front(static_cast<CPannel*>(pObject));
    return S_OK;
}

void CPannel::Free()
{
    __super::Free();
}

void CPannel::Describe_Entity()
{
}
