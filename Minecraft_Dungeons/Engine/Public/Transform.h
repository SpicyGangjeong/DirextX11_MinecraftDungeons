#pragma once
#include "Component.h"

NS_BEGIN(Engine)

class ENGINE_DLL CTransform final:
    public CComponent
{
public:
	typedef struct tagTransformDesc
	{
		_float		fSpeedPerSec = 0.f;
		_float		fRotationPerSec = 0.f;
		_float		fRadius = 2.f;

	}TRANSFORM_DESC;
private:
	CTransform(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CTransform(const CTransform& rhs);
	virtual ~CTransform() = default;
public:
	HRESULT Bind_ShaderResource(class CShader* pShader, const _char* pConstantName);

	_vector Get_State(STATE eState) const {
		return XMLoadFloat4(reinterpret_cast<const _float4*>(&m_WorldMatrix.m[ENUM_CLASS(eState)]));
	}

	_float3 Get_Scale() const;
	void	Set_Scale(_float3& vScale);
	void	Mult_Scale(_float3& vScale);
	void	Move(_fvector vMovement);

	void Set_State(STATE eState, _fvector vState) {
		XMStoreFloat4(reinterpret_cast<_float4*>(&m_WorldMatrix.m[ENUM_CLASS(eState)]), vState);
	}

	const _float4x4* Get_WorldMatrixPtr() const {
		return &m_WorldMatrix;
	}
	const _matrix Get_XMWorldMatrix() const {
		return XMLoadFloat4x4(&m_WorldMatrix);
	}
	_vector Get_QuarternionVector() { // 회전정보를 담고 있는 쿼터니언 벡터를 out
		return XMQuaternionRotationMatrix(XMLoadFloat4x4(&m_WorldMatrix));
	}
	_matrix Get_WorldMatrixInv() const {
		return XMMatrixInverse(nullptr, XMLoadFloat4x4(&m_WorldMatrix));
	}
	void Set_WorldMatrix(_float4x4& dstMatrix) {
		memcpy_s(&m_WorldMatrix, sizeof(_float4x4), &dstMatrix, sizeof(_float4x4));
	}
	void Set_WorldMatrix(_fmatrix& dstMatrix) {
		XMStoreFloat4x4(&m_WorldMatrix, dstMatrix);
	}

	_float3* Get_ViewSpacePos() {
		_vector vPos = Get_State(STATE::POSITION);
		//m_pContext->GetTran
		return nullptr;
	}

	_float Get_Radius() {
		return m_fRadius;
	}
public:
	void Go_Straight(_float fTimeDelta);
	void Go_Backward(_float fTimeDelta);
	void Go_Left(_float fTimeDelta);
	void Go_Right(_float fTimeDelta);
	void Go_Up(_float fTimeDelta);
	void Go_Down(_float fTimeDelta);

	void Turn(_fvector vAxis, _float fTimeDelta);
	void Rotation(_fvector vAxis, _float fRadian);
	void Rotation(_float fRadianX, _float fRadianY, _float fRadianZ);

	void LookAt(_fvector vAt);

private:
	_float				m_fSpeedPerSec = {};
	_float				m_fRotationPerSec = {};
	_float4x4			m_WorldMatrix = {};
	_float				m_fRadius = {};


private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;


public:
	static CTransform* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CComponent* Clone(void* pArg, class CGameObject* pOwner = nullptr) override;
	virtual void Free() override;
	virtual void Describe_Entity() override;
};

NS_END