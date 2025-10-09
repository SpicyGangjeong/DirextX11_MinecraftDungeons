#pragma once
#include "Client_Define.h"
#include "GameObject.h"

NS_BEGIN(Engine)
class CCollider;
NS_END

NS_BEGIN(Client)

class CHitBox final : public CGameObject
{
public:
	enum DAMAGE_TYPE : _u64Flag {
		NORMAL		= 1ULL << 0,
		CRITICAL	= 1ULL << 1,
		KNOCKBACK	= 1ULL << 2,
		GRAPPLE		= 1ULL << 3,
		HARD		= 1ULL << 4,
		COUNTER		= 1ULL << 5,

		SPECIAL		= 1ULL << 30,
		ABSORB		= 1ULL << 31,
		NIGHTMARE	= 1ULL << 32,


		END			= 1ULL << 63
	};
	typedef struct tagHitBoxInformation {
		CGameObject*	pCaster;
		_float4x4		worldMatrix;
		_float3			vDeltaDirection;
		_float3			vDeltaScale;
		_float			fSpeed;
		_float			fDuration;
		_float			fDamage;
		_uint			iColliderGroup;
		_u64Flag		u64DamageType;
	}HITBOX_INFO;
	typedef struct tagHitBoxDesc {
		HITBOX_INFO pInfo = { nullptr };
		CBounding::BOUNDING_DESC* pBoundingDesc = { nullptr };
	}HITBOX_DESC;
private:
	CHitBox(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CHitBox(const CHitBox& rhs);
	virtual ~CHitBox() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

	virtual HRESULT Initialize(HITBOX_DESC* pDesc);
	virtual HRESULT Finalize();

	queue<CGameObject*>* Get_Opponents() { return &m_qOpponents; }
	virtual void OnCollision(CGameObject* pOther = nullptr) override;

	_float			Get_Damage() { return m_Info.fDamage; }
	_u64Flag		Get_DamageType() { return m_Info.u64DamageType; }


private:
	CCollider*				m_pColliderCom = { nullptr };

	_bool					m_bCasted = { false };
	HITBOX_INFO				m_Info = {};
	queue<CGameObject*>		m_qOpponents = {};

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_Components(void* pArg);

public:
	static CHitBox* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CHitBox* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;

	void Describe_Entity() override;
	HRESULT Bind_ShaderResources() override;
};

NS_END