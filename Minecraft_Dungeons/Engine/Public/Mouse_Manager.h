#pragma once
#include "Base.h"

NS_BEGIN(Engine)
class ENGINE_DLL CMouse_Manager final : public CBase
{
public:
	enum class RAY { LOCAL, WORLD, END };

private:
	CMouse_Manager(HWND g_hWnd, ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~CMouse_Manager() = default;

public:
	void	Update();
	void    Render();
	void    Picking();
	HRESULT Ray_WorldToLocal(_float4x4* _InvWorldMatrix);
	_bool   MousePicking_InLocalSapce(const _float3& _vPointA, const _float3& _vPointB, const _float3& _vPointC, _float3* pOut);
	_bool   MousePicking_InWorldSapce(const _float3& _vPointA, const _float3& _vPointB, const _float3& _vPointC, _float3* pOut);

	_float2 Get_MouseMove() { return m_vMove; }
	POINT	Get_MouseViewPortPos();
	POINT	Get_MouseScreenPos();

	_bool	Toggle_MouseCenter() { return m_bLockMouseToCenter = !m_bLockMouseToCenter; }
	_bool	Set_MouseCenter(_bool _isLock) { return m_bLockMouseToCenter = _isLock; }
	void	Set_MouseObject(class CGameObject* _pMouse);
	void    Change_MouseVisible(_bool _bVisible);
private:
	HWND					m_ghWnd = {};
	ID3D11Device*			m_pDevice = { nullptr };
	ID3D11DeviceContext*	m_pContext = { nullptr };

	POINT			m_ptCurrentMouseCur = {};
	POINT			m_ptOldMouseCur = {};

	_float3			m_vRayPos[ENUM_CLASS(RAY::END)] = {};
	_float3			m_vRayDir[ENUM_CLASS(RAY::END)] = {};
	_float2			m_vMove = {};

	_uint			m_iWinCX = {};
	_uint			m_iWinCY = {};

	_bool			m_bLockMouseToCenter = { false };

	class CGameObject* m_pMouseObject = { nullptr };
private:
	HRESULT Initialize();
	POINT	Get_ScreenCenterPos();
	void	Lock_MouseToCenter();
public:
	static CMouse_Manager* Create(HWND _g_hWnd, ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual void Free() override;
};
NS_END

