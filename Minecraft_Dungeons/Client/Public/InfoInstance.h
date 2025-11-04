#pragma once
#include "Client_Define.h"
#include "Base.h"

NS_BEGIN(Engine)
class CGameInstance;
class CGameObject;
class CCell;
NS_END

NS_BEGIN(Client)

class CInfoInstance final : public CBase
{
	DECLARE_SINGLETON(CInfoInstance)
private:
	CInfoInstance();
	virtual ~CInfoInstance() = default;

public:
	HRESULT Initialize_Informations(ID3D11Device* pDevice = nullptr, ID3D11DeviceContext* pContext = nullptr);
	void Release_Informations();

public:
#pragma region INFO
	_char m_szMapPath[_MAX_PATH] = "../Bin/Resources/Maps/";
	_char m_szMapName[ENUM_CLASS(LEVEL::END)][_MAX_PATH] = {
		"Level_STATIC",
		"Level_LOADING",
		"Level_BACKUP",
		"Level_LOGO",
		"Level_LOBY",
		"Level_02",
		"Level_03",
		"Level_04",
	};

	const char* const m_szEffectVariation[EFFECT_VARIATION] = {
		/* 00 */	/* 00 */		"SK_ShadowTrap_Circle_0",
		/* 01 */	/* 01 */		"SK_ShadowTrap_Circle_1",
		/* 02 */	/* 02 */		"SK_ShadowTrap_Dagger",
		/* 03 */	/* 03 */		"SK_ShadowTrap_Dash",
		/* 04 */	/* 04 */		"SK_GlowingBrand_Stamp",
		/* 05 */	/* 05 */		"SK_GlowingBrand_Lightning0",
		/* 06 */	/* 06 */		"SK_GlowingBrand_Lightning1",
		/* 07 */	/* 07 */		"SK_GlowingBrand_Lightning2",
		/* 08 */	/* 08 */		"SK_GlowingBrand_Circle",
		/* 09 */	/* 09 */		"SK_GlowingBrand_Smoke",
		/* 10 */	/* 10 */		"SK_Nightmare_Dagger",
		/* 11 */	/* 11 */		"SK_DanceofFury_Trail",
		/* 12 */	/* 12 */		"SK_DanceofFury_Sphere",
		/* 13 */	/* 13 */		"SK_DanceofFury_Trace",
		/* 14 */	/* 14 */		"SK_RageSpear_Wave",
		/* 15 */	/* 15 */		"SK_RageSpear_Screw0",
		/* 16 */	/* 16 */		"SK_RageSpear_Spark",
		/* 17 */	/* 17 */		"SK_SilentSmasher_Trail",
		/* 18 */	/* 18 */		"SK_SilentSmasher_Screw",
		/* 19 */	/* 19 */		"SK_SilentSmasher_Crack",
		/* 20 */	/* 20 */		"SK_EclipseCadenza_Curtain",
		/* 21 */	/* 21 */		"SK_EclipseCadenza_Moon",
		/* 22 */	/* 22 */		"SK_EclipseCadenza_Circle",
		/* 23 */	/* 23 */		"SK_EclipseCadenza_Ring",
		/* 24 */	/* 24 */		"SK_EclipseCadenza_Statue",
		/* 25 */	/* 25 */		"SK_ShadowDot_Trail",
		/* 26 */	/* 26 */		"SK_ShadowDot_Trail_Inner",
		/* 27 */	/* 27 */		"SK_TNT_Cube",
		/* 28 */	/* 28 */		"SK_TNT_Sphere",
		/* 29 */	/* 29 */		"MN_Valtan_Spin_Trail",
		/* 30 */	/* 30 */		"MN_Valtan_StrikeField_Circle_0",
		/* 31 */	/* 31 */		"MN_Valtan_StrikeField_Circle_1", // Flamed
		/* 32 */	/* 32 */		"MN_Valtan_StrikeField_Crash",
		/* 33 */	/* 33 */		"EN_Portal",
		/* 34 */	/* 34 */		"EN_ReviveZone_Circle",
		/* 35 */	/* 35 */		"EN_ReviveZone_Ring",
		/* 36 */	/* 36 */		"EN_ReviveZone_Head",
		/* 37 */	/* 37 */		"MN_Valtan_HammerFall_Circle",
		/* 38 */	/* 38 */		"MN_Valtan_HammerFall_Crash",
		/* 39 */	/* 39 */		"MN_Valtan_HammerFall_Hammer",
		/* 40 */	/* 40 */		"MN_Valtan_HammerFall_Ring",
		/* 41 */	/* 41 */		"SK_Razer",
		/* 42 */	/* 42 */		"EN_HealedCircle",
		/* 43 */	/* 43 */		"MN_Valtan_FirePiller_Circle",
		/* 44 */	/* 44 */		"MN_Valtan_FirePiller_Pillar",
	};

