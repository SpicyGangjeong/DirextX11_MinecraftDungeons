#pragma once

#include "Client_Define.h"
#include "EffectGroup.h"

NS_BEGIN(Engine)
NS_END

NS_BEGIN(Client)

class CEffectGroup_DanceofFury final : public CEffectGroup
{
private:
	CEffectGroup_DanceofFury(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CEffectGroup_DanceofFury(const CEffectGroup_DanceofFury& rhs);
	virtual ~CEffectGroup_DanceofFury() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;

private:

private:
	class CEffectParts* m_pTrailParts[4] = {};
	class CEffectParts* m_pSphereParts = { nullptr };
	class CEffectParts* m_pTraceParts[3] = { nullptr };
	_float m_fIncreaseTime = 0.35f;

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_Components(void* pArg);
	HRESULT Ready_PartObjects();
	HRESULT Ready_Subparts();
	void TrailReappearEvent(class CEffectParts* pEndedPart);
	void TraceReappearEvent(class CEffectParts* pEndedPart);

public:
	static CEffectGroup_DanceofFury* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;

	void Describe_Entity() override;
};

NS_END