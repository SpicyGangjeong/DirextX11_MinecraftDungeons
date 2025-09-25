#pragma once
#include "Engine_Define.h"
#include "FontObject.h"

NS_BEGIN(Engine)

class ENGINE_DLL CFontObject_Damage final : public CFontObject
{
public:
	typedef struct tagFontObjectDamageDesc : public CFontObject::FONTOBJECT_DESC {
		_float3		vInitialDirection = {};
		_float		fMaxDuration = {};
		_bool		bCritical = { false };
	}FONTOBJECTDAMAGE_DESC;

private:
	CFontObject_Damage(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CFontObject_Damage(const CFontObject_Damage& rhs);
	virtual ~CFontObject_Damage() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private: 
	_float3		m_vInitialDirection = {};
	_float		m_fMaxDuration = {};
	_float		m_fAccumultatedDuration = { 0.f };
	_bool		m_bCritical = { false };

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Bind_ShaderResources() override;
	HRESULT Ready_Components(void* pArg);

public:
	 static CFontObject_Damage* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	 CFontObject_Damage* Clone(void* pArg, class CGameObject* pOwner)override;
	virtual void Free();
	virtual void Describe_Entity();
};
NS_END