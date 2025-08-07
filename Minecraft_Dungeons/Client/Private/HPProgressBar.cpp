#include "pch.h"
#include "HPProgressBar.h"

#include "Button.h"
#include "Canvas.h"

CHPProgressBar::CHPProgressBar(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CPannel(pDevice, pContext)
{
}
CHPProgressBar::CHPProgressBar(const CHPProgressBar& rhs)
	: CPannel(rhs)
{

}

void CHPProgressBar::Priority_Update(_float fTimeDelta)
{

}
void CHPProgressBar::Update(_float fTimeDelta)
{
	Update_Transform(m_pTransformCom);
}
void CHPProgressBar::Late_Update(_float fTimeDelta)
{
	if (m_bVisible) {
		m_pGameInstance->Add_RenderGroup(RENDER::UI, this);
	}
}
HRESULT CHPProgressBar::Render()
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


HRESULT			CHPProgressBar::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_matWorld"))) {
		return E_FAIL;
	}
	if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0))) {
		return E_FAIL;
	}
	return S_OK;
}
HRESULT			CHPProgressBar::Ready_Components(void* pArg)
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
		m_pGameInstance->Find_Textures(TEXT("filled_heart"))))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CShader>(ENUM_CLASS(LEVEL::STATIC),
		&m_pShaderCom,
		m_pGameInstance->Find_Effects(TEXT("FX_POSTEX"))))) {
		return E_FAIL;
	}

	return S_OK;
}
HRESULT	CHPProgressBar::Initialize_Prototype()
{
	return S_OK;
}
HRESULT	CHPProgressBar::Initialize(void* pArg)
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
HRESULT			CHPProgressBar::Organize_UI()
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
		static_cast<CCanvas*>(m_pOwner)->ReorderPannel_Back(this);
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
	return S_OK;
}

CHPProgressBar* CHPProgressBar::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CHPProgressBar* pInstance = new CHPProgressBar(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CHPProgressBar");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CGameObject* CHPProgressBar::Clone(void* pArg, class CGameObject* pOwner)
{
	CHPProgressBar* pInstance = new CHPProgressBar(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CHPProgressBar");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
void CHPProgressBar::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pTextureCom);
	SAFE_RELEASE(m_pShaderCom);
	SAFE_RELEASE(m_pVIBufferCom);
}
void CHPProgressBar::Describe_Entity()
{

}