#pragma once
#include "Client_Define.h"
#include "CamPosition.h"

NS_BEGIN(Client)

class CCameraArm final : public CCamPosition
{
public:
	typedef struct tagCameraArm_Desc : public CCamPosition::CAMERAPOSITION_DESC
	{
		_float3		fEye{}, fAt{};
		_float		fMouseSensor{};
		_float		fDistance{};
	}CameraArm_DESC;
private:
	CCameraArm(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CCameraArm(const CCameraArm& rhs);
	virtual ~CCameraArm() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_Components(void* pArg);
	HRESULT Bind_ShaderResources();
	_bool	m_bMovable = true;
	_float	m_fMouseSensor = {};
	_float	m_fDistance = {};
	_float	m_fAccDegreeY = { };

public:
	static CCameraArm* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CCameraArm* Clone(void* pArg, class CGameObject* pOWner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END