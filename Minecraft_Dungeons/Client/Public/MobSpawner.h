#pragma once
#include "Client_Define.h"
#include "Hostile.h"

NS_BEGIN(Engine)
class CFSMPart;
class CState;
NS_END

NS_BEGIN(Client)

class CMobSpawner : public CHostile
{
public:
	typedef struct tagMobSpawnerDesc
	{
		_int iCellIndex = { -1 };
	}MOBSPAWNER_DESC;
private:
	CMobSpawner(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CMobSpawner(const CMobSpawner& rhs);
	virtual ~CMobSpawner() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual void OnCollision(CGameObject* pOther = nullptr)override;
	virtual void OnHit(CGameObject* pOther, CGameObject* pCaller = nullptr)override;
private:
	HRESULT			Bind_ShaderResources() override;
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual HRESULT	Ready_Components(void* pArg)override;
	HRESULT			Ready_PartObjects();
	void			Ready_States();
	virtual void	IdleBehavior();
	virtual void	AttackBehavior();
	_vector			Get_RandomPos();
	virtual void	Dead()override;
	virtual void	Dammage()override;
	
private:
	class CEffectGroup_MobSpawner_Spark*	m_pEffectPart = { nullptr };
	CCollider*								m_pColliderCom = { nullptr };
	CFSMPart*								m_pFSMCom = { nullptr };
	class CBody_Spawner*					m_pBody_Spawner = { nullptr };
	class CHPBoard*							m_pHPBoardPart = { nullptr };
	unordered_map<size_t, CState*>			m_pStates = {};
	CModel*									m_pModel = { nullptr };
	_float2									m_vSpawnTimer			= { 0.f, 10.f };
	_float3									m_vSpawnTimerMultiplier	= { 25.f, 240.f, 8.f };
	_int									m_iCellIndex = { -1 };

public:
	static CMobSpawner* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;

	void Describe_Entity() override;
};

NS_END