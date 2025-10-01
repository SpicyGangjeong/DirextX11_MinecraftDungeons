#pragma once

#include "Client_Define.h"

#include "ContainerObject.h"

NS_BEGIN(Client)

class CVerticalCamera_Container final : public CContainerObject
{
public:
	typedef struct tagFixedCameraContainer_Desc {
		const _float4x4* pColliderRegion = { nullptr };
		_float4x4* pFixedPosition = { nullptr };
		_string* pEventName = { nullptr };
	}FIXEDCAMERACONTAINER_DESC;
private:
	CVerticalCamera_Container(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CVerticalCamera_Container(const CVerticalCamera_Container& rhs);
	virtual ~CVerticalCamera_Container() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual void OnCollision(CGameObject* pOther = nullptr) override;
	virtual void OnHit(CGameObject* pOther, CGameObject* pCaller = nullptr) override;

private:
	class CCamPosition_Hangger*		m_pCamPosition_Hangger_FollowPart = { nullptr };
	CCollider*						m_pColliderCom = { nullptr };
	_bool							m_bActive = { false };
	_wstring						m_wstrCameraKey = {};
private:
	HRESULT Bind_ShaderResources() override;
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_Components(FIXEDCAMERACONTAINER_DESC* pArg);
	HRESULT Ready_PartObjects(FIXEDCAMERACONTAINER_DESC* pArg);

public:
	static CVerticalCamera_Container* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CVerticalCamera_Container* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;

	void Describe_Entity() override;

};

NS_END