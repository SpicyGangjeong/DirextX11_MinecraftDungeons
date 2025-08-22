#include "pch.h"
#include "DummyPlayer.h"

CDummyPlayer::CDummyPlayer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CDummyPlayer::CDummyPlayer(const CDummyPlayer& rhs)
	: CGameObject(rhs)
{
}

HRESULT CDummyPlayer::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CDummyPlayer::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}

	return S_OK;
}

void CDummyPlayer::Priority_Update(_float fTimeDelta)
{

}

void CDummyPlayer::Update(_float fTimeDelta)
{
}

void CDummyPlayer::Late_Update(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this);
}

HRESULT CDummyPlayer::Render()
{
	if (FAILED(Bind_ShaderResources())) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CDummyPlayer::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CDummyPlayer::Bind_ShaderResources()
{
	return S_OK;
}

CDummyPlayer* CDummyPlayer::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CDummyPlayer* pInstance = new CDummyPlayer(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : pGraphic_Device");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CDummyPlayer::Clone(void* pArg, CGameObject* pOwner)
{
	CDummyPlayer* pInstance = new CDummyPlayer(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CDummyPlayer");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CDummyPlayer::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pModelCom);
	SAFE_RELEASE(m_pShaderCom);
}

void CDummyPlayer::Describe_Entity()
{
}
