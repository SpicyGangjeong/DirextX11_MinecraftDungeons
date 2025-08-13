#pragma once

#include "Client_Define.h"
#include "Base.h"

NS_BEGIN(Client)

class CPlayerInfo final : public CBase
{
private:
	static CPlayerInfo* s_pInstance;
	NO_COPY(CPlayerInfo)
	CPlayerInfo() = default;
	~CPlayerInfo() = default;

public:
	enum class STAT { POWER, AGILITY, INTELLIGENT, MAXHP, HP, ARMOR, SPEED, RAGE, END };
	enum class STANCE { STEVE, RAGE0, RAGE1, RAGE2, END};
	enum class CAMERAPOS { TOP, LSHOULDER, RSHOULDER, END};
	enum class SKILLSLOT { STEAVE0, STAEVE1, STEAVE2, REAPER0, REAPER1, REAPER2, REAPER3, REAPER4, REAPER5, REAPER6, REAPER7, END };

public:
	HRESULT Update(_float fTimeDelta);

private:
	STANCE		m_eStance = STANCE::STEVE;
	CAMERAPOS	m_eCamPos = CAMERAPOS::TOP;

	_int		m_iStats[ENUM_CLASS(STAT::END)] = {};

	class CSkillIndicator* m_pSlots[ENUM_CLASS(SKILLSLOT::END)] = {};

private:
	HRESULT Initialize();

public:
	static CPlayerInfo* Get_Instance();
	static _uint Destroy_Instance();
};

NS_END