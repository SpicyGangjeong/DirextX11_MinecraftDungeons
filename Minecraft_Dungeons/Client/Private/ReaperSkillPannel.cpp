#include "pch.h"
#include "ReaperSkillPannel.h"
#include "Canvas.h"

CReaperSkillPannel::CReaperSkillPannel(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CPannel(pDevice, pContext)
{
}
CReaperSkillPannel::CReaperSkillPannel(const CReaperSkillPannel& rhs)
	: CPannel(rhs)
{

}

void CReaperSkillPannel::UI_Priority_Update(_float fTimeDelta)
{
	__super::UI_Priority_Update(fTimeDelta);
}
void CReaperSkillPannel::UI_Update(_float fTimeDelta)
{
	Update_Transform(m_pTransformCom);
	__super::UI_Update(fTimeDelta);
	Apply_RenderTexture();
}
void CReaperSkillPannel::UI_Late_Update(_float fTimeDelta)
{
	if (m_bVisible) {
		m_pGameInstance->Add_RenderGroup(RENDER::UI, this);
		__super::UI_Late_Update(fTimeDelta);
	}
}
HRESULT CReaperSkillPannel::Render()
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


HRESULT			CReaperSkillPannel::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_matWorld"))) {
		return E_FAIL;
	}
	if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 8))) {
		return E_FAIL;
	}
	return S_OK;
}
HRESULT			CReaperSkillPannel::Ready_Components(void* pArg)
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
HRESULT	CReaperSkillPannel::Initialize_Prototype()
{
	return S_OK;
}
HRESULT	CReaperSkillPannel::Initialize(void* pArg)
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
HRESULT			CReaperSkillPannel::Organize_UI()
{
	return S_OK;
}

CReaperSkillPannel* CReaperSkillPannel::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CReaperSkillPannel* pInstance = new CReaperSkillPannel(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CReaperSkillPannel");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CGameObject* CReaperSkillPannel::Clone(void* pArg, class CGameObject* pOwner)
{
	CReaperSkillPannel* pInstance = new CReaperSkillPannel(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CReaperSkillPannel");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
void CReaperSkillPannel::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pTextureCom);
	SAFE_RELEASE(m_pShaderCom);
	SAFE_RELEASE(m_pVIBufferCom);
}
void CReaperSkillPannel::Describe_Entity()
{

}