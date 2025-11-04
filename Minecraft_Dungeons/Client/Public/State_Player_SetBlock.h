#pragma once

#include "Client_Define.h"
#include "State_Player.h"

NS_BEGIN(Client)

class CState_Player_SetBlock final : public CState_Player
{
public:
	typedef struct tagState_Player_SetBlock_Desc : public CState_Player::STATE_PLAYER_DESC {

	}STATE_PLAYER_SETBLOCK_DESC;
private:
	CState_Player_SetBlock(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	~CState_Player_SetBlock() = default;

public:
	HRESULT OnAttacked() override;
	HRESULT Await() override;
	HRESULT Enter() override;
	HRESULT Update(_float fDeltaTime) override;
	HRESULT Exit() override;

private:
	_float2 m_fPowerStat = { 3000.f, 680.f };

private:
	virtual void Key_Input()override;
	HRESULT Initialize(void* pArg) override;

public:
	static CState_Player_SetBlock* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg);
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END