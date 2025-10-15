#pragma once

#include "Editor_Define.h"
#include "EffectGroup.h"

NS_BEGIN(Engine)
NS_END

NS_BEGIN(Editor)

class CEffectGroup_RageSpear final : public CEffectGroup
{
private:
	CEffectGroup_RageSpear(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CEffectGroup_RageSpear(const CEffectGroup_RageSpear& rhs);
	virtual ~CEffectGroup_RageSpear() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;

private:
	_float m_fRatio = 0.f;

private:
	class CEffectParts* m_pWavePart_Left = { nullptr };
	class CEffectParts* m_pWavePart_Right = { nullptr };
	class CEffectParts* m_pScrewPart = { nullptr };
	class CEffectParts* m_pSparkPart = { nullptr };
	_uint m_iClippingTextureIndex_Screw = 0;
	_uint m_iClippingTextureIndex_Spark = 0;
	

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Additional_BlendingShaderResources(class CEffectParts* pEndedPart) override;
	void Additional_BlendingShaderResources_Screw(class CEffectParts* pEndedPart);
	void Additional_BlendingShaderResources_Spark(class CEffectParts* pEndedPart);
	HRESULT Ready_Components(void* pArg);
	HRESULT Ready_PartObjects();
	HRESULT Ready_Subparts();
	void ReappearEvent(class CEffectParts* pEndedPart);

public:
	static CEffectGroup_RageSpear* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;

	void Describe_Entity() override;
};

NS_END