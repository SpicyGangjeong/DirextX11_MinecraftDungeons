#pragma once

#include "Client_Define.h"
#include "State_Player.h"

NS_BEGIN(Client)

class CState_Player_Run final : public CState_Player
{
public:
	typedef struct tagState_Player_Run_DESC : public CState_Player::STATE_PLAYER_DESC {

	}STATE_PLAYER_RUN_DESC;
private:
	CState_Player_Run(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	~CState_Player_Run() = default;

public:
	HRESULT OnAttacked() override;
	HRESULT Await() override;
	HRESULT Enter() override;
	HRESULT Update(_float fDeltaTime) override;
	HRESULT Exit() override;
	void Set_Destination(_float3 vDestination);

private:

private:
	void Move(_float fDeltaTime);
	virtual void Key_Input()override;
	HRESULT Initialize(void* pArg) override;
	_float3					m_vDestination = { };

public:
	static CState_Player_Run* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg);
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END