#pragma once

#include "Editor_Define.h"

#include "PartObject.h"

NS_BEGIN(Engine)
class CTexture;
class CShader;
NS_END

NS_BEGIN(Editor)

class CChunk_Boundary final : public CPartObject
{
public:
	typedef struct tagChunkVIBuffer : public CPartObject::PARTOBJECT_DESC
	{
		_uint m_iWidthX = {};
		_uint m_iWidthY = {};
		_uint m_iWidthZ = {};
	}CHUNKVIBUFFER_DESC;
private:
	CChunk_Boundary(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CChunk_Boundary(const CChunk_Boundary& rhs);
	virtual ~CChunk_Boundary() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	HRESULT IsPicked();
	HRESULT SaveAsBinary(HANDLE hFile, DWORD& dwByte);
	HRESULT LoadAsBinary(HANDLE hFile, DWORD& dwByte);

private:
	class CVIBuffer_Cube* m_pVIBufferCom = { nullptr };
	class CShader* m_pShaderCom = { nullptr };

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual HRESULT Ready_Components(void* pArg) override;
	virtual HRESULT Bind_ShaderResources() override;

public:
	static CChunk_Boundary* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CChunk_Boundary* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END