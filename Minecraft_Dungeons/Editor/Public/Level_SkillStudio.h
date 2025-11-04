#pragma once

#include "Editor_Define.h"
#include "Level.h"

NS_BEGIN(Engine)
class CEffectGroup;
NS_END

NS_BEGIN(Editor)

class CLevel_SkillStudio final : public CLevel
{
private:
	CLevel_SkillStudio(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID);
	virtual ~CLevel_SkillStudio() = default;

public:
	virtual void Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	_bool	m_bOpenLoadMenu = { false };
	_bool	m_bOpenSaveMenu = { false };
	_bool	m_bWelcome = { true };
	_bool	m_bReadyToCreate = { true };
	_int	m_iSelectedSkill = { 0 };
	const char* const m_szSkillNames[EFFECT_GROUP_VARIATION] = {
		/* 00 */ "ShadowTrap",
		/* 01 */ "GlowingBrand",
		/* 02 */ "Nightmare",
		/* 03 */ "DanceofFury",
		/* 04 */ "RageSpear",
		/* 05 */ "SilentSmasher",
		/* 06 */ "Eclipse_Cadenza",
		/* 07 */ "ShadowDot",
		/* 08 */ "TNT",
		/* 09 */ "Valtan_Spin",
		/* 10 */ "Valtan_Strike_Field",
		/* 11 */ "Portal",
		/* 12 */ "ReviveZone",
		/* 13 */ "Valtan_HammerFall",
		/* 14 */ "Razer",
		/* 15 */ "Flamed",
		/* 16 */ "Healed",
		/* 17 */ "MobSpawner_Spark",
		/* 18 */ "Zombie_Attacked",
		/* 19 */ "Skeleton_Attacked",
		/* 20 */ "Player_Attacked",
		/* 21 */ "Valtan_Backbone_Gas",
		/* 22 */ "Valtan_AttSpin_First",
		/* 23 */ "Fire_Block",
		/* 24 */ "Valtan_FirePillar",
	};

	CEffectGroup* m_pEffect = { nullptr };
	_float m_fMaximumLifeTime = 4.f;
	_float m_fAnimDuration = 4.f;

private:
	virtual HRESULT Initialize() override;
	void	Ready_Lights();
	HRESULT Ready_Layer_BackGround(const _wstring& strLayerTag);
	HRESULT Ready_Layer_Camera(const _wstring& strLayerTag);

private:
	HRESULT Create_Effect();
	void	Render_LoadOption();
public:
	static CLevel_SkillStudio* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID);
	virtual void Free() override;
};

NS_END