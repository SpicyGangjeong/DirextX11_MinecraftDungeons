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
	//ScreenToClient(m_ghWnd, &m_ptCurrentMouseCur);

	m_vMove = { _float(m_ptCurrentMouseCur.x - m_ptOldMouseCur.x), _float(m_ptCurrentMouseCur.y - m_ptOldMouseCur.y) };
	if (m_bLockMouseToCenter) {
		Lock_MouseToCenter();
	}
	m_ptOldMouseCur = m_ptCurrentMouseCur;

	Picking();
}

void CMouse_Manager::Picking()
{

	//_float4  vMousePos = {};
	//POINT  vViewPortMousePos = {};

	//GetCursorPos(&vViewPortMousePos);
	//ScreenToClient(m_ghWnd, &vViewPortMousePos);

	///* 뷰포트 좌표를 투영 스페이스 좌표로 바꾸는 작업 */
	//vMousePos.x = vViewPortMousePos.x / (m_iWinCX * 0.5f) - 1.f;
	//vMousePos.y = vViewPortMousePos.y / -(m_iWinCY * 0.5f) + 1.f;
	//vMousePos.z = 0.f; // 근평면상의 좌표이기 때문에 0
	//vMousePos.w = 1.f; // W 나누기를 수행한 상태이기 때문에 1

	///* 투영스페이스 좌표 -> 뷰스페이스 좌표*/

	//_float4x4  projSpace_Inv_Matrix{};

	//m_pGraphic_Device->GetTransform(D3DTS_PROJECTION, &projSpace_Inv_Matrix);
	//D3DXMatrixInverse(&projSpace_Inv_Matrix, nullptr, &projSpace_Inv_Matrix);

	//D3DXVec4Transform(&vMousePos, &vMousePos, &projSpace_Inv_Matrix);

	///* 뷰스페이스 좌표  -> 월드 스페이스 좌표*/

	//_float3    vRayPos, vRayDir = {};

	//vRayPos = _float3{ 0.f,0.f,0.f }; // 뷰포트 상에서 카메라의 위치는 0,0,0
	//vRayDir = _float3{ vMousePos.x - 0.f, vMousePos.y - 0.f , vMousePos.z - 0.f }; // 레이의 방향벡터는 마우스위치에서 카메라 위치 뺀 값

	//_float4x4  viewSpace_Inv_Matrix{};

	//m_pGraphic_Device->GetTransform(D3DTS_VIEW, &viewSpace_Inv_Matrix);
	//D3DXMatrixInverse(&viewSpace_Inv_Matrix, nullptr, &viewSpace_Inv_Matrix);

	//D3DXVec3TransformCoord(&m_vRayPos[ENUM_CLASS(RAY::WORLD)], &vRayPos, &viewSpace_Inv_Matrix);
	//D3DXVec3TransformNormal(&m_vRayDir[ENUM_CLASS(RAY::WORLD)], &vRayDir, &viewSpace_Inv_Matrix);


	//D3DXVec3Normalize(&m_vRayDir[ENUM_CLASS(RAY::WORLD)], &m_vRayDir[ENUM_CLASS(RAY::WORLD)]);
}

HRESULT CMouse_Manager::Ray_WorldToLocal(_float4x4* _InvWorldMatrix)
{
	if (_InvWorldMatrix == nullptr)
		return E_FAIL;

	//D3DXVec3TransformCoord(&m_vRayPos[ENUM_CLASS(RAY::LOCAL)], &m_vRayPos[ENUM_CLASS(RAY::WORLD)], _InvWorldMatrix);
	//D3DXVec3TransformNormal(&m_vRayDir[ENUM_CLASS(RAY::LOCAL)], &m_vRayDir[ENUM_CLASS(RAY::WORLD)], _InvWorldMatrix);

	//D3DXVec3Normalize(&m_vRayDir[ENUM_CLASS(RAY::LOCAL)], &m_vRayDir[ENUM_CLASS(RAY::LOCAL)]);

	return S_OK;
}

_bool CMouse_Manager::MousePicking_InLocalSapce(const _float3& _vPointA, const _float3& _vPointB, const _float3& _vPointC, _float3* pOut)
{
	_bool isCollision = {};

	//_float fU, fV, fDest = {};

	//isCollision = D3DXIntersectTri(&_vPointA, &_vPointB, &_vPointC, &m_vRayPos[ENUM_CLASS(RAY::LOCAL)], &m_vRayDir[ENUM_CLASS(RAY::LOCAL)],
	//	&fU, &fV, &fDest);

	//if (isCollision == true)
	//{
	//	*pOut = m_vRayPos[ENUM_CLASS(RAY::LOCAL)] + m_vRayDir[ENUM_CLASS(RAY::LOCAL)] * fDest;
	//}

	return isCollision;
}

_bool CMouse_Manager::MousePicking_InWorldSapce(const _float3& _vPointA, const _float3& _vPointB, const _float3& _vPointC, _float3* pOut)
{
	_bool isCollision = {};

	//_float fU, fV, fDest = {};

	//isCollision = D3DXIntersectTri(&_vPointA, &_vPointB, &_vPointC, &m_vRayPos[ENUM_CLASS(RAY::WORLD)], &m_vRayDir[ENUM_CLASS(RAY::WORLD)],
	//	&fU, &fV, &fDest);

	//if (isCollision == true)
	//{
	//	*pOut = m_vRayPos[ENUM_CLASS(RAY::WORLD)] + m_vRayDir[ENUM_CLASS(RAY::WORLD)] * fDest;
	//}

	return isCollision;
}

POINT CMouse_Manager::Get_MouseViewPortPos()
{
	POINT ptViewportPos = {};
	GetCursorPos(&ptViewportPos);
	ScreenToClient(m_ghWnd, &ptViewportPos);
	return ptViewportPos;
}

POINT CMouse_Manager::Get_MouseScreenPos()
{
	POINT ptScreenPos = {};
	GetCursorPos(&ptScreenPos);
	return ptScreenPos;
}

void CMouse_Manager::Set_MouseObject(CGameObject* _pMouse)
{
	if (_pMouse != nullptr && m_pMouseObject == nullptr)
		m_pMouseObject = _pMouse;
}

void CMouse_Manager::Change_MouseVisible(_bool _bVisible)
{
	//m_pMouseObject->Set_Visible(_bVisible);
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
	//ScreenToClient(m_ghWnd, &m_ptCurrentMouseCur);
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
