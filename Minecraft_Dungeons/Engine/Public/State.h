#pragma once

#include "Base.h"

NS_BEGIN(Engine)

NS_BEGIN(FSM)

class ENGINE_DLL CState abstract :public Engine::CBase
{
protected:
	CState(ID3D11Device * pDevice, ID3D11DeviceContext * pContext);
	virtual ~CState() = default;
public:
	virtual HRESULT	Await()PURE;
	virtual HRESULT Enter()PURE;
	virtual HRESULT Update()PURE;
	virtual HRESULT Exit()PURE;

protected:
	virtual HRESULT Initialize(void* pArg);

protected:
	ID3D11Device* m_pDevice = { nullptr };
	ID3D11DeviceContext* m_pContext = { nullptr };
	class CGameInstance* m_pGameInstance = { nullptr };
	class CGameObject* m_pOwner = { nullptr };
	_ullong		m_iState = { 0 };

public:
	virtual void Free();
	virtual void Describe_Entity()PURE;
};


NS_END

NS_END