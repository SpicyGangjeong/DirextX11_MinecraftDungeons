#include "pch.h"
#include "NaviDot.h"

#include "GameInstance.h"


CNaviDot::CNaviDot(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CNaviDot::CNaviDot(const CNaviDot& rhs)
	: CGameObject(rhs)
{
}

HRESULT CNaviDot::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CNaviDot::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))){
		return E_FAIL;
	}

	if (FAILED(Ready_Components(pArg))){
		return E_FAIL;
	}
	NAVIDOT_DESC* pDesc = static_cast<NAVIDOT_DESC*>(pArg);
	pDesc->vNewPos.x = (floorf(pDesc->vNewPos.x * 2.f) * 0.5f);
	pDesc->vNewPos.y = (floorf(pDesc->vNewPos.y * 2.f) * 0.5f);
	pDesc->vNewPos.z = (floorf(pDesc->vNewPos.z * 2.f) * 0.5f);

	m_vNewPos[0] = pDesc->vNewPos.x;
	m_vNewPos[1] = pDesc->vNewPos.y;
	m_vNewPos[2] = pDesc->vNewPos.z;

	m_pTransformCom->Set_State(STATE::POSITION, XMVectorSet(m_vNewPos[0], m_vNewPos[1], m_vNewPos[2], 1.f));
	m_pTransformCom->Rotation(XMConvertToRadians(90.f), 0.f, 0.f);

	return S_OK;
}

_bool CNaviDot::Compare_Coord(const _float3& pOther) const
{
	return 1.f > XMVectorGetX(XMVector3Length(XMLoadFloat3(&pOther) - m_pTransformCom->Get_State(STATE::POSITION)));
}

void CNaviDot::Priority_Update(_float fTimeDelta)
{
	m_iTexIndex = 0;
}

void CNaviDot::Update(_float fTimeDelta)
{
}

void CNaviDot::Late_Update(_float fTimeDelta)
{
	if (m_bVisible) {
		_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
		m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this, *vPos, m_pTransformCom->Get_Radius());
	}
}

HRESULT CNaviDot::Render()
{
	if (FAILED(Bind_ShaderResources())) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Begin(ENUM_CLASS(SHADER_PASS_POSTEX::DEFAULT)))) {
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

HRESULT CNaviDot::SaveAsBinary(HANDLE hFile, DWORD& dwByte)
{
	_vector vPos = m_pTransformCom->Get_State(STATE::POSITION);
	WriteFile(hFile, &vPos, sizeof(_vector), &dwByte, nullptr);
	return S_OK;
}

void CNaviDot::ExternKeyInput()
{
	if (m_pGameInstance->Key_Up(DIK_LEFTARROW)) {
		m_vNewPos[0] += -0.5f;
		m_pTransformCom->Set_State(STATE::POSITION, XMVectorSet(m_vNewPos[0], m_vNewPos[1], m_vNewPos[2], 1.f));
	}
	else if (m_pGameInstance->Key_Up(DIK_RIGHTARROW)) {
		m_vNewPos[0] += 0.5f;
		m_pTransformCom->Set_State(STATE::POSITION, XMVectorSet(m_vNewPos[0], m_vNewPos[1], m_vNewPos[2], 1.f));
	}
	else if (m_pGameInstance->Key_Up(DIK_UPARROW)) {
		m_vNewPos[2] += 0.5f;
		m_pTransformCom->Set_State(STATE::POSITION, XMVectorSet(m_vNewPos[0], m_vNewPos[1], m_vNewPos[2], 1.f));
	}
	else if (m_pGameInstance->Key_Up(DIK_DOWNARROW)) {
		m_vNewPos[2] += -0.5f;
		m_pTransformCom->Set_State(STATE::POSITION, XMVectorSet(m_vNewPos[0], m_vNewPos[1], m_vNewPos[2], 1.f));
	}
	else if (m_pGameInstance->Key_Up(DIK_T)) {
		m_vNewPos[1] += +0.5f;
		m_pTransformCom->Set_State(STATE::POSITION, XMVectorSet(m_vNewPos[0], m_vNewPos[1], m_vNewPos[2], 1.f));
	}
	else if (m_pGameInstance->Key_Up(DIK_G)) {
		m_vNewPos[1] += -0.5f;
		m_pTransformCom->Set_State(STATE::POSITION, XMVectorSet(m_vNewPos[0], m_vNewPos[1], m_vNewPos[2], 1.f));
	}

}

void CNaviDot::Toggle_VisibleDot()
{
	m_bVisible = !m_bVisible;
}

HRESULT CNaviDot::Set_Dead()
{
	m_bDead = true;
	return S_OK;
}

void CNaviDot::Highlight(_uint i)
{
	m_iTexIndex = i;
}

HRESULT CNaviDot::Ready_Components(void* pArg)
{
	CTransform::TRANSFORM_DESC DescTransfrom = {};
	DescTransfrom.fRadius = -30.f;
	DescTransfrom.fRotationPerSec = 0.f;
	DescTransfrom.fSpeedPerSec = 0.f;

	if (FAILED(__super::Ready_Components(&DescTransfrom))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CVIBuffer_CellDot>("Main_CVIBuffer_CellDot", g_iStaticLevel,
		&m_pVIBufferCom))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CTexture>("Main_CTexture",g_iStaticLevel,
		&m_pTextureCom,
		m_pGameInstance->Find_Textures(TEXT("Dot"))))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CShader>("Main_CShader", g_iStaticLevel,
		&m_pShaderCom,
		m_pGameInstance->Find_Shader_Effects(FX_POSTEX)))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CNaviDot::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_matWorld"))) {
		return E_FAIL;
	}
	if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", m_iTexIndex))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_Matrix("g_matView", m_pGameInstance->Get_Transform_Float4x4(D3DTS::VIEW)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_Matrix("g_matProj", m_pGameInstance->Get_Transform_Float4x4(D3DTS::PROJ)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fFar", m_pGameInstance->Get_CurrentCameraFar(), sizeof(_float)))) {
		return E_FAIL;
	}
	return S_OK;
}

