#pragma once

#include "CamPosition.h"

NS_BEGIN(Client)

class CCamPosition_Valtan : public CCamPosition
{
public:
	typedef struct tagCamPosition_Valtan : public CCamPosition::CAMERAPOSITION_DESC
	{
		const _float4x4* pSocketMatrix = { nullptr };
	}CAMERAPOSITION_VALTAN_DESC;
private:
	CCamPosition_Valtan(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CCamPosition_Valtan(const CCamPosition_Valtan& rhs);
	virtual ~CCamPosition_Valtan() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_Components(void* pArg);
	HRESULT Bind_ShaderResources() override;
	void Describe_Entity() override;

private:
	const _float4x4* pSocketMatrix = { nullptr };

public:
	static CCamPosition_Valtan* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CCamPosition_Valtan* Clone(void* pArg, class CGameObject* pOWner) override;
	virtual void Free() override;

};

NS_END