#pragma once
#include "Component.h"

NS_BEGIN(Engine)

class ENGINE_DLL CUIComponent abstract:
    public CComponent
{
public:
	typedef struct tagUIObject
	{
		_float		fX{}, fY{}, fSizeX{}, fSizeY{};
		_uint		iRenderOrderAsc{};
	}UIOBJECT_DESC;

protected:
	CUIComponent(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CUIComponent(const CUIComponent& rhs);
	virtual ~CUIComponent() = default;


public:
	_vector Get_UIPos() const { return XMVectorSet(m_fX, m_fY, 0.f, 0.f); }
	_vector Get_UISize() const { return XMVectorSet(m_vScale.x, m_vScale.y, m_vScale.z, 0.f); }

	void Set_UIPos(_float _fX, _float _fY) { m_fX = _fX; m_fY = _fY; }
	void Add_UIPos(_float _fX, _float _fY) { m_fX += _fX; m_fY += _fY; }
	
	void Set_UISize(_float _fSizeX, _float _fSizeY) { m_vScale.x = _fSizeX; m_vScale.y = _fSizeY; }

	virtual void Update_Transform(class CTransform* pTransform);
protected:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;

protected:
	_float3		m_vScale = { };
	_float		m_fX{}, m_fY{};
	_float		m_fViewPortSizeX{}, m_fViewPortSizeY{};
	_uint       m_iRenderOrderAsc = { 0 };

public:
	virtual void Free() override;
};

NS_END