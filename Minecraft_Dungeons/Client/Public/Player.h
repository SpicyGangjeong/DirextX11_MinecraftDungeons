#pragma once

#include "Client_Define.h"
#include "ContainerObject.h"

NS_BEGIN(Engine)
class CFSMPart;
class CBuffPart;
class CNavigation;
class CCollider;
class CCell;
class CState;
NS_END

NS_BEGIN(Client)

class CPlayer final : public CContainerObject
{
public:
	typedef struct tagPlayer_Desc {
		_int					iCurrentCellIndex = { -1 };
		_float3					vScale = { };
		_float3					vTranslation = { };
		_float3					vRotationDegree = { }; //RPY
		vector<CCell*>*			pCells = { nullptr };
	}PLAYER_DESC;
private:
	CPlayer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CPlayer(const CPlayer& rhs);
	virtual ~CPlayer() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual void OnCollision(CGameObject* pOther = nullptr) override;
	virtual void OnHit(CGameObject* pOther, CGameObject* pCaller = nullptr) override;


	/* Behavior */
	virtual void BackStep();
	HRESULT ThrowTNT();
	void	EquipTNT();
	void	Get_Dammage(_float fDammage, _bool bCritical);
	void 	Push_RunState(_float3& vDestination);

private:
	size_t									m_iStateMask = {};
	const STANCE*							m_pStance = { nullptr };
	class CBody_Steve*						m_pBodyStevePart = { nullptr };
	class CWeapon_Steve*					m_pWeaponStevePart_L = { nullptr };
	class CWeapon_Steve*					m_pWeaponStevePart_R = { nullptr };
	class CBody_Reaper*						m_pBodyReaperPart = { nullptr };
	class CWeapon_Reaper*					m_pWeaponReaperPart = { nullptr };
	class CBody_CapturePart*				m_pReaperCapturePart = { nullptr };
	class CBody_CapturePart*				m_pSteveCapturePart = { nullptr };


	CFSMPart*								m_pFSMPart = { nullptr };
	CBuffPart*								m_pBuffPart = { nullptr };
	_float2									m_fReaperCaptureInterval = { 0.f, 1.2f };
	_float2									m_fSteveCaptureInterval = { 0.f, 1.2f };
	_float2									m_vMoveDistance = { 0.f, 2.f };


	class CCamPosition_Player*				m_pCamPosition_TopDown_LookPart = { nullptr };
	class CCamPosition_Arm*					m_pCamPosition_TopDown_FollowPart = { nullptr };
	class CCamPosition_Player*				m_pCamPosition_Head_LookPart = { nullptr };
	class CCamPosition_Player*				m_pCamPosition_Head_FollowPart = { nullptr };
	class CCamPosition_Cinematic*			m_pCamPosition_Cinematic_FollowPart = { nullptr };

private:
	CCollider*								m_pColliderCom = { nullptr };
	CNavigation*							m_pNavigationCom = { nullptr };
	CGameObject*							m_pNightmareTarget = { nullptr };
	unordered_map<size_t, CState*>			m_pStates = {};
	class CTNT*								m_pTNT = { nullptr };
	class CInfoInstance*					m_pInfoInstance = { nullptr };

	class CEffectGroup_Flamed*				m_pFlameEffect = { nullptr };
	class CEffectGroup_Healed*				m_pHealEffect = { nullptr };
	class CLight*							m_pPlayerSpotLight = { nullptr };
private:
	HRESULT Bind_ShaderResources() override;
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_Components(void* pArg);
	HRESULT Ready_PartObjects();
	HRESULT Ready_Subparts();
	void	Ready_States();

public:
	static CPlayer* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;

	void Describe_Entity() override;
};

NS_END