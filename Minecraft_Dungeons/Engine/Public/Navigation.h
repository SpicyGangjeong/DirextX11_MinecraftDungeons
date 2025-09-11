#pragma once

#include "Component.h"

NS_BEGIN(Engine)

class ENGINE_DLL CNavigation final : public CComponent
{
public:
	typedef struct tagNavigaionDesc
	{
		_int				iCurrentCellIndex = { -1 };
	}NAVIGATION_DESC;
private:
	CNavigation(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CNavigation(const CNavigation& rhs);
	virtual ~CNavigation() = default;

public:
	virtual HRESULT Initialize_Prototype(const _tchar* pNavigationDataFiles);
	virtual HRESULT Initialize(void* pArg);
	void Update(_fmatrix WorldMatrix);

	_bool isMove(_fvector vPosition);
	void Compute_Height(class CTransform* pTransform);
#ifdef EDITOR_PROJECT
	vector<class CCell*>* Get_AccessCells();
#endif // EDITOR_PROJECT
#ifdef _DEBUG
public:
	HRESULT Render();
#endif

private:
	_int							m_iCurrentCellIndex = { -1 };
	vector<class CCell*>			m_Cells;
	static _float4x4				m_WorldMatrix;

#ifdef _DEBUG
private:
	class CShader* m_pShader = { nullptr };
#endif

private:
	void SetUp_Neighbors();

public:
	static CNavigation* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const _tchar* pNavigationDataFiles = nullptr);
	virtual CComponent* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;

	void Describe_Entity() override;
};

NS_END