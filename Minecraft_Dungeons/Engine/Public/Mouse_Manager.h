#pragma once
#include "Base.h"

NS_BEGIN(Engine)
class ENGINE_DLL CMouse_Manager final : public CBase
{
private:
	CMouse_Manager(HWND g_hWnd, ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~CMouse_Manager() = default;

public:
	void	Update();
	void    Render();
	//_float2 Get_MouseMove() { return m_vMove; }
	POINT	Get_MouseViewPortPos();
	POINT	Get_MouseScreenPos();

	_bool	Toggle_MouseCenter() { return m_bLockMouseToCenter = !m_bLockMouseToCenter; }

private:
	HWND					m_ghWnd = {};
	ID3D11Device*			m_pDevice = { nullptr };
	ID3D11DeviceContext*	m_pContext = { nullptr };

	POINT			m_ptCurrentMouseCur = {};
	POINT			m_ptOldMouseCur = {};

	_float2			m_vMove = {};

	_uint			m_iWinCX = {};
	_uint			m_iWinCY = {};

	_bool			m_bLockMouseToCenter = { false };

private:
	HRESULT Initialize();
	POINT	Get_ScreenCenterPos();
	void	Lock_MouseToCenter();
public:
	static CMouse_Manager* Create(HWND _g_hWnd, ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual void Free() override;
};
NS_END

