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

HRESULT CRenderer::Add_RenderGroup(RENDER eRenderGroup, CGameObject* pRenderObject, _float4& vPos, _float fCullRadius)
{
	if (nullptr == pRenderObject)
		return E_FAIL;

	_bool	bPossible = { true };
	if (pRenderObject->isDead()) {
		return E_FAIL;
	}
	// 프러스텀컬링 예외 추가
	if (RENDER::UI == eRenderGroup || RENDER::PRIORITY == eRenderGroup) {
		m_RenderObjects[ENUM_CLASS(eRenderGroup)].push_back(pRenderObject);
		SAFE_ADDREF(pRenderObject);
		return S_OK;
	}
	for (int i = 0; i < 6; ++i) {
		if (XMVectorGetX(XMVector4Dot(XMLoadFloat4(&m_vPlanes[i]),
			XMLoadFloat4(&vPos))) + fCullRadius < 0) {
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

void CRenderer::Render()
{
	Render_Priority();
	Render_NonBlend();
	Render_Blend();
	Render_UI();

//#ifdef _DEBUG
//	Render_Debug();
//#endif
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
	//if (FAILED(m_pGameInstance->Begin_MRT(TEXT("MRT_GameObjects")))){
	//	return;
	//}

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
	//if (FAILED(m_pGameInstance->End_MRT())){
	//	return;
	//}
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
	m_RenderObjects[ENUM_CLASS(RENDER::UI)].sort([](CGameObject* pDest, CGameObject* pSrc)->_bool {
		_float3 vDstPos = {};
		_float3 vSrcPos = {};
		XMStoreFloat3(&vDstPos, pDest->Get_Component<CTransform>()->Get_State(STATE::POSITION));
		XMStoreFloat3(&vSrcPos, pSrc->Get_Component<CTransform>()->Get_State(STATE::POSITION));

		return vDstPos.z > vSrcPos.z;
	}); // z 소팅

	for (auto& pRenderObject : m_RenderObjects[ENUM_CLASS(RENDER::UI)])
	{
		if (nullptr != pRenderObject) {
			if (FAILED(pRenderObject->Render())) {
				assert(false);
			}
		}

		SAFE_RELEASE(pRenderObject);
	}
	m_RenderObjects[ENUM_CLASS(RENDER::UI)].clear();
}

#ifdef _DEBUG

void CRenderer::Render_Debug()
{
	if (FAILED(m_pShader->Bind_Matrix("g_matView", &m_ViewMatrix))){
		return;
	}
	if (FAILED(m_pShader->Bind_Matrix("g_matProj", &m_ProjMatrix))){
		return;
	}

	/* 렌더타겟을 디버그로 직교투영을 통해 그려라. */
	if (FAILED(m_pGameInstance->Render_RenderTarget_Debug(TEXT("MRT_GameObjects"), m_pShader, m_pVIBuffer))){
		return;
	}
	if (FAILED(m_pGameInstance->Render_RenderTarget_Debug(TEXT("MRT_LightAcc"), m_pShader, m_pVIBuffer))){
		return;
	}
}

#endif

HRESULT CRenderer::Initialize()
{
	_uint		iNumViewports = { 1 };

	D3D11_VIEWPORT		Viewport{};
	m_pContext->RSGetViewports(&iNumViewports, &Viewport);

	/* 후처리 쉐이딩을 위한 렌더타겟들을 준비하낟. */
	/* Target_Diffuse */
	if (FAILED(m_pGameInstance->Add_RenderTarget(TEXT("Target_Diffuse"), (_uint)Viewport.Width, (_uint)Viewport.Height, DXGI_FORMAT_R8G8B8A8_UNORM, _float4(0.0f, 0.f, 0.f, 1.f)))){
		return E_FAIL;
	}

	/* Target_Normal */
	if (FAILED(m_pGameInstance->Add_RenderTarget(TEXT("Target_Normal"), (_uint)Viewport.Width, (_uint)Viewport.Height, DXGI_FORMAT_R16G16B16A16_UNORM, _float4(0.0f, 0.f, 0.f, 1.f)))){
		return E_FAIL;
	}

	/* Target_Shade */
	if (FAILED(m_pGameInstance->Add_RenderTarget(TEXT("Target_Shade"), (_uint)Viewport.Width, (_uint)Viewport.Height, DXGI_FORMAT_R16G16B16A16_UNORM, _float4(0.0f, 0.f, 0.f, 1.f)))){
		return E_FAIL;
	}

	/* MRT_GameObjects */
	if (FAILED(m_pGameInstance->Add_MRT(TEXT("MRT_GameObjects"), TEXT("Target_Diffuse")))){
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_MRT(TEXT("MRT_GameObjects"), TEXT("Target_Normal")))){
		return E_FAIL;
	}

	/* MRT_LightAcc */
	if (FAILED(m_pGameInstance->Add_MRT(TEXT("MRT_LightAcc"), TEXT("Target_Shade")))){
		return E_FAIL;
	}


	m_pShader = m_pGameInstance->Clone_Prototype<CShader>(g_iStaticLevel, 
		m_pGameInstance->Find_Effects(TEXT("FX_DEFERRED")), nullptr);
	if (nullptr == m_pShader){
		return E_FAIL;
	}

	m_pVIBuffer = CVIBuffer_Rect::Create(m_pDevice, m_pContext);
	if (nullptr == m_pVIBuffer){
		return E_FAIL;
	}

	XMStoreFloat4x4(&m_ViewMatrix, XMMatrixIdentity());
	XMStoreFloat4x4(&m_ProjMatrix, XMMatrixOrthographicLH(Viewport.Width, Viewport.Height, 0.f, 1.f));

#ifdef _DEBUG
	if (FAILED(m_pGameInstance->Ready_RenderTarget_Debug(TEXT("Target_Diffuse"), 150.0f, 150.0f, 300.f, 300.f))){
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Ready_RenderTarget_Debug(TEXT("Target_Normal"), 150.0f, 450.0f, 300.f, 300.f))){
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Ready_RenderTarget_Debug(TEXT("Target_Shade"), 450.0f, 150.0f, 300.f, 300.f))){
		return E_FAIL;
	}
#endif

	return S_OK;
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

	SAFE_RELEASE(m_pShader);
	SAFE_RELEASE(m_pVIBuffer);
	SAFE_RELEASE(m_pDevice);
	SAFE_RELEASE(m_pContext);
	SAFE_RELEASE(m_pGameInstance);
}
