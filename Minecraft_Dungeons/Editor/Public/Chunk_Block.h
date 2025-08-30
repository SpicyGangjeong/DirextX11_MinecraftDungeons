#pragma once

#include "Editor_Define.h"
#include "GameObject.h"

NS_BEGIN(Engine)
class CModel;
class CShader;
class CVIBuffer_Cube;
NS_END

NS_BEGIN(Editor)

class CChunk_Block final : public CGameObject
{
private:
	CChunk_Block(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CChunk_Block(const CChunk_Block& rhs);
	virtual ~CChunk_Block() = default;

public:
	void Set_Info( vector<BLOCKINFO>& infos);
	HRESULT CheckInstanceCapacity(_uint iNeed);
	HRESULT UpdateInstanceBuffer(const vector<INSTANCEBLOCK>& data);
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
public:
	HRESULT SaveAsBinary(HANDLE hFile, DWORD& dwByte);
	HRESULT LoadAsBinary(HANDLE hFile, DWORD& dwByte);


private:
	vector<BLOCKINFO>	m_Info = {};
	CShader*			m_pShaderCom = { nullptr };
	CVIBuffer_Cube*		m_pVIBufferCom = { nullptr };
	CTexture*			m_pTextureCom = { nullptr };
	ID3D11Buffer*		m_pInstanceBuffer = { nullptr };

	_uint m_InstanceCapacity = { 0 };
	

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual HRESULT Ready_Components(void* pArg) override;
	virtual HRESULT Bind_ShaderResources() override;

public:
	static CChunk_Block* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END