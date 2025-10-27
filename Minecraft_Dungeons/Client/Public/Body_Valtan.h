#pragma once
#include "PartObject.h"

NS_BEGIN(Engine)
class CEffectGroup;
NS_END

NS_BEGIN(Client)

class CBody_Valtan final : public CPartObject
{
public:
	typedef struct tagBody_Valtan_Desc : public CPartObject::PARTOBJECT_DESC
	{
		const size_t* pParentState = { nullptr };
	}Body_Valtan_DESC;
private:
	CBody_Valtan(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CBody_Valtan(const CBody_Valtan& rhs);
	virtual ~CBody_Valtan() = default;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual HRESULT Render_Shadow() override;

private:
	CEffectGroup* m_pEffectGroup = { nullptr };
	CModel* m_pModelCom = { nullptr };
	CShader* m_pShaderCom = { nullptr };

private:
	const size_t*	m_pParentState = { nullptr };
	_bool			m_isAnimFinish = { false };
	_bool			m_bRimLight = { true };
	_float			m_fRimLightPower = { 1.8f };
	_float			m_fRimLightStrength = { 1.1f };
	_float3			m_vRimLightColor = { 54.f / 255.f, 194.f / 255.f, 132.f / 255.f };

private:
	HRESULT Ready_Components(void* pArg);
	HRESULT Bind_ShaderResources();

public:
	static CBody_Valtan* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CBody_Valtan* Clone(void* pArg, class CGameObject* pOWner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END