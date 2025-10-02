#pragma once

#include "Client_Define.h"
#include "State.h"

NS_BEGIN(Engine)
class CModel;
NS_END

NS_BEGIN(Client)

class CState_ShadowClone abstract : public Engine::CState
{
public:
	enum SHADOWCLONE_STATE : unsigned long long {
		IDLE				= 1ULL << 0,
		ATTACK				= 1ULL << 1,
		RUN					= 1ULL << 2,
		HURT				= 1ULL << 5,
		HOVER				= 1ULL << 6,
		DANCEOFFURY			= 1ULL << 32,
		RAGESPEAR			= 1ULL << 34,
		GLOWINGBRAND		= 1ULL << 37,
		SILENTSMASHER		= 1ULL << 38,
	};
public:
	typedef struct tagState_ShadowClone_Desc : public CState::STATEDESC {
		size_t*			stateMask = { nullptr };
		_float 			fAnimLerpDuration = { 0.1f };
		_uint			iAnimStartIndex = {};
		_bool			bLoopAnim = { true };
		class CModel*	pModel = { nullptr };
		SHADOWCLONE_STATE		eStateType = {};
	}State_ShadowClone_DESC;
protected:
	CState_ShadowClone(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	~CState_ShadowClone() = default;

public:
	virtual HRESULT	Await()PURE;
	virtual HRESULT Enter()PURE;
	virtual HRESULT Update(_float fTimeDelta) override;
	virtual HRESULT Exit()PURE;

protected:
	virtual HRESULT OnAttacked()PURE;
	virtual HRESULT OnDead();
	HRESULT InputSkill();
	virtual HRESULT OnDamaged();
	void LookAtMousePos();
	void			ChangeAnim();
	virtual void KeyInput();
	void ProcessSkill();

protected:
	 _float 				m_fAnimLerpDuration = { 0.1f };
	 _uint					m_iAnimStartIndex = {};
	 _bool					m_bLoopAnim = { true };
	 SHADOWCLONE_STATE		m_eState = {};
	class CModel*			m_pModel = { nullptr };
	class CInfoInstance*	m_pInfoInstance = { nullptr };
protected:
	virtual HRESULT Initialize(void* pArg) override;

public:
	virtual void Free() override;

	// CState을(를) 통해 상속됨
	void Describe_Entity() override;
};

NS_END