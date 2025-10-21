#pragma once
#include "Editor_Define.h"
#include "GameObject.h"

NS_BEGIN(Editor)

class CParticleDummyObject final : public CGameObject
{
protected:
	CParticleDummyObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CParticleDummyObject(const CParticleDummyObject& rhs);
	virtual ~CParticleDummyObject() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

	HRESULT SaveAsBinary(HANDLE hFile, DWORD& dwByte);
	HRESULT LoadAsBinary(HANDLE hFile, DWORD& dwByte);


protected:
	CShader* m_pShaderCom = { nullptr };
	PARTICLE_DESC m_Desc = {};

protected:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Bind_ShaderResources() override;
	HRESULT Ready_Components(void* pArg);

public:
	static CParticleDummyObject* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CParticleDummyObject* Clone(void* pArg, CGameObject* pOwner);
	virtual void Free();

	// CGameObject을(를) 통해 상속됨
	void Describe_Entity() override;
};

NS_END