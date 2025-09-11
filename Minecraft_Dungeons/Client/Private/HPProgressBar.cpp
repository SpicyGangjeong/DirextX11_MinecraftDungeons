#include "pch.h"
#include "HPProgressBar.h"

CHPProgressBar::CHPProgressBar(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CPannel(pDevice, pContext)
{
}
CHPProgressBar::CHPProgressBar(const CHPProgressBar& rhs)
	: CPannel(rhs)
{

}

void CHPProgressBar::UI_Priority_Update(_float fTimeDelta)
{
	__super::UI_Priority_Update(fTimeDelta);
}
void CHPProgressBar::UI_Update(_float fTimeDelta)
{
	GUI::DragFloat("fValue", &m_fValue, 1.f, -1.f, m_vTexSize.y);
	_float fRatio = m_pUIProgressBar->Get_Ratio(m_fValue);
	m_fRealSize = fRatio * m_vTexSize.y;
	Update_Transform(m_pTransformCom);
	__super::UI_Update(fTimeDelta);
	Apply_RenderTexture();
}
void CHPProgressBar::UI_Late_Update(_float fTimeDelta)
{
	if (m_bVisible) {
		_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
		m_pGameInstance->Add_RenderGroup(RENDER::UI, this, *vPos, m_pTransformCom->Get_Radius());
		__super::UI_Late_Update(fTimeDelta);
	}
}
HRESULT CHPProgressBar::Render()
{
	_uint iOld = 0;
	m_pContext->RSGetScissorRects(&iOld, nullptr);
	vector<D3D11_RECT> rcOlds = {};

	if (iOld > 0) {
		rcOlds.resize(iOld);
		m_pContext->RSGetScissorRects(&iOld, &rcOlds[0]);
	}

	D3D11_RECT rc = Get_UIRect();
	rc.top = rc.bottom - (LONG)m_fRealSize;
	m_pContext->RSSetScissorRects(1, &rc);

	GUI::Begin("HPProgressbar");
	GUI::Text("L: %d, T: %d, R: %d, B: %d", rc.left, rc.top, rc.right, rc.bottom);
	GUI::End();

	ID3D11RasterizerState* pRsOld = {};
	m_pContext->RSGetState(&pRsOld);

	m_pGameInstance->Set_RenderState(RENDERSTATE::RASTERIZE, TEXT("RS_SCISSOR"));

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
	if (iOld > 0) {
		m_pContext->RSSetScissorRects(iOld, &rcOlds[0]);
	}
	else {
		m_pContext->RSSetScissorRects(iOld, nullptr);
	}
	m_pContext->RSSetState(pRsOld);
	SAFE_RELEASE(pRsOld);
	return S_OK;
}


HRESULT			CHPProgressBar::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_matWorld"))) {
		return E_FAIL;
	}
	if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0))) {
		return E_FAIL;
	}
	return S_OK;
}
HRESULT			CHPProgressBar::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(&pArg))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CVIBuffer_Rect>(g_iStaticLevel,
		&m_pVIBufferCom))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CTexture>(g_iStaticLevel,
		&m_pTextureCom,
		m_pGameInstance->Find_Textures(TEXT("filled_heart"))))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CShader>(g_iStaticLevel,
		&m_pShaderCom,
		m_pGameInstance->Find_Effects(TEXT("FX_POSTEX"))))) {
		return E_FAIL;
	}

	CUIProgressBar::PROGRESSBARDESC UIDesc = {};
	UIDesc.fMax = m_vTexSize.y;
	UIDesc.fMin = 0.f;
	UIDesc.fValue = m_vTexSize.y;
	m_fRealSize = m_vTexSize.y;
	m_fValue = m_vTexSize.y;
	if (FAILED(Add_Component<CUIProgressBar>(g_iStaticLevel, &m_pUIProgressBar, &UIDesc))) {
		return E_FAIL;
	}
	return S_OK;
}
HRESULT	CHPProgressBar::Initialize_Prototype()
{
	return S_OK;
}
HRESULT	CHPProgressBar::Initialize(void* pArg)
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
HRESULT			CHPProgressBar::Organize_UI()
{
	return S_OK;
}

CHPProgressBar* CHPProgressBar::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CHPProgressBar* pInstance = new CHPProgressBar(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CHPProgressBar");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CGameObject* CHPProgressBar::Clone(void* pArg, class CGameObject* pOwner)
{
	CHPProgressBar* pInstance = new CHPProgressBar(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CHPProgressBar");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
void CHPProgressBar::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pTextureCom);
	SAFE_RELEASE(m_pShaderCom);
	SAFE_RELEASE(m_pVIBufferCom);
	SAFE_RELEASE(m_pUIProgressBar);
}
void CHPProgressBar::Describe_Entity()
{

}