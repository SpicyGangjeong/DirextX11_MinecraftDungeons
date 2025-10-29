#pragma once

#include "Client_Define.h"
#include "EffectGroup.h"

NS_BEGIN(Engine)
NS_END

NS_BEGIN(Client)

class CEffectGroup_Valtan_HammerFall final : public CEffectGroup
{
private:
	CEffectGroup_Valtan_HammerFall(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CEffectGroup_Valtan_HammerFall(const CEffectGroup_Valtan_HammerFall& rhs);
	virtual ~CEffectGroup_Valtan_HammerFall() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;

private:
	_float			m_fHeight = 50.f;
	_float3			m_vInitialHammerPos = { };
	_bool 			m_bHammerFall = { false };
	_bool			m_bHammerImpact = { false };

	class CEffectParts* m_pCirclePart = { nullptr };
	class CEffectParts* m_pRingPart = { nullptr };
	class CEffectParts* m_pHammerPart = { nullptr };
	class CEffectParts* m_pCrashPart = { nullptr };

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_Components(void* pArg);
	HRESULT Ready_PartObjects();
	HRESULT Ready_Subparts();
	void Create_HitBox();

	virtual void Additional_BlendingShaderResources(CEffectParts* pPart) override;

public:
	static CEffectGroup_Valtan_HammerFall* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;

	void Describe_Entity() override;
};

NS_END