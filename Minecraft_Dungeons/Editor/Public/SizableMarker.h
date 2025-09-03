#pragma once

#include "Editor_Define.h"

#include "GameObject.h"

NS_BEGIN(Engine)
class CModel;
class CShader;
NS_END

NS_BEGIN(Editor)

class CSizableMarker final : public CGameObject
{
private:
	CSizableMarker(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CSizableMarker(const CSizableMarker& rhs);
	virtual ~CSizableMarker() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	CModel* m_pModelCom = { nullptr };
	CShader* m_pShaderCom = { nullptr };

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_Components(void* pArg);
	HRESULT Bind_ShaderResources() override;

public:
	static CSizableMarker* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CSizableMarker* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;

	void Describe_Entity() override;
};

NS_END