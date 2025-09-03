#pragma once

#include "Editor_Define.h"
#include "ContainerObject.h"

NS_BEGIN(Editor)

class CPlayer final : public CContainerObject
{
public:
	enum STATE {
		STATE_IDLE = 0x00000001, // 0000 0000 0000 0000 0000 0000 0000 0001
		STATE_WALK = 0x00000002, // 0000 0000 0000 0000 0000 0000 0000 0010
		STATE_ATTACK = 0x00000004, // 0000 0000 0000 0000 0000 0000 0000 0100
	};
private:
	CPlayer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CPlayer(const CPlayer& rhs);
	virtual ~CPlayer() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	_uint				m_iState = {};
	class CBody_Player* m_pBodyPart = {};


private:
	HRESULT Bind_ShaderResources() override;
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_PartObjects();

public:
	static CPlayer* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;

	void Describe_Entity() override;
};

NS_END