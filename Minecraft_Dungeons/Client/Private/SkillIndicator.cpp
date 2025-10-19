#include "pch.h"
#include "InfoInstance.h"
#include "SkillIndicator.h"
#include "Skill.h"

CSkillIndicator::CSkillIndicator(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CPannel(pDevice, pContext)
{
}
CSkillIndicator::CSkillIndicator(const CSkillIndicator& rhs)
	: CPannel(rhs)
{

}

void CSkillIndicator::UI_Priority_Update(_float fTimeDelta)
{
	__super::UI_Priority_Update(fTimeDelta);
}
void CSkillIndicator::UI_Update(_float fTimeDelta)
{
	Update_Transform(m_pTransformCom);
	__super::UI_Update(fTimeDelta);
	Apply_RenderTextureScale();
}
void CSkillIndicator::UI_Late_Update(_float fTimeDelta)
{
	if (m_bVisible) {
		_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
		m_pGameInstance->Add_RenderGroup(RENDER::UI, this, *vPos, m_pTransformCom->Get_Radius());
		__super::UI_Late_Update(fTimeDelta);
	}
}
HRESULT CSkillIndicator::Render()
{
	if (nullptr == m_pAllocatedSkill) {
		return S_OK;
	}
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
	if (FAILED(m_pAllocatedSkill->Render_CoolTime(m_pTransformCom, "g_matWorld", m_pShaderCom, ENUM_CLASS(SHADER_PASS_POSTEX::SCISSOR), m_pVIBufferCom, "g_Texture"))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fFar", m_pGameInstance->Get_CurrentCameraFar(), sizeof(_float)))) {
		return E_FAIL;
	}
	return S_OK;
}

void CSkillIndicator::Subscribe_Skill(CSkill* pSkill)
{
	if (nullptr == pSkill) {
		assert(false);
	}
	DeSubscribe_Skill();
	m_pAllocatedSkill = pSkill;
	SAFE_ADDREF(pSkill);
}

void CSkillIndicator::DeSubscribe_Skill()
{
	SAFE_RELEASE(m_pAllocatedSkill);
	m_pAllocatedSkill = nullptr;
}


HRESULT			CSkillIndicator::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_matWorld"))) {
		return E_FAIL;
	}
	if (FAILED(m_pAllocatedSkill->Bind_ShaderResource(m_pShaderCom, "g_Texture"))) {
		return E_FAIL;
	}
	return S_OK;
}
HRESULT			CSkillIndicator::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(&pArg))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CVIBuffer_Rect>("Main_CVIBuffer_Rect", g_iStaticLevel,
		&m_pVIBufferCom))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CShader>("Main_CShader", g_iStaticLevel,
		&m_pShaderCom,
		m_pGameInstance->Find_Shader_Effects(FX_POSTEX)))) {
		return E_FAIL;
	}

	return S_OK;
}
HRESULT	CSkillIndicator::Initialize_Prototype()
{
	return S_OK;
}
HRESULT	CSkillIndicator::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}

	SKILLDESC* pDesc = static_cast<SKILLDESC*>(pArg);
	m_iInputKey = pDesc->iInputKey;
	CInfoInstance::GetInstance()->Designate_Slot(m_iInputKey, this);

	if (FAILED(Organize_UI())) {
		return E_FAIL;
	}
	
	m_bVisible = true;

	return S_OK;
}
HRESULT			CSkillIndicator::Organize_UI()
{
	return S_OK;
}

CSkillIndicator* CSkillIndicator::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CSkillIndicator* pInstance = new CSkillIndicator(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CSkillIndicator");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CGameObject* CSkillIndicator::Clone(void* pArg, class CGameObject* pOwner)
{
	CSkillIndicator* pInstance = new CSkillIndicator(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CSkillIndicator");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
void CSkillIndicator::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pAllocatedSkill);
	SAFE_RELEASE(m_pShaderCom);
	SAFE_RELEASE(m_pVIBufferCom);
}
void CSkillIndicator::Describe_Entity()
{

}