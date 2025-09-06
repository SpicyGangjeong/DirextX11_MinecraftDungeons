#pragma once

#include "Client_Define.h"
#include "State_Player.h"

NS_BEGIN(Client)

class CState_Player_Transition final : public CState_Player
{
public:
	typedef struct tagState_Player_Transition_Desc : public CState_Player::STATE_PLAYER_DESC {

	}STATE_PLAYER_TRANSITION_DESC;
private:
	CState_Player_Transition(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	~CState_Player_Transition() = default;

public:
	HRESULT Await() override;
	HRESULT Enter() override;
	HRESULT Update(_float fDeltaTime) override;
	HRESULT Exit() override;

private:
	pair<_uint, _uint>	m_iSteveITransitionIndex = {};
	pair<_uint, _uint>	m_iReaperTransitionIndex = {};

private:
	virtual void Key_Input()override;
	HRESULT Initialize(void* pArg) override;

public:
	static CState_Player_Transition* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg);
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END