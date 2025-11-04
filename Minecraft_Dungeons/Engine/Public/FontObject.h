#pragma once
#include "Engine_Define.h"
#include "GameObject.h"

NS_BEGIN(Engine)

class ENGINE_DLL CFontObject abstract : public CGameObject
{
protected:
	typedef struct tagFontObjectDesc : public CTransform::TRANSFORM_DESC {
		const _wstring* pFontKey = { nullptr };
		const _wstring*	pContents = { nullptr };
		_float3			vInitialPos = { };
		_float4			vColor = { };
	}FONTOBJECT_DESC;

protected:
	CFontObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CFontObject(const CFontObject& rhs);
	virtual ~CFontObject() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual void RewriteContents(const _wstring& wstrContents);
	void Set_ViewPortPos(_float2 vViewPortPos);

protected:
	_wstring	m_wstrContents = { };
	_float2		m_vViewPortPos = { };
	_float4		m_vColor = { };
	
protected:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Bind_ShaderResources() override;
	HRESULT Ready_Components(void* pArg);

public:
	// static CFontObject* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	// CFontObject* Clone(void* pArg, class CGameObject* pOwner)override;
	virtual void Free();
};
NS_END