#pragma once

#include "Skill.h"

NS_BEGIN(Engine)
class CGameObject;
NS_END


NS_BEGIN(Client)

class CSkill_Nightmare_Second final : public CSkill
{
public:
	typedef struct tagSkill_Nightmare_Second_DESC : public CSkill::SKILLDESC {
		CGameObject* pTarget = { nullptr };

	}Skill_Nightmare_Second_DESC;
protected:
	CSkill_Nightmare_Second(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~CSkill_Nightmare_Second() = default;
	NO_COPY(CSkill_Nightmare_Second)

public:
	virtual void Change_Level()override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Update(_float fTimeDelta) override;
	virtual HRESULT UseSkill()override;

	virtual void EnableSkill(CGameObject* pTarget);

private:
	virtual void Set_Equip(_int iKey)override;
	virtual void Set_UnEquip()override;
	virtual HRESULT Initialize_Prototype(void* pArg) override;
	CGameObject* m_pTargetObject = { nullptr };

public:
	static CSkill_Nightmare_Second* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg);
	virtual void Free() override;
	virtual void Describe_Entity() override;
};

NS_END