#pragma once

#include "Client_Define.h"
#include "State_Player.h"

NS_BEGIN(Client)

class CState_Player_Cadenza final : public CState_Player
{
public:
	typedef struct tagState_Player_Cadenza_Desc : public CState_Player::STATE_PLAYER_DESC {

	}State_Player_Cadenza_DESC;
private:
	CState_Player_Cadenza(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	~CState_Player_Cadenza() = default;

public:
	HRESULT OnAttacked() override;
	HRESULT Await() override;
	HRESULT Enter() override;
	HRESULT Update(_float fDeltaTime) override;
	HRESULT Exit() override;
	void Ready_CameraAnim(class CCamPosition_Cinematic* pCamFollowCinematic);

private:
	_bool m_bAttackable = true;
	_uint m_iCadenzaSequence = { 0};
	class CCamPosition_Cinematic* m_pCamFollowCinematic = { nullptr };

private:
	void Cadenza_Cinematic_SequenceZero();
	void Cadenza_Cinematic_SequenceOne();
	void Cadenza_Cinematic_SequenceTwo();
	virtual void Key_Input()override;
	void Create_Cadenza_SpreadingHitBox(_uint iKeyFrame);
	void Create_Effect();
	HRESULT Initialize(void* pArg) override;

public:
	static CState_Player_Cadenza* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg);
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END