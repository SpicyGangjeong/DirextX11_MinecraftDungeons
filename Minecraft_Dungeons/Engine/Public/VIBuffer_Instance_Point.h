#pragma once

#include "VIBuffer_Instance.h"

NS_BEGIN(Engine)

class ENGINE_DLL CVIBuffer_Instance_Point final : public CVIBuffer_Instance
{
private:
	CVIBuffer_Instance_Point(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CVIBuffer_Instance_Point(const CVIBuffer_Instance_Point& rhs);
	virtual ~CVIBuffer_Instance_Point() = default;

public:
	virtual HRESULT Bind_SRV(class CShader* pShader, const _char* pConstantName, _uint iIndex);
	virtual HRESULT Bind_Resources() override;
	virtual HRESULT Render() override;
public:
	virtual void Drop(_float fTimeDelta) override;
	virtual void Spread(_float fTimeDelta);
	virtual void Throw(_float fTimeDelta);


private:
	VTX_INSTANCE_PARTICLE*	m_pInstanceVertices = { nullptr };
	PARTICLE_RESOURCES		m_Resources = { };
	_float3					m_vPivot = {};
	_float*					m_pSpeeds = { nullptr };
	_bool					m_bIsLoop = { false };
	_bool					m_bApplyWorldMatrix = { false };

private:
	virtual HRESULT			Initialize_Prototype() override;
	virtual HRESULT			Initialize(void* pArg) override;
	ID3D11ShaderResourceView* Get_SRV(_uint iIndex);

public:
	static CVIBuffer_Instance_Point* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CVIBuffer_Instance_Point* Clone(void* pArg, CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END