#pragma once
#include "UIComponent.h"

NS_BEGIN(Engine)
class ENGINE_DLL CText final :
	public CUIComponent
{
protected:
	CText(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CText(const CText& rhs);
	virtual ~CText() = default;

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;

public:
	static CText* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CText* Clone(void* pArg, class CGameObject* pOwner = nullptr) override;
	virtual void Free() override;
	virtual void Describe_Entity() override;
};

NS_END