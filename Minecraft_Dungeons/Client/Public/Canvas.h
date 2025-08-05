#pragma once

#include "Client_Define.h"
#include "UIObject.h"

NS_BEGIN(Engine)
class CTexture;
class CShader;
class CVIBuffer_Rect;
NS_END

NS_BEGIN(Client)

class CCanvas abstract : public CUIObject
{
protected:
	CCanvas(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CCanvas(const CCanvas& rhs);
	virtual ~CCanvas() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

public:
	_float4x4* Get_ViewMatrix() { return &m_ViewMatrix; }
	_float4x4* Get_ProjMatrix() { return &m_ProjMatrix; }
	HRESULT Add_Pannel(class CPannel* pPannel);
	HRESULT SortUI();
	HRESULT Remove_Pannel(class CPannel* pPannel);
	virtual HRESULT ReorderPannel_Front(class CPannel* pObject);
	virtual HRESULT ReorderPannel_Back(class CPannel* pObject);
	virtual _string GetType() const override { return "Canvas"; }
protected:
	_float4x4	m_ProjMatrix = { };
	_float4x4	m_ViewMatrix = { };

protected:
	virtual HRESULT	Ready_Components(void* pArg) override;
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual HRESULT	Register_List(CUIObject* pObject) override;

	list<class CPannel*>	m_PannelList = {};
	list<CUIObject*>*	m_pUIProjectionList = {};

public:
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner)PURE;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END