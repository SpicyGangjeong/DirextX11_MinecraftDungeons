#pragma once

#include "Editor_Define.h"

#include "GameObject.h"

NS_BEGIN(Editor)

class CChunk final : public CGameObject
{
public:
	typedef struct tagChunkDesc : public CTransform::TRANSFORM_DESC{
		class CChunk_Block* pBlocks = { nullptr };
		class CChunk_Terrain* pTerrain = { nullptr };
		_float4 vPosition = {};
		_string m_strPathWithID = {};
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

private:
	_uint m_iWidthX = {};
	_uint m_iWidthY = {};
	_uint m_iWidthZ = {};
	class CChunk_Block* m_pBlocks = { nullptr };
	class CChunk_Terrain* m_pTerrain = { nullptr };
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