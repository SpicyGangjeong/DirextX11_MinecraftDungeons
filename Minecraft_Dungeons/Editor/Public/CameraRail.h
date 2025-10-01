#pragma once

#include "Editor_Define.h"

#include "GameObject.h"

NS_BEGIN(Engine)
class CModel;
class CShader;
NS_END
NS_BEGIN(Editor)

class CCameraRail final : public CGameObject
{
private:
	CCameraRail(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CCameraRail(const CCameraRail& rhs);
	virtual ~CCameraRail() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

	HRESULT SaveAsBinary(HANDLE hFile, DWORD& dwByte);
	HRESULT LoadAsBinary(HANDLE hFile, DWORD& dwByte);
private:
	CModel* m_pModelCom = { nullptr };
	CShader* m_pShaderCom = { nullptr };

	CCameraRail* m_pNextRail = { nullptr };
	CCameraRail* m_pBeforeRail = { nullptr };
private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual HRESULT Ready_Components(void* pArg) override;
	virtual HRESULT Bind_ShaderResources() override;

public:
	static CCameraRail* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};


NS_END