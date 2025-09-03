#include "pch.h"
#include "Transform.h"
#include "Shader.h"

CTransform::CTransform(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CComponent{ pDevice, pContext }
{

}

CTransform::CTransform(const CTransform& rhs)
	: CComponent(rhs)
	, m_fRadius(rhs.m_fRadius)
{

}

HRESULT CTransform::Bind_ShaderResource(CShader* pShader, const _char* pConstantName)
{
	return pShader->Bind_Matrix(pConstantName, &m_WorldMatrix);
}

_float3 CTransform::Get_Scale() const
{
	return _float3(
		XMVectorGetX(XMVector3Length(Get_State(STATE::RIGHT))),
		XMVectorGetX(XMVector3Length(Get_State(STATE::UP))),
		XMVectorGetX(XMVector3Length(Get_State(STATE::LOOK)))
	);
}

void CTransform::Set_Scale(_float3& vScale)
{
	_vector vRight = XMVector4Normalize(Get_State(STATE::RIGHT));
	_vector vUp = XMVector4Normalize(Get_State(STATE::UP));
	_vector vLook = XMVector4Normalize(Get_State(STATE::LOOK));

	Set_State(STATE::RIGHT, vRight * vScale.x);
	Set_State(STATE::UP, vUp * vScale.y);
	Set_State(STATE::LOOK, vLook * vScale.z);
}

void CTransform::Mult_Scale(_float3& vScale)
{
	_vector vRight = (Get_State(STATE::RIGHT));
	_vector vUp = (Get_State(STATE::UP));
	_vector vLook = (Get_State(STATE::LOOK));

	Set_State(STATE::RIGHT, vRight * vScale.x);
	Set_State(STATE::UP, vUp * vScale.y);
	Set_State(STATE::LOOK, vLook * vScale.z);
}

void CTransform::Move(_fvector fvMovement)
{
	Set_State(STATE::POSITION, XMVectorSetW((Get_State(STATE::POSITION) + fvMovement), 1.f));
}


HRESULT CTransform::Initialize_Prototype()
{

	return S_OK;
}

HRESULT CTransform::Initialize(void* pArg)
{
	XMStoreFloat4x4(&m_WorldMatrix, XMMatrixIdentity());

	if (nullptr == pArg)
		return S_OK;

	TRANSFORM_DESC* pDesc = static_cast<TRANSFORM_DESC*>(pArg);

	m_fSpeedPerSec = pDesc->fSpeedPerSec;
	m_fRotationPerSec = pDesc->fRotationPerSec;
	m_fRadius = pDesc->fRadius;

	return S_OK;
}

void CTransform::Go_Straight(_float fTimeDelta)
{
	_vector		vPos = Get_State(STATE::POSITION);
	_vector		vLook = Get_State(STATE::LOOK);
	vPos += XMVector3Normalize(vLook) * m_fSpeedPerSec * fTimeDelta;
	Set_State(STATE::POSITION, vPos);
}

void CTransform::Go_Backward(_float fTimeDelta)
{
	_vector		vPos = Get_State(STATE::POSITION);
	_vector		vLook = Get_State(STATE::LOOK);
	vPos -= XMVector3Normalize(vLook) * m_fSpeedPerSec * fTimeDelta;
	Set_State(STATE::POSITION, vPos);
}

void CTransform::Go_Left(_float fTimeDelta)
{
	_vector		vPos = Get_State(STATE::POSITION);
	_vector		vRight = Get_State(STATE::RIGHT);
	vPos -= XMVector3Normalize(vRight) * m_fSpeedPerSec * fTimeDelta;
	Set_State(STATE::POSITION, vPos);
}

void CTransform::Go_Right(_float fTimeDelta)
{
	_vector		vPos = Get_State(STATE::POSITION);
	_vector		vRight = Get_State(STATE::RIGHT);
	vPos += XMVector3Normalize(vRight) * m_fSpeedPerSec * fTimeDelta;
	Set_State(STATE::POSITION, vPos);
}

void CTransform::Go_Up(_float fTimeDelta)
{
	_vector vPos = Get_State(STATE::POSITION);
	_vector vUp = Get_State(STATE::UP);
	vPos += XMVector3Normalize(vUp) * m_fSpeedPerSec * fTimeDelta;
	Set_State(STATE::POSITION, vPos);
}

void CTransform::Go_Down(_float fTimeDelta)
{
	_vector vPos = Get_State(STATE::POSITION);
	_vector vUp = Get_State(STATE::UP);
	vPos -= XMVector3Normalize(vUp) * m_fSpeedPerSec * fTimeDelta;
	Set_State(STATE::POSITION, vPos);
}

void CTransform::Turn(_fvector vAxis, _float fTimeDelta)
{
	_vector vRight = Get_State(STATE::RIGHT);
	_vector vUp = Get_State(STATE::UP);
	_vector vLook = Get_State(STATE::LOOK);

	_matrix TurnMatrix = XMMatrixRotationAxis(vAxis, m_fRotationPerSec * fTimeDelta);
	
	vRight = XMVector3TransformNormal(vRight, TurnMatrix);
	vUp = XMVector3TransformNormal(vUp, TurnMatrix);
	vLook = XMVector3TransformNormal(vLook, TurnMatrix);
		
	Set_State(STATE::RIGHT, vRight);
	Set_State(STATE::UP, vUp);
	Set_State(STATE::LOOK, vLook);
}

void CTransform::Rotation(_fvector vAxis, _float fRadian)
{
	_float3 vScale = Get_Scale();
	_vector vRight = XMVectorSet(1.f, 0.f, 0.f, 0.f) * vScale.x;
	_vector vUp = XMVectorSet(0.f, 1.f, 0.f, 0.f) * vScale.y;
	_vector vLook = XMVectorSet(0.f, 0.f, 1.f, 0.f) * vScale.z;

	_matrix RotationMatrix = XMMatrixRotationAxis(vAxis, fRadian);

	vRight = XMVector3TransformNormal(vRight, RotationMatrix);
	vUp = XMVector3TransformNormal(vUp, RotationMatrix);
	vLook = XMVector3TransformNormal(vLook, RotationMatrix);

	Set_State(STATE::RIGHT, vRight);
	Set_State(STATE::UP, vUp);
	Set_State(STATE::LOOK, vLook);
}

void CTransform::Rotation(_float fRadianX, _float fRadianY, _float fRadianZ)
{
	_float3 vScale = Get_Scale();
	_vector vRight = XMVectorSet(1.f, 0.f, 0.f, 0.f) * vScale.x;
	_vector vUp = XMVectorSet(0.f, 1.f, 0.f, 0.f) * vScale.y;
	_vector vLook = XMVectorSet(0.f, 0.f, 1.f, 0.f) * vScale.z;

	_vector vQuternion = XMQuaternionRotationRollPitchYaw(fRadianX, fRadianY, fRadianZ);
	_matrix RotationMatrix = XMMatrixRotationQuaternion(vQuternion);

	vRight = XMVector3TransformNormal(vRight, RotationMatrix);
	vUp = XMVector3TransformNormal(vUp, RotationMatrix);
	vLook = XMVector3TransformNormal(vLook, RotationMatrix);

	Set_State(STATE::RIGHT, vRight);
	Set_State(STATE::UP, vUp);
	Set_State(STATE::LOOK, vLook);
}

void CTransform::LookAt(_fvector vAt)
{
	_float3 vScale = Get_Scale();

	_vector vLook = vAt - Get_State(STATE::POSITION);
	_vector vRight = XMVector3Cross(XMVectorSet(0.f, 1.f, 0.f, 0.f), vLook);
	_vector vUp = XMVector3Cross(vLook, vRight);

	Set_State(STATE::RIGHT, XMVector3Normalize(vRight) * vScale.x);
	Set_State(STATE::UP, XMVector3Normalize(vUp) * vScale.y);
	Set_State(STATE::LOOK, XMVector3Normalize(vLook) * vScale.z);
}

CTransform* CTransform::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CTransform* pInstance = new CTransform(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CTransform");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CComponent* CTransform::Clone(void* pArg, class CGameObject* pOwner)
{
	CTransform* pInstance = new CTransform(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CTransform");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CTransform::Free()
{
	__super::Free();

}

void CTransform::Describe_Entity()
{
	if (GUI::TreeNode("Transform")) {
		GUI::SeparatorText("Component's Members");
		GUI::SeparatorText("Transform's Members");
		_float tempArr[3] = { m_WorldMatrix._41, m_WorldMatrix._42, m_WorldMatrix._43 };
		_vector tempVec = {};
		_float3 tempFloat3 = {};

		GUI::PushID(0); // position
		GUI::InputFloat3("Position01", tempArr);
		GUI::DragFloat3("Position02", tempArr, 0.25f, -10.f, 40.f);
		GUI::PopID();
		tempVec = XMLoadFloat3(reinterpret_cast<_float3*>(tempArr));
		Set_State(STATE::POSITION, tempVec);
		tempFloat3 = Get_Scale();
		memcpy(&tempArr, &tempFloat3, sizeof(_float3)); // scale
		GUI::InputFloat3("Scale", tempArr); 
		tempFloat3 = *(reinterpret_cast<_float3*>(tempArr));
		Set_Scale(tempFloat3);

		tempVec = Get_State(STATE::RIGHT);// right
		memcpy(&tempArr, &tempVec, sizeof(_float3)); 
		GUI::InputFloat3("Right", tempArr, "%.3f", ImGuiInputTextFlags_ReadOnly);
		tempVec = Get_State(STATE::UP); // up
		memcpy(&tempArr, &tempVec, sizeof(_float3));
		GUI::InputFloat3("Up", tempArr, "%.3f", ImGuiInputTextFlags_ReadOnly);
		tempVec = Get_State(STATE::LOOK);// look
		memcpy(&tempArr, &tempVec, sizeof(_float3)); 
		GUI::InputFloat3("Look", tempArr, "%.3f", ImGuiInputTextFlags_ReadOnly);

		GUI::InputFloat("SpeedPerSec", &m_fSpeedPerSec);
		GUI::InputFloat("RotationPerSec", &m_fRotationPerSec);
		GUI::TreePop();
		GUI::Spacing();
	}
}
