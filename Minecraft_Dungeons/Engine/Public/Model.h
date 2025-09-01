#pragma once

#include "Component.h"

NS_BEGIN(Engine)

class ENGINE_DLL CModel final : public CComponent
{
private:
	CModel(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CModel(const CModel& rhs);
	virtual ~CModel() = default;

public:
	static _int Get_BoneIndex(vector<class CBone*> Bones, const _char* pBoneName);
	_uint Get_NumMeshes() const {
		return m_iNumMeshes;
	}
	MODEL Get_Type() {
		return m_eType;
	}
	void Set_AnimationIndex(_int iAnimationIndex) {
		m_iCurrentAnimIndex = iAnimationIndex;
	}

public:
	HRESULT Bind_Material(_uint iMeshIndex, class CShader* pShader, const _char* pConstantName, _uint iType, _uint iTextureIndex);
	HRESULT Bind_BoneMatrices(_uint iMeshIndex, class CShader* pShader, const _char* pConstantName);
	void Play_Animation(_float fTimeDelta);
	virtual HRESULT Render(_uint iMeshIndex);
	virtual HRESULT Render_Indexed(_uint iMeshIndex, _uint IndexCount, _uint StartIndexLocation, _uint BaseVertexLocation);

private:
	MODEL					m_eType = {};
	_float4x4				m_PreTransformMatrix = {};

	_uint					m_iNumMeshes = {};
	vector<class CMesh*>	m_Meshes;

	_uint						m_iNumMaterials = {};
	vector<class CMaterial*>	m_Materials;

	vector<class CBone*>		m_Bones;

	_int						m_iCurrentAnimIndex = { -1 };
	_uint						m_iNumAnimations = {};
	vector<class CAnimation*>	m_Animations;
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