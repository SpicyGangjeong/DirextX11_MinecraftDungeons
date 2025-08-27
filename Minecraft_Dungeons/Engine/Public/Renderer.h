#pragma once

#include "Base.h"

NS_BEGIN(Engine)

class CRenderer final : public CBase
{
private:
	CRenderer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~CRenderer() = default;

public:
	HRESULT Initialize();
	HRESULT Add_RenderGroup(RENDER eRenderGroup, class CGameObject* pRenderObject);
	HRESULT Add_RenderState(RENDERSTATE eRenderState, const _wstring& wstrRenderStateTag, void* pDesc);
	HRESULT Set_RenderState(RENDERSTATE eRenderState, const _wstring& wstrRenderStateTag);
	void Render();

private:
	HRESULT Find_RenderState(RENDERSTATE eRenderState, const _wstring& wstrRenderStateTag, void** ppOut);

private:
	ID3D11Device*											m_pDevice = { nullptr };
	ID3D11DeviceContext*									m_pContext = { nullptr };
	list<class CGameObject*>								m_RenderObjects[ENUM_CLASS(RENDER::END)];
	unordered_map<_wstring, ID3D11RasterizerState*>			m_mapRasterizerStates = {}; 
	unordered_map<_wstring, ID3D11BlendState*>				m_mapBlendStates = {};
	unordered_map<_wstring, ID3D11DepthStencilState*>		m_mapDepthStencilState = {};


	_float3								m_CubeViewFrustum[8] = {};
	_float3								m_CubeNDC[8] = {
		{ -1.f, -1.f, 0.f }, { 1.f, -1.f, 0.f }, { 1.f, 1.f, 0.f }, { -1.f, 1.f, 0.f },
		{ -1.f, -1.f, 1.f }, { 1.f, -1.f, 1.f }, { 1.f, 1.f, 1.f }, { -1.f, 1.f, 1.f }
	};

private:
	void Render_Priority();
	void Render_NonBlend();
	void Render_Blend();
	void Render_UI();

public:
	static CRenderer* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual void Free();
};

NS_END