#pragma once
#include "Client_Define.h"
#include "Base.h"

NS_BEGIN(Client)

class CMarker final : public CBase
{
private:
	CMarker();
	virtual ~CMarker() = default;

public:
	HRESULT ParseToObject();
	const MARKER_DESC* Get_MarkerDesc();
	HRESULT LoadAsBinary(HANDLE hFile, DWORD& dwByte);

private:
	MARKER_DESC		m_Desc = {};
	HRESULT GenerateMonsters();
	HRESULT GenerateProps();
	HRESULT GeneratePlayer();
	HRESULT GenerateCamera();

public:
	static CMarker* Create();
	virtual void Free() override;
};

NS_END