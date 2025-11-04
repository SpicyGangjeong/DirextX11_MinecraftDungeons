#pragma once

#include "Client_Define.h"
#include "State.h"

NS_BEGIN(Engine)
class CModel;
NS_END

NS_BEGIN(Client)

class CState_Valtan abstract : public CState
{
public:
	enum VALTAN_STATE : unsigned long long {
		FIRST_DEAD			= 1ULL << 0,
		SECOND_DEAD			= 1ULL << 1,
		BATTLE				= 1ULL << 2,
		IDLE				= 1ULL << 3,
		RUN					= 1ULL << 4,
		FINALSTART			= 1ULL << 5,
		CROSSSTRIKE			= 1ULL << 6,
		FRONTSTRIKE			= 1ULL << 7,
		HEAVYSTRIKE			= 1ULL << 8,
		JUMPSTRIKE			= 1ULL << 9,
		SPIN				= 1ULL << 10,
		GAZEATTACK			= 1ULL << 11,
		TACKLE				= 1ULL << 12,
		TURN				= 1ULL << 13,
		HURT				= 1ULL << 14,
		ATTSPIN				= 1ULL << 15,
		INTRO				= 1ULL << 31,
	};
public:
	typedef struct tagState_Valtan_Desc : public CState::STATEDESC {
		CModel*				pModel = { nullptr };
		const _float*		pTargetDistance = { nullptr };
		const _float4*		pTargetPos = { nullptr };
		const _int*			iOwnerHp = { nullptr };
		size_t*				stateMask = { nullptr };

		_float				fLerpDuration = {};
		_uint				iCurrentAnimIndex = {};
		_bool				bLoopAnim = {};
		VALTAN_STATE		eStateType = {};
	}STATE_VALTAN_DESC;
protected:
	CState_Valtan(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	~CState_Valtan() = default;

public:
	virtual HRESULT	Await()PURE;
	virtual HRESULT Enter()PURE;
	virtual HRESULT Update(_float fTimeDelta) override;
	virtual HRESULT Exit()PURE;

protected:
	virtual HRESULT OnAttacked()PURE;
	virtual HRESULT OnDead();
	virtual HRESULT OnDamaged();
	void ChangeAnim();
	void GazeTarget();

protected:
	_uint			m_iCurrentAnimIndex = { 2 };
	_float			m_LerpDuration = { 0.1f };
	_bool			m_bLoopAnim = { true };
	class CModel*	m_pModel = { nullptr };
	const _float*	m_pTargetDistance = { nullptr };
	const _int*		m_pOwnerHp = { nullptr };
	const _float4*	m_pTargetPos = { nullptr };
	VALTAN_STATE	m_eStateType = {};

protected:
	virtual HRESULT Initialize(void* pArg) override;

public:
	virtual void Free() override;

	// CState을(를) 통해 상속됨
	void Describe_Entity() override;
};

NS_END