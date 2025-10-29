#pragma once

#include "Client_Define.h"
#include "EffectGroup.h"

NS_BEGIN(Engine)
class CEffectParts;
class CParticlePart;
NS_END

NS_BEGIN(Client)

class CEffectGroup_Valtan_BackBoneGas final : public CEffectGroup
{
private:
	CEffectGroup_Valtan_BackBoneGas(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CEffectGroup_Valtan_BackBoneGas(const CEffectGroup_Valtan_BackBoneGas& rhs);
	virtual ~CEffectGroup_Valtan_BackBoneGas() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;

private:
	CParticlePart* m_pGasPart = { nullptr };
	CParticlePart* m_pLightPart = { nullptr };

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_Components(void* pArg);
	HRESULT Ready_PartObjects();

	virtual void Additional_BlendingShaderResources(CEffectParts* pPart) override;

public:
	static CEffectGroup_Valtan_BackBoneGas* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;

	void Describe_Entity() override;
};

NS_END