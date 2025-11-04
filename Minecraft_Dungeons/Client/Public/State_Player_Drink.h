#pragma once

#include "Client_Define.h"
#include "State_Player.h"

NS_BEGIN(Engine)
class CBuffPart;
NS_END

NS_BEGIN(Client)

class CState_Player_Drink final : public CState_Player
{
public:
	typedef struct tagState_Player_Drink_Desc : public CState_Player::STATE_PLAYER_DESC {

	}State_Player_Drink_DESC;
private:
	CState_Player_Drink(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	~CState_Player_Drink() = default;

public:
	HRESULT OnAttacked() override;
	HRESULT Await() override;
	HRESULT Enter() override;
	HRESULT Update(_float fDeltaTime) override;
	HRESULT Exit() override;

private:
	CBuffPart* m_pBuffPart = { nullptr };
private:
	virtual void Key_Input()override;
	HRESULT Initialize(void* pArg) override;

public:
	static CState_Player_Drink* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg);
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END