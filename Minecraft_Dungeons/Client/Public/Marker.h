#pragma once
#include "Client_Define.h"
#include "Base.h"

NS_BEGIN(Engine)
class CGameInstance;
class CCell;
NS_END
NS_BEGIN(Client)

class CMarker final : public CBase
{
	enum class MONSTER_DESC{
		SKELECTON,
		ZOMBIE,
		VALTAN,
		REDSTONEMONSTROSITY,
	};
private:
	CMarker();
	virtual ~CMarker() = default;

public:
	HRESULT ParseToObject(vector<CCell*>*	pCells);
	const MARKER_DESC* Get_MarkerDesc();
	HRESULT LoadAsBinary(HANDLE hFile, DWORD& dwByte);

private:
	MARKER_DESC		m_Desc = {};
	CGameInstance* m_pGameInstance = { nullptr };

private:
	HRESULT GenerateMonsters(vector<CCell*>* pCells);
	HRESULT GenerateProps(vector<CCell*>* pCells);
	HRESULT GeneratePlayer(vector<CCell*>* pCells);
	HRESULT GeneratePortal(vector<CCell*>* pCells);
	HRESULT GenerateCamera(vector<CCell*>* pCells);

public:
	static CMarker* Create();
	virtual void Free() override;
};

NS_END