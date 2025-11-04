#pragma once

#include "Client_Define.h"
#include "EffectGroup.h"

NS_BEGIN(Engine)
class CEffectParts;
class CParticlePart;
NS_END

NS_BEGIN(Client)

class CEffectGroup_TNT final : public CEffectGroup
{
private:
	CEffectGroup_TNT(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CEffectGroup_TNT(const CEffectGroup_TNT& rhs);
	virtual ~CEffectGroup_TNT() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;

private:

private:
	_float3			m_vInitialDirection[10] = {};
	CEffectParts* m_pDebris[10] = { nullptr };
	CEffectParts* m_pBlurCircle = { nullptr };
	CParticlePart* m_pGasPart = { nullptr };
	_float			m_fAccumultatedDuration = 0.f;

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_Components(void* pArg);
	HRESULT Ready_PartObjects();
	HRESULT Ready_Subparts();
	void TrailReappearEvent(class CEffectParts* pEndedPart);
	void TraceReappearEvent(class CEffectParts* pEndedPart);

public:
	static CEffectGroup_TNT* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;

	void Describe_Entity() override;
};

NS_END