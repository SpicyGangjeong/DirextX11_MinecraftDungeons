#pragma once

#include "Client_Define.h"
#include "UIObject.h"

NS_BEGIN(Client)

class CPannel abstract : public CUIObject
{
protected:
	CPannel(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CPannel(const CPannel& rhs);
	virtual ~CPannel() = default;

public:
	virtual void UI_Priority_Update(_float fTimeDelta) override;
	virtual void UI_Update(_float fTimeDelta) override;
	virtual void UI_Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	void Add_UIToShow(list<CUIObject*>* pDestList);
	virtual HRESULT ReorderPannel_Front(class CPannel* pObject);
	virtual HRESULT ReorderPannel_Back(class CPannel* pObject);
	virtual _string GetType() const override { return "Pannel"; }

protected:
	virtual HRESULT	Ready_Components(void* pArg) override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual HRESULT	Register_List(CUIObject* pObject) override;


	list<CPannel*> m_SubUIList = {};

public:
	virtual void Free() override;
	void Describe_Entity() override;

};

NS_END