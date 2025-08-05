#include "pch.h"
#include "GearSlotPannel.h"

#include "Button.h"

CGearSlotPannel::CGearSlotPannel(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CPannel(pDevice, pContext)
{
}
CGearSlotPannel::CGearSlotPannel(const CGearSlotPannel& rhs)
	: CPannel(rhs)
{

}

void CGearSlotPannel::Priority_Update(_float fTimeDelta)
{

}
void CGearSlotPannel::Update(_float fTimeDelta)
{
	Update_Transform(m_pTransformCom);
}
void CGearSlotPannel::Late_Update(_float fTimeDelta)
{
	if (m_bVisible) {
		m_pGameInstance->Add_RenderGroup(RENDER::UI, this);
	}
}
HRESULT CGearSlotPannel::Render()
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


HRESULT			CGearSlotPannel::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_matWorld"))) {
		return E_FAIL;
	}
	if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 4))) {
		return E_FAIL;
	}
	return S_OK;
}
HRESULT			CGearSlotPannel::Ready_Components(void* pArg)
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
HRESULT			CGearSlotPannel::Initialize_Prototype()
{
	return S_OK;
}
HRESULT			CGearSlotPannel::Initialize(void* pArg)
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
HRESULT			CGearSlotPannel::Organize_UI()
{
	return S_OK;
}

CGearSlotPannel* CGearSlotPannel::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CGearSlotPannel* pInstance = new CGearSlotPannel(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CGearSlotPannel");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CGameObject* CGearSlotPannel::Clone(void* pArg, class CGameObject* pOwner)
{
	CGearSlotPannel* pInstance = new CGearSlotPannel(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CGearSlotPannel");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
void CGearSlotPannel::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pTextureCom);
	SAFE_RELEASE(m_pShaderCom);
	SAFE_RELEASE(m_pVIBufferCom);
}
void CGearSlotPannel::Describe_Entity()
{

}