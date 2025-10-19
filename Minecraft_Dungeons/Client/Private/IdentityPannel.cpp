#include "pch.h"
#include "IdentityPannel.h"
#include "InfoInstance.h"
#include "IdentityProgressBar.h"

CIdentityPannel::CIdentityPannel(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CPannel(pDevice, pContext)
{
}
CIdentityPannel::CIdentityPannel(const CIdentityPannel& rhs)
	: CPannel(rhs)
{

}

void CIdentityPannel::UI_Priority_Update(_float fTimeDelta)
{
	__super::UI_Priority_Update(fTimeDelta);
}
void CIdentityPannel::UI_Update(_float fTimeDelta)
{
	Update_Transform(m_pTransformCom);
	__super::UI_Update(fTimeDelta);
	Apply_RenderTextureScale();
}
void CIdentityPannel::UI_Late_Update(_float fTimeDelta)
{
	if (m_bVisible) {
		_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
		m_pGameInstance->Add_RenderGroup(RENDER::UI, this, *vPos, m_pTransformCom->Get_Radius());
		__super::UI_Late_Update(fTimeDelta);
	}
}
HRESULT CIdentityPannel::Render()
{
	_uint iRageLevel = CInfoInstance::GetInstance()->Get_RageInfo().second;

	{ // BackgroundFog
		if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_matWorld"))) {
			return E_FAIL;
		}
		if (FAILED(m_pTextureCom_Extra->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0))) {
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
	}
	{ // AnimationFog
		_uint iFogTextureIndex = 0;
		if (2 == iRageLevel) {
			iFogTextureIndex = 1;
		}
		if (FAILED(Bind_ShaderResources())) {
			return E_FAIL;
		}
		if (FAILED(m_pTextureCom_Fog->Bind_ShaderResource(m_pShaderCom, "g_Texture", iFogTextureIndex))) {
			return E_FAIL;
		}
		if (FAILED(m_pShaderCom->Begin(ENUM_CLASS(SHADER_PASS_POSTEX::UVMOVE)))) {
			return E_FAIL;
		}
		if (FAILED(m_pVIBufferCom->Bind_Resources())) {
			return E_FAIL;
		}
		if (FAILED(m_pVIBufferCom->Render())) {
			return E_FAIL;
		}
	}
	{ // Animation_Head
		XMStoreFloat4((_float4*)&m_matHead.m[3], m_pTransformCom->Get_State(STATE::POSITION));
		if (FAILED(Bind_ShaderResources_Head())) {
			return E_FAIL;
		}
		if (FAILED(m_pTextureCom_Head->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0))) {
			return E_FAIL;
		}
		if (FAILED(m_pShaderCom->Begin(ENUM_CLASS(SHADER_PASS_POSTEX::UVMOVE)))) {
			return E_FAIL;
		}
		if (FAILED(m_pVIBufferCom->Bind_Resources())) {
			return E_FAIL;
		}
		if (FAILED(m_pVIBufferCom->Render())) {
			return E_FAIL;
		}
	}
	{ // BarBackground
		XMStoreFloat4((_float4*)&m_matBarBackground.m[3], m_pTransformCom->Get_State(STATE::POSITION));
		if (FAILED(m_pShaderCom->Bind_Matrix("g_matWorld", &m_matBarBackground))) {
			return E_FAIL;
		}
		if (FAILED(m_pTextureCom_Extra->Bind_ShaderResource(m_pShaderCom, "g_Texture", 1))) {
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
	}
	{ // HeadMask
		_uint iMaskIndex = 2 + iRageLevel;
		m_matMask = m_matHead;
		switch (iRageLevel)
		{
		case 0:
			m_matMask._11 = 208.f * 0.75f;
			m_matMask._22 = 144.f * 0.75f;
			break;
		case 1:
			m_matMask._11 = 224.f * 0.75f;
			m_matMask._22 = 160.f * 0.75f;
			break;
		case 2:
			m_matMask._11 = 224.f * 0.75f;
			m_matMask._22 = 128.f * 0.75f;
			break;
		default:
			break;
		}
		if (FAILED(m_pShaderCom->Bind_Matrix("g_matWorld", &m_matHead))) {
			return E_FAIL;
		}
		if (FAILED(m_pTextureCom_Extra->Bind_ShaderResource(m_pShaderCom, "g_Texture", iMaskIndex))) {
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
	}
	return S_OK;
}


HRESULT	CIdentityPannel::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_matWorld"))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fFar", m_pGameInstance->Get_CurrentCameraFar(), sizeof(_float)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fDeltaU", &m_fDeltaU_Fog, sizeof(_float)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fDeltaV", &m_fDeltaV_Fog, sizeof(_float)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fAspect", &m_fAspect_Fog, sizeof(_float)))) {
		return E_FAIL;
	}
	m_iIndexU_Fog++;
	if (FAILED(m_pShaderCom->Bind_RawValue("g_iIndexU", &m_iIndexU_Fog, sizeof(_float)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_iIndexV", &m_iIndexV_Fog, sizeof(_float)))) {
		return E_FAIL;
	}
	if (m_iIndexU_Fog >= m_iLoadingMax_Fog) {
		m_iIndexU_Fog = 0;
	}
	return S_OK;
}
HRESULT CIdentityPannel::Bind_ShaderResources_Head()
{
	if (FAILED(m_pShaderCom->Bind_Matrix("g_matWorld", &m_matHead))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fFar", m_pGameInstance->Get_CurrentCameraFar(), sizeof(_float)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fDeltaU", &m_fDeltaU_Head, sizeof(_float)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fDeltaV", &m_fDeltaV_Head, sizeof(_float)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fAspect", &m_fAspect_Head, sizeof(_float)))) {
		return E_FAIL;
	}
	m_iIndexU_Head++;
	//GUI::DragInt("Head", &m_iIndexU_Head);
	if (FAILED(m_pShaderCom->Bind_RawValue("g_iIndexU", &m_iIndexU_Head, sizeof(_float)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_iIndexV", &m_iIndexV_Head, sizeof(_float)))) {
		return E_FAIL;
	}
	if (m_iIndexU_Head >= m_iLoadingMax_Head) {
		m_iIndexU_Head = 0;
	}
	return S_OK;
}
HRESULT			CIdentityPannel::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(&pArg))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CVIBuffer_Rect>("Main_CVIBuffer_Rect", g_iStaticLevel,
		&m_pVIBufferCom))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CTexture>("Main_CTexture", g_iStaticLevel,
		&m_pTextureCom_Fog,
		m_pGameInstance->Find_Textures(TEXT("IdentityReaperFog"))))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CTexture>("Sub_CTexture_Head", g_iStaticLevel,
		&m_pTextureCom_Head,
		m_pGameInstance->Find_Textures(TEXT("IdentityReaperHead"))))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CTexture>("Sub_CTexture_Extra", g_iStaticLevel,
		&m_pTextureCom_Extra,
		m_pGameInstance->Find_Textures(TEXT("IdentityReaperExtra"))))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CShader>("Main_CShader", g_iStaticLevel,
		&m_pShaderCom,
		m_pGameInstance->Find_Shader_Effects(FX_POSTEX)))) {
		return E_FAIL;
	}

	return S_OK;
}
HRESULT	CIdentityPannel::Initialize_Prototype()
{
	return S_OK;
}
HRESULT	CIdentityPannel::Initialize(void* pArg)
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

	m_fDeltaU_Fog = 1.f / 40.f;
	m_fDeltaV_Fog = 1.f / 1.f;
	m_fAspect_Fog = 12000.f / 300.f;
	m_iIndexU_Fog = 0;
	m_iIndexV_Fog = 0;

	m_fDeltaU_Head = 1.f / 23.f;
	m_fDeltaV_Head = 1.f / 1.f;
	m_fAspect_Head = 2300.f / 100.f;
	m_iIndexU_Head = 0;
	m_iIndexV_Head = 0;
	XMStoreFloat4x4(&m_matHead, XMMatrixIdentity());
	XMStoreFloat4x4(&m_matBarBackground, XMMatrixIdentity());
	m_matHead._11 = 100.f * 0.75f;
	m_matHead._22 = 152.f * 0.75f;
	m_matBarBackground._11 = 192.f * 0.75f;
	m_matBarBackground._22 = 176.f * 0.75f;
	return S_OK;
}
HRESULT			CIdentityPannel::Organize_UI()
{
	{
		CUIObject::UIOBJECT_DESC UIDesc = {};
		UIDesc.fSizeX = 113.f;
		UIDesc.fSizeY = 52.f;
		UIDesc.fX = 0.f;
		UIDesc.fY = -m_fY;
		UIDesc.fSpeedPerSec = 5.f;
		UIDesc.fRotationPerSec = XMConvertToRadians(60.f);
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CIdentityProgressBar>(g_iStaticLevel, NEXT_LEVEL, LAYER_UI, &UIDesc, this))) {
			return E_FAIL;
		}
	}
	return S_OK; 
}

CIdentityPannel* CIdentityPannel::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CIdentityPannel* pInstance = new CIdentityPannel(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CIdentityPannel");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CGameObject* CIdentityPannel::Clone(void* pArg, class CGameObject* pOwner)
{
	CIdentityPannel* pInstance = new CIdentityPannel(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CIdentityPannel");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
void CIdentityPannel::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pTextureCom_Head);
	SAFE_RELEASE(m_pTextureCom_Extra);
	SAFE_RELEASE(m_pTextureCom_Fog);
	SAFE_RELEASE(m_pShaderCom);
	SAFE_RELEASE(m_pVIBufferCom);
}
void CIdentityPannel::Describe_Entity()
{

}