#pragma once

#include "Transform.h"
#include "GameInstance.h"

NS_BEGIN(Engine)

class ENGINE_DLL CGameObject abstract 
	: public CBase
{
protected:
	CGameObject(ID3D11Device * pDevice, ID3D11DeviceContext * pContext);
	CGameObject(const CGameObject& rhs);
	virtual ~CGameObject() = default;

public:
	virtual void Priority_Update(_float fTimeDelta);
	virtual void Update(_float fTimeDelta);
	virtual void Late_Update(_float fTimeDelta);
	virtual HRESULT Render();
	virtual HRESULT Render_Shadow() { return S_OK; }
	virtual HRESULT Render_Blur() { return S_OK; }
	virtual _float Get_Depth();
	virtual void OnCollision(CGameObject* pOther = nullptr);
	virtual void OnHit(CGameObject * pOther, CGameObject* pCaller = nullptr);
	virtual _vector Get_WorldPosVector();
	_bool	isDead() const { return m_bDead; }
	void	Set_Dead() { m_bDead = true; }
	_uint	Get_ObjectTag() const { return m_iObjectTag; }
	_uint	GetCollisionID() const { return m_iCollisionID; }

public:
	template<typename T>
	HRESULT Add_Component(const _string& strPartKey, _uint iPrototypeLevelIndex, T** ppOut, void* pArg = nullptr) {

		if (nullptr != Find_Component<T>(strPartKey)) {
			return E_FAIL;
		}

		T* pComponent = m_pGameInstance->Clone_Prototype<T>(iPrototypeLevelIndex, pArg, this);

		if (nullptr == pComponent) {
			return E_FAIL;
		}
		
		pair<unordered_map<_string, class CComponent*>::iterator, _bool> pairResult = m_Components.emplace(strPartKey, pComponent);
		if (true != pairResult.second) { // 삽입 실패
			assert(false); // 해당 string은 이미 차지되어 있습니다.
			SAFE_RELEASE(pComponent);
			return E_FAIL;
		}

		*ppOut = pComponent;
		SAFE_ADDREF(pComponent);

		return S_OK;
	}
	template<typename T>
	T* Find_Component(const _string& strPartKey) {
		unordered_map<_string, class CComponent*>::iterator iter = m_Components.find(strPartKey);

		if (iter != m_Components.end() && typeid(*(*iter).second) == typeid(T))
		{
			return dynamic_cast<T*>((*iter).second);
		}
		return nullptr;
	}

protected:
	virtual HRESULT Initialize_Prototype();
	virtual HRESULT Initialize(void* pArg);

	void Compute_Depth();

protected:
	ID3D11Device*				m_pDevice = { nullptr };
	ID3D11DeviceContext*		m_pContext = { nullptr };
	class CGameInstance*		m_pGameInstance = { nullptr };
	class CGameObject*			m_pOwner = { nullptr };
	class CTransform*			m_pTransformCom = { nullptr };

	unordered_map<_string, class CComponent*>		m_Components;
	_uint	m_iCollisionID = {};
	_uint	m_iObjectTag = {};
	_float	m_fCamDepth = { FLT_MAX };
	_bool	m_bDead = { false };
protected:
	virtual HRESULT		Bind_ShaderResources()PURE;
	virtual HRESULT		Ready_Components(void* pArg);
public:
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner = nullptr)PURE;
	virtual void Free() override;
	virtual void Describe_Entity()PURE;
};

NS_END