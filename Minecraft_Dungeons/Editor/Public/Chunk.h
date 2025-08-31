#pragma once

#include "Editor_Define.h"

#include "GameObject.h"

NS_BEGIN(Engine)
class CShader;
class CVIBuffer_Cube;
NS_END

NS_BEGIN(Editor)

class CChunk final : public CGameObject
{
public:
	typedef struct tagChunkDesc : public CTransform::TRANSFORM_DESC{
		class CChunk_Block* pBlocks = { nullptr };
		class CChunk_Terrain* m_pTerrain_Walkable = { nullptr };
		class CChunk_Terrain* m_pTerrain_Height = { nullptr };
		_float4 vPosition = {};
		_float3 vScale = {};
		_string strPathWithID = {};
	}CHUNK_DESC;
private:
	CChunk(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CChunk(const CChunk& rhs);
	virtual ~CChunk() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	void Move(_fvector fvMovement);
	void Rotate(_float fRadian);
	HRESULT IsPicked();
	HRESULT GenerateProp(class CMarker* pMarker, class CMarker** pOut);
	HRESULT SaveAsBinary(HANDLE hFile, DWORD& dwByte);
	HRESULT LoadAsBinary(HANDLE hFile, DWORD& dwByte);

private:
	_uint m_iWidthX = {};
	_uint m_iWidthY = {};
	_uint m_iWidthZ = {};
	class CChunk_Block*		m_pBlocks = { nullptr };
	class CChunk_Terrain*	m_pTerrain_Height = { nullptr };
	class CChunk_Terrain*	m_pTerrain_Walkable = { nullptr };
	class CVIBuffer_Cube*	m_pVIBufferCom = { nullptr };
	class CShader*			m_pShaderCom = { nullptr };
	list<class CMarker*>	m_pMarkers = {};

	_string m_strPathWithID = {};
private:
	virtual HRESULT Initialize_Prototype();
	virtual HRESULT Initialize(void* pArg);
	virtual HRESULT Ready_Components(void* pArg) override;
	HRESULT Bind_ShaderResources() override;

public:
	static CChunk* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END