#pragma once

#include "Client_Define.h"
#include "State.h"

NS_BEGIN(Engine)
class CModel;
NS_END

NS_BEGIN(Client)

class CState_Skeleton abstract : public Engine::CState
{
public: // J_L_WEAPON
	enum Skeleton_STATE : unsigned long long {
		SHOT				= 1ULL << 0,
		HURT					= 1ULL << 1,
		IDLE					= 1ULL << 2,
		NOVELTY					= 1ULL << 3,
		STUN					= 1ULL << 4,
		WALK					= 1ULL << 5,
	};
public:
	typedef struct tagState_Skeleton_Desc : public CState::STATEDESC {
		const _float* fTargetDistance = { nullptr };
		const _int* iOwnerHp = { nullptr };
		size_t* stateMask = { nullptr };
	}State_Skeleton_DESC;
protected:
	CState_Skeleton(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	~CState_Skeleton() = default;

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
	class CModel* m_pModel = { nullptr };
	const _float* m_pTargetDistance = { nullptr };
	const _int*		m_pOwnerHp = { nullptr };

protected:
	virtual HRESULT Initialize(void* pArg) override;

public:
	virtual void Free() override;
};

NS_END