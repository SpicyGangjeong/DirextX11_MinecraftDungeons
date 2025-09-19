#pragma once

#include "Client_Define.h"
#include "State.h"

NS_BEGIN(Engine)
class CModel;
NS_END

NS_BEGIN(Client)

class CState_Monster_Basic abstract : public Engine::CState
{
public:
	enum MONSTER_BASIC_STATE : unsigned long long {
		ATTACK					= 1ULL << 0,
		HURT					= 1ULL << 1,
		IDLE					= 1ULL << 2,
		NOVELTY					= 1ULL << 3,
		STUN					= 1ULL << 4,
		RUN						= 1ULL << 5,
		HOVER					= 1ULL << 6,
		KNOCKBACK				= 1ULL << 7,
		GRAPPLE					= 1ULL << 8,
	};
public:
	typedef struct tagState_Monster_Basic_Desc : public CState::STATEDESC {
		CModel*				pModel = { nullptr };
		const _float*		pTargetDistance = { nullptr };
		const _float4*		pTargetPos = { nullptr };
		const _int*			iOwnerHp = { nullptr };
		size_t*				stateMask = { nullptr };

		_float				fLerpDuration = {};
		_uint				iCurrentAnimIndex = {};
		_bool				bLoopAnim = {};
	}STATE_MONSTER_BASIC_DESC;
protected:
	CState_Monster_Basic(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	~CState_Monster_Basic() = default;

public:
	virtual HRESULT	Await()PURE;
	virtual HRESULT Enter()PURE;
	virtual HRESULT Update(_float fTimeDelta) override;
	virtual HRESULT Exit()PURE;

protected:
	virtual HRESULT OnAttacked()PURE;
	virtual HRESULT OnDamaged();
	void GazeTarget();
	void ChangeAnim();

protected:
	_uint			m_iCurrentAnimIndex = { 2 };
	_float			m_LerpDuration = { 0.1f };
	_bool			m_bLoopAnim = { true };
	CModel*			m_pModel = { nullptr };
	const _float*	m_pTargetDistance = { nullptr };
	const _float4*	m_pTargetPos = { nullptr };
	const _int*		m_pOwnerHp = { nullptr };

protected:
	virtual HRESULT Initialize(void* pArg) override;

public:
	virtual void Free() override;

	// CState을(를) 통해 상속됨
	void Describe_Entity() override;
};

NS_END