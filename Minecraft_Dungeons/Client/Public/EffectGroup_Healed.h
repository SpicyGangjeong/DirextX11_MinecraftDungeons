#pragma once

#include "Client_Define.h"
#include "EffectGroup.h"

NS_BEGIN(Engine)
class CEffectParts;
class CParticlePart;
NS_END

NS_BEGIN(Client)

class CEffectGroup_Healed final : public CEffectGroup
{
private:
	CEffectGroup_Healed(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CEffectGroup_Healed(const CEffectGroup_Healed& rhs);
	virtual ~CEffectGroup_Healed() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;

private:

	CEffectParts* m_pCirclePart = { nullptr };
	CParticlePart* m_pHealingPart = { nullptr };

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_Components(void* pArg);
	HRESULT Ready_PartObjects();
	HRESULT Ready_Subparts();

	virtual void Additional_BlendingShaderResources(CEffectParts* pPart) override;

public:
	static CEffectGroup_Healed* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;

	void Describe_Entity() override;
};

NS_END