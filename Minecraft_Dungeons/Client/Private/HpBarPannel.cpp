#include "pch.h"
#include "HpBarPannel.h"

#include "Button.h"
#include "Canvas.h"
#include "HPProgressBar.h"

CHpBarPannel::CHpBarPannel(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CPannel(pDevice, pContext)
{
}
CHpBarPannel::CHpBarPannel(const CHpBarPannel& rhs)
	: CPannel(rhs)
{

}

void CHpBarPannel::Priority_Update(_float fTimeDelta)
{

}
void CHpBarPannel::Update(_float fTimeDelta)
{
	Update_Transform(m_pTransformCom);
}
void CHpBarPannel::Late_Update(_float fTimeDelta)
{
	if (m_bVisible) {
		m_pGameInstance->Add_RenderGroup(RENDER::UI, this);
	}
}
HRESULT CHpBarPannel::Render()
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


HRESULT			CHpBarPannel::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_matWorld"))) {
		return E_FAIL;
	}
	if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0))) {
		return E_FAIL;
	}
	return S_OK;
}
HRESULT			CHpBarPannel::Ready_Components(void* pArg)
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
		m_pGameInstance->Find_Textures(TEXT("heart_frame"))))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CShader>(ENUM_CLASS(LEVEL::STATIC),
		&m_pShaderCom,
		m_pGameInstance->Find_Effects(TEXT("FX_POSTEX"))))) {
		return E_FAIL;
	}

	return S_OK;
}
HRESULT	CHpBarPannel::Initialize_Prototype()
{
	return S_OK;
}
HRESULT	CHpBarPannel::Initialize(void* pArg)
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
HRESULT			CHpBarPannel::Organize_UI()
{
	CButton::BUTTONDESC UIDesc = {};
	UIDesc.fSizeX = 100.f;
	UIDesc.fSizeY = 100.f;
	UIDesc.fX = _float(g_iWinSizeX >> 1);
	UIDesc.fY = _float(g_iWinSizeY >> 1);
	UIDesc.fSpeedPerSec = 5.f;
	UIDesc.fRotationPerSec = XMConvertToRadians(60.f);
	_uint iFuncEnd = ENUM_CLASS(CButton::BUTTONFUNC::END);
	for (_uint i = 0; i < iFuncEnd; ++i) {
		UIDesc.m_func[i] = {};
	}
	//UIDesc.m_func[ENUM_CLASS(CButton::BUTTONFUNC::HOVERED)] = [this]() { m_bVisible = true; };
	UIDesc.m_func[ENUM_CLASS(CButton::BUTTONFUNC::CLICKED)] = [this]() {
		m_bVisible = true;
		static_cast<CPannel*>(m_pOwner)->ReorderPannel_Back(this);
		};
	UIDesc.m_func[ENUM_CLASS(CButton::BUTTONFUNC::DRAGGED)] = [this]() {
		_float3 fMove = m_pGameInstance->Get_MouseMove();
		Add_UIPos(fMove.x, fMove.y);
		for (auto& iter : m_UIList) {
			iter->Add_UIPos(fMove.x, fMove.y);
		}
		};
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CButton>(ENUM_CLASS(LEVEL::STATIC), ENUM_CLASS(LEVEL::LOGO), LAYER_UI, &UIDesc, this))) {
		return E_FAIL;
	}

	{
		CUIObject::UIOBJECT_DESC UIDesc = {};
		UIDesc.fSizeX = 155.f;
		UIDesc.fSizeY = 147.f;
		UIDesc.fX = _float(g_iWinSizeX >> 1);
		UIDesc.fY = _float(g_iWinSizeY >> 1);
		UIDesc.fSpeedPerSec = 5.f;
		UIDesc.fRotationPerSec = XMConvertToRadians(60.f);
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CHPProgressBar>(ENUM_CLASS(LEVEL::STATIC), ENUM_CLASS(LEVEL::LOGO), LAYER_UI, &UIDesc, this))) {
			return E_FAIL;
		}
	}
	return S_OK;
}

CHpBarPannel* CHpBarPannel::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CHpBarPannel* pInstance = new CHpBarPannel(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CHpBarPannel");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CGameObject* CHpBarPannel::Clone(void* pArg, class CGameObject* pOwner)
{
	CHpBarPannel* pInstance = new CHpBarPannel(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CHpBarPannel");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
void CHpBarPannel::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pTextureCom);
	SAFE_RELEASE(m_pShaderCom);
	SAFE_RELEASE(m_pVIBufferCom);
}
void CHpBarPannel::Describe_Entity()
{

}