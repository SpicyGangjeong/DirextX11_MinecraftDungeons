#pragma once
#include "Engine_Define.h"
#include "FontObject.h"

NS_BEGIN(Engine)

class ENGINE_DLL CFontObject_UI final : public CFontObject
{
public:
	typedef struct tagFontObjecUIDesc : public CFontObject::FONTOBJECT_DESC {
		_bool* pVisible = { nullptr };
	}FONTOBJECTUI_DESC;

private:
	CFontObject_UI(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CFontObject_UI(const CFontObject_UI& rhs);
	virtual ~CFontObject_UI() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Bind_ShaderResources() override;
	HRESULT Ready_Components(void* pArg);
	_bool* m_pVisible = { nullptr };

public:
	static CFontObject_UI* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CFontObject_UI* Clone(void* pArg, class CGameObject* pOwner)override;
	virtual void Free();
	virtual void Describe_Entity();
};
NS_END