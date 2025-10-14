#pragma once

#include "Editor_Define.h"
#include "EffectGroup.h"

NS_BEGIN(Engine)
NS_END

NS_BEGIN(Editor)

class CEffectGroup_ShadowTrap final : public CEffectGroup
{
private:
	CEffectGroup_ShadowTrap(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CEffectGroup_ShadowTrap(const CEffectGroup_ShadowTrap& rhs);
	virtual ~CEffectGroup_ShadowTrap() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;

private:
	class CEffectParts* m_pCirclePurplePart = { nullptr };
	class CEffectParts* m_pCircleWhitePart = { nullptr };
	class CEffectParts* m_pDaggerPart = { nullptr };
	class CEffectParts* m_pShadowPart0 = { nullptr };
	class CEffectParts* m_pShadowPart1 = { nullptr };
	class CEffectParts* m_pShadowPart2 = { nullptr };
	class CEffectParts* m_pShadowPart3 = { nullptr };

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_Components(void* pArg);
	HRESULT Ready_PartObjects();
	HRESULT Ready_Subparts();

public:
	static CEffectGroup_ShadowTrap* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;

	void Describe_Entity() override;
};

NS_END