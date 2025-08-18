#pragma once

#include "Component.h"

NS_BEGIN(Engine)

class ENGINE_DLL CUIButton final : public CComponent
{
public:
	typedef enum class UIButtonFunction { HOVERED, CLICKED, DRAGGED, PRESSED, UP, END }BUTTONFUNC;
	typedef struct tagUIButtonDesc {
		function<void()>	m_func[ENUM_CLASS(BUTTONFUNC::END)] = {};
	}BUTTONDESC;

private:
	CUIButton(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CUIButton(const CUIButton& rhs);
	virtual ~CUIButton() = default;

public:
	void Update(_float fTimeDelta);

private:
	function<void()>	m_func[ENUM_CLASS(BUTTONFUNC::END)] = {};
	_bool				m_bCondition[ENUM_CLASS(BUTTONFUNC::END)] = {};
	_bool				m_bCurrentPressed = { false };
	_bool				m_bBeforePressed = { false };

private:
	bool	Hovered();
	bool	Clicked();
	bool	Dragged();
	bool	Pressed();
	bool	Up();
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;

public:
	static CUIButton* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CComponent* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END