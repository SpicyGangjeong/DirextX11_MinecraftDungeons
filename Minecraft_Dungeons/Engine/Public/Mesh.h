#pragma once

#include "VIBuffer.h"

NS_BEGIN(Engine)

class ENGINE_DLL CMesh final : public CVIBuffer
{
private:
	CMesh(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CMesh(const CMesh& rhs);
	virtual ~CMesh() = default;

public:
	_uint Get_MaterialIndex() const {
		return m_iMaterialIndex;
	}

#ifdef ASSIMP_IMPORT
private:
	virtual HRESULT Initialize_Prototype(MODEL eType, const aiMesh* pAIMesh, _fmatrix& PreTransformMatrix);
	HRESULT Ready_VertexBuffer_For_NonAnim(const aiMesh* pAIMesh, _fmatrix PreTransformMatrix);
	HRESULT Ready_VertexBuffer_For_Anim(const aiMesh* pAIMesh);
public:
	static CMesh* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, MODEL eType, const aiMesh* pAIMesh, _fmatrix& PreTransformMatrix);
	HRESULT SaveAsBinary(HANDLE hFile, DWORD& dwByte);
#endif // ASSIMP_IMPORT

private:
	virtual HRESULT Initialize_Prototype(HANDLE hFile, DWORD& dwByte);
	HRESULT Ready_VertexBuffer_For_NonAnim(HANDLE hFile, DWORD& dwByte);
	HRESULT Ready_VertexBuffer_For_Anim(HANDLE hFile, DWORD& dwByte);
	virtual HRESULT Initialize(void* pArg) override;

private:
	_uint	m_iMaterialIndex = {};
	_uint	m_iNumBones = { };

public:
	static CMesh* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, HANDLE hFile, DWORD& dwByte);
	virtual CComponent* Clone(void* pArg, class CGameObject* pOwner = nullptr) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END