#include "pch.h"
#include "BackGround.h"

#include "GameInstance.h"

CBackGround::CBackGround(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CBackGround::CBackGround(const CBackGround& rhs)
	: CGameObject(rhs)
{
}

void CBackGround::Priority_Update(_float fTimeDelta)
{
}

void CBackGround::Update(_float fTimeDelta)
{
	m_pCanvasCom->Update_Transform(m_pTransformCom);
}

void CBackGround::Late_Update(_float fTimeDelta)
{

	m_pGameInstance->Add_RenderGroup(RENDER::UI, this);
}

HRESULT CBackGround::Render()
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

HRESULT CBackGround::Ready_Components(void* pArg)
{
	CTransform::TRANSFORM_DESC		TransformDesc{ 5.f, XMConvertToRadians(60.0f) };
	if (FAILED(__super::Ready_Components(&TransformDesc))) {
		return E_FAIL;
	}

	if (FAILED(Add_Component<CVIBuffer_Rect>(ENUM_CLASS(LEVEL::STATIC),
		&m_pVIBufferCom))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CTexture>(ENUM_CLASS(LEVEL::STATIC),
		&m_pTextureCom,
		m_pGameInstance->Find_Textures(TEXT("BackGrounds"))))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CShader>(ENUM_CLASS(LEVEL::STATIC),
		&m_pShaderCom,
		m_pGameInstance->Find_Effects(TEXT("FX_POSTEX"))))) {
		return E_FAIL;
	}

	CUIComponent::UIOBJECT_DESC UIDesc = {};
	UIDesc.fSizeX = (_float)g_iWinSizeX;
	UIDesc.fSizeY = (_float)g_iWinSizeY;
	UIDesc.fX = _float(g_iWinSizeX >> 1);
	UIDesc.fY = _float(g_iWinSizeY >> 1);
	UIDesc.iRenderOrderAsc = 0;
	if (FAILED(Add_Component<CCanvas>(ENUM_CLASS(LEVEL::STATIC), &m_pCanvasCom, &UIDesc))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CBackGround::Bind_ShaderResources()
{

	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_matWorld"))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_Matrix("g_matView", &m_matView))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_Matrix("g_matProj", m_pCanvasCom->Get_ProjMatrix()))) {
		return E_FAIL;
	}
	if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CBackGround::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CBackGround::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}
	XMStoreFloat4x4(&m_matView, XMMatrixIdentity());
	return S_OK;
}


CBackGround* CBackGround::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CBackGround* pInstance = new CBackGround(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : pGraphic_Device");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CBackGround::Clone(void* pArg, class CGameObject* pOwner)
{
	CBackGround* pInstance = new CBackGround(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CBackGround");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CBackGround::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pTextureCom);
	SAFE_RELEASE(m_pShaderCom);
	SAFE_RELEASE(m_pVIBufferCom);
	SAFE_RELEASE(m_pCanvasCom);
}

void CBackGround::Describe_Entity()
{
}
