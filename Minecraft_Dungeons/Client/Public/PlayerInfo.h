#pragma once

#include "Client_Define.h"
#include "Base.h"

NS_BEGIN(Client)

class CPlayerInfo final : public CBase
{
private:
	NO_COPY(CPlayerInfo)
	CPlayerInfo(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~CPlayerInfo() = default;

public:
	enum class STAT { POWER, AGILITY, INTELLIGENT, MAXHP, HP, ARMOR, SPEED, RAGE, END };
	enum class CAMERAPOS { TOP, LSHOULDER, RSHOULDER, END};
	enum class SKILLSLOT { STEVE0, STEVE1, STEVE2, REAPER0, REAPER1, REAPER2, REAPER3, REAPER4, REAPER5, REAPER6, REAPER7, END };

public:
	HRESULT Update(_float fTimeDelta);

	_float	Modify_Stat(_uint iType, _float fVariation);
	_float	Get_Stat(_uint iType);
	void	Set_Stat(_uint iType, _float fVariation);

	_uint	Get_SkillSerialCode(_uint iDestSlot);
	HRESULT Skill_Equip(_uint iSkillSerialCode, _uint iDestSlot);
	HRESULT Skill_UnEquip(_uint iDestSlot);
	HRESULT Skill_Initialize(_uint iSkillSerialCode, void* pArg);
	void	ReduceRageSkillCoolTime();
	HRESULT Use_SuperCadenza();

	// UI랑  실제 정보랑 링크
	HRESULT				Designate_Slot(_uint iKey, class CSkillIndicator* pSlot);
	HRESULT				Designate_Slot(_uint iIndex, class CInventorySlot* pSlot);
	void				Change_Level();
	void				Change_Stance();
	const STANCE*		Get_PlayerStancePtr() { return &m_eStance; }
	pair<_float, _int>	Get_RageInfo();
	void				Add_Rage(_float fAmount);
	HRESULT				UseSkill(_char cKey);

	void				Push_Item(class CItem* pItem);
	void				Swap_ItemSlots(_int iSrcIndex, _int iDestIndex);

private:
	ID3D11Device* m_pDevice = { nullptr };
	ID3D11DeviceContext* m_pContext = { nullptr };

	STANCE		m_eStance = STANCE_INITIAL;
	CAMERAPOS	m_eCamPos = CAMERAPOS::TOP;

	_float		m_fStats[ENUM_CLASS(STAT::END)] = {};
	_int		m_iRageLevel = { 0 };

	class CSkillIndicator*	m_pSkillSlots[ENUM_CLASS(SKILLSLOT::END)] = { nullptr };
	class CSkill*			m_pEquippedSkills[ENUM_CLASS(SKILLSLOT::END)] = { nullptr };
	class CSkill*			m_pSkills[SKILL_SIZE] = { nullptr };
	vector<class CItem*>	m_InventoryItems = {};

private:
	HRESULT Initialize();
	void Clipping_Rage();

	_int Find_EmptyItemSlot();
	class CItem* Find_ItemByCode(_uint itemCode);
public:
	static CPlayerInfo* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual void Free() override;
};

NS_END