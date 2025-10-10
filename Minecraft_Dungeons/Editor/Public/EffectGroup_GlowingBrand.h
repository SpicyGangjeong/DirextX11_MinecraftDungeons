#pragma once

#include "Editor_Define.h"
#include "EffectGroup.h"

NS_BEGIN(Engine)
NS_END

NS_BEGIN(Editor)

class CEffectGroup_GlowingBrand final : public CEffectGroup
{
private:
	CEffectGroup_GlowingBrand(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CEffectGroup_GlowingBrand(const CEffectGroup_GlowingBrand& rhs);
	virtual ~CEffectGroup_GlowingBrand() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;

private:
	_float m_fDistance = 0.f;
	_float m_fCurrentDistance = 0.f;
	_float m_fMaxDistance = 4.f;
	_float m_fIncreaseTime = 0.86f;

	_int m_iCurrentLightning = 0;

private:
	class CEffectParts* m_pStampPart = { nullptr };
	class CEffectParts* m_pCirclePart = { nullptr };
	class CEffectParts* m_pSmokePart = { nullptr };
	class CEffectParts* m_pLightning0 = { nullptr };
	class CEffectParts* m_pLightning1 = { nullptr };
	class CEffectParts* m_pLightning2 = { nullptr };
private:
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_Components(void* pArg);
	HRESULT Ready_PartObjects();
	HRESULT Ready_Subparts();
	void ReappearEvent(class CEffectParts* pEndedPart);

public:
	static CEffectGroup_GlowingBrand* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;

	void Describe_Entity() override;
};

NS_END