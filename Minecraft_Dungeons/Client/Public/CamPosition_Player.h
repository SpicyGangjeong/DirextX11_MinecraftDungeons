#pragma once

#include "CamPosition.h"

NS_BEGIN(Client)

class CCamPosition_Player : public CCamPosition
{
public:
	typedef struct tagCamPosition_Player : public CCamPosition::CAMERAPOSITION_DESC
	{
		pair< const _float4x4*, const _float4x4*> pSocketMatrices = {  };
		const STANCE* pStance = { nullptr };
	}CAMERAPOSITION_PLAYER_DESC;
private:
	CCamPosition_Player(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CCamPosition_Player(const CCamPosition_Player& rhs);
	virtual ~CCamPosition_Player() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_Components(void* pArg);

private:
	pair<const _float4x4*, const _float4x4*> m_pSocketMatrices = {  };
	const STANCE* m_pStance = { nullptr };

public:
	static CCamPosition_Player* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CCamPosition_Player* Clone(void* pArg, class CGameObject* pOWner) override;
	virtual void Free() override;

	// CPartObject을(를) 통해 상속됨
	HRESULT Bind_ShaderResources() override;
	void Describe_Entity() override;
};

NS_END