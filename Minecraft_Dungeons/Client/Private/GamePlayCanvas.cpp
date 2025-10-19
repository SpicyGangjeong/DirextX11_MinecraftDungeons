#include "pch.h"
#include "GamePlayCanvas.h"
#include "GameInstance.h"
#include "HotBarPannel.h"
#include "InfoInstance.h"
#include "PlayerInfo.h"
#include "InventoryPannel.h"

CGamePlayCanvas::CGamePlayCanvas(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CCanvas{ pDevice, pContext }
{
}

CGamePlayCanvas::CGamePlayCanvas(const CGamePlayCanvas& rhs)
	: CCanvas(rhs)
{
}

void CGamePlayCanvas::UI_Priority_Update(_float fTimeDelta)
{
	list<CPannel*> TempPannelList = m_PannelList;
	for (auto& iter : TempPannelList) {
		iter->UI_Priority_Update(fTimeDelta);
	}
}

void CGamePlayCanvas::UI_Update(_float fTimeDelta)
{
	Update_Transform(m_pTransformCom);
	list<CPannel*> TempPannelList = m_PannelList;
	for (auto& iter : TempPannelList) {
		iter->UI_Update(fTimeDelta);
	}
	Apply_RenderTextureScale();
}

void CGamePlayCanvas::UI_Late_Update(_float fTimeDelta)
{
	if (m_bVisible) {
		SortUI();
		_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
		m_pGameInstance->Add_RenderGroup(RENDER::UI, this, *vPos, m_pTransformCom->Get_Radius());
	}
	list<CPannel*> TempPannelList = m_PannelList;
	for (auto& iter : TempPannelList) {
		iter->UI_Late_Update(fTimeDelta);
	}
}

HRESULT CGamePlayCanvas::Render()
{
	if (FAILED(Bind_ShaderResources())) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Begin(ENUM_CLASS(SHADER_PASS_POSTEX::UI)))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CGamePlayCanvas::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(&pArg))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CShader>("Main_CShader", g_iStaticLevel,
		&m_pShaderCom,
		m_pGameInstance->Find_Shader_Effects(FX_POSTEX)))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CGamePlayCanvas::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_matWorld"))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_Matrix("g_matView", &m_ViewMatrix))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_Matrix("g_matProj", &m_ProjMatrix))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fFar", m_pGameInstance->Get_CurrentCameraFar(), sizeof(_float)))) {
		return E_FAIL;
	}
	return S_OK;
}


HRESULT CGamePlayCanvas::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CGamePlayCanvas::Initialize(void* pArg)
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

HRESULT CGamePlayCanvas::Organize_UI()
{
	{
		CUIObject::UIOBJECT_DESC UIDesc = {};
		UIDesc.fSizeX = 960.f;
		UIDesc.fSizeY = 80.f;
		UIDesc.fX = 0.f;
		UIDesc.fY = m_fY - (UIDesc.fSizeY * 0.5f);
		UIDesc.fSpeedPerSec = 5.f;
		UIDesc.fRotationPerSec = XMConvertToRadians(60.f);
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CHotBarPannel>(g_iStaticLevel, NEXT_LEVEL, LAYER_UI, &UIDesc, this))) {
			return E_FAIL;
		}
	}
	{
		CUIObject::UIOBJECT_DESC UIDesc = {};
		UIDesc.fSizeX = 300.f;
		UIDesc.fSizeY = 450.f;
		UIDesc.fX = 0.f;
		UIDesc.fY = 0.f;
		UIDesc.fSpeedPerSec = 5.f;
		UIDesc.fRotationPerSec = XMConvertToRadians(60.f);
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CInventoryPannel>(g_iStaticLevel, NEXT_LEVEL, LAYER_UI, &UIDesc, this))) {
			return E_FAIL;
		}
	}
	{

		CInfoInstance::GetInstance()->Skill_Equip(8, ENUM_CLASS(CPlayerInfo::SKILLSLOT::REAPER0));
		CInfoInstance::GetInstance()->Skill_Equip(4, ENUM_CLASS(CPlayerInfo::SKILLSLOT::REAPER1));
		CInfoInstance::GetInstance()->Skill_Equip(12, ENUM_CLASS(CPlayerInfo::SKILLSLOT::REAPER2));
		CInfoInstance::GetInstance()->Skill_Equip(21, ENUM_CLASS(CPlayerInfo::SKILLSLOT::REAPER3));

		CInfoInstance::GetInstance()->Skill_Equip(14, ENUM_CLASS(CPlayerInfo::SKILLSLOT::REAPER4));
		CInfoInstance::GetInstance()->Skill_Equip(15, ENUM_CLASS(CPlayerInfo::SKILLSLOT::REAPER5));
		CInfoInstance::GetInstance()->Skill_Equip(16, ENUM_CLASS(CPlayerInfo::SKILLSLOT::REAPER6));
		CInfoInstance::GetInstance()->Skill_Equip(13, ENUM_CLASS(CPlayerInfo::SKILLSLOT::REAPER7));

		CInfoInstance::GetInstance()->Skill_Equip(26, ENUM_CLASS(CPlayerInfo::SKILLSLOT::STEVE0));
		CInfoInstance::GetInstance()->Skill_Equip(27, ENUM_CLASS(CPlayerInfo::SKILLSLOT::STEVE1));
		CInfoInstance::GetInstance()->Skill_Equip(28, ENUM_CLASS(CPlayerInfo::SKILLSLOT::STEVE2));
	}
	return S_OK;
}


CGamePlayCanvas* CGamePlayCanvas::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CGamePlayCanvas* pInstance = new CGamePlayCanvas(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CGamePlayCanvas");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}


CGameObject* CGamePlayCanvas::Clone(void* pArg, class CGameObject* pOwner)
{
	CGamePlayCanvas* pInstance = new CGamePlayCanvas(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CGamePlayCanvas");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CGamePlayCanvas::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pShaderCom);
}

void CGamePlayCanvas::Describe_Entity()
{
}
