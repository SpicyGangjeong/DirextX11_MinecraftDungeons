#pragma once

#include "Editor_Define.h"
#include "GameObject.h"

NS_BEGIN(Engine)
class CModel;
class CShader;
NS_END

NS_BEGIN(Editor)

class CGroup_Block final : public CGameObject
{
private:
	CGroup_Block(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CGroup_Block(const CGroup_Block& rhs);
	virtual ~CGroup_Block() = default;

public:
	bool EnsureInstanceCapacity(UINT needed);
	bool UpdateInstanceBuffer(const std::vector<INSTANCEBLOCK>& data);
	void Make_InstanceBuffer();
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

	vector<BLOCKINFO> m_Info = {};

private:
	CShader* m_pShaderCom = { nullptr };
	CTexture* m_pTextureCom = { nullptr };
	ID3D11Buffer* m_pInstanceBuffer = { nullptr };
	ID3D11Buffer* m_pVertexBuffer = { nullptr };
	ID3D11Buffer* m_pIndexBuffer = { nullptr };
	D3D11_BUFFER_DESC m_InstanceDesc = {};
	UINT m_InstanceCapacity = { 0 };
	_int m_iVertexCount = {};
	_int m_iInstanceCount = {};
	

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual HRESULT Ready_Components(void* pArg) override;
	virtual HRESULT Bind_ShaderResources() override;

public:
	static CGroup_Block* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END