#pragma once

#include "Base.h"

NS_BEGIN(Engine)

NS_BEGIN(FSM)

class ENGINE_DLL CState abstract :public Engine::CBase
{
public:
	struct HASH {
		size_t operator()(const CState& s) const noexcept {
			return typeid(s).hash_code();
		}
	};
	typedef struct tagStateDesc {
		class CGameObject* pOwner = { nullptr };
		_ullong iState = {};
	}STATEDESC;
protected:
	CState(ID3D11Device * pDevice, ID3D11DeviceContext * pContext);
	virtual ~CState() = default;
public:
	virtual HRESULT	Await()PURE;
	virtual HRESULT Enter()PURE;
	virtual HRESULT Update(_float fDeltaTime)PURE;
	virtual HRESULT Exit()PURE;

	bool operator==(const CState& other) const {
		return typeid(this).hash_code() == typeid(other).hash_code()
			&& m_iState == other.m_iState;
	}

protected:
	virtual HRESULT Initialize(void* pArg)PURE;

protected:
	ID3D11Device*			m_pDevice = { nullptr };
	ID3D11DeviceContext*	m_pContext = { nullptr };
	class CGameInstance*	m_pGameInstance = { nullptr };
	class CGameObject*		m_pOwner = { nullptr };
	_ullong					m_iState = { 0 };

public:
	virtual void Free();
	virtual void Describe_Entity()PURE;
};


NS_END

NS_END