#pragma once
#include "GameObject.h"

NS_BEGIN(Engine)

class ENGINE_DLL CUIObject abstract : public CGameObject
{

public:
	typedef struct tagUIObject : public CTransform::TRANSFORM_DESC
	{
		_float		fX{}, fY{}, fSizeX{}, fSizeY{};
	}UIOBJECT_DESC;
protected:
	CUIObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CUIObject(const CUIObject& rhs);
	virtual ~CUIObject() = default;

public:
	_bool		m_bVisible = { false };
public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

public:
	_vector Get_UIPos() const { return XMVectorSet(m_fX, m_fY, 0.f, 0.f); }
	_vector Get_UISize() const { return XMVectorSet(m_vScale.x, m_vScale.y, m_vScale.z, 0.f); }

	void Set_UIPos(_float _fX, _float _fY) { m_fX = _fX; m_fY = _fY; }
	void Add_UIPos(_float _fX, _float _fY) { m_fX += _fX; m_fY += _fY; }
	void Set_ZPos(_float fZPos) { m_fZPos = fZPos; }
	_float Get_ZPos() { return m_fZPos; }

	void Set_UISize(_float _fSizeX, _float _fSizeY) { m_vScale.x = _fSizeX; m_vScale.y = _fSizeY; }

	virtual void Update_Transform(class CTransform* pTransform);

	RECT Get_UIRect();


protected:
	virtual HRESULT	Bind_ShaderResources() override;
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual HRESULT Ready_Components(void* pArg) override;
	virtual HRESULT	Organize_UI()PURE;
	virtual HRESULT Register_List(CUIObject* pObject)PURE;

protected:
	_float3		m_vScale = { };
	_float		m_fX{}, m_fY{};
	_float		m_fViewPortSizeX{}, m_fViewPortSizeY{};
	_float      m_fZPos = { 1.1f };


public:
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner)PURE;
	virtual void Free() override;
};

NS_END