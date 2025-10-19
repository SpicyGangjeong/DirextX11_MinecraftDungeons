#pragma once

#include "Editor_Define.h"
#include "PartObject.h"

NS_BEGIN(Engine)
class CModel;
class CShader;
class CVIBuffer_Cube;
NS_END

NS_BEGIN(Editor)

class CChunk_Block final : public CPartObject
{
public:
	typedef struct tagChunkBlockDesc : public CPartObject::PARTOBJECT_DESC
	{
		vector<BLOCKINFO> vBlockContainer = {};
	}CHUNKBLOCK_DESC;
private:
	CChunk_Block(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CChunk_Block(const CChunk_Block& rhs);
	virtual ~CChunk_Block() = default;

public:
	void Set_ParentTransform(class CTransform* pTransform);
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual HRESULT Render_Shadow() override;
	void Toggle_Visible() { m_bRender = !m_bRender; }
public:
	HRESULT SaveAsBinary(HANDLE hFile, DWORD& dwByte);
	DWORD	Get_ByteSize();
	HRESULT LoadAsBinary(HANDLE hFile, DWORD& dwByte);
	void	Fill_BlockMap(map<_uint, _uint>* BlockMap);


private:
	vector<BLOCKINFO>	m_Info = {};
	CShader*			m_pShaderCom = { nullptr };
	CVIBuffer_Cube*		m_pVIBufferCom = { nullptr };
	CTexture*			m_pTextureCom = { nullptr };
	ID3D11Buffer*		m_pBlocksBuffer = { nullptr };

	_bool m_bRender = { true };
	_uint m_BlockCapacity = { 0 };
	

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual HRESULT Ready_Components(void* pArg) override;
	virtual HRESULT Bind_ShaderResources() override;
	HRESULT Ready_BlockMap();

public:
	static CChunk_Block* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END