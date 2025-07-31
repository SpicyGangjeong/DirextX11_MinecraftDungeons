#pragma once
#include "UIComponent.h"

NS_BEGIN(Engine)
class ENGINE_DLL CPanel final :
	public CUIComponent
{
protected:
	CPanel(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CPanel(const CPanel& rhs);
	virtual ~CPanel() = default;

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;

public:
	static CPanel* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CPanel* Clone(void* pArg, class CGameObject* pOwner = nullptr) override;
	virtual void Free() override;
	virtual void Describe_Entity() override;
};

NS_END