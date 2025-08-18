#include "pch.h"
#include "InventorySlotContainer.h"
#include "InventorySlot.h"

CInventorySlotContainer::CInventorySlotContainer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CPannel(pDevice, pContext)
{
}
CInventorySlotContainer::CInventorySlotContainer(const CInventorySlotContainer& rhs)
	: CPannel(rhs)
{

}

void CInventorySlotContainer::UI_Priority_Update(_float fTimeDelta)
{
	__super::UI_Priority_Update(fTimeDelta);
}
void CInventorySlotContainer::UI_Update(_float fTimeDelta)
{
	Update_Transform(m_pTransformCom);
	__super::UI_Update(fTimeDelta);
	Apply_RenderTexture();
}
void CInventorySlotContainer::UI_Late_Update(_float fTimeDelta)
{
	if (m_bVisible) {
		m_pGameInstance->Add_RenderGroup(RENDER::UI, this);
		__super::UI_Late_Update(fTimeDelta);
	}
}
HRESULT CInventorySlotContainer::Render()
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


HRESULT			CInventorySlotContainer::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_matWorld"))) {
		return E_FAIL;
	}
	if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 1))) {
		return E_FAIL;
	}
	return S_OK;
}
HRESULT			CInventorySlotContainer::Ready_Components(void* pArg)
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
		m_pGameInstance->Find_Textures(TEXT("Inventory"))))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CShader>(ENUM_CLASS(LEVEL::STATIC),
		&m_pShaderCom,
		m_pGameInstance->Find_Effects(TEXT("FX_POSTEX"))))) {
		return E_FAIL;
	}

	return S_OK;
}
HRESULT			CInventorySlotContainer::Initialize_Prototype()
{
	return S_OK;
}
HRESULT			CInventorySlotContainer::Initialize(void* pArg)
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
HRESULT			CInventorySlotContainer::Organize_UI()
{
	_uint iPadding = 4;
	{
		CInventorySlot::INVENTORYSLOTDESC UIDesc = {};
		UIDesc.fSizeX = 64.f;
		UIDesc.fSizeY = 64.f;
		UIDesc.fX = 0.f;
		UIDesc.fY = 0.f;
		UIDesc.fSpeedPerSec = 5.f;
		UIDesc.fRotationPerSec = XMConvertToRadians(60.f);
		UIDesc.iIndex = 0;
		UIDesc.iRow = 0;
		UIDesc.iCol = 0;
		for (UIDesc.iRow = 0; UIDesc.iRow < 20; ++UIDesc.iRow) {
			for (UIDesc.iCol = 0; UIDesc.iCol < 4; ++UIDesc.iCol, ++UIDesc.iIndex) {
				if (UIDesc.iIndex >= INVEN_SIZE) { // PlayerInfo의 슬롯벡터 갯수만큼
					break;
				}
				UIDesc.fX = (-(m_vTexSize.x * 0.5f) + UIDesc.fSizeX * 0.5f) + ((iPadding + UIDesc.fSizeX) * UIDesc.iCol);
				UIDesc.fY = (-(m_vTexSize.y * 0.5f) + UIDesc.fSizeY * 0.5f) + ((iPadding + UIDesc.fSizeY) * UIDesc.iRow);
				if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CInventorySlot>(ENUM_CLASS(LEVEL::STATIC), NEXT_LEVEL, LAYER_UI, &UIDesc, this
					, reinterpret_cast<CGameObject**>(&m_pSlots[UIDesc.iIndex])
				))) {
					return E_FAIL;
				}
			}
			if (UIDesc.iIndex >= INVEN_SIZE) { // PlayerInfo의 슬롯벡터 갯수만큼
				break;
			}
		}
	}
	return S_OK;
}



CInventorySlotContainer* CInventorySlotContainer::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CInventorySlotContainer* pInstance = new CInventorySlotContainer(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CInventorySlotContainer");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CGameObject* CInventorySlotContainer::Clone(void* pArg, class CGameObject* pOwner)
{
	CInventorySlotContainer* pInstance = new CInventorySlotContainer(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CInventorySlotContainer");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
void CInventorySlotContainer::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pTextureCom);
	SAFE_RELEASE(m_pShaderCom);
	SAFE_RELEASE(m_pVIBufferCom);
}
void CInventorySlotContainer::Describe_Entity()
{

}