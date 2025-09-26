#pragma once

#include "GameObject.h"

NS_BEGIN(Engine)

class ENGINE_DLL CCamera abstract : public CGameObject
{
public:
	typedef struct tagCameraDesc : public CTransform::TRANSFORM_DESC
	{
		_bool		bLerp{};
		_float3		vEye{}, vAt{};
		_float		fFovy{}, fNear{}, fFar{};
	}CAMERA_DESC;

protected:
	CCamera(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CCamera(const CCamera& rhs);
	virtual ~CCamera() = default;

public:
	virtual void Active_Camera();
	virtual void DeActive_Camera();
	virtual void Target_Camera(CGameObject* pTarget);
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual HRESULT	Ready_Components(void* pArg)override;

protected:
	_float			m_fFovy = {};
	_float			m_fAspect = {};
	_float			m_fNear = {};
	_float			m_fFar = {};
	_bool			m_bLerp = { false };
	_bool			m_bActive = { false };
	CGameObject*	m_pTarget = { nullptr };

protected:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Bind_Matrices();

public:
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner)PURE;
	virtual void Free() override;
};

NS_END