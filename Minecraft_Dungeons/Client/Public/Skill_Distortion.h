#pragma once

#include "Skill.h"

NS_BEGIN(Client)

class CSkill_Distortion final : public CSkill
{
public:
	typedef struct tagSkill_Distortion_DESC : public CSkill::SKILLDESC {
	}Skill_Distortion_DESC;
protected:
	CSkill_Distortion(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~CSkill_Distortion() = default;
	NO_COPY(CSkill_Distortion)

public:
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Update(_float fTimeDelta) override;
	virtual HRESULT UseSkill()override;

private:
	virtual HRESULT Initialize_Prototype(void* pArg) override;

public:
	static CSkill_Distortion* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg);
	virtual void Free() override;
	virtual void Describe_Entity() override;
};

NS_END