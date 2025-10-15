#pragma once
#include "PartObject.h"

NS_BEGIN(Engine)

class ENGINE_DLL CEffectParts final : public CPartObject
{
public:
	typedef struct tagEffectParts_Desc : public PARTOBJECT_DESC
	{
		EFFECT_DESC Desc = {  };
		function<void(CEffectParts*)> funcAdditionalBidingResources_AlphaBlend = {};
		function<void(CEffectParts*)> funcOnEnd = {};
		_float3		vScale = { 1.f, 1.f, 1.f };
		_float3		vTranslation = { };
		_float3		vRadian = { };
	}EFFECT_PARTS_DESC;

private:
	CEffectParts(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CEffectParts(const CEffectParts& rhs);
	virtual ~CEffectParts() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render()override;

public:
	virtual void InitializeEffectPart();
	void Set_Visible(_bool bVisible);
	void Set_AccumulatedTime(_float fTime);

private:
	EFFECT_DESC						m_Desc = { };
	function<void(CEffectParts*)>	m_funcAdditionalBidingResources_AlphaBlend = {};
	function<void(CEffectParts*)>	m_funcOnEnd = {};
	CShader*						m_pShaderCom = { nullptr };
	_float3							m_vScale = { 1.f, 1.f, 1.f };
	_float3							m_vTranslation = { };
	_float3							m_vRadian = { };
	_bool							m_bVisible = { true };

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg);
	virtual HRESULT	Ready_Components(void* pArg) override;
	virtual void InitializeEffect(); // 초기행렬로 복귀 시키고, 곱스케일, +라디안, +이동으로 행렬세팅
	virtual void ApplyDelta(_float fDeltaTime);
	HRESULT Bind_ShaderResources();
public:
	static CEffectParts* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CEffectParts* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END