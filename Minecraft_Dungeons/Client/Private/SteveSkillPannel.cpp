#include "pch.h"
#include "SteveSkillPannel.h"
#include "SkillSlot.h"
#include "SkillPannelCover.h"
#include "PlayerInfo.h"

CSteveSkillPannel::CSteveSkillPannel(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CPannel(pDevice, pContext)
{
}
CSteveSkillPannel::CSteveSkillPannel(const CSteveSkillPannel& rhs)
	: CPannel(rhs)
{

}

void CSteveSkillPannel::UI_Priority_Update(_float fTimeDelta)
{
	__super::UI_Priority_Update(fTimeDelta);
}
void CSteveSkillPannel::UI_Update(_float fTimeDelta)
{
	//GUI::DragFloat3("SteveSkillScale", reinterpret_cast<_float*>(&m_vScale.x), 0.05f);
	Update_Transform(m_pTransformCom);
	__super::UI_Update(fTimeDelta);
	Apply_RenderTexture();
}
void CSteveSkillPannel::UI_Late_Update(_float fTimeDelta)
{
	if (m_bVisible) {
		m_pGameInstance->Add_RenderGroup(RENDER::UI, this);
		__super::UI_Late_Update(fTimeDelta);
	}
}
HRESULT CSteveSkillPannel::Render()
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


HRESULT			CSteveSkillPannel::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_matWorld"))) {
		return E_FAIL;
	}
	if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0))) {
		return E_FAIL;
	}
	return S_OK;
}
HRESULT			CSteveSkillPannel::Ready_Components(void* pArg)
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
		m_pGameInstance->Find_Textures(TEXT("SkillSide"))))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CShader>(ENUM_CLASS(LEVEL::STATIC),
		&m_pShaderCom,
		m_pGameInstance->Find_Effects(TEXT("FX_POSTEX"))))) {
		return E_FAIL;
	}

	return S_OK;
}
HRESULT	CSteveSkillPannel::Initialize_Prototype()
{
	return S_OK;
}
HRESULT	CSteveSkillPannel::Initialize(void* pArg)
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
HRESULT			CSteveSkillPannel::Organize_UI()
{
	for (int i = 0; i < 3; ++i)
	{
		CSkillSlot::SKILLDESC UIDesc = {};
		UIDesc.fSizeX = 92.f;
		UIDesc.fSizeY = 92.f;
		UIDesc.fX = -(m_vTexSize.x * 0.5f) + 8.f + (UIDesc.fSizeX * 0.5f) + (UIDesc.fSizeX + 8.f) * i;
		UIDesc.fY = 0.f;
		UIDesc.fSpeedPerSec = 5.f;
		UIDesc.fRotationPerSec = XMConvertToRadians(60.f);
		UIDesc.iInputKey = ENUM_CLASS(CPlayerInfo::SKILLSLOT::STEVE0) + i;
		CSkillSlot** ppResult = { nullptr };
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CSkillSlot>(ENUM_CLASS(LEVEL::STATIC), NEXT_LEVEL, LAYER_UI, &UIDesc, this, reinterpret_cast<CGameObject**>(ppResult)))) {
			return E_FAIL;
		}
		//(*ppResult)
	}
	{
		//CUIObject::UIOBJECT_DESC UIDesc = {};
		//UIDesc.fSizeX = m_vTexSize.x;
		//UIDesc.fSizeY = m_vTexSize.y;
		//UIDesc.fX = 0.f;
		//UIDesc.fY = 0.f;
		//UIDesc.fSpeedPerSec = 5.f;
		//UIDesc.fRotationPerSec = XMConvertToRadians(60.f);
		//if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CSkillPannelCover>(ENUM_CLASS(LEVEL::STATIC), NEXT_LEVEL, LAYER_UI, &UIDesc, this))) {
		//	return E_FAIL;
		//}
	}
	return S_OK;
}

CSteveSkillPannel* CSteveSkillPannel::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CSteveSkillPannel* pInstance = new CSteveSkillPannel(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CSteveSkillPannel");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CGameObject* CSteveSkillPannel::Clone(void* pArg, class CGameObject* pOwner)
{
	CSteveSkillPannel* pInstance = new CSteveSkillPannel(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CSteveSkillPannel");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
void CSteveSkillPannel::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pTextureCom);
	SAFE_RELEASE(m_pShaderCom);
	SAFE_RELEASE(m_pVIBufferCom);
}
void CSteveSkillPannel::Describe_Entity()
{

}