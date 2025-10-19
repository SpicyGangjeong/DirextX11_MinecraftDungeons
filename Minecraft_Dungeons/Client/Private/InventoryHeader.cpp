#include "pch.h"
#include "InventoryHeader.h"
#include "Canvas.h"

CInventoryHeader::CInventoryHeader(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CPannel(pDevice, pContext)
{
}
CInventoryHeader::CInventoryHeader(const CInventoryHeader& rhs)
	: CPannel(rhs)
{

}

void CInventoryHeader::UI_Priority_Update(_float fTimeDelta)
{
	__super::UI_Priority_Update(fTimeDelta);
}
void CInventoryHeader::UI_Update(_float fTimeDelta)
{
	m_pUIButtonCom->Update(fTimeDelta);
	Update_Transform(m_pTransformCom);
	__super::UI_Update(fTimeDelta);
	Apply_RenderTextureScale();
}
void CInventoryHeader::UI_Late_Update(_float fTimeDelta)
{
	if (m_bVisible) {
		_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
		m_pGameInstance->Add_RenderGroup(RENDER::UI, this, *vPos, m_pTransformCom->Get_Radius());
		__super::UI_Late_Update(fTimeDelta);
	}
}
HRESULT CInventoryHeader::Render()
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


HRESULT			CInventoryHeader::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_matWorld"))) {
		return E_FAIL;
	}
	if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 2))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fFar", m_pGameInstance->Get_CurrentCameraFar(), sizeof(_float)))) {
		return E_FAIL;
	}
	return S_OK;
}
HRESULT			CInventoryHeader::Ready_Components(void* pArg)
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
		m_pGameInstance->Find_Textures(TEXT("Inventory"))))) {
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
	//UIDesc.m_func[ENUM_CLASS(CButton::BUTTONFUNC::HOVERED)] = [this]() { m_bVisible = true; };
	UIDesc.m_func[ENUM_CLASS(CUIButton::BUTTONFUNC::CLICKED)] = [this]() {
		m_bVisible = true;
		static_cast<CCanvas*>(m_pOwner)->ReorderPannel_Back(this);
		};
	UIDesc.m_func[ENUM_CLASS(CUIButton::BUTTONFUNC::DRAGGED)] = [this]() {
		_float3 fMove = m_pGameInstance->Get_MouseMove();
		static_cast<CPannel*>(m_pOwner)->Add_UIPos(fMove.x, fMove.y);
		};
	if (FAILED(Add_Component<CUIButton>("Main_CUIButton", g_iStaticLevel, &m_pUIButtonCom, &UIDesc))) {
		return E_FAIL;
	}

	return S_OK;
}
HRESULT			CInventoryHeader::Initialize_Prototype()
{
	return S_OK;
}
HRESULT			CInventoryHeader::Initialize(void* pArg)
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
HRESULT			CInventoryHeader::Organize_UI()
{
	return S_OK;
}



CInventoryHeader* CInventoryHeader::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CInventoryHeader* pInstance = new CInventoryHeader(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CInventoryHeader");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CGameObject* CInventoryHeader::Clone(void* pArg, class CGameObject* pOwner)
{
	CInventoryHeader* pInstance = new CInventoryHeader(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CInventoryHeader");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
void CInventoryHeader::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pTextureCom);
	SAFE_RELEASE(m_pShaderCom);
	SAFE_RELEASE(m_pVIBufferCom);
	SAFE_RELEASE(m_pUIButtonCom);
}
void CInventoryHeader::Describe_Entity()
{

}