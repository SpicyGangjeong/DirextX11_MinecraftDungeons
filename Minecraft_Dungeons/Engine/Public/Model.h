#pragma once

#include "Component.h"

NS_BEGIN(Engine)

struct ENGINE_DLL MODEL_DESC {
	vector<class CMesh*>*		pMeshes = { nullptr };
	vector<class CMaterial*>*	pMaterials = { nullptr };
	vector<class CBone*>*		pBones = { nullptr };
	MODEL eType = {};
	_float4x4 PreTransformMatrix = {};
};

class ENGINE_DLL CModel final : public CComponent
{
private:
	CModel(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CModel(const CModel& rhs);
	virtual ~CModel() = default;

public:
	_uint Get_NumMeshes() const {
		return m_iNumMeshes;
	}

public:
	HRESULT Bind_Material(_uint iMeshIndex, class CShader* pShader, const _char* pConstantName, _uint iType, _uint iTextureIndex);
	void Play_Animation(_float fTimeDelta);
	virtual HRESULT Render(_uint iMeshIndex);

private:
	MODEL					m_eType = {};
	_float4x4				m_PreTransformMatrix = {};

	_uint					m_iNumMeshes = {};
	vector<class CMesh*>	m_Meshes;

	_uint						m_iNumMaterials = {};
	vector<class CMaterial*>	m_Materials;

	vector<class CBone*>		m_Bones;
private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;


public:
	static CModel* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CComponent* Clone(void* pArg, class CGameObject* pOwner = nullptr);
	virtual void Free(); public:
	void Describe_Entity() override;
};

NS_END