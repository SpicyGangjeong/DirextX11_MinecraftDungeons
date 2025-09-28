#pragma once
#include "Client_Define.h"
#include "CamPosition.h"

NS_BEGIN(Client)

class CCamPosition_Hangger final : public CCamPosition
{
public:
	typedef struct tagCamPosition_Hangger : public CCamPosition::CAMERAPOSITION_DESC
	{
		_float4x4* pFixedPosition = { nullptr };
	}CAMERAPOSITION_HANGGER_DESC;
private:
	CCamPosition_Hangger(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CCamPosition_Hangger(const CCamPosition_Hangger& rhs);
	virtual ~CCamPosition_Hangger() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_Components(void* pArg);

public:
	static CCamPosition_Hangger* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CCamPosition_Hangger* Clone(void* pArg, class CGameObject* pOWner) override;
	virtual void Free() override;

	// CPartObject을(를) 통해 상속됨
	HRESULT Bind_ShaderResources() override;
	void Describe_Entity() override;
};

NS_END