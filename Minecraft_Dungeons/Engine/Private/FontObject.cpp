#include "pch.h"
#include "FontObject.h"

CFontObject::CFontObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CGameObject(pDevice, pContext)
{
}

CFontObject::CFontObject(const CFontObject& rhs)
	:CGameObject(rhs)
{
}

void CFontObject::Priority_Update(_float fTimeDelta)
{
}

void CFontObject::Update(_float fTimeDelta)
{
}

void CFontObject::Late_Update(_float fTimeDelta)
{
}

HRESULT CFontObject::Render()
{
	m_pGameInstance->Render_Font(TEXT("HYHL"), m_wstrContents.c_str(), m_vViewPortPos, XMLoadFloat4(&m_vColor));
	return S_OK;
}

void CFontObject::RewriteContents(const _wstring& wstrContents)
{
	m_wstrContents = wstrContents;
}

void CFontObject::Set_ViewPortPos(_float2 vViewPortPos)
{
	m_vViewPortPos = vViewPortPos;
}

HRESULT CFontObject::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CFontObject::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CFontObject::Bind_ShaderResources()
{
	return S_OK;
}

HRESULT CFontObject::Ready_Components(void* pArg) {
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}
	return S_OK;
}
void CFontObject::Free() {
	__super::Free();
}