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