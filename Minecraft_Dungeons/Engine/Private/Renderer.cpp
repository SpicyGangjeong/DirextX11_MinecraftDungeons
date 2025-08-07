#include "pch.h"
#include "Renderer.h"

#include "GameObject.h"
#include "UIObject.h"


CRenderer::CRenderer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: m_pDevice{ pDevice }
	, m_pContext{ pContext }
{
	SAFE_ADDREF(m_pDevice);
	SAFE_ADDREF(m_pContext);
}

HRESULT CRenderer::Initialize()
{
	/*
		D3D11_FILL_MODE FillMode;
		D3D11_CULL_MODE CullMode;
		BOOL FrontCounterClockwise;
		INT DepthBias;
		FLOAT DepthBiasClamp;
		FLOAT SlopeScaledDepthBias;
		BOOL DepthClipEnable;
		BOOL ScissorEnable;
		BOOL MultisampleEnable;
		BOOL AntialiasedLineEnable;
	*/
	D3D11_RASTERIZER_DESC rsDesc = {};
	rsDesc.FillMode = D3D11_FILL_SOLID;
	rsDesc.CullMode = D3D11_CULL_NONE;
	rsDesc.FrontCounterClockwise = false;
	rsDesc.DepthClipEnable = false;
	Add_RenderState(RENDERSTATE::RASTERIZE, TEXT("RS_NOCULL"), &rsDesc);

	//D3D11_BLEND_DESC;

	return S_OK;
}

HRESULT CRenderer::Add_RenderGroup(RENDER eRenderGroup, CGameObject* pRenderObject)
{
	if (nullptr == pRenderObject)
		return E_FAIL;

	m_RenderObjects[ENUM_CLASS(eRenderGroup)].push_back(pRenderObject);

	SAFE_ADDREF(pRenderObject);

	return S_OK;
}

