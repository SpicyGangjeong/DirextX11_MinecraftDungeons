#include "pch.h"
#include "SkillSlot.h"
#include "SkillIndicator.h"

CSkillSlot::CSkillSlot(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CPannel(pDevice, pContext)
{
}
CSkillSlot::CSkillSlot(const CSkillSlot& rhs)
	: CPannel(rhs)
{

}

void CSkillSlot::UI_Priority_Update(_float fTimeDelta)
{
	__super::UI_Priority_Update(fTimeDelta);
}
void CSkillSlot::UI_Update(_float fTimeDelta)
{
	Update_Transform(m_pTransformCom);
	__super::UI_Update(fTimeDelta);
	Apply_RenderTextureScale();
}
void CSkillSlot::UI_Late_Update(_float fTimeDelta)
{
	if (m_bVisible) {
		_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
		m_pGameInstance->Add_RenderGroup(RENDER::UI, this, *vPos, m_pTransformCom->Get_Radius());
		__super::UI_Late_Update(fTimeDelta);
	}
}
HRESULT CSkillSlot::Render()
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


HRESULT			CSkillSlot::Bind_ShaderResources()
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
HRESULT			CSkillSlot::Ready_Components(void* pArg)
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
		m_pGameInstance->Find_Textures(TEXT("SkillSlot"))))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CShader>("Main_CShader", g_iStaticLevel,
		&m_pShaderCom,
		m_pGameInstance->Find_Shader_Effects(FX_POSTEX)))) {
		return E_FAIL;
	}

	return S_OK;
}
HRESULT	CSkillSlot::Initialize_Prototype()
{
	return S_OK;
}
HRESULT	CSkillSlot::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}

	CSkillSlot::SKILLDESC* pDesc = static_cast<SKILLDESC*>(pArg);
	m_iInputKey = pDesc->iInputKey;

	if (FAILED(Organize_UI())) {
		return E_FAIL;
	}

	m_bVisible = true;

	return S_OK;
}
HRESULT			CSkillSlot::Organize_UI()
{
	{ // CSkillIndicator
		CSkillIndicator::SKILLDESC UIDesc = {};
		UIDesc.fSizeX = m_vTexSize.x * 0.92f;
		UIDesc.fSizeY = m_vTexSize.y * 0.92f;
		UIDesc.fX = 0.f;
		UIDesc.fY = 0.f;
		UIDesc.fSpeedPerSec = 5.f;
		UIDesc.fRotationPerSec = XMConvertToRadians(60.f);
		UIDesc.iInputKey = m_iInputKey;
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CSkillIndicator>(g_iStaticLevel, NEXT_LEVEL, LAYER_UI, &UIDesc, this))) {
			return E_FAIL;
		}
	}
	return S_OK;
}

CSkillSlot* CSkillSlot::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CSkillSlot* pInstance = new CSkillSlot(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CSkillSlot");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CGameObject* CSkillSlot::Clone(void* pArg, class CGameObject* pOwner)
{
	CSkillSlot* pInstance = new CSkillSlot(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CSkillSlot");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
void CSkillSlot::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pTextureCom);
	SAFE_RELEASE(m_pShaderCom);
	SAFE_RELEASE(m_pVIBufferCom);
}
void CSkillSlot::Describe_Entity()
{

}