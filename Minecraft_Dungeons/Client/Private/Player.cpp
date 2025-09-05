#include "pch.h"
#include "Camera_Player.h"
#include "Player.h"
#include "Body_Player.h"
#include "Layer.h"

CPlayer::CPlayer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CContainerObject{ pDevice, pContext }
{
}

CPlayer::CPlayer(const CPlayer& Prototype)
	: CContainerObject{ Prototype }
{
}

HRESULT CPlayer::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CPlayer::Initialize(void* pArg)
{
	CTransform::TRANSFORM_DESC Desc{};
	Desc.fRotationPerSec = XMConvertToRadians(180.0f);
	Desc.fSpeedPerSec = 10.f;

	if (FAILED(__super::Initialize(&Desc))){
		return E_FAIL;
	}

	if (FAILED(Ready_PartObjects())){
		return E_FAIL;
	}

	return S_OK;
}

void CPlayer::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);

}

void CPlayer::Update(_float fTimeDelta)
{
	CTransform* pCamTransform = m_pGameInstance->Get_Layer(ENUM_CLASS(LEVEL::GAMEPLAY), LAYER_CAMERA)->Get_Object_Reverse<CCamera_Player>()->Get_Component<CTransform>();

	if (m_pGameInstance->Key_Pressing(DIK_W)) {
		pCamTransform->Set_State(Engine::STATE::POSITION, pCamTransform->Get_State(Engine::STATE::POSITION) + m_pTransformCom->Go_Straight(fTimeDelta));
	}
	if (m_pGameInstance->Key_Pressing(DIK_S)) {
		pCamTransform->Set_State(Engine::STATE::POSITION, pCamTransform->Get_State(Engine::STATE::POSITION) + m_pTransformCom->Go_Backward(fTimeDelta));
	}
	if (m_pGameInstance->Key_Pressing(DIK_A)) {
		m_pTransformCom->Turn(XMVectorSet(0.f, 1.f, 0.f, 0.f), -fTimeDelta);
	}
	if (m_pGameInstance->Key_Pressing(DIK_D)) {
		m_pTransformCom->Turn(XMVectorSet(0.f, 1.f, 0.f, 0.f), fTimeDelta);
	}
	if (GetKeyState(VK_SPACE) & 0x8000)
	{
		m_iState |= STATE::STATE_ATTACK;
	}
	
	



	__super::Update(fTimeDelta);
}

void CPlayer::Late_Update(_float fTimeDelta)
{
	if (m_iState & STATE_ATTACK)
	{
		CBody_Player* pPartBody = Find_PartObject<CBody_Player>();

		if (true == pPartBody->isFinish_Att()) {
			m_iState ^= STATE_ATTACK;
		}
	}

	__super::Late_Update(fTimeDelta);
}

HRESULT CPlayer::Render()
{
	return S_OK;
}

HRESULT CPlayer::Ready_PartObjects()
{
	CBody_Player::BODY_PLAYER_DESC BodyDesc{};
	BodyDesc.pParentState = &m_iState;
	BodyDesc.pParentTransform = m_pTransformCom;

	/* Part_Body */
	if (FAILED(Add_PartObject<CBody_Player>(g_iStaticLevel, &m_pBodyPart, &BodyDesc))) {
		return E_FAIL;
	}

	return S_OK;
}

CPlayer* CPlayer::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CPlayer* pInstance = new CPlayer(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CPlayer");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CPlayer::Clone(void* pArg, CGameObject* pOwner)
{
	CPlayer* pInstance = new CPlayer(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CPlayer");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CPlayer::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pBodyPart);
}

HRESULT CPlayer::Bind_ShaderResources()
{
	return S_OK;
}

void CPlayer::Describe_Entity()
{
}