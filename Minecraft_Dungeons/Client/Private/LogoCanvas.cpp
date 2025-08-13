#include "pch.h"
#include "LogoCanvas.h"

#include "GameInstance.h"
#include "LogoPannel.h"
#include "InventoryPannel.h"

CLogoCanvas::CLogoCanvas(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CCanvas{ pDevice, pContext }
{
}

CLogoCanvas::CLogoCanvas(const CLogoCanvas& rhs)
	: CCanvas(rhs)
{
}

void CLogoCanvas::UI_Priority_Update(_float fTimeDelta)
{
	list<CPannel*> TempPannelList = m_PannelList;
	for (auto& iter : TempPannelList) {
		iter->UI_Priority_Update(fTimeDelta);
	}
}

void CLogoCanvas::UI_Update(_float fTimeDelta)
{
	Update_Transform(m_pTransformCom);
	list<CPannel*> TempPannelList = m_PannelList;
	for (auto& iter : TempPannelList) {
		iter->UI_Update(fTimeDelta);
	}
	Apply_RenderTexture();
}

void CLogoCanvas::UI_Late_Update(_float fTimeDelta)
{
	if (m_bVisible) {
		SortUI();
		m_pGameInstance->Add_RenderGroup(RENDER::UI, this);
	}
	list<CPannel*> TempPannelList = m_PannelList;
	for (auto& iter : TempPannelList) {
		iter->UI_Late_Update(fTimeDelta);
	}
}

HRESULT CLogoCanvas::Render()
{
	if (FAILED(Bind_ShaderResources())) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Begin(0))) {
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

HRESULT CLogoCanvas::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(&pArg))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CVIBuffer_Rect>(ENUM_CLASS(LEVEL::STATIC),
		&m_pVIBufferCom))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CTexture>(ENUM_CLASS(LEVEL::STATIC),
		&m_pTextureCom,
		m_pGameInstance->Find_Textures(TEXT("LoadingScreen"))))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CShader>(ENUM_CLASS(LEVEL::STATIC),
		&m_pShaderCom,
		m_pGameInstance->Find_Effects(TEXT("FX_POSTEX"))))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CLogoCanvas::Bind_ShaderResources()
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
	if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0))) {
		return E_FAIL;
	}
	return S_OK;
}


HRESULT CLogoCanvas::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CLogoCanvas::Initialize(void* pArg)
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

	return S_OK;
}

HRESULT CLogoCanvas::Organize_UI()
{
	{
		CUIObject::UIOBJECT_DESC UIDesc = {};
		UIDesc.fSizeX = 600.f;
		UIDesc.fSizeY = 200.f;
		UIDesc.fX = 0.f;
		UIDesc.fY = 0.f;
		UIDesc.fSpeedPerSec = 5.f;
		UIDesc.fRotationPerSec = XMConvertToRadians(60.f);
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CLogoPannel>(ENUM_CLASS(LEVEL::LOGO), ENUM_CLASS(LEVEL::LOGO), LAYER_UI, &UIDesc, this))) {
			return E_FAIL;
		}
	}
	{
		CUIObject::UIOBJECT_DESC UIDesc = {};
		UIDesc.fSizeX = 200.f;
		UIDesc.fSizeY = 400.f;
		UIDesc.fX = 0.f;
		UIDesc.fY = 0.f;
		UIDesc.fSpeedPerSec = 5.f;
		UIDesc.fRotationPerSec = XMConvertToRadians(60.f);
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CInventoryPannel>(ENUM_CLASS(LEVEL::LOGO), ENUM_CLASS(LEVEL::LOGO), LAYER_UI, &UIDesc, this))) {
			return E_FAIL;
		}
	}
	return S_OK;
}


CLogoCanvas* CLogoCanvas::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CLogoCanvas* pInstance = new CLogoCanvas(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CLogoCanvas");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}


CGameObject* CLogoCanvas::Clone(void* pArg, class CGameObject* pOwner)
{
	CLogoCanvas* pInstance = new CLogoCanvas(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CLogoCanvas");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CLogoCanvas::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pTextureCom);
	SAFE_RELEASE(m_pShaderCom);
	SAFE_RELEASE(m_pVIBufferCom);
}

void CLogoCanvas::Describe_Entity()
{
}