CNaviDot* CNaviDot::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CNaviDot* pInstance = new CNaviDot(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CNaviDot");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CNaviDot::Clone(void* pArg, CGameObject* pOwner)
{
	CNaviDot* pInstance = new CNaviDot(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CNaviDot");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CNaviDot::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pTextureCom);
	SAFE_RELEASE(m_pVIBufferCom);
	SAFE_RELEASE(m_pShaderCom);
}

void CNaviDot::Describe_Entity()
{
	_vector vCurrentPos = m_pTransformCom->Get_State(STATE::POSITION);
	_float3 vPos = {}; XMStoreFloat3(&vPos, vCurrentPos);
	char buffer[128];
	snprintf(buffer, sizeof(buffer), "%.2f  %.2f  %.2f", vPos.x, vPos.y, vPos.z);

	if (ImGui::TreeNode(buffer))
	{
		if (GUI::Button("Apply_Changes")) {
			m_pTransformCom->Set_State(STATE::POSITION, XMVectorSet(m_vNewPos[0], m_vNewPos[1], m_vNewPos[2], 1.f));
		}
		GUI::DragFloat3("To", m_vNewPos, 0.25f);
		if (GUI::ArrowButton("Lb_X", ImGuiDir_Left)) { m_vNewPos[0] += -0.5f; } GUI::SameLine();
		if (GUI::ArrowButton("Rb_X", ImGuiDir_Right)) { m_vNewPos[0] += 0.5f; } GUI::SameLine(0.f, 15.f);
		if (GUI::ArrowButton("Lb_Y", ImGuiDir_Left)) { m_vNewPos[1] += -0.5f; } GUI::SameLine();
		if (GUI::ArrowButton("Rb_Y", ImGuiDir_Right)) { m_vNewPos[1] += 0.5f; } GUI::SameLine(0.f, 15.f);
		if (GUI::ArrowButton("Lb_Z", ImGuiDir_Left)) { m_vNewPos[2] += -0.5f; } GUI::SameLine();
		if (GUI::ArrowButton("Rb_Z", ImGuiDir_Right)) { m_vNewPos[2] += 0.5f; }
		ImGui::TreePop();
	}
}
