#pragma once

#include "Client_Define.h"
#include "UIObject.h"

NS_BEGIN(Engine)
class CShader;
class CVIBuffer_Rect;
NS_END

NS_BEGIN(Client)

class CButton final : public CUIObject
{
public:
	typedef enum class ButtonFunction { HOVERED, CLICKED, DRAGGED, END }BUTTONFUNC;
	typedef struct tagButtonDesc : public CUIObject::UIOBJECT_DESC {
		function<void()>	m_func[ENUM_CLASS(BUTTONFUNC::END)] = {};
	}BUTTONDESC;
private:
	CButton(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CButton(const CButton& rhs);
	virtual ~CButton() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	bool	Hovered();
	bool	Clicked();
	bool	Dragged();

private:
	virtual HRESULT	Bind_ShaderResources() override;
	virtual HRESULT	Ready_Components(void* pArg) override;
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual HRESULT	Organize_UI() override;
	virtual HRESULT	Register_List(CUIObject* pObject) override;

private:
	CVIBuffer_Rect*					m_pVIBufferCom = { nullptr };

	function<void()>	m_func[ENUM_CLASS(BUTTONFUNC::END)] = {};
	_bool				m_bCondition[ENUM_CLASS(BUTTONFUNC::END)] = {};
	_bool				m_bCurrentPressed = { false };
	_bool				m_bBeforePressed = { false };
	_bool				m_bCurrentClicked = { false };
	
public:
	static CButton* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END