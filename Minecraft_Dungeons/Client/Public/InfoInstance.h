#pragma once
#include "Client_Define.h"
#include "Base.h"

NS_BEGIN(Client)
class CPlayerInfo;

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
	HRESULT Update(_float fTimeDelta);
	void Change_Level();

public: // INFO_PLAYER
	HRESULT Skill_Equip(_uint iSkillSerialCode, _uint iDestSlot);
	HRESULT Skill_UnEquip(_uint iDestSlot);
	HRESULT Designate_Slot(_uint iKey, class CSkillIndicator* pSlot);
	HRESULT Designate_Slot(_uint iIndex, class CInventorySlot* pSlot);
	void Change_Stance();
	_int Get_Stance();
	pair<_float, _int> Get_RageInfo();
	void Add_Rage(_float fAmount);
private:
	ID3D11Device* m_pDevice = { nullptr };
	ID3D11DeviceContext* m_pContext = { nullptr };
	CPlayerInfo* m_pPlayerInfo = { nullptr };

public:
	virtual void Free() override;
};

NS_END