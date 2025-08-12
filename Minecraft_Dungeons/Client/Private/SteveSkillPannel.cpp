#include "pch.h"
#include "SteveSkillPannel.h"
#include "Canvas.h"

CSteveSkillPannel::CSteveSkillPannel(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CPannel(pDevice, pContext)
{
}
CSteveSkillPannel::CSteveSkillPannel(const CSteveSkillPannel& rhs)
	: CPannel(rhs)
{

}

void CSteveSkillPannel::Priority_Update(_float fTimeDelta)
{

}
void CSteveSkillPannel::Update(_float fTimeDelta)
{
	Update_Transform(m_pTransformCom);
}
void CSteveSkillPannel::Late_Update(_float fTimeDelta)
{
	if (m_bVisible) {
		m_pGameInstance->Add_RenderGroup(RENDER::UI, this);
	}
}
HRESULT CSteveSkillPannel::Render()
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


HRESULT			CSteveSkillPannel::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_matWorld"))) {
		return E_FAIL;
	}
	if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 6))) {
		return E_FAIL;
	}
	return S_OK;
}
HRESULT			CSteveSkillPannel::Ready_Components(void* pArg)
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
HRESULT	CSteveSkillPannel::Initialize_Prototype()
{
	return S_OK;
}
HRESULT	CSteveSkillPannel::Initialize(void* pArg)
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
HRESULT			CSteveSkillPannel::Organize_UI()
{
	return S_OK;
}

CSteveSkillPannel* CSteveSkillPannel::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CSteveSkillPannel* pInstance = new CSteveSkillPannel(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CSteveSkillPannel");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CGameObject* CSteveSkillPannel::Clone(void* pArg, class CGameObject* pOwner)
{
	CSteveSkillPannel* pInstance = new CSteveSkillPannel(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CSteveSkillPannel");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
void CSteveSkillPannel::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pTextureCom);
	SAFE_RELEASE(m_pShaderCom);
	SAFE_RELEASE(m_pVIBufferCom);
}
void CSteveSkillPannel::Describe_Entity()
{

}