#pragma once

#include "Client_Define.h"
#include "EffectGroup.h"

NS_BEGIN(Engine)
NS_END

NS_BEGIN(Client)

class CEffectGroup_ReviveZone final : public CEffectGroup
{
private:
	CEffectGroup_ReviveZone(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CEffectGroup_ReviveZone(const CEffectGroup_ReviveZone& rhs);
	virtual ~CEffectGroup_ReviveZone() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;

private:

private:
	class CEffectParts* m_pRingPart = { nullptr };
	class CEffectParts* m_pCirclePart = { nullptr };
	class CEffectParts* m_pGearPart = { nullptr };

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_Components(void* pArg);
	HRESULT Ready_PartObjects();
	HRESULT Ready_Subparts();

public:
	static CEffectGroup_ReviveZone* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;

	void Describe_Entity() override;
};

NS_END