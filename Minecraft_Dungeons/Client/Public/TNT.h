#pragma once
#include "Client_Define.h"
#include "GameObject.h"

NS_BEGIN(Client)
class CTNT final :public CGameObject
{
public:
	typedef struct tagTNT_Desc {
		_float3 vDeltaDirection = {};
		CNavigation::NAVIGATION_DESC Desc = {};
	}TNT_DESC;
private:
	CTNT(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CTNT(const CTNT& rhs);
	virtual ~CTNT() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual HRESULT Render_Blur() override;
	void Throw(_float3 vDeltaDirection, _uint iCurrentCell, vector<class CCell*>* pCells);

private:
	CModel*			m_pModelCom = { nullptr };
	CShader*		m_pShaderCom = { nullptr };
	CNavigation*	m_pNavigationCom = { nullptr };
	ID3D11ShaderResourceView* m_pSRV = { nullptr };

	_bool			m_bThrowned = { false };
	_bool			m_bMovable = { true };
	_bool			m_bWhiteTexture = { false };
	_float3			m_vDeltaDirection = {};
	_float			m_fMaxDuration = { 3.f };
	_float			m_fAccumultatedDuration = { 0.f };
	_float3			m_vTextureSwapTimer = { 0.f, 0.125f, 1.5f };
	_float2			m_vWhiteTextureTimer = { 0.f, 0.125f };

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual HRESULT Ready_Components(void* pArg) override;
	virtual HRESULT Bind_ShaderResources() override;
	void Detonate();
	void Create_Effect();

public:
	static CTNT* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END