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
	{
		D3D11_RASTERIZER_DESC rsDesc = {};
		rsDesc.FillMode = D3D11_FILL_SOLID;
		rsDesc.CullMode = D3D11_CULL_NONE;
		rsDesc.FrontCounterClockwise = false;
		rsDesc.DepthClipEnable = true;
		Add_RenderState(RENDERSTATE::RASTERIZE, TEXT("RS_NOCULL"), &rsDesc);
	}
	{
		D3D11_RASTERIZER_DESC rsDesc = {};
		rsDesc.FillMode = D3D11_FILL_WIREFRAME;
		rsDesc.CullMode = D3D11_CULL_NONE;
		rsDesc.FrontCounterClockwise = false;
		rsDesc.DepthBias = 0;
		rsDesc.SlopeScaledDepthBias = 0.f;
		rsDesc.DepthBiasClamp = 0.f;
		rsDesc.DepthClipEnable = true;
		rsDesc.ScissorEnable = false;
		rsDesc.MultisampleEnable = false;
		rsDesc.AntialiasedLineEnable = false;
		Add_RenderState(RENDERSTATE::RASTERIZE, TEXT("RS_NOCULL_WIREFRAME"), &rsDesc);
	}
	{
		D3D11_RASTERIZER_DESC rsDesc = {};
		rsDesc.FillMode = D3D11_FILL_SOLID;
		rsDesc.CullMode = D3D11_CULL_BACK;
		rsDesc.FrontCounterClockwise = false;
		rsDesc.DepthClipEnable = true;
		rsDesc.ScissorEnable = true;
		Add_RenderState(RENDERSTATE::RASTERIZE, TEXT("RS_SCISSOR"), &rsDesc);
	}
	{
		D3D11_BLEND_DESC bsDesc = {};
		bsDesc.AlphaToCoverageEnable = FALSE;
		bsDesc.IndependentBlendEnable = FALSE;

		bsDesc.RenderTarget[0].BlendEnable = TRUE;

		bsDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
		bsDesc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
		bsDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;

		bsDesc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
		bsDesc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ZERO;
		bsDesc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;

		bsDesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
		Add_RenderState(RENDERSTATE::BLEND, TEXT("BS_BASIC"), &bsDesc);
	}
	{
		//typedef struct D3D11_DEPTH_STENCIL_DESC
		//{
		//	BOOL DepthEnable;
		//	D3D11_DEPTH_WRITE_MASK DepthWriteMask;
		//	D3D11_COMPARISON_FUNC DepthFunc;
		//	BOOL StencilEnable;
		//	UINT8 StencilReadMask;
		//	UINT8 StencilWriteMask;
		//	D3D11_DEPTH_STENCILOP_DESC FrontFace;
		//	D3D11_DEPTH_STENCILOP_DESC BackFace;
		//} 	D3D11_DEPTH_STENCIL_DESC;

		//D3D11_DEPTH_STENCILOP_DESC allFaceDesc = {};
		//allFaceDesc.StencilFailOp		= D3D11_STENCIL_OP::D3D11_STENCIL_OP_KEEP;
		//allFaceDesc.StencilDepthFailOp= D3D11_STENCIL_OP::D3D11_STENCIL_OP_KEEP;
		//allFaceDesc.StencilPassOp		= D3D11_STENCIL_OP::D3D11_STENCIL_OP_KEEP;
		//allFaceDesc.StencilFunc = D3D11_COMPARISON_FUNC::D3D11_COMPARISON_ALWAYS;

		//D3D11_DEPTH_STENCIL_DESC dsDesc = {};
		//dsDesc.DepthEnable = FALSE;
		//dsDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK::D3D11_DEPTH_WRITE_MASK_ZERO;
		//dsDesc.DepthFunc = D3D11_COMPARISON_FUNC::D3D11_COMPARISON_LESS;
		//dsDesc.StencilEnable = TRUE;
		//dsDesc.StencilReadMask = 0xff;
		//dsDesc.StencilWriteMask = 0xff;
		//dsDesc.FrontFace = allFaceDesc;
		//dsDesc.BackFace = allFaceDesc;

		//Add_RenderState(RENDERSTATE::DEPTHSTENCIL, TEXT("DS_UI"), &dsDesc);
	}
	return S_OK;
}

