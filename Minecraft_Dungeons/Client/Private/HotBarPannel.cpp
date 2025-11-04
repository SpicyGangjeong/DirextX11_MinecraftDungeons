#include "pch.h"
#include "HotBarPannel.h"
#include "Canvas.h"
#include "PlayerHpBarPannel.h"
#include "IdentityPannel.h"
#include "SteveSkillPannel.h"
#include "SkillPannelCover.h"
#include "ReaperSkillPannel.h"
#include "InfoInstance.h"

CHotBarPannel::CHotBarPannel(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CPannel(pDevice, pContext)
{
}
CHotBarPannel::CHotBarPannel(const CHotBarPannel& rhs)
	: CPannel(rhs)
{

}

void CHotBarPannel::UI_Priority_Update(_float fTimeDelta)
{
	__super::UI_Priority_Update(fTimeDelta);
}

void CHotBarPannel::UI_Update(_float fTimeDelta)
{
	Check_Stance();
	m_pUIButtonCom->Update(fTimeDelta);
	Update_Transform(m_pTransformCom);
	__super::UI_Update(fTimeDelta);
	Apply_RenderTextureScale();
}


void CHotBarPannel::UI_Late_Update(_float fTimeDelta)
{
	if (m_bVisible) {
		_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
		m_pGameInstance->Add_RenderGroup(RENDER::UI, this, *vPos, m_pTransformCom->Get_Radius());
		__super::UI_Late_Update(fTimeDelta);
	}
}

HRESULT CHotBarPannel::Render()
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

void CHotBarPannel::Check_Stance()
{
	const STANCE* eCurrStance = CInfoInstance::GetInstance()->Get_StancePtr();
	if (m_eCurrentStance != *eCurrStance) {
		m_eCurrentStance = *eCurrStance;
		swap(m_PairSkillPannels_fPos.first, m_PairSkillPannels_fPos.second);
		swap(m_PairSkillPannels_fScale.first, m_PairSkillPannels_fScale.second);

		m_PairSkillPannels_PTR.first->Set_UIPos(m_PairSkillPannels_fPos.first.x, m_PairSkillPannels_fPos.first.y);
		m_PairSkillPannels_PTR.first->Set_UIScale(m_PairSkillPannels_fScale.first.x, m_PairSkillPannels_fScale.first.y);

		m_PairSkillPannels_PTR.second->Set_UIPos(m_PairSkillPannels_fPos.second.x, m_PairSkillPannels_fPos.second.y);
		m_PairSkillPannels_PTR.second->Set_UIScale(m_PairSkillPannels_fScale.second.x, m_PairSkillPannels_fScale.second.y);
	}
}

HRESULT			CHotBarPannel::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_matWorld"))) {
		return E_FAIL;
	}
	if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fFar", m_pGameInstance->Get_CurrentCameraFar(), sizeof(_float)))) {
		return E_FAIL;
	}
	return S_OK;
}
HRESULT			CHotBarPannel::Ready_Components(void* pArg)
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
		m_pGameInstance->Find_Textures(TEXT("hotbarBackground"))))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CShader>("Main_CShader", g_iStaticLevel,
		&m_pShaderCom,
		m_pGameInstance->Find_Shader_Effects(FX_POSTEX)))) {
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
		_float3 fMove = m_pGameInstance->Get_MouseMove();
		Add_UIPos(fMove.x, fMove.y);
		};
	if (FAILED(Add_Component<CUIButton>("Main_CUIButton", g_iStaticLevel, &m_pUIButtonCom, &UIDesc))) {
		return E_FAIL;
	}
	return S_OK;
}
HRESULT	CHotBarPannel::Initialize_Prototype()
{
	return S_OK;
}
HRESULT	CHotBarPannel::Initialize(void* pArg)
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
	m_eCurrentStance = STANCE_INITIAL;
	Check_Stance();
	m_eCurrentStance = *CInfoInstance::GetInstance()->Get_StancePtr();
	m_bVisible = true;

	return S_OK;
}
HRESULT			CHotBarPannel::Organize_UI()
{
	{ // CHpBarPannel
		CUIObject::UIOBJECT_DESC UIDesc = {};
		UIDesc.fSizeX = 155.f;
		UIDesc.fSizeY = 147.f;
		UIDesc.fX = 0.f;
		UIDesc.fY = 0.f - (UIDesc.fSizeY * 0.25f);
		UIDesc.fSpeedPerSec = 5.f;
		UIDesc.fRotationPerSec = XMConvertToRadians(60.f);
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CPlayerHpBarPannel>(g_iStaticLevel, NEXT_LEVEL, LAYER_UI, &UIDesc, this))) {
			return E_FAIL;
		}
	}
	{ // CIdentityPannel
		CUIObject::UIOBJECT_DESC UIDesc = {};
		UIDesc.fSizeX = 200.f;
		UIDesc.fSizeY = 200.f;
		UIDesc.fX = 0.f + (m_vTexSize.x * 0.5f) - UIDesc.fSizeX * 0.5f;
		UIDesc.fY = 0.f - (UIDesc.fSizeY * 0.30f);
		UIDesc.fSpeedPerSec = 5.f;
		UIDesc.fRotationPerSec = XMConvertToRadians(60.f);
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CIdentityPannel>(g_iStaticLevel, NEXT_LEVEL, LAYER_UI, &UIDesc, this))) {
			return E_FAIL;
		}
	}
	{ // CSteveSkillPannel
		CUIObject::UIOBJECT_DESC UIDesc = {};
		UIDesc.fSizeX = 300.f;
		UIDesc.fSizeY = 137.f;
		UIDesc.fX = m_PairSkillPannels_fPos.first.x = 0.f - (UIDesc.fSizeX * 0.5f + 90.f);
		UIDesc.fY = m_PairSkillPannels_fPos.first.y = 0.f - (UIDesc.fSizeY * 0.45f);
		UIDesc.fScaleX = m_PairSkillPannels_fScale.first.x = 1.f;
		UIDesc.fScaleY = m_PairSkillPannels_fScale.first.y = 1.f;
		UIDesc.fSpeedPerSec = 5.f;
		UIDesc.fRotationPerSec = XMConvertToRadians(60.f);
		if (FAILED((m_pGameInstance->Add_GameObject_ToLayer<CSteveSkillPannel>(
			g_iStaticLevel, NEXT_LEVEL, LAYER_UI, 
			&UIDesc, this, reinterpret_cast<CGameObject**>(&m_PairSkillPannels_PTR.first))))) 
		{
			return E_FAIL;
		}
	}
	{ // CReaperSkillPannel
		CUIObject::UIOBJECT_DESC UIDesc = {};
		UIDesc.fSizeX = 300.f;
		UIDesc.fSizeY = 137.f;
		UIDesc.fX = m_PairSkillPannels_fPos.second.x = 0.f + (UIDesc.fSizeX * 0.5f + 32.5f);
		UIDesc.fY = m_PairSkillPannels_fPos.second.y = 0.f - (UIDesc.fSizeY * 0.25f);
		UIDesc.fScaleX = m_PairSkillPannels_fScale.second.x = 0.67f;
		UIDesc.fScaleY = m_PairSkillPannels_fScale.second.y = 0.67f;
		UIDesc.fSpeedPerSec = 5.f;
		UIDesc.fRotationPerSec = XMConvertToRadians(60.f);
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CReaperSkillPannel>(
			g_iStaticLevel, NEXT_LEVEL, LAYER_UI, 
			&UIDesc, this, reinterpret_cast<CGameObject**>(&m_PairSkillPannels_PTR.second)))) 
		{
			return E_FAIL;
		}
	}
	{
		CUIObject::UIOBJECT_DESC UIDesc = {};
		UIDesc.fSizeX = 308.f;
		UIDesc.fSizeY = 147.f;
		UIDesc.fX = m_PairSkillPannels_fPos.second.x = 0.f + (UIDesc.fSizeX * 0.5f + 32.5f);
		UIDesc.fY = m_PairSkillPannels_fPos.second.y = 0.f - (UIDesc.fSizeY * 0.25f);
		UIDesc.fScaleX = m_PairSkillPannels_fScale.second.x = 0.67f;
		UIDesc.fScaleY = m_PairSkillPannels_fScale.second.y = 0.67f;
		UIDesc.fSpeedPerSec = 5.f;
		UIDesc.fRotationPerSec = XMConvertToRadians(60.f);
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CSkillPannelCover>(g_iStaticLevel, NEXT_LEVEL, LAYER_UI, &UIDesc, this))) {
			return E_FAIL;
		}
	}
	return S_OK;
}

CHotBarPannel* CHotBarPannel::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CHotBarPannel* pInstance = new CHotBarPannel(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CHotBarPannel");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CGameObject* CHotBarPannel::Clone(void* pArg, class CGameObject* pOwner)
{
	CHotBarPannel* pInstance = new CHotBarPannel(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CHotBarPannel");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
void CHotBarPannel::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pTextureCom);
	SAFE_RELEASE(m_pShaderCom);
	SAFE_RELEASE(m_pVIBufferCom);
	SAFE_RELEASE(m_pUIButtonCom);
}
void CHotBarPannel::Describe_Entity()
{

}