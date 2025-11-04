#include "pch.h"
#include "UIButton.h"
#include "UIObject.h"

#include "GameInstance.h"

CUIButton::CUIButton(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CComponent(pDevice, pContext)
{
}

CUIButton::CUIButton(const CUIButton& rhs)
	:CComponent(rhs)
{
}

void CUIButton::Update(_float fTimeDelta)
{
	m_bCurrentPressed = false;
	m_bCondition[ENUM_CLASS(BUTTONFUNC::HOVERED)] = Hovered();
	m_bCondition[ENUM_CLASS(BUTTONFUNC::CLICKED)] = Clicked();
	m_bCondition[ENUM_CLASS(BUTTONFUNC::DRAGGED)] = Dragged();
	m_bCondition[ENUM_CLASS(BUTTONFUNC::PRESSED)] = Pressed();
	m_bCondition[ENUM_CLASS(BUTTONFUNC::UP)] = Up();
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

bool CUIButton::Hovered()
{
	RECT rc = static_cast<CUIObject*>(m_pOwner)->Get_UIRect();
	POINT pt = m_pGameInstance->Get_MouseViewPortPos();
	if (PtInRect(&rc, pt)) {
		return true;
	}
	return false;
}

bool CUIButton::Clicked()
{
	if (m_bCondition[ENUM_CLASS(BUTTONFUNC::HOVERED)]) {
		if (m_pGameInstance->Mouse_Down(DIM_LBUTTON)) {
			m_bCurrentPressed = true;
			return true;
		}
	}
	return false;
}

bool CUIButton::Dragged()
{
	if ((m_bCondition[ENUM_CLASS(BUTTONFUNC::CLICKED)] && m_bCondition[ENUM_CLASS(BUTTONFUNC::HOVERED)]) || m_bBeforePressed) {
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

bool CUIButton::Pressed()
{
	if (m_bBeforePressed) {
		if (m_pGameInstance->Mouse_Pressing(DIM_LBUTTON)) {
			m_bCurrentPressed = true;
			return true;
		}
	}
	return false;
}

bool CUIButton::Up()
{
	if (m_bBeforePressed) {
		if (m_pGameInstance->Mouse_Up(DIM_LBUTTON)) {
			return true;
		}
	}
	return false;
}

HRESULT CUIButton::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CUIButton::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	BUTTONDESC* pDesc = static_cast<BUTTONDESC*>(pArg);

	_uint iFuncEnd = ENUM_CLASS(BUTTONFUNC::END);
	for (_uint i = 0; i < iFuncEnd; ++i) {
		m_func[i] = pDesc->m_func[i];
	}

	return S_OK;
}

CUIButton* CUIButton::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CUIButton* pInstance = new CUIButton(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CUIButton");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CComponent* CUIButton::Clone(void* pArg, CGameObject* pOwner)
{
	CUIButton* pInstance = new CUIButton(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CUIButton");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CUIButton::Free()
{
	__super::Free();

}

void CUIButton::Describe_Entity()
{
}