HRESULT CRenderer::Add_RenderGroup(RENDER eRenderGroup, CGameObject* pRenderObject)
{
	if (nullptr == pRenderObject)
		return E_FAIL;

	if (pRenderObject->isDead()) {
		return E_FAIL;
	}
	if (RENDER::UI == eRenderGroup || RENDER::PRIORITY == eRenderGroup || m_pGameInstance->Get_CurrentLevelID() == 3) {
		m_RenderObjects[ENUM_CLASS(eRenderGroup)].push_back(pRenderObject);
		SAFE_ADDREF(pRenderObject);
		return S_OK;
	}
	_bool	bPossible = { true };
	CTransform* pTransform = pRenderObject->Get_Component<CTransform>();
	_float3 vPos = pTransform->Get_State(STATE::POSITION);
	_float fCullRadius = pTransform->Get_CullRadius();

	for (int i = 0; i < 6; ++i) {
		if ((m_Planes[i].a * vPos.x + m_Planes[i].b * vPos.y + m_Planes[i].c * vPos.z + m_Planes[i].d) + fCullRadius < 0) {
			bPossible = false;
			break;
		}
	}
	if (bPossible) {
		m_RenderObjects[ENUM_CLASS(eRenderGroup)].push_back(pRenderObject);
		SAFE_ADDREF(pRenderObject);
		return S_OK;
	}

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
			if (FAILED(m_pDevice->CreateRasterizerState(static_cast<D3D11_RASTERIZER_DESC*>(pDesc), &pOut))) {
				return E_FAIL;
			}
			m_mapRasterizerStates.emplace(wstrRenderStateTag, pOut);
		}
		break;
		case RENDERSTATE::BLEND:
		{
			ID3D11BlendState* pOut = { nullptr };
			if (FAILED(m_pDevice->CreateBlendState(static_cast<D3D11_BLEND_DESC*>(pDesc), &pOut))) {
				return E_FAIL;
			}
			m_mapBlendStates.emplace(wstrRenderStateTag, pOut);
		}
			break;
		case RENDERSTATE::DEPTHSTENCIL:
		{
			ID3D11DepthStencilState* pOut = { nullptr };
			m_pDevice->CreateDepthStencilState(static_cast<D3D11_DEPTH_STENCIL_DESC*>(pDesc), &pOut);
			m_mapDepthStencilState.emplace(wstrRenderStateTag, pOut);
		}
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
		{
			_float blendfactor[4] = { 0.f, 0.f, 0.f, 0.f }; // 보통 안씀
			m_pContext->OMSetBlendState(static_cast<ID3D11BlendState*>(pResult), blendfactor, 0xffffffff); // 마스킹도 보통은 안씀
			return S_OK;
		}
			break;
		case RENDERSTATE::DEPTHSTENCIL:
			 //m_pContext->OMSetDepthStencilState(static_cast<ID3D11DepthStencilState*>(pResult), 1);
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
	{
		unordered_map<_wstring, ID3D11BlendState*>::iterator iter = m_mapBlendStates.find(wstrRenderStateTag);
		if (iter != m_mapBlendStates.end()) {
			*ppOut = (*iter).second;
			hr = S_OK;
		}
	}
		break;
	case RENDERSTATE::DEPTHSTENCIL:
	{
		unordered_map<_wstring, ID3D11DepthStencilState*>::iterator iter = m_mapDepthStencilState.find(wstrRenderStateTag);
		if (iter != m_mapDepthStencilState.end()) {
			*ppOut = (*iter).second;
			hr = S_OK;
		}
	}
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
		if (nullptr != pRenderObject) {
			if (FAILED(pRenderObject->Render())) {
				assert(false);
			}
		}

		SAFE_RELEASE(pRenderObject);
	}

	m_RenderObjects[ENUM_CLASS(RENDER::PRIORITY)].clear();
}

