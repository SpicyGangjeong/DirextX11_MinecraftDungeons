#pragma once

#include "Client_Define.h"
#include "State_RedStoneMonstrosity.h"

NS_BEGIN(Client)

class CState_RedStoneMonstrosity_Down final : public CState_RedStoneMonstrosity
{
public:
	typedef struct tagState_RedStoneMonstrosity_Down_Desc : public CState_RedStoneMonstrosity::State_RedStoneMonstrosity_DESC {

	}State_RedStoneMonstrosity_Down_DESC;
private:
	CState_RedStoneMonstrosity_Down(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	~CState_RedStoneMonstrosity_Down() = default;

public:
	HRESULT OnAttacked() override;
	HRESULT Await() override;
	HRESULT Enter() override;
	HRESULT Update(_float fDeltaTime) override;
	HRESULT Exit() override;

private:

private:
	HRESULT Initialize(void* pArg) override;

public:
	static CState_RedStoneMonstrosity_Down* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg);
	virtual void Free() override;
	void Describe_Entity() override;

};

NS_END