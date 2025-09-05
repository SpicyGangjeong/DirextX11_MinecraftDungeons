#pragma once

#include "Base.h"

NS_BEGIN(Engine)

NS_BEGIN(FSM)

class CFSM final : public CBase
{
private:
	CFSM();
	virtual ~CFSM() = default;

public:
	void ChangeState(class CState* pNewState);
	void Update(_float fDeltaTime);

private:
	HRESULT Initialize(HINSTANCE hInst, HWND hWnd);

private:
	class CState* m_pPrevState = nullptr;
	class CState* m_pCurrentState = nullptr;
public:
	static CFSM* Create(HINSTANCE hInstance, HWND hWnd);
	virtual void			Free() override;
};

NS_END

NS_END