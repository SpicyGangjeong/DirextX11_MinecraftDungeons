#pragma once

#include "Editor_Define.h"
#include "GameObject.h"

NS_BEGIN(Engine)
class CModel;
class CShader;
NS_END

NS_BEGIN(Editor)

class CImmotileObjects final : public CGameObject
{
public:
	typedef struct tagImmotileDesc {
		_uint istrLength;
		_string strModelDesc;
		_uint iAdditionalByteSize;
		void* pArg;
	}IMMOTILE_DESC;
private:
	CImmotileObjects(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CImmotileObjects(const CImmotileObjects& rhs);
	virtual ~CImmotileObjects() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	_string	m_strDescName = {};
	CModel* m_pModelCom = { nullptr };
	CShader* m_pShaderCom = { nullptr };

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual HRESULT Ready_Components(void* pArg) override;
	virtual HRESULT Bind_ShaderResources() override;

public:
	static CImmotileObjects* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END