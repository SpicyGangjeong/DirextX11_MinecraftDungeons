#pragma once

#include "Client_Define.h"
#include "Camera.h"

NS_BEGIN(Client)

class CCamera_TopView final : public CCamera
{
public:
	typedef struct tagCamera_TopView : public CCamera::CAMERA_DESC
	{
		_float		fMouseSensor = {};
		_float		fDistance = {};
	}CAMERA_TOPVIEW_DESC;
private:
	CCamera_TopView(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CCamera_TopView(const CCamera_TopView& rhs);
	virtual ~CCamera_TopView() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	_bool m_bMovable = true;
	_float m_fMouseSensor = {};
	_float m_fDistance = {};
	_float m_fAccDegreeY = { };

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual HRESULT Ready_Components(void* pArg) override;
	HRESULT Bind_ShaderResources() override;

public:
	static CCamera_TopView* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;

};

NS_END