#include "pch.h"
#include "ReaperSkillPannel.h"
#include "SkillSlot.h"
#include "PlayerInfo.h"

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
	Apply_RenderTextureScale();
}
void CReaperSkillPannel::UI_Late_Update(_float fTimeDelta)
{
	if (m_bVisible) {
		_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
		m_pGameInstance->Add_RenderGroup(RENDER::UI, this, *vPos, m_pTransformCom->Get_Radius());
		__super::UI_Late_Update(fTimeDelta);
	}
}
HRESULT CReaperSkillPannel::Render()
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


HRESULT			CReaperSkillPannel::Bind_ShaderResources()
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
HRESULT			CReaperSkillPannel::Ready_Components(void* pArg)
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
		m_pGameInstance->Find_Textures(TEXT("SkillSide"))))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CShader>("Main_CShader", g_iStaticLevel,
		&m_pShaderCom,
		m_pGameInstance->Find_Shader_Effects(FX_POSTEX)))) {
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
	for (int i = 0; i < 2; ++i) {
		for (int j = 0; j < 4; ++j)
		{
			CSkillSlot::SKILLDESC UIDesc = {};
			UIDesc.fSizeX = 64.f;
			UIDesc.fSizeY = 64.f;
			UIDesc.fX = -(m_vTexSize.x * 0.5f) + 15.f + (UIDesc.fSizeX * 0.5f) + (UIDesc.fSizeX + 4.f) * j;
			UIDesc.fY = -(m_vTexSize.y * 0.5f) + (UIDesc.fSizeY * 0.5f) + (UIDesc.fSizeY + 4.f) * i;
			UIDesc.fSpeedPerSec = 5.f;
			UIDesc.fRotationPerSec = XMConvertToRadians(60.f);
			UIDesc.iInputKey = ENUM_CLASS(CPlayerInfo::SKILLSLOT::REAPER0) + (i * 4) + j;
			if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CSkillSlot>(g_iStaticLevel, NEXT_LEVEL, LAYER_UI, &UIDesc, this))) {
				return E_FAIL;
			}
		}
	}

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