#include "pch.h"
#include "InventorySlot.h"
#include "InfoInstance.h"
#include "Item.h"

CInventorySlot::CInventorySlot(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CPannel(pDevice, pContext)
{
}
CInventorySlot::CInventorySlot(const CInventorySlot& rhs)
	: CPannel(rhs)
{

}

void CInventorySlot::UI_Priority_Update(_float fTimeDelta)
{
	__super::UI_Priority_Update(fTimeDelta);
}
void CInventorySlot::UI_Update(_float fTimeDelta)
{
	m_pUIButtonCom->Update(fTimeDelta);
	Update_Transform(m_pTransformCom);
	__super::UI_Update(fTimeDelta);
	Apply_RenderTexture();
}
void CInventorySlot::UI_Late_Update(_float fTimeDelta)
{
	if (m_bVisible) {
		_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
		m_pGameInstance->Add_RenderGroup(RENDER::UI, this, *vPos, m_pTransformCom->Get_Radius());
		__super::UI_Late_Update(fTimeDelta);
	}
}
HRESULT CInventorySlot::Render()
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

void CInventorySlot::Designate_Item(CItem** ppItem)
{
	m_pItem = *ppItem;
	SAFE_ADDREF(m_pItem);
}


HRESULT			CInventorySlot::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_matWorld"))) {
		return E_FAIL;
	}
	if (FAILED(m_pItem->Bind_ShaderResource(m_pShaderCom, "g_Texture"))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT			CInventorySlot::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(&pArg))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CVIBuffer_Rect>(g_iStaticLevel,
		&m_pVIBufferCom))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CShader>(g_iStaticLevel,
		&m_pShaderCom,
		m_pGameInstance->Find_Effects(TEXT("FX_POSTEX"))))) {
		return E_FAIL;
	}

	CUIButton::BUTTONDESC UIDesc = {};
	_uint iFuncEnd = ENUM_CLASS(CUIButton::BUTTONFUNC::END);
	for (_uint i = 0; i < iFuncEnd; ++i) {
		UIDesc.m_func[i] = {};
	}
	//UIDesc.m_func[ENUM_CLASS(CButton::BUTTONFUNC::HOVERED)] = [this]() { m_bVisible = true; };
	UIDesc.m_func[ENUM_CLASS(CUIButton::BUTTONFUNC::CLICKED)] = [this]() {
		m_bVisible = true;
		static_cast<CPannel*>(m_pOwner)->ReorderPannel_Back(this);
		};
	UIDesc.m_func[ENUM_CLASS(CUIButton::BUTTONFUNC::DRAGGED)] = [this]() {
		_float3 fMove = m_pGameInstance->Get_MouseMove();
		Add_UIPos(fMove.x, fMove.y);
		};
	if (FAILED(Add_Component<CUIButton>(g_iStaticLevel, &m_pUIButtonCom, &UIDesc))) {
		return E_FAIL;
	}

	return S_OK;
}
HRESULT	CInventorySlot::Initialize_Prototype()
{
	return S_OK;
}
HRESULT	CInventorySlot::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}

	INVENTORYSLOTDESC* pDesc = static_cast<INVENTORYSLOTDESC*>(pArg);
	m_iRow = pDesc->iRow;
	m_iCol = pDesc->iCol;
	CInfoInstance::GetInstance()->Designate_Slot(pDesc->iIndex, this);


	if (FAILED(Organize_UI())) {
		return E_FAIL;
	}

	m_bVisible = true;

	return S_OK;
}
HRESULT			CInventorySlot::Organize_UI()
{
	return S_OK;
}

CInventorySlot* CInventorySlot::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CInventorySlot* pInstance = new CInventorySlot(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CInventorySlot");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CGameObject* CInventorySlot::Clone(void* pArg, class CGameObject* pOwner)
{
	CInventorySlot* pInstance = new CInventorySlot(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CInventorySlot");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
void CInventorySlot::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pItem);
	SAFE_RELEASE(m_pShaderCom);
	SAFE_RELEASE(m_pVIBufferCom);
	SAFE_RELEASE(m_pUIButtonCom);
}
void CInventorySlot::Describe_Entity()
{

}