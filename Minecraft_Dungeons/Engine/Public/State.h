#pragma once

#include "Base.h"

NS_BEGIN(Engine)

class ENGINE_DLL CState abstract :public CBase
{
public:
	typedef struct tagStateDesc {
		class CContainerObject* pOwner = { nullptr };
	}STATEDESC;

protected:
	CState(ID3D11Device * pDevice, ID3D11DeviceContext * pContext);
	virtual ~CState() = default;
public:
	virtual HRESULT	Await()PURE;
	virtual HRESULT Enter()PURE;
	virtual HRESULT Update(_float fDeltaTime)PURE;
	virtual HRESULT Exit()PURE;

protected:
	virtual HRESULT Initialize(void* pArg)PURE;

protected:
	ID3D11Device*			m_pDevice = { nullptr };
	ID3D11DeviceContext*	m_pContext = { nullptr };
	class CGameInstance*	m_pGameInstance = { nullptr };
	class CContainerObject*	m_pOwner = { nullptr };
	class CModel*			m_pModel = { nullptr };
	class CTransform*		m_pTransform = { nullptr };
	class CFSM*				m_pFSM = { nullptr };

public:
	virtual void Free();
	virtual void Describe_Entity()PURE;
};


NS_END
