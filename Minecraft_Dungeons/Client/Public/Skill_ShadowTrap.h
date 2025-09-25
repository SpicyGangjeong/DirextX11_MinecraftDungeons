#pragma once

#include "Skill.h"

NS_BEGIN(Client)

class CSkill_ShadowTrap final : public CSkill
{
public:
	typedef struct tagSkill_ShadowTrap_DESC : public CSkill::SKILLDESC {
	}Skill_ShadowTrap_DESC;
protected:
	CSkill_ShadowTrap(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~CSkill_ShadowTrap() = default;
	NO_COPY(CSkill_ShadowTrap)

public:
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Update(_float fTimeDelta) override;
	virtual HRESULT UseSkill()override;

private:
	virtual HRESULT Initialize_Prototype(void* pArg) override;

public:
	static CSkill_ShadowTrap* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg);
	virtual void Free() override;
	virtual void Describe_Entity() override;
};

NS_END