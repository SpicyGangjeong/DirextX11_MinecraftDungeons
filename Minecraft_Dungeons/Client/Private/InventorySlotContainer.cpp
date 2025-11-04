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
	//GUI::Text("%f, %f, %f", m_fMinPosY, m_fRenderStartPosY, m_fMaxPosY);
	Update_Transform(m_pTransformCom);
	__super::UI_Update(fTimeDelta);
	Apply_RenderTextureScale();
}
void CInventorySlotContainer::UI_Late_Update(_float fTimeDelta)
{
	if (m_bVisible) {
		_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
		m_pGameInstance->Add_RenderGroup(RENDER::UI, this, *vPos, m_pTransformCom->Get_Radius());
		Calc_ScissoringRect();
		RECT rcCollision = { };
		/* __super::UI_Late_Update(fTimeDelta) */
		list<CPannel*> TempPannelList = m_SubUIList;
		for (auto& iter : TempPannelList) {
			RECT rcIter = iter->Get_UIRect();
			if (IntersectRect(&rcCollision, &m_rcScissor, &rcIter)) { // 사각충돌로 스크롤 구현
				iter->UI_Late_Update(fTimeDelta);
			}
		}
	}
}
HRESULT CInventorySlotContainer::Render()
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

void CInventorySlotContainer::Calc_RenderStartingPos(_float fRatio)
{
	m_fRenderStartPosY = CMyTools::Lerp_f1D(m_fMinPosY, m_fMaxPosY, fRatio);
	m_fY = -m_fRenderStartPosY;
}

HRESULT			CInventorySlotContainer::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_matWorld"))) {
		return E_FAIL;
	}
	if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 1))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fFar", m_pGameInstance->Get_CurrentCameraFar(), sizeof(_float)))) {
		return E_FAIL;
	}
	return S_OK;
}
HRESULT			CInventorySlotContainer::Ready_Components(void* pArg)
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

	m_rcScissor = Get_UIRect();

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
				if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CInventorySlot>(g_iStaticLevel, NEXT_LEVEL, LAYER_UI, &UIDesc, this
					, reinterpret_cast<CGameObject**>(&m_pSlots[UIDesc.iIndex])
				))) {
					return E_FAIL;
				}
			}
			if (UIDesc.iIndex >= INVEN_SIZE) { // PlayerInfo의 슬롯벡터 갯수만큼
				break;
			}
		}
		// 마지막 슬롯의 Y값 + 슬롯의 y크기 절반 -> 마지막 슬롯의 RECT_BOTTOM 값
		// 마지막슬롯의 RECT_BOTTOM값 - 내 텍스쳐사이즈의 절반 = 마지막슬롯이 보이는 값?
		m_fMaxPosY = UIDesc.fY + (UIDesc.fSizeY * 0.5f) - (m_vTexSize.y * 0.5f); 
		m_fMinPosY = -m_fY;
	}
	return S_OK;
}
void CInventorySlotContainer::Calc_ScissoringRect()
{
	// UI_RECT에서 조금 바꾼 것
	_float3 vPos = {};
	XMStoreFloat3(&vPos, m_pTransformCom->Get_State(STATE::POSITION));
	vPos.x += m_fViewPortSizeX * 0.5f;
	vPos.y = -vPos.y + m_fViewPortSizeY * 0.5f + m_fRenderStartPosY;
	m_rcScissor ={ LONG(vPos.x - (m_vTexSize.x * 0.5f)), 
		LONG(vPos.y - (m_vTexSize.y * 0.6f)), 
		LONG(vPos.x + (m_vTexSize.x * 0.5f)), 
		LONG(vPos.y + (m_vTexSize.y * 0.6f))
	};
}

CInventorySlot* CInventorySlotContainer::CheckMouseInSlot(CInventorySlot* pExceptSlot)
{
	RECT rc = {};
	POINT pt = m_pGameInstance->Get_MouseViewPortPos();
	CInventorySlot* pFinalSlot = { nullptr };
	for (int i = 0; i < INVEN_SIZE; ++i) {
		rc = m_pSlots[i]->Get_UIRect();
		if (PtInRect(&rc, pt)) {
			if (true == pExceptSlot->Compare((*m_pSlots[i]))) {
				continue;
			}
			pFinalSlot = m_pSlots[i];
		}
	}
	return pFinalSlot;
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