#pragma once

#include "Client_Define.h"
#include "PartObject.h"

NS_BEGIN(Engine)
NS_END

NS_BEGIN(Client)

class CBody_CapturePart final : public CPartObject
{
public:
	typedef struct tagBody_CapturePart_Desc : public CPartObject::PARTOBJECT_DESC
	{
		vector<class CMesh*>* pMeshes = { nullptr };
		const size_t* pParentState = { nullptr };
		const STANCE* pStance = { nullptr };
		MODEL eType = {};
		_float fCaptureLifeTime = {};
	}Body_CapturePart_DESC;
private:
	CBody_CapturePart(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CBody_CapturePart(const CBody_CapturePart& rhs);
	virtual ~CBody_CapturePart() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

	virtual HRESULT Capture_Model(_float fTimeDelta, CModel* pModel, const _float4x4* matCombinedTransform);
	virtual void Set_Renderable();
private:
	ID3D11ShaderResourceView*	m_pSRV = { nullptr };
	CModel_Capture*				m_pModelCom = { nullptr };
	CShader*					m_pShaderCom = { nullptr };

	_bool						m_bIsRenderable = { false };

private:
	const size_t* m_pParentState = { nullptr };
	const STANCE* m_pStance = { nullptr };

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_Components(void* pArg);
	HRESULT Bind_ShaderResources();

public:
	static CBody_CapturePart* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CBody_CapturePart* Clone(void* pArg, class CGameObject* pOWner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END