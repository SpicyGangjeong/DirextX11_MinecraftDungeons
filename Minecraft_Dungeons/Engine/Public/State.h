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
	inline void		Enable_State(size_t stateMask)		{ *m_pStateMask |= stateMask; }
	inline void		Disable_State(size_t stateMask)		{ *m_pStateMask &= ~stateMask; }
	inline _bool	IsEnable(size_t stateMask) const	{ return (*m_pStateMask & stateMask) != 0; }
	inline void		Set_State(size_t initialStateMask)	{ *m_pStateMask = initialStateMask; }

protected:
	virtual HRESULT Initialize(void* pArg)PURE;

protected:
	ID3D11Device*			m_pDevice = { nullptr };
	ID3D11DeviceContext*	m_pContext = { nullptr };
	class CGameInstance*	m_pGameInstance = { nullptr };
	class CContainerObject*	m_pOwner = { nullptr };
	class CTransform*		m_pTransform = { nullptr };
	class CFSMPart*				m_pFSM = { nullptr };
	size_t*					m_pStateMask = { nullptr };

public:
	virtual void Free();
	virtual void Describe_Entity()PURE;
};


NS_END