HRESULT CRenderer::Add_RenderState(RENDERSTATE eRenderState, const _wstring& wstrRenderStateTag, void* pDesc)
{
	void* pResult = { nullptr };
	if (FAILED(Find_RenderState(eRenderState, wstrRenderStateTag, &pResult))) {
		// 없음
		switch (eRenderState) {
		case RENDERSTATE::RASTERIZE:
		{
			ID3D11RasterizerState* pOut = { nullptr };
			m_pDevice->CreateRasterizerState(static_cast<D3D11_RASTERIZER_DESC*>(pDesc), &pOut);
			m_mapRasterizerStates.emplace(wstrRenderStateTag, pOut);
		}
		break;
		case RENDERSTATE::BLEND:
			break;
		case RENDERSTATE::DEPTHSTENCIL:
			break;
		default:
			return E_FAIL;
			break;
		}
	}
	else {
		if (nullptr == pResult) {
			assert(false); // 찾았는데 없으면? 어?
		}
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CRenderer::Set_RenderState(RENDERSTATE eRenderState, const _wstring& wstrRenderStateTag)
{
	void* pResult = { nullptr };
	if (FAILED(Find_RenderState(eRenderState, wstrRenderStateTag, &pResult))) {
		return E_FAIL;
	}
	else {
		if (nullptr == pResult) {
			assert(false); // 찾았는데 없으면? 어?
			return E_FAIL;
		}
		switch (eRenderState) {
		case RENDERSTATE::RASTERIZE:
			m_pContext->RSSetState(static_cast<ID3D11RasterizerState*>(pResult));
			return S_OK;
			break;
		case RENDERSTATE::BLEND:
			// m_pContext->OMSetBlendState();
			return S_OK;
			break;
		case RENDERSTATE::DEPTHSTENCIL:
			// m_pContext->OMSetDepthStencilState();
			return S_OK;
			break;
		default:
			return E_FAIL;
			break;
		}
	}
}

void CRenderer::Render()
{
	Render_Priority();
	Render_NonBlend();
	Render_Blend();
	Render_UI();
}

HRESULT CRenderer::Find_RenderState(RENDERSTATE eRenderState, const _wstring& wstrRenderStateTag, void** ppOut)
{
	HRESULT hr = E_FAIL;
	switch (eRenderState) {
	case RENDERSTATE::RASTERIZE:
	{
		unordered_map<_wstring, ID3D11RasterizerState*>::iterator iter = m_mapRasterizerStates.find(wstrRenderStateTag);
		if (iter != m_mapRasterizerStates.end()) {
			*ppOut = (*iter).second;
			hr = S_OK;
		}
	}
		break;
	case RENDERSTATE::BLEND:
		break;
	case RENDERSTATE::DEPTHSTENCIL:
		break;
	default:
		return hr;
		break;
	}
	return hr;
}

void CRenderer::Render_Priority()
{
	for (auto& pRenderObject : m_RenderObjects[ENUM_CLASS(RENDER::PRIORITY)])
	{
		if (nullptr != pRenderObject)
			pRenderObject->Render();

		SAFE_RELEASE(pRenderObject);
	}

	m_RenderObjects[ENUM_CLASS(RENDER::PRIORITY)].clear();
}

void CRenderer::Render_NonBlend()
{
	for (auto& pRenderObject : m_RenderObjects[ENUM_CLASS(RENDER::NONBLEND)])
	{
		if (nullptr != pRenderObject)
			pRenderObject->Render();

		SAFE_RELEASE(pRenderObject);
	}

	m_RenderObjects[ENUM_CLASS(RENDER::NONBLEND)].clear();
}




void CRenderer::Render_Blend()
{
	for (auto& pRenderObject : m_RenderObjects[ENUM_CLASS(RENDER::BLEND)])
	{
		if (nullptr != pRenderObject)
			pRenderObject->Render();

		SAFE_RELEASE(pRenderObject);
	}

	m_RenderObjects[ENUM_CLASS(RENDER::BLEND)].clear();
}

void CRenderer::Render_UI()
{
	GUI::Begin("Renderer_UnSorted");
	for (auto& iter : m_RenderObjects[ENUM_CLASS(RENDER::UI)]) {
		GUI::Text(iter->GetType().c_str());
		GUI::SameLine();
		GUI::Text("\t%f", static_cast<CUIObject*>(iter)->Get_ZPos());
	}
	GUI::End();
	m_RenderObjects[ENUM_CLASS(RENDER::UI)].sort([](CGameObject* pDest, CGameObject* pSrc)->_bool {

		_float3 vDstPos = {};
		_float3 vSrcPos = {};
		XMStoreFloat3(&vDstPos, pDest->Get_Component<CTransform>()->Get_State(STATE::POSITION));
		XMStoreFloat3(&vSrcPos, pSrc->Get_Component<CTransform>()->Get_State(STATE::POSITION));

		return vDstPos.z > vSrcPos.z;
		}); // z 소팅

	GUI::Begin("Renderer_Sorted");
	for (auto& iter : m_RenderObjects[ENUM_CLASS(RENDER::UI)]) {
		GUI::Text(iter->GetType().c_str());
		GUI::SameLine();
		GUI::Text("\t%f", static_cast<CUIObject*>(iter)->Get_ZPos());
	}
	GUI::End();

	ID3D11RasterizerState* pRSOld = { nullptr };
	m_pContext->RSGetState(&pRSOld);
	Set_RenderState(RENDERSTATE::RASTERIZE, TEXT("RS_NOCULL"));

	for (auto& pRenderObject : m_RenderObjects[ENUM_CLASS(RENDER::UI)])
	{
		if (nullptr != pRenderObject)
			pRenderObject->Render();

		SAFE_RELEASE(pRenderObject);
	}

	m_pContext->RSSetState(pRSOld);

	m_RenderObjects[ENUM_CLASS(RENDER::UI)].clear();
}

CRenderer* CRenderer::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CRenderer* pInstance = new CRenderer(pDevice, pContext);

	if (FAILED(pInstance->Initialize()))
	{
		MSG_BOX("Failed to Created : CRenderer");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CRenderer::Free()
{
	__super::Free();

	for (auto& RenderObjects : m_RenderObjects)
	{
		for (auto& pRenderObject : RenderObjects)
			SAFE_RELEASE(pRenderObject);
		RenderObjects.clear();
	}
	
	for (auto& iter : m_mapRasterizerStates) {
		SAFE_RELEASE((iter).second);
	} 
	m_mapRasterizerStates.clear();
		


	SAFE_RELEASE(m_pDevice);
	SAFE_RELEASE(m_pContext);


}
