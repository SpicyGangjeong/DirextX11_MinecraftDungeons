#include "pch.h"
#include "Mouse_Manager.h"
#include "GameObject.h"


CMouse_Manager::CMouse_Manager(HWND g_hWnd, ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: m_ghWnd(g_hWnd)
	, m_pDevice(pDevice)
	, m_pContext(pContext)
{
	SAFE_ADDREF(pDevice);
	SAFE_ADDREF(pContext);
}

HRESULT CMouse_Manager::Initialize()
{
	GetCursorPos(&m_ptCurrentMouseCur);
	ScreenToClient(m_ghWnd, &m_ptCurrentMouseCur);
	m_ptOldMouseCur = m_ptCurrentMouseCur;

	D3D11_VIEWPORT	viewPort;
	_uint TargetViewPort = 1;
	m_pContext->RSGetViewports(&TargetViewPort, &viewPort);
	
	m_iWinCX = (_uint)viewPort.Width;
	m_iWinCY = (_uint)viewPort.Height;

	return S_OK;
}

void CMouse_Manager::Update()
{
	/* 뷰포트 마우스 좌표*/
	GetCursorPos(&m_ptCurrentMouseCur);

	m_vMove = { _float(m_ptCurrentMouseCur.x - m_ptOldMouseCur.x), _float(m_ptCurrentMouseCur.y - m_ptOldMouseCur.y) , 0.f };
	if (m_bLockMouseToCenter) {
		Lock_MouseToCenter();
	}
	m_ptOldMouseCur = m_ptCurrentMouseCur;

	GUI::Begin("Mouse_Manager");
	GUI::Text("Move %f, %f", m_vMove.x, m_vMove.y);
	GUI::Text("CurPos %d, %d", m_ptCurrentMouseCur.x, m_ptCurrentMouseCur.y);
	GUI::Text("Lock %d", m_bLockMouseToCenter);
	POINT pt = Get_MouseViewPortPos();
	GUI::Text("VPPOS: %d, %d", pt.x, pt.y);
	pt = Get_MouseScreenPos();
	GUI::Text("SCPOS: %d, %d", pt.x, pt.y);

	pt = Get_MouseViewPortPos();
	D3D11_VIEWPORT	viewPort;
	_uint TargetViewPort = 1;
	m_pContext->RSGetViewports(&TargetViewPort, &viewPort);
	GUI::Text("INV_VPPOS: %f, %f", pt.x - (viewPort.Width * 0.5f), pt.y -(viewPort.Height* 0.5f));

	GUI::End();
}

POINT CMouse_Manager::Get_MouseViewPortPos()
{
	POINT ptViewportPos = m_ptCurrentMouseCur;
	ScreenToClient(m_ghWnd, &ptViewportPos);
	return ptViewportPos;
}

POINT CMouse_Manager::Get_MouseScreenPos()
{
	return m_ptCurrentMouseCur;
}

POINT CMouse_Manager::Get_ScreenCenterPos()
{
	D3D11_VIEWPORT	viewPort;
	_uint TargetViewPort = 1;
	m_pContext->RSGetViewports(&TargetViewPort, &viewPort);

	RECT	currRect = {};
	GetWindowRect(m_ghWnd, &currRect);
	return { currRect.left + _long(viewPort.Width * 0.5f), currRect.top + _long(viewPort.Height * 0.5f) };
}

void CMouse_Manager::Lock_MouseToCenter()
{
	m_ptCurrentMouseCur = Get_ScreenCenterPos();
	SetCursorPos(m_ptCurrentMouseCur.x, m_ptCurrentMouseCur.y);
}

CMouse_Manager* CMouse_Manager::Create(HWND _g_hWnd, ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CMouse_Manager* pInstance = new CMouse_Manager(_g_hWnd, pDevice, pContext);

	if (FAILED(pInstance->Initialize()))
	{
		MSG_BOX("Failed to Created : CMouse_Manager");
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CMouse_Manager::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pDevice);
	SAFE_RELEASE(m_pContext);
}
