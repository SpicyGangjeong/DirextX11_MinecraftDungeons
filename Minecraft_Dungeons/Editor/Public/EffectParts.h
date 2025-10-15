#pragma once

#include "Editor_Define.h"
#include "EffectObject.h"

NS_BEGIN(Engine)
class CModel;
class CShader;
NS_END

NS_BEGIN(Editor)

class CEffectParts final : public CEffectObject
{
public:
	typedef struct tagEffectParts_Desc : public CEffectObject::EFFECT_INITIALIZE_DESC
	{
		function<void(CEffectParts*)> funcAdditionalBidingResources_AlphaBlend = {};
	}EffectParts_DESC;
private:
	CEffectParts(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CEffectParts(const CEffectParts& rhs);
	virtual ~CEffectParts() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual void InitializeEffectPart();
	void Set_Visible(_bool bVisible);
	void Set_AccumulatedTime(_float fTime);
	void Set_EndEvent(function<void(CEffectParts*)> funcEndEvent);

private:
	function<void(CEffectParts*)> m_funcAdditionalBidingResources_AlphaBlend = {};
	function<void(CEffectParts*)> m_funcOnEnd = {};
	_bool m_bVisible = { true };
private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_Components(void* pArg);
	HRESULT Bind_ShaderResources();

public:
	static CEffectParts* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CEffectParts* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END