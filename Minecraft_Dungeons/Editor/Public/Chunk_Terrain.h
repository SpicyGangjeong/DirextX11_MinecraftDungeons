#pragma once

#include "Editor_Define.h"
#include "PartObject.h"

NS_BEGIN(Engine)
class CVIBuffer_ChunkTerrain;
class CTexture;
class CShader;
NS_END

NS_BEGIN(Editor)

class CChunk_Terrain final : public CPartObject
{
public:
	typedef struct tagChunkTerrainDesc : public CPartObject::PARTOBJECT_DESC
	{
		_float fY = { 0.f };
	}CHUNKTERRAIN_DESC;
private:
	CChunk_Terrain(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CChunk_Terrain(const CChunk_Terrain& rhs);
	virtual ~CChunk_Terrain() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	HRESULT SaveAsBinary(HANDLE hFile, DWORD& dwByte);
	DWORD	Get_ByteSize();
	HRESULT LoadAsBinary(HANDLE hFile, DWORD& dwByte);
	HRESULT PickingNearest(_float3& vOut);
	void Toggle_Visible() { m_bRender = !m_bRender; }
	void Set_ParentTransform(class CTransform* pTransform);

	CVIBuffer_ChunkTerrain* m_pVIBufferCom = { nullptr };
private:
	CTexture* m_pTextureCom = { nullptr };
	CShader* m_pShaderCom = { nullptr };
	_bool	m_bRender = { true };

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual HRESULT Ready_Components(void* pArg) override;
	virtual HRESULT Bind_ShaderResources() override;

public:
	static CChunk_Terrain* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CChunk_Terrain* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END