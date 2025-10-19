#include "pch.h"
#include "VerticalButton.h"
#include "InfoInstance.h"
#include "Item.h"

CVerticalButton::CVerticalButton(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CPannel(pDevice, pContext)
{
}
CVerticalButton::CVerticalButton(const CVerticalButton& rhs)
	: CPannel(rhs)
{

}

void CVerticalButton::UI_Priority_Update(_float fTimeDelta)
{
	__super::UI_Priority_Update(fTimeDelta);
}
void CVerticalButton::UI_Update(_float fTimeDelta)
{
	m_iTextureIndex = 1;
	m_pUIButtonCom->Update(fTimeDelta);
	m_fRatio = CMyTools::InverseLerp_f1D((_float)m_iButtonMinPos, (_float)m_iButtonMaxPos, m_fY);
	GUI::Text("%d, %f, %d, %f", m_iButtonMinPos, m_fY, m_iButtonMaxPos, m_fRatio);
	Update_Transform(m_pTransformCom);
	__super::UI_Update(fTimeDelta);
	Apply_RenderTextureScale();
}
void CVerticalButton::UI_Late_Update(_float fTimeDelta)
{
	if (m_bVisible) {
		_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
		m_pGameInstance->Add_RenderGroup(RENDER::UI, this, *vPos, m_pTransformCom->Get_Radius());
		__super::UI_Late_Update(fTimeDelta);
	}
}
HRESULT CVerticalButton::Render()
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

HRESULT			CVerticalButton::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_matWorld"))) {
		return E_FAIL;
	}
	if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", m_iTextureIndex))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fFar", m_pGameInstance->Get_CurrentCameraFar(), sizeof(_float)))) {
		return E_FAIL;
	}
	return S_OK;
}
HRESULT			CVerticalButton::Ready_Components(void* pArg)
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
		m_pGameInstance->Find_Textures(TEXT("Scroll"))))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CShader>("Main_CShader", g_iStaticLevel,
		&m_pShaderCom,
		m_pGameInstance->Find_Shader_Effects(FX_POSTEX)))) {
		return E_FAIL;
	}

	CUIButton::BUTTONDESC UIDesc = {};
	_uint iFuncEnd = ENUM_CLASS(CUIButton::BUTTONFUNC::END);
	for (_uint i = 0; i < iFuncEnd; ++i) {
		UIDesc.m_func[i] = {};
	}
	UIDesc.m_func[ENUM_CLASS(CUIButton::BUTTONFUNC::HOVERED)] = [this]() { 
		m_iTextureIndex = 2;
		};
	UIDesc.m_func[ENUM_CLASS(CUIButton::BUTTONFUNC::CLICKED)] = [this]() {
		m_iTextureIndex = 3;
		static_cast<CPannel*>(m_pOwner)->ReorderPannel_Back(this);
		};
	UIDesc.m_func[ENUM_CLASS(CUIButton::BUTTONFUNC::DRAGGED)] = [this]() {
		m_iTextureIndex = 3;
		_float3 fMove = m_pGameInstance->Get_MouseMove();
		MovePosY(fMove.y);
		};
	UIDesc.m_func[ENUM_CLASS(CUIButton::BUTTONFUNC::PRESSED)] = [this]() {
		m_iTextureIndex = 3;
		};
	if (FAILED(Add_Component<CUIButton>("Main_CUIButton", g_iStaticLevel, &m_pUIButtonCom, &UIDesc))) {
		return E_FAIL;
	}
	return S_OK;
}
HRESULT	CVerticalButton::Initialize_Prototype()
{
	return S_OK;
}
HRESULT	CVerticalButton::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}

	VERTICALSLIDERBUTTON_DESC* pDesc = static_cast<VERTICALSLIDERBUTTON_DESC*>(pArg);
	m_bVisible = true;
	m_iButtonMinPos = (INT)pDesc->iMinPosY;
	m_iButtonMaxPos = (INT)pDesc->iMaxPosY;

	if (FAILED(Organize_UI())) {
		return E_FAIL;
	}

	return S_OK;
}
HRESULT			CVerticalButton::Organize_UI()
{
	return S_OK;
}

void CVerticalButton::MovePosY(_float fMoveY)
{
	_float2 vPos = {};
	XMStoreFloat2(&vPos, Get_UIPos());

	vPos.y += fMoveY;
	if (vPos.y < m_iButtonMinPos) {
		vPos.y = (_float)m_iButtonMinPos;
	}
	else if (vPos.y > m_iButtonMaxPos) {
		vPos.y = (_float)m_iButtonMaxPos;
	}
	Set_UIPos(vPos.x, vPos.y);
}

CVerticalButton* CVerticalButton::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CVerticalButton* pInstance = new CVerticalButton(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CVerticalButton");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CGameObject* CVerticalButton::Clone(void* pArg, class CGameObject* pOwner)
{
	CVerticalButton* pInstance = new CVerticalButton(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CVerticalButton");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
void CVerticalButton::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pShaderCom);
	SAFE_RELEASE(m_pVIBufferCom);
	SAFE_RELEASE(m_pTextureCom);
	SAFE_RELEASE(m_pUIButtonCom);
}
void CVerticalButton::Describe_Entity()
{

}