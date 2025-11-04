#pragma once

#include "Client_Define.h"
#include "State_Player.h"

NS_BEGIN(Client)

class CState_Player_Distortion final : public CState_Player
{
public:
	typedef struct tagState_Player_Distortion_Desc : public CState_Player::STATE_PLAYER_DESC {
		class CBody_CapturePart* pBodyPart = { nullptr };
	}STATE_PLAYER_DISTORTION_DESC;
private:
	CState_Player_Distortion(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	~CState_Player_Distortion() = default;

public:
	HRESULT OnAttacked() override;
	HRESULT Await() override;
	HRESULT Enter() override;
	HRESULT Update(_float fDeltaTime) override;
	HRESULT Exit() override;

private:
	CBody_CapturePart*	m_pCapturePart = { nullptr };
	class CBody_Reaper*	m_pBodyPart= { nullptr };
	_bool m_bAttackable = true;
private:
	virtual void Key_Input()override;
	void Create_DistortionHitBox();
	HRESULT Initialize(void* pArg) override;

public:
	static CState_Player_Distortion* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg);
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END