void CRenderer::Render_NonBlend()
{
	for (auto& pRenderObject : m_RenderObjects[ENUM_CLASS(RENDER::NONBLEND)])
	{
		if (nullptr != pRenderObject) {
			if (FAILED(pRenderObject->Render())) {
				assert(false);
			}
		}

		SAFE_RELEASE(pRenderObject);
	}

	m_RenderObjects[ENUM_CLASS(RENDER::NONBLEND)].clear();
}

void CRenderer::Render_Blend()
{
	for (auto& pRenderObject : m_RenderObjects[ENUM_CLASS(RENDER::BLEND)])
	{
		if (nullptr != pRenderObject) {
			if (FAILED(pRenderObject->Render())) {
				assert(false);
			}
		}

		SAFE_RELEASE(pRenderObject);
	}

	m_RenderObjects[ENUM_CLASS(RENDER::BLEND)].clear();
}

void CRenderer::Render_UI()
{
	//GUI::Begin("Renderer_UnSorted");
	//for (auto& iter : m_RenderObjects[ENUM_CLASS(RENDER::UI)]) {
	//	GUI::Text(iter->GetType().c_str());
	//	GUI::SameLine();
	//	GUI::Text("\t%f", static_cast<CUIObject*>(iter)->Get_ZPos());
	//}
	//GUI::End();
	m_RenderObjects[ENUM_CLASS(RENDER::UI)].sort([](CGameObject* pDest, CGameObject* pSrc)->_bool {

		_float3 vDstPos = {};
		_float3 vSrcPos = {};
		XMStoreFloat3(&vDstPos, pDest->Get_Component<CTransform>()->Get_State(STATE::POSITION));
		XMStoreFloat3(&vSrcPos, pSrc->Get_Component<CTransform>()->Get_State(STATE::POSITION));

		return vDstPos.z > vSrcPos.z;
		}); // z 소팅

	//GUI::Begin("Renderer_Sorted");
	//for (auto& iter : m_RenderObjects[ENUM_CLASS(RENDER::UI)]) {
	//	GUI::Text(iter->GetType().c_str());
	//	GUI::SameLine();
	//	GUI::Text("\t%f", static_cast<CUIObject*>(iter)->Get_ZPos());
	//}
	//GUI::End();

	ID3D11RasterizerState* pRSOld = { nullptr };
	m_pContext->RSGetState(&pRSOld);
	if (FAILED(Set_RenderState(RENDERSTATE::RASTERIZE, TEXT("RS_NOCULL")))) {
		assert(false);
		return;
	}
	ID3D11BlendState* pBSOld = { nullptr };
	_float blendfactor[4] = { 0.f, 0.f, 0.f, 0.f };
	_uint r = 0xffffffff;
	m_pContext->OMGetBlendState(&pBSOld,blendfactor, &r);
	if (FAILED(Set_RenderState(RENDERSTATE::BLEND, TEXT("BS_BASIC")))) {
		assert(false);
		return;
	}

	for (auto& pRenderObject : m_RenderObjects[ENUM_CLASS(RENDER::UI)])
	{
		if (nullptr != pRenderObject) {
			if (FAILED(pRenderObject->Render())) {
				assert(false);
			}
		}

		SAFE_RELEASE(pRenderObject);
	}

	m_pContext->RSSetState(pRSOld);
	SAFE_RELEASE(pRSOld);
	m_pContext->OMSetBlendState(pBSOld, blendfactor, r);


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

	for (auto& iter : m_mapBlendStates) {
		SAFE_RELEASE((iter).second);
	} 
	m_mapBlendStates.clear();

	for (auto& iter : m_mapDepthStencilState) {
		SAFE_RELEASE((iter).second);
	} 
	m_mapDepthStencilState.clear();

	SAFE_RELEASE(m_pDevice);
	SAFE_RELEASE(m_pContext);
}
