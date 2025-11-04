#include "pch.h"
#include "HPProgressBar.h"
#include "InfoInstance.h"
#include "PlayerInfo.h"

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
	m_fValue = CInfoInstance::GetInstance()->Get_Stat(ENUM_CLASS(CPlayerInfo::STAT::HP));
	_float fRatio = m_pUIProgressBar->Get_Ratio(m_fValue);
	m_fRealSize = fRatio * m_vTexSize.y;
	Update_Transform(m_pTransformCom);
	__super::UI_Update(fTimeDelta);
	Apply_RenderTextureScale();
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

	if (FAILED(Bind_ShaderResources())) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Begin(ENUM_CLASS(SHADER_PASS_POSTEX::SCISSOR)))) {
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
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fFar", m_pGameInstance->Get_CurrentCameraFar(), sizeof(_float)))) {
		return E_FAIL;
	}
	return S_OK;
}
HRESULT			CHPProgressBar::Ready_Components(void* pArg)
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
		m_pGameInstance->Find_Textures(TEXT("filled_heart"))))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CShader>("Main_CShader", g_iStaticLevel,
		&m_pShaderCom,
		m_pGameInstance->Find_Shader_Effects(FX_POSTEX)))) {
		return E_FAIL;
	}

	CUIProgressBar::PROGRESSBARDESC UIDesc = {};
	UIDesc.fMax = CInfoInstance::GetInstance()->Get_Stat(ENUM_CLASS(CPlayerInfo::STAT::MAXHP));
	UIDesc.fMin = 0.f;
	UIDesc.fValue = CInfoInstance::GetInstance()->Get_Stat(ENUM_CLASS(CPlayerInfo::STAT::HP));
	m_fRealSize = m_vTexSize.y;
	m_fValue = m_vTexSize.y;
	if (FAILED(Add_Component<CUIProgressBar>("Main_CUIProgressBar", g_iStaticLevel, &m_pUIProgressBar, &UIDesc))) {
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