#include "pch.h"

#include "Player.h"

#include "Body_Player.h"
#include "Camera_Player.h"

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

	if (FAILED(Ready_PartObjects())) {
		return E_FAIL;
	}

	if (FAILED(Ready_SubObjects())){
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
	if (GetKeyState(VK_SPACE) & 0x8000)
	{
		m_iState |= STATE::STATE_ATTACK;
	}

	if (GetKeyState(VK_DOWN) & 0x8000)
	{
		m_pTransformCom->Go_Backward(fTimeDelta);
	}

	if (GetKeyState(VK_LEFT) & 0x8000)
	{
		m_pTransformCom->Turn(XMVectorSet(0.f, 1.f, 0.f, 0.f), fTimeDelta * -1.f);
	}

	if (GetKeyState(VK_RIGHT) & 0x8000)
	{
		m_pTransformCom->Turn(XMVectorSet(0.f, 1.f, 0.f, 0.f), fTimeDelta);
	}

	if (GetKeyState(VK_UP) & 0x8000)
	{
		m_pTransformCom->Go_Straight(fTimeDelta);

		if (m_iState & STATE_IDLE) {
			m_iState ^= STATE_IDLE;
		}

		m_iState |= STATE_WALK;
	}
	else
	{
		if (m_iState & STATE_WALK) {
			m_iState ^= STATE_WALK;
		}

		m_iState |= STATE_IDLE;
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

HRESULT CPlayer::Ready_SubObjects()
{
	CCamera_Player::CAMERA_PLAYER_DESC			CameraDesc{};
	CameraDesc.fFovy = XMConvertToRadians(60.0f);
	CameraDesc.fNear = 0.1f;
	CameraDesc.fFar = 500.f;
	CameraDesc.vEye = _float3(0.f, 10.f, -10.f);
	CameraDesc.vAt = _float3(0.f, 0.f, 0.f);
	CameraDesc.fSpeedPerSec = 5.f;
	CameraDesc.fRotationPerSec = XMConvertToRadians(90.f);
	CameraDesc.fMouseSensor = 0.05f;
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CCamera_Player>(g_iStaticLevel, ENUM_CLASS(LEVEL::GAMEPLAY), LAYER_CAMERA, &CameraDesc, this, (CGameObject**)(m_pSubCamera)))) {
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
		Safe_Release(pInstance);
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
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CPlayer::Free()
{
	__super::Free();
}

HRESULT CPlayer::Bind_ShaderResources()
{
	return S_OK;
}

void CPlayer::Describe_Entity()
{
}