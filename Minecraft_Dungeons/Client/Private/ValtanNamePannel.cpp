#include "pch.h"
#include "ValtanNamePannel.h"
#include "InfoInstance.h"
#include "ValtanNamePannel.h"

CValtanNamePannel::CValtanNamePannel(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CPannel(pDevice, pContext)
{
}
CValtanNamePannel::CValtanNamePannel(const CValtanNamePannel& rhs)
	: CPannel(rhs)
{

}

void CValtanNamePannel::UI_Priority_Update(_float fTimeDelta)
{
	__super::UI_Priority_Update(fTimeDelta);
}

void CValtanNamePannel::UI_Update(_float fTimeDelta)
{
	Update_Transform(m_pTransformCom);
	{
		XMStoreFloat2(&m_vTextPosition, m_pTransformCom->Get_State(STATE::POSITION));
		m_vTextPosition.x += 50.f;
		m_vTextPosition.y -= 10.f;
	}
	__super::UI_Update(fTimeDelta);
	Apply_RenderTextureScale();
}

void CValtanNamePannel::UI_Late_Update(_float fTimeDelta)
{
	if (m_bVisible) {
		_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
		m_pGameInstance->Add_RenderGroup(RENDER::UI, this, *vPos, m_pTransformCom->Get_Radius());

		__super::UI_Late_Update(fTimeDelta);
	}
}

HRESULT CValtanNamePannel::Render()
{
	{ // 백그라운드
		if (FAILED(m_pShaderCom->Bind_Matrix("g_matWorld", m_pTransformCom->Get_WorldMatrixPtr()))) {
			return E_FAIL;
		}
		if (FAILED(m_pShaderCom->Bind_RawValue("g_fFar", m_pGameInstance->Get_CurrentCameraFar(), sizeof(_float)))) {
			return E_FAIL;
		}
		if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0))) {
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
	}
	m_pGameInstance->Render_Font(TEXT("HYHL"), wstrBossName.c_str(), m_vTextPosition);
	return S_OK;
}

HRESULT			CValtanNamePannel::Bind_ShaderResources()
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
HRESULT			CValtanNamePannel::Ready_Components(void* pArg)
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
		m_pGameInstance->Find_Textures(TEXT("boss_skull"))))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CShader>("Main_CShader", g_iStaticLevel,
		&m_pShaderCom,
		m_pGameInstance->Find_Shader_Effects(FX_POSTEX)))) {
		return E_FAIL;
	}
	return S_OK;
}
HRESULT	CValtanNamePannel::Initialize_Prototype()
{
	return S_OK;
}
HRESULT	CValtanNamePannel::Initialize(void* pArg)
{
	VALTANNAME_DESC* pDesc = static_cast<VALTANNAME_DESC*> (pArg);
	wstrBossName = CMyTools::ToWstring(*pDesc->pBossName);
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
HRESULT	CValtanNamePannel::Organize_UI()
{
	return S_OK;
}

CValtanNamePannel* CValtanNamePannel::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CValtanNamePannel* pInstance = new CValtanNamePannel(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CValtanNamePannel");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CGameObject* CValtanNamePannel::Clone(void* pArg, class CGameObject* pOwner)
{
	CValtanNamePannel* pInstance = new CValtanNamePannel(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CValtanNamePannel");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
void CValtanNamePannel::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pTextureCom);
	SAFE_RELEASE(m_pShaderCom);
	SAFE_RELEASE(m_pVIBufferCom);
}
void CValtanNamePannel::Describe_Entity()
{

}