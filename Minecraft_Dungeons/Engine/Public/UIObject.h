#pragma once
#include "GameObject.h"

NS_BEGIN(Engine)

class ENGINE_DLL CUIObject abstract : public CGameObject
{

public:
	typedef struct tagUIObject : public CTransform::TRANSFORM_DESC
	{
		_float		fX{}, fY{}, fSizeX{}, fSizeY{}, fScaleX{1.f}, fScaleY{1.f};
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

	virtual void UI_Priority_Update(_float fTimeDelta)PURE;
	virtual void UI_Update(_float fTimeDelta)PURE;
	virtual void UI_Late_Update(_float fTimeDelta)PURE;
	virtual HRESULT Render() override;

public:
	_vector Get_UIPos() const { return XMVectorSet(m_fX, m_fY, 0.f, 0.f); }
	_vector Get_UISize() const { return XMVectorSet(m_vTexSize.x, m_vTexSize.y, m_vTexSize.z, 0.f); }

	void Set_UIPos(_float fX, _float fY) { m_fX = fX; m_fY = fY; }
	void Add_UIPos(_float fX, _float fY) { m_fX += fX; m_fY += fY; }
	void Set_ZPos(_float fZPos) { m_fZPos = fZPos; }
	_float Get_ZPos() { return m_fZPos; }

	void Set_UISize(_float fSizeX, _float fSizeY) { m_vTexSize.x = fSizeX; m_vTexSize.y = fSizeY; }
	void Set_UIScale(_float fX, _float fY) { m_vScale = { fX, fY, 1.f }; }
	_float3 Get_UIScale() { return m_vScale; }
	virtual void Update_Transform(class CTransform* pTransform);
	virtual void Apply_RenderTextureScale();

	// m_pTransform의 41, 42는
	// Update_Transform이후 ~ Apply_RenderTexture까지는 로컬 위치에 있음, // 정 반대인듯
	// 그 외에는 모두 뷰포트좌표에 있음 
	RECT Get_UIRect();


protected:
	virtual HRESULT	Bind_ShaderResources() override;
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual HRESULT Ready_Components(void* pArg) override;
	virtual HRESULT	Organize_UI()PURE;
	virtual HRESULT Register_List(CUIObject* pObject)PURE;

protected:
	_float3		m_vTexSize = { };
	_float3		m_vScale = { };
	_float		m_fX{}, m_fY{};
	_float		m_fViewPortSizeX{}, m_fViewPortSizeY{};
	_float      m_fZPos = { 1.1f };
	_float2		m_vInitialPos = {};

public:
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner)PURE;
	virtual void Free() override;
};

NS_END