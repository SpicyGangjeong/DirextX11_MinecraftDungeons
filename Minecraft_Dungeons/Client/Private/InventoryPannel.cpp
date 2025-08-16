#include "pch.h"
#include "InventoryPannel.h"

#include "Canvas.h"
#include "InventorySlot.h"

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
	GUI::DragFloat("Elements Interval : %f", &m_fInterval);
	for (auto& iter : m_pSlots) {
		_float2 vPos = {};
		XMStoreFloat2(&vPos, iter->Get_UIPos());
		iter->Set_UIPos(vPos.x, vPos.y + m_fInterval);
	}
	m_pUIButtonCom->Update(fTimeDelta);
	Update_Transform(m_pTransformCom);
	__super::UI_Update(fTimeDelta);
	Apply_RenderTexture();
}
void CInventoryPannel::UI_Late_Update(_float fTimeDelta)
{
	if (m_bVisible) {
		m_pGameInstance->Add_RenderGroup(RENDER::UI, this);
		__super::UI_Late_Update(fTimeDelta);
	}
}
HRESULT CInventoryPannel::Render()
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


HRESULT			CInventoryPannel::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_matWorld"))) {
		return E_FAIL;
	}
	if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0))) {
		return E_FAIL;
	}
	return S_OK;
}
HRESULT			CInventoryPannel::Ready_Components(void* pArg)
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

	CUIButton::BUTTONDESC UIDesc = {};
	_uint iFuncEnd = ENUM_CLASS(CUIButton::BUTTONFUNC::END);
	for (_uint i = 0; i < iFuncEnd; ++i) {
		UIDesc.m_func[i] = {};
	}
	//UIDesc.m_func[ENUM_CLASS(CButton::BUTTONFUNC::HOVERED)] = [this]() { m_bVisible = true; };
	UIDesc.m_func[ENUM_CLASS(CUIButton::BUTTONFUNC::CLICKED)] = [this]() {
		m_bVisible = true;
		static_cast<CCanvas*>(m_pOwner)->ReorderPannel_Back(this);
		};
	UIDesc.m_func[ENUM_CLASS(CUIButton::BUTTONFUNC::DRAGGED)] = [this]() {
		if (m_rcSlotArea.top < m_pGameInstance->Get_MouseViewPortPos().y - m_fViewPortSizeY * 0.5f) {
			return;
		}
		_float3 fMove = m_pGameInstance->Get_MouseMove();
		Add_UIPos(fMove.x, fMove.y);
		m_rcSlotArea.left		+= (LONG)fMove.x;
		m_rcSlotArea.right		+= (LONG)fMove.x;
		m_rcSlotArea.top		+= (LONG)fMove.y;
		m_rcSlotArea.bottom		+= (LONG)fMove.y;
	};
	if (FAILED(Add_Component<CUIButton>(ENUM_CLASS(LEVEL::STATIC), &m_pUIButtonCom, &UIDesc))) {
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

	m_bVisible = true;

	return S_OK;
}
HRESULT			CInventoryPannel::Organize_UI()
{
	m_rcSlotArea = { LONG(-m_vTexSize.x * 0.40f), LONG(-m_vTexSize.y * 0.35f), LONG(m_vTexSize.x * 0.40f) , LONG(m_vTexSize.x * 0.40f) };
	_uint iPadding = 4;
	{
		CInventorySlot::INVENTORYSLOTDESC UIDesc = {};
		UIDesc.fSizeX = 32.f;
		UIDesc.fSizeY = 32.f;
		UIDesc.fX = 0.f;
		UIDesc.fY = 0.f;
		UIDesc.fSpeedPerSec = 5.f;
		UIDesc.fRotationPerSec = XMConvertToRadians(60.f);
		UIDesc.iIndex = 0;
		UIDesc.iRow = 0;
		UIDesc.iCol = 0;
		for (UIDesc.iRow = 0; UIDesc.iRow < 20; ++UIDesc.iRow) {
			for (UIDesc.iCol = 0; UIDesc.iCol < 7; ++UIDesc.iCol, ++UIDesc.iIndex) {
				if (UIDesc.iIndex >= INVEN_SIZE) { // PlayerInfo의 슬롯벡터 갯수만큼
					break;
				}
				UIDesc.fX = (m_rcSlotArea.left + UIDesc.fSizeX * 0.5f) + ((iPadding + UIDesc.fSizeX) * UIDesc.iCol);
				UIDesc.fY = (m_rcSlotArea.top + UIDesc.fSizeY * 0.5f) + ((iPadding + UIDesc.fSizeY) * UIDesc.iRow);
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
	SAFE_RELEASE(m_pUIButtonCom);
}
void CInventoryPannel::Describe_Entity()
{

}