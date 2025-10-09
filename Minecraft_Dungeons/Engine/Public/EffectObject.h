#pragma once

#include "PartObject.h"

NS_BEGIN(Engine)

class ENGINE_DLL CEffectObject abstract : public CPartObject
{
public:
	typedef struct tagEffectInitialize_Desc: public PARTOBJECT_DESC
	{
		EFFECT_DESC* pDesc = { nullptr };
		_float3		vScale = { 1.f, 1.f, 1.f };
		_float3		vTranslation = { };
		_float3		vRadian = { };
	}EFFECT_INITIALIZE_DESC;

protected:
	CEffectObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CEffectObject(const CEffectObject& rhs);
	virtual ~CEffectObject() = default;

public:
	virtual HRESULT Render()override;

protected:
	CShader* m_pShaderCom = { nullptr };
	EFFECT_DESC m_Desc = { };
	_float3		m_vScale = { 1.f, 1.f, 1.f };
	_float3		m_vTranslation = { };
	_float3		m_vRadian = { };
protected:
	virtual HRESULT Initialize(void* pArg);
	virtual HRESULT	Ready_Components(void* pArg) override;
	virtual void InitializeEffect(); // 초기행렬로 복귀 시키고, 곱스케일, +라디안, +이동으로 행렬세팅
	virtual void ApplyDelta(_float fDeltaTime);
public:
	virtual void Free() override;
};

NS_END