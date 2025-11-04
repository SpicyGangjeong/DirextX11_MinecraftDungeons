#include "pch.h"
#include "VerticalSlider.h"
#include "InfoInstance.h"
#include "VerticalButton.h"
#include "Item.h"

CVerticalSlider::CVerticalSlider(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CPannel(pDevice, pContext)
{
}
CVerticalSlider::CVerticalSlider(const CVerticalSlider& rhs)
	: CPannel(rhs)
{

}

void CVerticalSlider::UI_Priority_Update(_float fTimeDelta)
{
	__super::UI_Priority_Update(fTimeDelta);
}
void CVerticalSlider::UI_Update(_float fTimeDelta)
{
	Update_Transform(m_pTransformCom);
	__super::UI_Update(fTimeDelta);
	Apply_RenderTextureScale();
}
void CVerticalSlider::UI_Late_Update(_float fTimeDelta)
{
	if (m_bVisible) {
		_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
		m_pGameInstance->Add_RenderGroup(RENDER::UI, this, *vPos, m_pTransformCom->Get_Radius());
		__super::UI_Late_Update(fTimeDelta);
	}
}
HRESULT CVerticalSlider::Render()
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

_float CVerticalSlider::Get_Ratio() {
	return m_pScrollButton->Get_Ratio();
}

HRESULT			CVerticalSlider::Bind_ShaderResources()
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
HRESULT			CVerticalSlider::Ready_Components(void* pArg)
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

	return S_OK;
}
HRESULT	CVerticalSlider::Initialize_Prototype()
{
	return S_OK;
}
HRESULT	CVerticalSlider::Initialize(void* pArg)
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
HRESULT			CVerticalSlider::Organize_UI()
{
	{
		CVerticalButton::VERTICALSLIDERBUTTON_DESC UIDesc = {};
		UIDesc.fSizeX = m_vTexSize.x;
		UIDesc.fSizeY = m_vTexSize.y * 0.2f;
		UIDesc.fX = 0.f;
		UIDesc.fY = -(m_vTexSize.y * 0.5f - UIDesc.fSizeY * 0.5f);
		UIDesc.fSpeedPerSec = 5.f;
		UIDesc.fRotationPerSec = XMConvertToRadians(60.f);
		UIDesc.iMinPosY = (_int)UIDesc.fY;
		UIDesc.iMaxPosY = -(_int)UIDesc.fY;
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CVerticalButton>(g_iStaticLevel, 
			NEXT_LEVEL, LAYER_UI, &UIDesc, this, 
			reinterpret_cast<CGameObject**>(&m_pScrollButton)))) 
		{
			return E_FAIL;
		}
	}
	return S_OK;
}

CVerticalSlider* CVerticalSlider::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CVerticalSlider* pInstance = new CVerticalSlider(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CVerticalSlider");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CGameObject* CVerticalSlider::Clone(void* pArg, class CGameObject* pOwner)
{
	CVerticalSlider* pInstance = new CVerticalSlider(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CVerticalSlider");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
void CVerticalSlider::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pShaderCom);
	SAFE_RELEASE(m_pVIBufferCom);
	SAFE_RELEASE(m_pTextureCom);
}
void CVerticalSlider::Describe_Entity()
{

}