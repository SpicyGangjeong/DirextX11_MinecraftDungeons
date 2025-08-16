#include "pch.h"
#include "Item.h"

CItem::CItem(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: m_pDevice{ pDevice }
	, m_pContext{ pContext }
	, m_pGameInstance{ CGameInstance::GetInstance() }
{
	SAFE_ADDREF(m_pDevice);
	SAFE_ADDREF(m_pContext);
	SAFE_ADDREF(m_pGameInstance);
}

void CItem::Update(_float fTimeDelta)
{
}

HRESULT CItem::Bind_ShaderResource(CShader* pShader, const _char* pConstantName)
{
	return m_pTextureCom->Bind_ShaderResource(pShader, pConstantName, m_iSerialCode);
}

HRESULT CItem::Initialize(void* pArg) 
{
	if (nullptr == pArg) {
		return E_FAIL;
	}
	m_pTextureCom = m_pGameInstance->Clone_Prototype<CTexture>(ENUM_CLASS(LEVEL::STATIC), m_pGameInstance->Find_Textures(TEXT("Item")));
	if (nullptr == m_pTextureCom) {
		return E_FAIL;
	}
	SAFE_ADDREF(m_pTextureCom); // 이거 해제하려면 맨 아래 텍스쳐 두번 해제해야함

	ITEMDESC* pDesc = static_cast<ITEMDESC*>(pArg);
	m_iSerialCode = pDesc->iSerialCode;

	return S_OK;
}


CItem* CItem::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CItem* pInstance = new CItem(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CItem");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}


void CItem::Free()
{
	SAFE_RELEASE(m_pDevice);
	SAFE_RELEASE(m_pContext);
	SAFE_RELEASE(m_pGameInstance);
	SAFE_RELEASE(m_pTextureCom);
	SAFE_RELEASE(m_pTextureCom);
}

void CItem::Describe_Entity()
{

}