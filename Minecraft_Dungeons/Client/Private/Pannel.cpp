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

void CPannel::Priority_Update(_float fTimeDelta)
{
}

void CPannel::Update(_float fTimeDelta)
{
}

void CPannel::Late_Update(_float fTimeDelta)
{
}

HRESULT CPannel::Render()
{
    return S_OK;
}

void CPannel::Add_UIToShow(list<CUIObject*>* pDestList)
{
    if (m_bVisible) {
        pDestList->push_front(this);
        for (list<CUIObject*>::iterator iter = m_UIList.begin(); iter != m_UIList.end(); iter++) {
            if ((*iter)->m_bVisible) {
                CPannel* pPannel = dynamic_cast<CPannel*>(*iter);
                if (nullptr != pPannel) {
                    pPannel->Add_UIToShow(pDestList);
                }
                else {
                    pDestList->push_front(*iter);
                }
            }
        }
    }
}
HRESULT CPannel::ReorderPannel_Front(CPannel* pObject)
{
    m_UIList.remove(pObject);
    m_UIList.push_front(pObject);
    return S_OK;
}

HRESULT CPannel::ReorderPannel_Back(CPannel* pObject)
{
    m_UIList.remove(pObject);
    m_UIList.push_back(pObject);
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
    m_UIList.push_front(pObject);
    return S_OK;
}

void CPannel::Free()
{
    __super::Free();
}

void CPannel::Describe_Entity()
{
}
