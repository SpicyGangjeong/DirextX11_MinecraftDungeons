#pragma once

#include "Base.h"

NS_BEGIN(Engine)

class CKey_Manager final : public CBase
{
private:
	CKey_Manager();
	virtual ~CKey_Manager() = default;

public:
	// 꾹 누를 때
	bool		Key_Pressing(int _iKey);
	// 눌렀다가 뗐을 때
	bool		Key_Up(int _iKey);
	// 누른 타이밍 딱 한 번 만
	bool		Key_Down(int _iKey);

	void		Update();
private:
	bool		m_bKeyState[VK_MAX];
	bool		m_bNewState[VK_MAX];


public:
	static CKey_Manager*	Create();
	virtual void			Free() override;
};

NS_END