#pragma once

#include "Client_Define.h"

#include "ContainerObject.h"

NS_BEGIN(Client)

class CChunk final : public CContainerObject
{
public:
	typedef struct tagChunkDesc{
		HANDLE hFile;
		DWORD* dwByte;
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
	virtual HRESULT Render_Shadow() override;
	const _char* Get_ChunkPath();

	HRESULT LoadPartObjectsAsBinary(HANDLE hFile, DWORD& dwByte);

	void Move(_fvector fvMovement);
	void Rotate(_float fRadian);
private:
	class CChunk_Block* m_pBlocks = { nullptr };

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