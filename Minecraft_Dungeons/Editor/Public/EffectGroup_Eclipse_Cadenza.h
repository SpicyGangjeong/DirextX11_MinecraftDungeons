#pragma once

#include "Editor_Define.h"
#include "EffectGroup.h"

NS_BEGIN(Engine)
NS_END

NS_BEGIN(Editor)

class CEffectGroup_Eclipse_Cadenza final : public CEffectGroup
{
private:
	CEffectGroup_Eclipse_Cadenza(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CEffectGroup_Eclipse_Cadenza(const CEffectGroup_Eclipse_Cadenza& rhs);
	virtual ~CEffectGroup_Eclipse_Cadenza() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;

private:
	class CEffectParts* m_pCirclePart = { nullptr };
	class CEffectParts* m_pRingPart = { nullptr };
	class CEffectParts* m_pStatueParts[8] = {};
	class CEffectParts* m_pDashParts[8] = {};
	_uint m_iNextStatue = 0;

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_Components(void* pArg);
	HRESULT Ready_PartObjects();
	HRESULT Ready_Subparts();
	void StatueEndEvent(class CEffectParts* pPart);

public:
	static CEffectGroup_Eclipse_Cadenza* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;

	void Describe_Entity() override;
};

NS_END