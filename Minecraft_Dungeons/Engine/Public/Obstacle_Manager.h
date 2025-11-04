#pragma once
#include "Base.h"

NS_BEGIN(Engine)

class CObstacle_Manager final : public CBase
{
private:
	CObstacle_Manager();
	virtual ~CObstacle_Manager() = default;
public:
	HRESULT Register_Region(_float2 vCurrentPos, _float vRadius);
	HRESULT IsMove(_fvector vCurrentPos, _fvector vCurrentDir, _float fRadius, _vector& vCorrectDir);
	void Refresh_Region();

private:
	vector<pair<_float2, _float>> m_Obstacles = {};
private:
	HRESULT Initialize();
	_bool Compare(const _fvector & vA, const _fvector & vB, _float fRadiusA, _float fRadiusB) const;

public:
	static CObstacle_Manager* Create();
	virtual void Free()override;
};

NS_END