	const char* const m_szParticleVariation[PARTICLE_VARIATION] = {
		/* 00 */	/* 00 */		"BUFF_Fire",
		/* 01 */	/* 01 */		"BUFF_Heal",
		/* 02 */	/* 02 */		"MN_MobSpawner_Particle",
		/* 03 */	/* 03 */		"MN_Zombie_Attacked",
		/* 04 */	/* 04 */		"MN_SKeleton_Attacked",
		/* 05 */	/* 05 */		"SK_Player_Attacked",
		/* 06 */	/* 06 */		"MN_Valtan_BackBoneGas",
		/* 07 */	/* 07 */		"MN_Valtan_BackBoneLight",
		/* 08 */	/* 08 */		"MN_Valtan_FirePillar",
		/* 09 */	/* 09 */		"SK_TNT_Gas",
	};

#pragma endregion
public:
	HRESULT Update(_float fTimeDelta);
	void Change_Level(LEVEL eNextLevel);
	void Push_Cells(vector<CCell*>* Cells);
	_float4* Get_BeforeMousePickedCellPos();
	void PickCells(_fmatrix matWorldInv);

	_bool IsRestartable();
	void Set_RestartPosition(const _char* szRestartTriggerBoxName, LEVEL eRestartLevel);
	const _char* Get_RestartPosition();
	LEVEL Get_RestartLevel();

public: // INFO_PLAYER
	_float				Modify_Stat(_uint iType, _float fVariation = 0.f);
	_float				Get_Stat(_uint iType);
	void				Set_Stat(_uint iType, _float fVariation);
	_uint				Get_SkillSerialCode(_uint iDestSlot);
	HRESULT				Skill_Equip(_uint iSkillSerialCode, _uint iDestSlot);
	HRESULT				Skill_UnEquip(_uint iDestSlot);
	HRESULT				Skill_Initialize(_uint iSkillSerialCode, void* pArg);
	HRESULT				Designate_Slot(_uint iKey, class CSkillIndicator* pSlot);
	HRESULT				Designate_Slot(_uint iIndex, class CInventorySlot* pSlot);
	void				Change_Stance();
	pair<_float, _int>	Get_RageInfo();
	const STANCE*		Get_StancePtr();
	HRESULT				UseSkill(_char cKey);
	HRESULT				Use_SuperCadenza();
	void				Push_Item(class CItem* pItem);
	void				Swap_ItemSlots(_int iSrcIndex, _int iDestIndex);
	void				ReduceRageSkillCoolTime();

public: // INFO_MONSTER
	void Push_PlayerForce(CGameObject* pObject);
	pair<CGameObject*, _float> Get_NearestPlayerForce(_fvector vPosition);

private:
	ID3D11Device*			m_pDevice = { nullptr };
	ID3D11DeviceContext*	m_pContext = { nullptr };

	class CPlayerInfo*		m_pPlayerInfo = { nullptr };
	class CMonsterInfo*		m_pMonsterInfo = { nullptr };
	CGameInstance*			m_pGameInstance = { nullptr };
	_float4					m_vPrevPickedCellPos = { };
	
	vector<CCell*>			m_pCurrentCells = { nullptr };

	_char m_szRestartTriggerBoxName[MAX_PATH] = {};
	_bool m_bRestartable = { false };
	LEVEL m_eLevelRestart = { LEVEL::END };

public:
	virtual void Free() override;
};

NS_END