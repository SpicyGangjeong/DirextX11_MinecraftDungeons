#include "pch.h"
#include "Skill.h"

CSkill::CSkill(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: m_pDevice{ pDevice }
	, m_pContext{ pContext }
	, m_pGameInstance{ CGameInstance::GetInstance() }
{
	SAFE_ADDREF(m_pGameInstance);
	SAFE_ADDREF(m_pDevice);
	SAFE_ADDREF(m_pContext);
}

void CSkill::Reduce_CoolTime(_float fTimeDelta)
{
	if (m_fRemainingCoolTime > 0) {
		m_fRemainingCoolTime -= fTimeDelta;
	}
	if (m_fRemainingCoolTime < 0) {
		m_fRemainingCoolTime = 0.f;
	}
}

HRESULT CSkill::Bind_ShaderResource(CShader* pShader, const _char* pConstantName)
{
	return m_pTextureCom->Bind_ShaderResource(pShader, pConstantName, m_iSerialCode);
}

HRESULT CSkill::Initialize(void* pArg) 
{
	if (nullptr == pArg) {
		return E_FAIL;
	}
	m_pTextureCom = m_pGameInstance->Clone_Prototype<CTexture>(ENUM_CLASS(LEVEL::STATIC), m_pGameInstance->Find_Textures(TEXT("Skill")));
	if (nullptr == m_pTextureCom) {
		return E_FAIL;
	}
	SAFE_ADDREF(m_pTextureCom); // 이거 해제하려면 맨 아래 텍스쳐 두번 해제해야함

	SKILLDESC* pDesc = static_cast<SKILLDESC*>(pArg);
	m_iSerialCode = pDesc->iSerialCode;

	return S_OK;
}

void CSkill::Free()
{
	SAFE_RELEASE(m_pGameInstance);
	SAFE_RELEASE(m_pDevice);
	SAFE_RELEASE(m_pContext);
	SAFE_RELEASE(m_pTextureCom);
	SAFE_RELEASE(m_pTextureCom);
}
