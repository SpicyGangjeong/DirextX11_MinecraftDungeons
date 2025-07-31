#pragma once
#include "UIComponent.h"

NS_BEGIN(Engine)
class ENGINE_DLL CButton final :
	public CUIComponent
{
protected:
	CButton(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CButton(const CButton& rhs);
	virtual ~CButton() = default;

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;

public:
	static CButton* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CButton* Clone(void* pArg, class CGameObject* pOwner = nullptr) override;
	virtual void Free() override;
	virtual void Describe_Entity() override;
};

NS_END