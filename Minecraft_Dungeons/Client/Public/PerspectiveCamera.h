#pragma once

#include "Client_Define.h"
#include "Camera.h"

NS_BEGIN(Engine)
class CShader;
NS_END

NS_BEGIN(Client)

class CPerspectiveCamera final : public CCamera
{
private:
	CPerspectiveCamera(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CPerspectiveCamera(const CPerspectiveCamera& rhs);
	virtual ~CPerspectiveCamera() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	CShader* m_pShaderCom = { nullptr };

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual HRESULT Ready_Components(void* pArg) override;
	virtual HRESULT Bind_ShaderResources() override;

public:
	static CPerspectiveCamera* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END