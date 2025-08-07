#include "pch.h"
#include "Button.h"

#include "GameInstance.h"

CButton::CButton(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CUIObject(pDevice, pContext)
{
}

CButton::CButton(const CButton& rhs)
	:CUIObject(rhs)
{
}

void CButton::Priority_Update(_float fTimeDelta)
{
	m_bCurrentPressed = false;
	m_bCurrentClicked = false;
	m_bCondition[ENUM_CLASS(BUTTONFUNC::HOVERED)] = Hovered();
	m_bCondition[ENUM_CLASS(BUTTONFUNC::CLICKED)] = Clicked();
	m_bCondition[ENUM_CLASS(BUTTONFUNC::DRAGGED)] = Dragged();
	_uint iFuncEnd = ENUM_CLASS(BUTTONFUNC::END);
	for (_uint i = 0; i < iFuncEnd; ++i) {
		if (m_bCondition[i]) {
			if (m_func[i]) {
				m_func[i]();
			}
		}
	}
	m_bBeforePressed = m_bCurrentPressed;
}

void CButton::Update(_float fTimeDelta)
{
	Update_Transform(m_pTransformCom);
}

void CButton::Late_Update(_float fTimeDelta)
{
	if (m_bVisible) {
		m_pGameInstance->Add_RenderGroup(RENDER::UI, this);
	}
}

HRESULT CButton::Render()
{
	return S_OK;
}

bool CButton::Hovered()
{
	RECT rc = static_cast<CUIObject*>(m_pOwner)->Get_UIRect();
	POINT pt = m_pGameInstance->Get_MouseViewPortPos();
	if (PtInRect(&rc, pt)) {
		return true;
	}
	return false;
}

bool CButton::Clicked()
{
	if (m_bCondition[ENUM_CLASS(BUTTONFUNC::HOVERED)]) {
		if (m_pGameInstance->Mouse_Down(DIM_LBUTTON)) {
			m_bCurrentPressed = true;
			m_bCurrentClicked = true;
			return true;
		}
	}
	return false;
}

bool CButton::Dragged()
{
	if ((m_bCurrentClicked && m_bCondition[ENUM_CLASS(BUTTONFUNC::HOVERED)]) || m_bBeforePressed) {
		if (m_pGameInstance->Mouse_Pressing(DIM_LBUTTON)) {
			m_bCurrentPressed = true;
			_float3 fMove = m_pGameInstance->Get_MouseMove();
			if (sqrtf(fMove.x * fMove.x + fMove.y * fMove.y) > FLT_EPSILON) {
				return true;
			}
		}

	}
	return false;
}

HRESULT CButton::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(&pArg))) {
		return E_FAIL;
	}

	if (FAILED(Add_Component<CVIBuffer_Rect>(ENUM_CLASS(LEVEL::STATIC),
		&m_pVIBufferCom))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CButton::Bind_ShaderResources()
{

	return S_OK;
}

HRESULT CButton::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CButton::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}

	BUTTONDESC* pDesc = static_cast<BUTTONDESC*>(pArg);

	_uint iFuncEnd = ENUM_CLASS(BUTTONFUNC::END);
	for (_uint i = 0; i < iFuncEnd; ++i) {
		m_func[i] = pDesc->m_func[i];
	}

	return S_OK;
}

HRESULT CButton::Organize_UI()
{
	return S_OK;
}

HRESULT CButton::Register_List(CUIObject* pObject)
{
	return S_OK;
}


CButton* CButton::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CButton* pInstance = new CButton(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CButton");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CButton::Clone(void* pArg, CGameObject* pOwner)
{
	CButton* pInstance = new CButton(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CButton");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CButton::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pVIBufferCom);
}

void CButton::Describe_Entity()
{
}