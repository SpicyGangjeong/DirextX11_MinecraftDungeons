#include "pch.h"
#include "Renderer.h"
#include "GameInstance.h"
#include "GameObject.h"
#include "UIObject.h"
#include "Transform.h"


CRenderer::CRenderer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: m_pDevice{ pDevice }
	, m_pContext{ pContext }
	, m_pGameInstance { CGameInstance::GetInstance() }
{
	SAFE_ADDREF(m_pDevice);
	SAFE_ADDREF(m_pContext);
	SAFE_ADDREF(m_pGameInstance);
}

HRESULT CRenderer::Initialize()
{
	return S_OK;
}

void CRenderer::Refresh_Renderer()
{
	if (nullptr == m_pGameInstance->Get_CamPosition()) {
		return;
	}
	_matrix matViewInv = m_pGameInstance->Get_Transform_Matrix(D3DTS::VIEW);
	_matrix matProjInv = m_pGameInstance->Get_Transform_Matrix(D3DTS::PROJ);

	matProjInv = XMMatrixInverse(nullptr, matProjInv);
	matViewInv= XMMatrixInverse(nullptr, matViewInv);

	memcpy_s(&m_CubeViewFrustum, sizeof(_float3) * 8, m_CubeNDC, sizeof(_float3) * 8);

	for (int i = 0; i < 8; ++i) {
		XMStoreFloat3(&m_CubeViewFrustum[i], XMVector3TransformCoord(XMVectorSet(m_CubeViewFrustum[i].x, m_CubeViewFrustum[i].y, m_CubeViewFrustum[i].z, 1.f), matProjInv));
		XMStoreFloat3(&m_CubeViewFrustum[i], XMVector3TransformCoord(XMVectorSet(m_CubeViewFrustum[i].x, m_CubeViewFrustum[i].y, m_CubeViewFrustum[i].z, 1.f), matViewInv));
	}
	// 0(1, 3, 4), 6(2, 5, 7) ( 법선벡터 후보 )
	// 0, 6( 한 점 후보)
	//_float3								m_CubeNDC[8] = {
	//	근	좌하	우하	우상	좌상
	//	원	좌하	우하	우상	좌상
	//		0,		1,		2,		3
	//		4,		5,		6,		7
	//{ -1.f, -1.f, 0.f }, { 1.f, -1.f, 0.f }, { 1.f, 1.f, 0.f }, { -1.f, 1.f, 0.f },
	//{ -1.f, -1.f, 1.f }, { 1.f, -1.f, 1.f }, { 1.f, 1.f, 1.f }, { -1.f, 1.f, 1.f }
	//};
	_vector vPlanes[8] = {};
	XMStoreFloat4(&m_vPlanes[0], XMPlaneFromPoints(XMLoadFloat3(&m_CubeViewFrustum[0]), XMLoadFloat3(&m_CubeViewFrustum[3]), XMLoadFloat3(&m_CubeViewFrustum[4])));
	XMStoreFloat4(&m_vPlanes[1], XMPlaneFromPoints(XMLoadFloat3(&m_CubeViewFrustum[5]), XMLoadFloat3(&m_CubeViewFrustum[6]), XMLoadFloat3(&m_CubeViewFrustum[2])));
	XMStoreFloat4(&m_vPlanes[2], XMPlaneFromPoints(XMLoadFloat3(&m_CubeViewFrustum[1]), XMLoadFloat3(&m_CubeViewFrustum[2]), XMLoadFloat3(&m_CubeViewFrustum[3])));
	XMStoreFloat4(&m_vPlanes[3], XMPlaneFromPoints(XMLoadFloat3(&m_CubeViewFrustum[4]), XMLoadFloat3(&m_CubeViewFrustum[7]), XMLoadFloat3(&m_CubeViewFrustum[6])));
	XMStoreFloat4(&m_vPlanes[4], XMPlaneFromPoints(XMLoadFloat3(&m_CubeViewFrustum[0]), XMLoadFloat3(&m_CubeViewFrustum[4]), XMLoadFloat3(&m_CubeViewFrustum[5])));
	XMStoreFloat4(&m_vPlanes[5], XMPlaneFromPoints(XMLoadFloat3(&m_CubeViewFrustum[3]), XMLoadFloat3(&m_CubeViewFrustum[2]), XMLoadFloat3(&m_CubeViewFrustum[7])));
}

HRESULT CRenderer::Add_RenderGroup(RENDER eRenderGroup, CGameObject* pRenderObject)
{
	if (nullptr == pRenderObject)
		return E_FAIL;

	_bool	bPossible = { true };
	//if (pRenderObject->isDead()) {
	//	return E_FAIL;
	//}
	//// 프러스텀컬링 예외 추가
	//if (RENDER::UI == eRenderGroup || RENDER::PRIORITY == eRenderGroup) {
	//	m_RenderObjects[ENUM_CLASS(eRenderGroup)].push_back(pRenderObject);
	//	SAFE_ADDREF(pRenderObject);
	//	return S_OK;
	//}
	//CTransform* pTransform = pRenderObject->Get_Component<CTransform>();
	//_float4 vPos = {}; XMStoreFloat4(&vPos, pTransform->Get_State(STATE::POSITION));
	//_float fCullRadius = pTransform->Get_Radius();
	//for (int i = 0; i < 6; ++i) {
	//	if (XMVectorGetX(XMVector4Dot(XMLoadFloat4(&m_vPlanes[i]), XMLoadFloat4(&vPos))) + fCullRadius < 0) {
	//		bPossible = false;
	//		break;
	//	}
	//}
	if (bPossible) {
		m_RenderObjects[ENUM_CLASS(eRenderGroup)].push_back(pRenderObject);
		SAFE_ADDREF(pRenderObject);
		return S_OK;
	}
	return S_OK;
}

void CRenderer::Render()
{
	Render_Priority();
	Render_NonBlend();
	Render_Blend();
	Render_UI();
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
				//assert(false);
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
	if (FAILED(m_pGameInstance->Set_RenderState(RENDERSTATE::RASTERIZE, TEXT("RS_NOCULL")))) {
		assert(false);
		return;
	}
	ID3D11BlendState* pBSOld = { nullptr };
	_float blendfactor[4] = { 0.f, 0.f, 0.f, 0.f };
	_uint r = 0xffffffff;
	m_pContext->OMGetBlendState(&pBSOld,blendfactor, &r);
	if (FAILED(m_pGameInstance->Set_RenderState(RENDERSTATE::BLEND, TEXT("BS_BASIC")))) {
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
	SAFE_RELEASE(pBSOld);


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

	SAFE_RELEASE(m_pDevice);
	SAFE_RELEASE(m_pContext);
	SAFE_RELEASE(m_pGameInstance);
}
