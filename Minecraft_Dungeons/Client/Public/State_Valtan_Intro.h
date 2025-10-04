#pragma once

#include "Client_Define.h"
#include "State_Valtan.h"

NS_BEGIN(Client)

class CState_Valtan_Intro final : public CState_Valtan
{
public:
	typedef struct tagState_Valtan_Intro_Desc : public CState_Valtan::STATE_VALTAN_DESC {
	}State_Valtan_Intro_DESC;
private:
	CState_Valtan_Intro(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	~CState_Valtan_Intro() = default;

public:
	HRESULT OnAttacked() override;
	HRESULT Await() override;
	HRESULT Enter() override;
	HRESULT Update(_float fDeltaTime) override;
	HRESULT Exit() override;
	void Ready_CameraAnim(class CCamPosition_Cinematic* pCamPosition);

private:
	_uint m_iValtanIntroSequence = { 0 };
	class CCamPosition_Cinematic* m_pCamFollowCinematic = { nullptr };

private:
	HRESULT Initialize(void* pArg) override;

public:
	static CState_Valtan_Intro* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg);
	virtual void Free() override;
	void Describe_Entity() override;

};

NS_END