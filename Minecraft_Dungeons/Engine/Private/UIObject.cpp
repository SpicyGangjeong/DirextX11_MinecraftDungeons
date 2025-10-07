#include "pch.h"
#include "UIObject.h"

CUIObject::CUIObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject(pDevice, pContext)
{
}

CUIObject::CUIObject(const CUIObject& rhs)
	: CGameObject(rhs)
{
}

void CUIObject::Priority_Update(_float fTimeDelta)
{
}
void CUIObject::Update(_float fTimeDelta)
{
}
void CUIObject::Late_Update(_float fTimeDelta)
{
}
HRESULT CUIObject::Render()
{
	return S_OK;
}
HRESULT CUIObject::Bind_ShaderResources()
{
	return S_OK;
}
HRESULT CUIObject::Initialize_Prototype()
{
	return S_OK;
}
HRESULT CUIObject::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	UIOBJECT_DESC* pDesc = static_cast<UIOBJECT_DESC*>(pArg);
	D3D11_VIEWPORT vp{};
	_uint iDestViewPort = 1;

	m_fX = pDesc->fX;
	m_fY = pDesc->fY;
	m_vScale = { pDesc->fScaleX , pDesc->fScaleY, 1.f };
	m_vTexSize = { pDesc->fSizeX, pDesc->fSizeY, 1.f };
	m_pContext->RSGetViewports(&iDestViewPort, &vp);
	m_fViewPortSizeX = (FLOAT)vp.Width;
	m_fViewPortSizeY = (FLOAT)vp.Height;
	m_vInitialPos = { m_fX, m_fY };

	if (m_pOwner != nullptr) {
		if (FAILED(static_cast<CUIObject*>(m_pOwner)->Register_List(this))) {
			return E_FAIL;
		}
	}
	return S_OK;
}


void CUIObject::Update_Transform(class CTransform* pTransform) 
{
	_vector vScale = XMLoadFloat3(&m_vScale);
	_vector vPos = Get_UIPos();
	_matrix matInheritted = XMMatrixIdentity();
	if (nullptr != m_pOwner) {
		matInheritted = XMMatrixMultiply(matInheritted, XMLoadFloat4x4(m_pOwner->Find_Component<CTransform>("Main_CTransform")->Get_WorldMatrixPtr()));
	}
	_matrix matScale = XMMatrixScalingFromVector(vScale);
	_matrix matPos = XMMatrixTranslationFromVector(vPos);

	matInheritted = (matScale * matPos) * matInheritted;
	_float4x4 matResult = {};
	XMStoreFloat4x4(&matResult, matInheritted);
	m_pTransformCom->Set_WorldMatrix(matResult);
}

void CUIObject::Apply_RenderTextureScale()
{
	_float3 vNewPos = {};
	XMStoreFloat3(&vNewPos, m_pTransformCom->Get_State(STATE::POSITION));
	vNewPos.x = vNewPos.x - m_fViewPortSizeX * 0.5f;
	vNewPos.y = -vNewPos.y + m_fViewPortSizeY * 0.5f;
	m_pTransformCom->Set_State(STATE::POSITION, XMVectorSet(vNewPos.x, vNewPos.y, m_fZPos, 1.f));
	m_pTransformCom->Mult_Scale(m_vTexSize);
}

RECT CUIObject::Get_UIRect()
{
	// 뷰포트 중심이 좌상단인 위치의 렉트를 출력 (이유 : 시저렉트는 좌상단이 0, 0인걸로 자르고, 마우스피킹도 좌상단이 0,0인걸로 침)
	_float3 vPos = {};
	XMStoreFloat3(&vPos, m_pTransformCom->Get_State(STATE::POSITION));
	vPos.x += m_fViewPortSizeX * 0.5f;
	vPos.y = -vPos.y + m_fViewPortSizeY * 0.5f;
	return { LONG(vPos.x - (m_vTexSize.x * 0.5f)), LONG(vPos.y - (m_vTexSize.y * 0.5f)) , LONG(vPos.x + (m_vTexSize.x * 0.5f)) , LONG(vPos.y+ (m_vTexSize.y * 0.5f)) };
}


HRESULT CUIObject::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}
	return S_OK;
}
void CUIObject::Free()
{
	__super::Free();
}