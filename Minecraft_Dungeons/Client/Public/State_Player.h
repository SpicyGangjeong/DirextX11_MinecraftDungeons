#pragma once

#include "Client_Define.h"
#include "State.h"

NS_BEGIN(Engine)
class CModel;
NS_END

NS_BEGIN(Client)

class CState_Player abstract : public CState
{
public:
	enum PLAYER_STATE : _u64Flag {
		IDLE				= 1ULL << 0,
		ATTACK				= 1ULL << 1,
		RUN					= 1ULL << 2,
		TRANSITION			= 1ULL << 3,
		ROLL				= 1ULL << 4,
		HURT				= 1ULL << 5,
		HOVER				= 1ULL << 6,
		SETBLOCK			= 1ULL << 21,
		TNT					= 1ULL << 22,
		DRINK				= 1ULL << 23,
		DISTORTION			= 1ULL << 31,
		DANCEOFFURY			= 1ULL << 32,
		NIGHTMARE			= 1ULL << 33,
		RAGESPEAR			= 1ULL << 34,
		SHADOWTRAP			= 1ULL << 35,
		SHADOWDOT			= 1ULL << 36,
		GLOWINGBRAND		= 1ULL << 37,
		SILENTSMASHER		= 1ULL << 38,
		CADENZA				= 1ULL << 39,



		NIGHTMARE_2			= 1ULL << 50,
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

protected:
	virtual HRESULT OnAttacked()PURE;
	virtual void Key_Input()PURE;
	void LookAtMousePos();
	HRESULT InputSystem();
	HRESULT InputSkill();
	HRESULT InputAttack();
	HRESULT InputRun();
	void ProcessSkill();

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
	class CInfoInstance*	m_pInfoInstance = { nullptr };

protected:
	virtual HRESULT Initialize(void* pArg) override;

public:
	virtual void Free() override;
};

NS_END