#pragma once

#include "VIBuffer.h"

NS_BEGIN(Engine)

class ENGINE_DLL CVIBuffer_ChunkTerrain final : public CVIBuffer
{
public:
	struct VIBuffer_ChunkTerrain_Desc {
		vector<_ubyte>& byteValues;
		_uint			iNumVerticesX = {};
		_uint			iNumVerticesY = {};
		_uint			iNumVerticesZ = {};
	};
private:
	CVIBuffer_ChunkTerrain(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CVIBuffer_ChunkTerrain(const CVIBuffer_ChunkTerrain& rhs);
	virtual ~CVIBuffer_ChunkTerrain() = default;

public:
	HRESULT SaveAsBinary(HANDLE hFile, DWORD& dwByte);
	DWORD	Get_ByteSize();
	HRESULT LoadAsBinary(HANDLE hFile, DWORD& dwByte);
	HRESULT Picking_list(_matrix* pWorldMatrix, list<_float3>& vOut);
private:
	virtual HRESULT Initialize_Prototype();
	virtual HRESULT Initialize(void* pArg) override;

	vector<_ubyte>	m_targetValue = {};
private:
	_uint			m_iNumVerticesX = {};
	_uint			m_iNumVerticesY = {};
	_uint			m_iNumVerticesZ = {};

public:
	static CVIBuffer_ChunkTerrain* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CComponent* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END