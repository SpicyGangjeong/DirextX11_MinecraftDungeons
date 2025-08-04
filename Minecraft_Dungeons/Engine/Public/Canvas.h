#pragma once
#include "UIComponent.h"

NS_BEGIN(Engine)
class ENGINE_DLL CCanvas final:
    public CUIComponent
{
protected:
	CCanvas(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CCanvas(const CCanvas& rhs);
	virtual ~CCanvas() = default;

public:
	_float4x4* Get_ProjMatrix() { return &m_ProjMatrix; }

private:
	_float4x4	m_ProjMatrix = { };

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	

public:
	static CCanvas* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CCanvas* Clone(void* pArg, class CGameObject* pOwner = nullptr) override;
	virtual void Free() override;
	virtual void Describe_Entity() override;
};

NS_END