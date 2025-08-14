#pragma once

#include "Client_Define.h"
#include "Base.h"

NS_BEGIN(Client)

class CPlayerInfo final : public CBase
{
private:
	static CPlayerInfo* s_pInstance;
	NO_COPY(CPlayerInfo)
	CPlayerInfo(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	~CPlayerInfo() = default;

public:
	enum class STAT { POWER, AGILITY, INTELLIGENT, MAXHP, HP, ARMOR, SPEED, RAGE, END };
	enum class STANCE { STEVE, RAGE0, RAGE1, RAGE2, END};
	enum class CAMERAPOS { TOP, LSHOULDER, RSHOULDER, END};
	enum class SKILLSLOT { STEVE0, STEVE1, STEVE2, REAPER0, REAPER1, REAPER2, REAPER3, REAPER4, REAPER5, REAPER6, REAPER7, END };

public:
	HRESULT Update(_float fTimeDelta);
	HRESULT Skill_Equip(_uint iSkillSerialCode, _uint iDestSlot);
	HRESULT Skill_UnEquip(_uint iDestSlot);
	HRESULT Designate_Slot(_uint iKey, class CSkillIndicator* pIndicator);
	void Change_Level();

private:
	ID3D11Device* m_pDevice = { nullptr };
	ID3D11DeviceContext* m_pContext = { nullptr };

	STANCE		m_eStance = STANCE::STEVE;
	CAMERAPOS	m_eCamPos = CAMERAPOS::TOP;

	_int		m_iStats[ENUM_CLASS(STAT::END)] = {};

	class CSkillIndicator* m_pSlots[ENUM_CLASS(SKILLSLOT::END)] = { nullptr };
	class CSkill* m_pEquippedSkills[ENUM_CLASS(SKILLSLOT::END)] = { nullptr };
	class CSkill* m_pSkills[32] = { nullptr };
private:
	HRESULT Initialize();

public:
	virtual void Free() override;
	static CPlayerInfo* Get_Instance(ID3D11Device* pDevice = nullptr, ID3D11DeviceContext* pContext = nullptr);
	static _uint Destroy_Instance();
};

NS_END