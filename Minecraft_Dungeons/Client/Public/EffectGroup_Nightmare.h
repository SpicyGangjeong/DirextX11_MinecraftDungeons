#pragma once

#include "Client_Define.h"
#include "EffectGroup.h"

NS_BEGIN(Engine)
NS_END

NS_BEGIN(Client)

class CEffectGroup_Nightmare final : public CEffectGroup
{
private:
	CEffectGroup_Nightmare(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CEffectGroup_Nightmare(const CEffectGroup_Nightmare& rhs);
	virtual ~CEffectGroup_Nightmare() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	void Designate_HitBox(class CHitBox* pHitBox);

private:
	class CHitBox* m_pHitBox = { nullptr };
private:
	class CEffectParts* m_pDaggerPart = { nullptr };

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_Components(void* pArg);
	HRESULT Ready_PartObjects();
	HRESULT Ready_Subparts();

public:
	static CEffectGroup_Nightmare* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;

	void Describe_Entity() override;
};

NS_END