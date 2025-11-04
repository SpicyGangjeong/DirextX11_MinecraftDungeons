#include "pch.h"
#include "ValtanHPPannel.h"
#include "InfoInstance.h"
#include "ValtanNamePannel.h"

CValtanHPPannel::CValtanHPPannel(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CPannel(pDevice, pContext)
{
}
CValtanHPPannel::CValtanHPPannel(const CValtanHPPannel& rhs)
	: CPannel(rhs)
{

}

void CValtanHPPannel::UI_Priority_Update(_float fTimeDelta)
{
	__super::UI_Priority_Update(fTimeDelta);
}

void CValtanHPPannel::UI_Update(_float fTimeDelta)
{
	Update_Transform(m_pTransformCom);
	__super::UI_Update(fTimeDelta);
	Apply_RenderTextureScale();
	if (m_bVisible) {
		_float fRatio = m_pUIProgressBar->Get_Ratio((_float)*m_pHpCurrent);
		m_matSub = *m_pTransformCom->Get_WorldMatrixPtr();
		for (int i = 0; i < 3; ++i) {
			m_matSub.m[0][i] *= fRatio;
		}
		_vector vTranslation = XMLoadFloat4(reinterpret_cast<const _float4*>(&m_matSub.m[3]));
		_vector vRight = m_pTransformCom->Get_State(STATE::RIGHT);

		XMStoreFloat4(reinterpret_cast<_float4*>(m_matSub.m[3]), vTranslation - (0.5f * (1.f - fRatio) * vRight));
	}
}

void CValtanHPPannel::UI_Late_Update(_float fTimeDelta)
{
	if (m_bVisible) {
		_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
		m_pGameInstance->Add_RenderGroup(RENDER::UI, this, *vPos, m_pTransformCom->Get_Radius());
		__super::UI_Late_Update(fTimeDelta);
	}
}

HRESULT CValtanHPPannel::Render()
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

	{ // 체력게이지
		if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 1))) {
			return E_FAIL;
		}
		if (FAILED(m_pShaderCom->Bind_Matrix("g_matWorld", &m_matSub))) {
			return E_FAIL;
		}
		if (FAILED(m_pShaderCom->Bind_RawValue("g_fFar", m_pGameInstance->Get_CurrentCameraFar(), sizeof(_float)))) {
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
	return S_OK;
}

HRESULT			CValtanHPPannel::Bind_ShaderResources()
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
HRESULT			CValtanHPPannel::Ready_Components(void* pArg)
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
		m_pGameInstance->Find_Textures(TEXT("HealthBar"))))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CShader>("Main_CShader", g_iStaticLevel,
		&m_pShaderCom,
		m_pGameInstance->Find_Shader_Effects(FX_POSTEX)))) {
		return E_FAIL;
	}

	CUIProgressBar::PROGRESSBARDESC UIDesc = {};
	UIDesc.fMax = (_float)*m_pHpMax;
	UIDesc.fMin = 0.f;
	UIDesc.fValue = (_float)*m_pHpCurrent;
	if (FAILED(Add_Component<CUIProgressBar>("Main_CUIProgressBar", g_iStaticLevel, &m_pUIProgressBar, &UIDesc))) {
		return E_FAIL;
	}
	return S_OK;
}
HRESULT	CValtanHPPannel::Initialize_Prototype()
{
	return S_OK;
}
HRESULT	CValtanHPPannel::Initialize(void* pArg)
{
	VALTANHPBOARD_DESC* pDesc = static_cast<VALTANHPBOARD_DESC*> (pArg);
	m_pHpMax = pDesc->pHpMax;
	m_pHpCurrent = pDesc->pHpCurrent;
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}

	if (FAILED(Organize_UI(pDesc->strBossName))) {
		return E_FAIL;
	}
	m_bVisible = true;

	return S_OK;
}
HRESULT	CValtanHPPannel::Organize_UI(_string& strBossName)
{
	{ // ValtanNamePannel
		CValtanNamePannel::VALTANNAME_DESC UIDesc = {};
		UIDesc.fSizeX = 69.f;
		UIDesc.fSizeY = 59.f;
		UIDesc.fX = -300.f;
		UIDesc.fY = m_fY * 0.25f - (UIDesc.fSizeY * 0.5f);
		UIDesc.fSpeedPerSec = 5.f;
		UIDesc.fRotationPerSec = XMConvertToRadians(60.f);
		UIDesc.pBossName = &strBossName;
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CValtanNamePannel>(g_iStaticLevel, NEXT_LEVEL, LAYER_UI, &UIDesc, this))) {
			return E_FAIL;
		}
	}
	return S_OK;
}

CValtanHPPannel* CValtanHPPannel::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CValtanHPPannel* pInstance = new CValtanHPPannel(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CValtanHPPannel");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CGameObject* CValtanHPPannel::Clone(void* pArg, class CGameObject* pOwner)
{
	CValtanHPPannel* pInstance = new CValtanHPPannel(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CValtanHPPannel");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
void CValtanHPPannel::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pUIProgressBar);
	SAFE_RELEASE(m_pTextureCom);
	SAFE_RELEASE(m_pShaderCom);
	SAFE_RELEASE(m_pVIBufferCom);
}
void CValtanHPPannel::Describe_Entity()
{

}

HRESULT CValtanHPPannel::Organize_UI()
{
	return E_NOTIMPL;
}
