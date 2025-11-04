#include "pch.h"
#include "LoadingCanvas.h"

#include "GameInstance.h"
#include "LoadingPannel.h"

CLoadingCanvas::CLoadingCanvas(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CCanvas{ pDevice, pContext }
{
}

CLoadingCanvas::CLoadingCanvas(const CLoadingCanvas& rhs)
	: CCanvas(rhs)
{
}

void CLoadingCanvas::UI_Priority_Update(_float fTimeDelta)
{
	list<CPannel*> TempPannelList = m_PannelList;
	for (auto& iter : TempPannelList) {
		iter->UI_Priority_Update(fTimeDelta);
	}
}

void CLoadingCanvas::UI_Update(_float fTimeDelta)
{
	Update_Transform(m_pTransformCom);
	list<CPannel*> TempPannelList = m_PannelList;
	for (auto& iter : TempPannelList) {
		iter->UI_Update(fTimeDelta);
	}
	Apply_RenderTextureScale();
}

void CLoadingCanvas::UI_Late_Update(_float fTimeDelta)
{
	if (m_bVisible) {
		SortUI();
		_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
		m_pGameInstance->Add_RenderGroup(RENDER::UI, this, *vPos, m_pTransformCom->Get_Radius());
	}
	list<CPannel*> TempPannelList = m_PannelList;
	for (auto& iter : TempPannelList) {
		iter->UI_Late_Update(fTimeDelta);
	}
}

HRESULT CLoadingCanvas::Render()
{
	if (FAILED(Bind_ShaderResources())) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Begin(ENUM_CLASS(SHADER_PASS_POSTEX::UI)))) {
		return E_FAIL;
	}
	if (FAILED(m_pVIBufferCom->Bind_Resources())) {
		return E_FAIL;
	}
	if (FAILED(m_pVIBufferCom->Render())) {
		return E_FAIL;
	}


	return S_OK;
}

HRESULT CLoadingCanvas::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(&pArg))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CVIBuffer_Rect>("Main_CVIBuffer_Rect", g_iStaticLevel,
		&m_pVIBufferCom))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CTexture>("Main_CTexture", g_iStaticLevel,
		&m_pTextureCom,
		m_pGameInstance->Find_Textures(TEXT("LoadingScreen"))))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CShader>("Main_CShader", g_iStaticLevel,
		&m_pShaderCom,
		m_pGameInstance->Find_Shader_Effects(FX_POSTEX)))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CLoadingCanvas::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_matWorld"))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_Matrix("g_matView", &m_ViewMatrix))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_Matrix("g_matProj", &m_ProjMatrix))) {
		return E_FAIL;
	}
	if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", m_iTextureNum))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fFar", m_pGameInstance->Get_CurrentCameraFar(), sizeof(_float)))) {
		return E_FAIL;
	}
	return S_OK;
}


HRESULT CLoadingCanvas::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CLoadingCanvas::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}

	if (FAILED(Organize_UI())) {
		return E_FAIL;
	}

	m_bVisible = true;
	m_iTextureNum = rand() % 39 + 1;
	return S_OK;
}

HRESULT CLoadingCanvas::Organize_UI()
{
	CUIObject::UIOBJECT_DESC UIDesc = {};
	UIDesc.fSizeX = 120.f;
	UIDesc.fSizeY = 120.f;
	UIDesc.fX = -(m_fX * 0.8f);
	UIDesc.fY = (m_fY * 0.75f);
	UIDesc.fSpeedPerSec = 5.f;
	UIDesc.fRotationPerSec = XMConvertToRadians(60.f);
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CLoadingPannel>(g_iStaticLevel, ENUM_CLASS(LEVEL::LOADING), LAYER_UI, &UIDesc, this))) {
		return E_FAIL;
	}
	return S_OK;
}


CLoadingCanvas* CLoadingCanvas::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CLoadingCanvas* pInstance = new CLoadingCanvas(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CLoadingCanvas");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}


CGameObject* CLoadingCanvas::Clone(void* pArg, class CGameObject* pOwner)
{
	CLoadingCanvas* pInstance = new CLoadingCanvas(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CLoadingCanvas");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CLoadingCanvas::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pTextureCom);
	SAFE_RELEASE(m_pShaderCom);
	SAFE_RELEASE(m_pVIBufferCom);
}

void CLoadingCanvas::Describe_Entity()
{
}
