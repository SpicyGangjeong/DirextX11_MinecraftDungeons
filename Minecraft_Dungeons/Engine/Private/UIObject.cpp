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
	m_vTexSize = { pDesc->fSizeX, pDesc->fSizeY, 1.f };
	m_pContext->RSGetViewports(&iDestViewPort, &vp);
	m_fViewPortSizeX = (FLOAT)vp.Width;
	m_fViewPortSizeY = (FLOAT)vp.Height;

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
	if (nullptr != m_pOwner) { // 캔버스가 아닌 경우
		// 부모매트릭스에는 부모텍스사이즈가 있기 때문에 스케일이랑 포지션만 따로 떼서 곱해주고 더해줌
		CUIObject* pOwner = static_cast<CUIObject*>(m_pOwner);
		_float3 vOwnerScale = pOwner->Get_UIScale();
		vScale *= XMLoadFloat3(&vOwnerScale);
		vPos += pOwner->Get_UIPos();
	}
	
	_float3 vResultSize = {};
	XMStoreFloat3(&vResultSize, (XMVectorSet(m_vTexSize.x, m_vTexSize.y, m_vTexSize.z, 0.f) * vScale));
	pTransform->Set_Scale(vResultSize);

	_float3 vResultPos = {};
	XMStoreFloat3(&vResultPos, vPos);
	pTransform->Set_State(STATE::POSITION, XMVectorSet(
		vResultPos.x - m_fViewPortSizeX * 0.5f, 
		- vResultPos.y + m_fViewPortSizeY * 0.5f, 
		m_fZPos, 1.f));
	// 뷰포트 중심이 가운데인걸로 저장
}

RECT CUIObject::Get_UIRect()
{
	// 뷰포트 중심이 좌상단인 위치의 렉트를 출력
	_float3 vScale = m_pTransformCom->Get_Scale();
	_float3 vPos = {};
	XMStoreFloat3(&vPos, m_pTransformCom->Get_State(STATE::POSITION));
	vPos.x += m_fViewPortSizeX * 0.5f;
	vPos.y = -vPos.y + m_fViewPortSizeY * 0.5f;
	return { LONG(vPos.x - (vScale.x * 0.5f)), LONG(vPos.y - (vScale.y * 0.5f)) , LONG(vPos.x + (vScale.x * 0.5f)) , LONG(vPos.y+ (vScale.y * 0.5f)) };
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