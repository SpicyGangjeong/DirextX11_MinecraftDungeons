#include "pch.h"
#include "IdentityProgressBar.h"
#include "InfoInstance.h"

CIdentityProgressBar::CIdentityProgressBar(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CPannel(pDevice, pContext)
{
}
CIdentityProgressBar::CIdentityProgressBar(const CIdentityProgressBar& rhs)
	: CPannel(rhs)
{

}

void CIdentityProgressBar::UI_Priority_Update(_float fTimeDelta)
{
	__super::UI_Priority_Update(fTimeDelta);
}
void CIdentityProgressBar::UI_Update(_float fTimeDelta)
{
	if (m_pGameInstance->Key_Down(DIK_RBRACKET)) {
		CInfoInstance::GetInstance()->Add_Rage(+23);
	}
	if (m_pGameInstance->Key_Down(DIK_LBRACKET)) {
		CInfoInstance::GetInstance()->Add_Rage(-13);
	}
	pair<_float, _int> pairRage = CInfoInstance::GetInstance()->Get_RageInfo();
	m_fValue = (pairRage.first) - (_float)(100 * pairRage.second);
	m_iLoadingNum = pairRage.second;
	GUI::DragFloat("fIdentityValue", &m_fValue, 1.f, -1.f, m_vTexSize.y);
	_float fRatio = m_pUIProgressBar->Get_Ratio(m_fValue);
	m_fRealSize = fRatio * m_vTexSize.x;
	Update_Transform(m_pTransformCom);
	__super::UI_Update(fTimeDelta);
	Apply_RenderTexture();
}
void CIdentityProgressBar::UI_Late_Update(_float fTimeDelta)
{
	if (m_bVisible) {
		_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
		m_pGameInstance->Add_RenderGroup(RENDER::UI, this, *vPos, m_pTransformCom->Get_Radius());
		__super::UI_Late_Update(fTimeDelta);
	}
}
HRESULT CIdentityProgressBar::Render()
{
	_uint iOld = 0;
	m_pContext->RSGetScissorRects(&iOld, nullptr);
	vector<D3D11_RECT> rcOlds = {};

	if (iOld > 0) {
		rcOlds.resize(iOld);
		m_pContext->RSGetScissorRects(&iOld, &rcOlds[0]);
	}

	D3D11_RECT rc = Get_UIRect();
	rc.right = rc.left + (LONG)m_fRealSize;
	m_pContext->RSSetScissorRects(1, &rc);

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


HRESULT			CIdentityProgressBar::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_matWorld"))) {
		return E_FAIL;
	}
	if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", m_iLoadingNum))) {
		return E_FAIL;
	}
	return S_OK;
}
HRESULT			CIdentityProgressBar::Ready_Components(void* pArg)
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
		m_pGameInstance->Find_Textures(TEXT("IdentityReaperBar"))))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CShader>(g_iStaticLevel,
		&m_pShaderCom,
		m_pGameInstance->Find_Effects(TEXT("FX_POSTEX"))))) {
		return E_FAIL;
	}

	CUIProgressBar::PROGRESSBARDESC UIDesc = {};
	UIDesc.fMax = m_vTexSize.x;
	UIDesc.fMin = 0.f;
	UIDesc.fValue = m_vTexSize.x;
	m_fRealSize = m_vTexSize.x;
	m_fValue = m_vTexSize.x;
	if (FAILED(Add_Component<CUIProgressBar>(g_iStaticLevel, &m_pUIProgressBar, &UIDesc))) {
		return E_FAIL;
	}
	return S_OK;
}
HRESULT	CIdentityProgressBar::Initialize_Prototype()
{
	return S_OK;
}
HRESULT	CIdentityProgressBar::Initialize(void* pArg)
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
HRESULT			CIdentityProgressBar::Organize_UI()
{
	return S_OK;
}

CIdentityProgressBar* CIdentityProgressBar::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CIdentityProgressBar* pInstance = new CIdentityProgressBar(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CIdentityProgressBar");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CGameObject* CIdentityProgressBar::Clone(void* pArg, class CGameObject* pOwner)
{
	CIdentityProgressBar* pInstance = new CIdentityProgressBar(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CIdentityProgressBar");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
void CIdentityProgressBar::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pTextureCom);
	SAFE_RELEASE(m_pShaderCom);
	SAFE_RELEASE(m_pVIBufferCom);
	SAFE_RELEASE(m_pUIProgressBar);
}
void CIdentityProgressBar::Describe_Entity()
{

}