#pragma once
#include "Base.h"

NS_BEGIN(Engine)
class CCamera;

class CCamera_Manager final : public CBase
{
private:
	CCamera_Manager(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~CCamera_Manager() = default;

public:
	HRESULT Add_Camera(CCamera* pCamera, const _wstring& strCameraKey);
	HRESULT Add_MultiCamera(const _wstring& strMultiCameraKey, const _wstring& strCameraKey);
	HRESULT Bind_MultiCamera(const _wstring& strMultiCameraKey);


private:
	ID3D11Device*								m_pDevice = { nullptr };
	ID3D11DeviceContext*						m_pContext = { nullptr };

	unordered_map<_wstring, CCamera*>*			m_Cameras;
	unordered_map<_wstring, list<CCamera*>>*	m_MultiCameras;

	_uint										m_iLevelNumber = { };

private:
	class CRenderTarget* Find_RenderTarget(const _wstring& strRenderTargetKey);
	list<class CRenderTarget*>* Find_MRT(const _wstring& strMultiRenderTargetKey);

public:
	static CCamera_Manager* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual void Free()override;
};

NS_END