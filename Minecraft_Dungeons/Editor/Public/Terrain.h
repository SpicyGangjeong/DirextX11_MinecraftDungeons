#pragma once

#include "Editor_Define.h"
#include "GameObject.h"

NS_BEGIN(Engine)
class CCell;
class CNavigation;
NS_END

NS_BEGIN(Editor)

class CTerrain final : public CGameObject
{
public:
	typedef struct tagTerrainDesc {
		vector<CCell*>* pCells = { nullptr };
	}TERRAIN_DESC;
private:
	CTerrain(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CTerrain(const CTerrain& rhs);
	virtual ~CTerrain() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	HRESULT IsPicked(_int& iHittedCellIndex, _float3& vHittedCellPos);
	void Change_PrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY eType = D3D_PRIMITIVE_TOPOLOGY_LINELIST);


private:
	vector<CCell*>* m_pCells = {};
	CNavigation* m_pNavigationCom = { nullptr };

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual HRESULT Ready_Components(void* pArg) override;
	virtual HRESULT Bind_ShaderResources() override;

public:
	static CTerrain* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END