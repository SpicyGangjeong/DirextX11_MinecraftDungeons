#pragma once

#include "Client_Define.h"
#include "State.h"

NS_BEGIN(Engine)
class CModel;
NS_END

NS_BEGIN(Client)

class CState_Player abstract : public Engine::CState
{
public:
	enum PLAYER_STATE {
		IDLE				= 1ULL << 0,
		ATTACK				= 1ULL << 1,
		RUN					= 1ULL << 2,
		TRANSITION			= 1ULL << 3,
		ROLL				= 1ULL << 4,
		HURT				= 1ULL << 5,
		SETBLOCK			= 1ULL << 21,
		DISTORTION			= 1ULL << 31,

	};
public:
	typedef struct tagState_Player_Desc : public CState::STATEDESC {
		size_t* stateMask = { nullptr };
	}STATE_PLAYER_DESC;
protected:
	CState_Player(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	~CState_Player() = default;

public:
	virtual HRESULT	Await()PURE;
	virtual HRESULT Enter()PURE;
	virtual HRESULT Update(_float fTimeDelta) override;
	virtual HRESULT Exit()PURE;
	inline void		Enable_State(size_t stateMask) { *m_pStateMask |= stateMask; }
	inline void		Disable_State(size_t stateMask) { *m_pStateMask &= ~stateMask; }
	inline _bool	IsEnable(size_t stateMask) const { return (*m_pStateMask & stateMask) != 0; }
	inline void		Set_State(size_t initialStateMask) { *m_pStateMask = initialStateMask; }

protected:
	virtual HRESULT OnAttacked()PURE;
	virtual void Key_Input()PURE;
	HRESULT InputSystem();
	HRESULT InputSkill();
	HRESULT InputAttack();
	HRESULT InputRun();

	void IncreaseAnimIndexOffset();
	void ChangeAnim();

protected:
	pair<_float, _float>	m_fAnimLerpDuration = { 0.1f, 0.1f };
	pair<_uint, _uint>		m_iSteveAnimStartIndex = {};
	pair<_uint, _uint>		m_iReaperAnimStartIndex = {};
	pair<_uint, _uint>		m_iAdditionalAnimIndexMax = {};
	pair<_uint, _uint>		m_iAdditionalAnimIndexOffset = { 0, 0 };
	pair<_bool, _bool>		m_bLoopAnim = { true, true };
	class CModel*			m_pModels[ENUM_CLASS(STANCE::END)] = { nullptr, nullptr };
	const STANCE*			m_pStance = { nullptr };
	size_t*					m_pStateMask = { nullptr };

protected:
	virtual HRESULT Initialize(void* pArg) override;

public:
	virtual void Free() override;
};

NS_END