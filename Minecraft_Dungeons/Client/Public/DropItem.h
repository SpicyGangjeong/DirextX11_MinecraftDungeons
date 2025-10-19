#pragma once

#include "Client_Define.h"
#include "GameObject.h"

NS_BEGIN(Engine)
class CModel;
class CShader;
NS_END

NS_BEGIN(Client)

class CDropItem final : public CGameObject
{
public:
	typedef struct tagDropItem_Desc {
		_uint iItemCode = {};
		_float3 vDeltaDirection = {};
		_float3 vInitialPos = {};
		CNavigation::NAVIGATION_DESC Desc = {};
	}DROPITEM_DESC;
private:
	CDropItem(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CDropItem(const CDropItem& rhs);
	virtual ~CDropItem() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual HRESULT Render_Shadow() override;
	virtual void OnCollision(CGameObject* pOther = nullptr) override;
	virtual void OnHit(CGameObject* pOther, CGameObject* pCaller = nullptr) override;

private:
	CModel*			m_pModelCom = { nullptr };
	CShader*		m_pShaderCom = { nullptr };
	CNavigation*	m_pNavigationCom = { nullptr };
	CCollider*		m_pColliderCom = { nullptr };
	CGameObject*	m_pTarget = { nullptr };
	_uint			m_iItemCode = {};
	_float3			m_vDeltaDirection = {};
	_float			m_fMaxDuration = {};
	_float			m_fAccumultatedDuration = { 0.f };
	_float			m_fMinimumWaitTime = { 2.f };
	
private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual HRESULT Ready_Components(void* pArg) override;
	virtual HRESULT Bind_ShaderResources() override;
	void Get_Momentum();

public:
	static CDropItem* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END