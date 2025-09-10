#pragma once

#include "Client_Define.h"
#include "State.h"

NS_BEGIN(Engine)
class CModel;
NS_END

NS_BEGIN(Client)

class CState_RedStoneMonstrosity abstract : public Engine::CState
{
public:
	enum REDSTONEMONSTROSITY_STATE : unsigned long long {
		SHOT				= 1ULL << 0,
		DOWN				= 1ULL << 1,
		IDLE				= 1ULL << 2,
		SHORKWAVE			= 1ULL << 3,
		NOTIMPLEMENT0		= 1ULL << 4,
		CATAPULT			= 1ULL << 5,
		SHOTGUN				= 1ULL << 6,
		NOTIMPLEMENT1		= 1ULL << 7,
		STUN				= 1ULL << 8,
		RUN					= 1ULL << 9,
		AWAKE				= 1ULL << 10,
	};
public:
	typedef struct tagState_RedStoneMonstrosity_Desc : public CState::STATEDESC {
		const _float* fTargetDistance = { nullptr };
		const _int* iOwnerHp = { nullptr };
		size_t* stateMask = { nullptr };
	}State_RedStoneMonstrosity_DESC;
protected:
	CState_RedStoneMonstrosity(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	~CState_RedStoneMonstrosity() = default;

public:
	virtual HRESULT	Await()PURE;
	virtual HRESULT Enter()PURE;
	virtual HRESULT Update(_float fTimeDelta) override;
	virtual HRESULT Exit()PURE;

protected:
	virtual HRESULT OnAttacked()PURE;
	virtual HRESULT OnDead();
	void ChangeAnim();

protected:
	_uint			m_iCurrentAnimIndex = { 2 };
	_float			m_LerpDuration = { 0.1f };
	_bool			m_bLoopAnim = { true };
	class CModel*	m_pModel = { nullptr };
	const _float*	m_pTargetDistance = { nullptr };
	const _int*		m_pOwnerHp = { nullptr };

protected:
	virtual HRESULT Initialize(void* pArg) override;

public:
	virtual void Free() override;
};

NS_END