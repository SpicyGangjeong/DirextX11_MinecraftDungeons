#include "pch.h"
#include "Key_Manager.h"

CKey_Manager::CKey_Manager()
{
	ZeroMemory(m_bKeyState, sizeof(m_bKeyState));
}

bool CKey_Manager::Key_Pressing(int _iKey)
{
	if (GetAsyncKeyState(_iKey) & 0x8000)
		return true;

	return false;
}

bool CKey_Manager::Key_Up(int _iKey)
{
	if ((m_bKeyState[_iKey]))
	{
		if (!(GetAsyncKeyState(_iKey) & 0x8000))
		{
			m_bNewState[_iKey] = !m_bKeyState[_iKey];
			return true;
		}
	}
	return false;
}

bool CKey_Manager::Key_Down(int _iKey)
{
	if ((!m_bKeyState[_iKey]) && (GetAsyncKeyState(_iKey) & 0x8000))
	{
		m_bNewState[_iKey] = !m_bKeyState[_iKey];
		return true;
	}

	return false;
}

void CKey_Manager::Update()
{
	memcpy_s(m_bKeyState, sizeof(m_bKeyState), m_bNewState, sizeof(m_bNewState));
	for (int i = 0; i < VK_MAX; ++i)
	{
		if ((m_bKeyState[i]) && !(GetAsyncKeyState(i) & 0x8000)) {
			m_bKeyState[i] = !m_bKeyState[i];
		}

		if ((!m_bKeyState[i]) && (GetAsyncKeyState(i) & 0x8000)) {
			m_bKeyState[i] = !m_bKeyState[i];
		}
	}
	memcpy_s(m_bNewState, sizeof(m_bNewState), m_bKeyState, sizeof(m_bKeyState));
}

CKey_Manager* CKey_Manager::Create()
{
	return new CKey_Manager;
}

void CKey_Manager::Free()
{
	__super::Free();
}