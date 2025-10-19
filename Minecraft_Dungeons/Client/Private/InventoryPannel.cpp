#include "pch.h"
#include "InventoryPannel.h"
#include "InventoryHeader.h"
#include "InventorySlotContainer.h"
#include "InventorySlot.h"
#include "VerticalSlider.h"

CInventoryPannel::CInventoryPannel(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CPannel(pDevice, pContext)
{
}
CInventoryPannel::CInventoryPannel(const CInventoryPannel& rhs)
	: CPannel(rhs)
{

}

void CInventoryPannel::UI_Priority_Update(_float fTimeDelta)
{
	__super::UI_Priority_Update(fTimeDelta);
}
void CInventoryPannel::UI_Update(_float fTimeDelta)
{
	if (m_pGameInstance->Key_Up(DIK_I)) {
		m_bVisible = !m_bVisible;
	}
	m_pSlotContainer->Calc_RenderStartingPos(m_pSliderBar->Get_Ratio());
	Update_Transform(m_pTransformCom);
	__super::UI_Update(fTimeDelta);
	Apply_RenderTextureScale();
}
void CInventoryPannel::UI_Late_Update(_float fTimeDelta)
{
	if (m_bVisible) {
		_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
		m_pGameInstance->Add_RenderGroup(RENDER::UI, this, *vPos, m_pTransformCom->Get_Radius());
		__super::UI_Late_Update(fTimeDelta);
	}
}
HRESULT CInventoryPannel::Render()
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


HRESULT			CInventoryPannel::Bind_ShaderResources()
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
HRESULT			CInventoryPannel::Ready_Components(void* pArg)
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
	return S_OK;
}
HRESULT	CInventoryPannel::Initialize_Prototype()
{
	return S_OK;
}
HRESULT	CInventoryPannel::Initialize(void* pArg)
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

	m_bVisible = false;

	return S_OK;
}
HRESULT			CInventoryPannel::Organize_UI()
{
	{
		CUIObject::UIOBJECT_DESC UIDesc = {};
		UIDesc.fSizeX = m_vTexSize.x;
		UIDesc.fSizeY = 30.f;
		UIDesc.fX = 0.f;
		UIDesc.fY = -(m_vTexSize.y * 0.5f) + UIDesc.fSizeY * 0.5f;
		UIDesc.fSpeedPerSec = 5.f;
		UIDesc.fRotationPerSec = XMConvertToRadians(60.f);
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CInventoryHeader>(g_iStaticLevel, NEXT_LEVEL, LAYER_UI, &UIDesc, this))) {
			return E_FAIL;
		}
	}
	{
		CUIObject::UIOBJECT_DESC UIDesc = {};
		UIDesc.fSizeX = m_vTexSize.x - 35.f;
		UIDesc.fSizeY = m_vTexSize.y - 32.5f;
		UIDesc.fX = -17.5f;
		UIDesc.fY = 16.25f;
		UIDesc.fSpeedPerSec = 5.f;
		UIDesc.fRotationPerSec = XMConvertToRadians(60.f);
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CInventorySlotContainer>(g_iStaticLevel, 
			NEXT_LEVEL, LAYER_UI, &UIDesc, this,
			reinterpret_cast<CGameObject**>(&m_pSlotContainer)))) 
		{
			return E_FAIL;
		}
	}
	{
		CUIObject::UIOBJECT_DESC UIDesc = {};
		UIDesc.fSizeX = 35.f;
		UIDesc.fSizeY = m_vTexSize.y - 32.5f;
		UIDesc.fX = (m_vTexSize.x * 0.5f) - (UIDesc.fSizeX * 0.5f);
		UIDesc.fY = 16.25f;
		UIDesc.fSpeedPerSec = 5.f;
		UIDesc.fRotationPerSec = XMConvertToRadians(60.f);
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CVerticalSlider>(g_iStaticLevel, 
			NEXT_LEVEL, LAYER_UI, &UIDesc, this,
			reinterpret_cast<CGameObject**>(&m_pSliderBar)))) 
		{
			return E_FAIL;
		}
	}
	return S_OK;
}

CInventoryPannel* CInventoryPannel::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CInventoryPannel* pInstance = new CInventoryPannel(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CInventoryPannel");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CGameObject* CInventoryPannel::Clone(void* pArg, class CGameObject* pOwner)
{
	CInventoryPannel* pInstance = new CInventoryPannel(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CInventoryPannel");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
void CInventoryPannel::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pTextureCom);
	SAFE_RELEASE(m_pShaderCom);
	SAFE_RELEASE(m_pVIBufferCom);
}
void CInventoryPannel::Describe_Entity()
{

}