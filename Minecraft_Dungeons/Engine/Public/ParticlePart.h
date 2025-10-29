#pragma once
#include "PartObject.h"

NS_BEGIN(Engine)

class ENGINE_DLL CParticlePart final : public CPartObject
{
public:
	typedef struct tagParticlePart_Desc : public PARTOBJECT_DESC {
		PARTICLE_DESC* pParticleDesc = { nullptr };
		_float2 vDeltaUV = { 1.f, 1.f };
		_uint* pIndexU = { nullptr };
		_uint* pIndexV = { nullptr };
	}PARTICLEPART_DESC;
private:
	CParticlePart(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CParticlePart(const CParticlePart& rhs);
	virtual ~CParticlePart() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render()override;
	virtual HRESULT Render_Blur()override;

private:
	CShader* m_pShaderCom = { nullptr };
	CVIBuffer_Instance_Point* m_pVIBuffer = { nullptr };
	class CEffectGroup* m_pEffectGroup = { nullptr };
	_uint		m_iFuncIndex = { };
	_uint		m_iShaderPass = { };

	_float2		m_vDeltaUV = { 1.f, 1.f };
	_uint*		m_pIndexU = { nullptr };
	_uint*		m_pIndexV = { nullptr };

	_bool		m_bVisible = { true };

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg);
	virtual HRESULT	Ready_Components(void* pArg) override;
	HRESULT Bind_ShaderResources();
public:
	static CParticlePart* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CParticlePart* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END