#pragma once
#include "Client_Define.h"
#include "GameObject.h"

NS_BEGIN(Client)

class CTriggerBox : public CGameObject
{
private:
	CTriggerBox(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CTriggerBox(const CTriggerBox& rhs);
	virtual ~CTriggerBox() = default;

public:
	virtual void Update(_float fTimeDelta)override;
	virtual void Late_Update(_float fTimeDelta)override;
	virtual void OnCollision(CGameObject* pOther)override;

public:
	HRESULT Register(_string& strKey, function<void(const _float4x4*)> funcEvent);
	_string* ReadBox();

#ifdef _DEBUG
	virtual HRESULT Render() override;
#endif // _DEBUG


private:
	CCollider*					m_pColliderCom = { nullptr };
	_string						m_strEventName = {};
	vector<function<void(const _float4x4*)>>	m_funcEvents = { };
	_bool						m_bReusable = { false };
	_bool						m_bFixedCam = { false };

private:
	virtual HRESULT Initialize_Prototype();
	HRESULT Initialize(void* pArg);
	virtual HRESULT		Ready_Components(void* pArg);
	HRESULT Bind_ShaderResources() override;
	void Describe_Entity() override;

public:
	static CTriggerBox* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CTriggerBox* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;


};

NS_END