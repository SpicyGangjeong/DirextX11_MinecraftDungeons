#pragma once
#include "Client_Define.h"
#include "GameInstance.h"

NS_BEGIN(Engine)
class CGameInstance;
class CCell;
NS_END

NS_BEGIN(Client)
class CTriggerBox;

class CMarker final : public CBase
{
	enum class MONSTER_DESC{
		SKELECTON,
		ZOMBIE,
		VALTAN,
		MOBSPAWNER,
		REDSTONEMONSTROSITY,
	};

public:
	typedef struct tagMarker_Desc : public CNavigation::NAVIGATION_DESC {
		_float3		vScale = { };
		_float3		vTranslation = { };
		_float3		vRotationRPYVector = { }; //RPY
	}MARKER_PARSE_DESC;
private:
	CMarker();
	virtual ~CMarker() = default;

public:
	HRESULT Ready(vector<CCell*>* pCells, const vector<CTriggerBox*>* pTriggerBoxes);
	const MARKER_DESC* Get_MarkerDesc();
	HRESULT LoadAsBinary(HANDLE hFile, DWORD& dwByte);
	HRESULT CreateMonster(_fvector& vTranslation, vector<CCell*>* pCells, _int iCellIndex, _int iUnitDescribe);
	_bool Compare_UnitCode(_int iCode);
	_string Get_ActiveEventName();

private:
	MARKER_DESC			m_Desc = {};
	CGameInstance*		m_pGameInstance = { nullptr };
	CGameObject*		m_pBindedObject = { nullptr };
	vector<CCell*>*		m_pCells = { nullptr };
	_bool				m_bParsed = { false };

private:
	HRESULT ParseToObject(const _float4x4* pTriggerredWorldMatrix);

	HRESULT GenerateMonsters();
	HRESULT GenerateProps();
	HRESULT GeneratePlayer();
	HRESULT GeneratePortal();
	HRESULT GenerateCamera(const _float4x4* pTriggerredWorldMatrix);
	void Create_Effect();

public:
	static CMarker* Create();
	virtual void Free() override;
};

NS_END