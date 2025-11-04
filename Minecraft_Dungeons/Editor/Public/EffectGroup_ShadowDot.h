#pragma once

#include "Editor_Define.h"
#include "EffectGroup.h"

NS_BEGIN(Engine)
NS_END

NS_BEGIN(Editor)

class CEffectGroup_ShadowDot final : public CEffectGroup
{
private:
	CEffectGroup_ShadowDot(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CEffectGroup_ShadowDot(const CEffectGroup_ShadowDot& rhs);
	virtual ~CEffectGroup_ShadowDot() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;

private:

private:
	class CEffectParts* m_pTrailPart = { nullptr };
	class CEffectParts* m_pTrailPart_Inner = { nullptr };

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_Components(void* pArg);
	HRESULT Ready_PartObjects();
	HRESULT Ready_Subparts();
	virtual void Additional_BlendingShaderResources(class CEffectParts* pEndedPart) override;
public:
	static CEffectGroup_ShadowDot* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;

	void Describe_Entity() override;
};

NS_END