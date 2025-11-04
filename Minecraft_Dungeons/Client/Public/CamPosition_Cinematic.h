#pragma once
#include "Client_Define.h"
#include "CamPosition.h"

NS_BEGIN(Client)

class CCamPosition_Cinematic final : public CCamPosition
{
public:
	typedef struct tagCamPosition_Cinematic
	{
		_float4x4*	StartTargetMatrix = { nullptr };
		_float4x4*	NextTargetMatrix = { nullptr };
		_float		fMaxAccumulateTime = { 0.f };
	}CAMERAPOSITION_CINEMATIC_DESC;
private:
	CCamPosition_Cinematic(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CCamPosition_Cinematic(const CCamPosition_Cinematic& rhs);
	virtual ~CCamPosition_Cinematic() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	void Set_NextTargetMatrix(CAMERAPOSITION_CINEMATIC_DESC& Desc);
	const _float4x4* Get_CurrentTargetMatrix() const { return &m_TargetMatrix; }
	_bool IsFinishedLerp();

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_Components(void* pArg);
	
private:
	_bool		m_bLerp = { false };
	_float4x4	m_OriginMatrix = {};
	_float4x4	m_TargetMatrix = {};
	_float		m_fCurrentAccumultatedTime = {};
	_float		m_fMaxAccumulateTime = {};
public:
	static CCamPosition_Cinematic* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CCamPosition_Cinematic* Clone(void* pArg, class CGameObject* pOWner) override;
	virtual void Free() override;

	// CPartObject을(를) 통해 상속됨
	HRESULT Bind_ShaderResources() override;
	void Describe_Entity() override;
};

NS_END