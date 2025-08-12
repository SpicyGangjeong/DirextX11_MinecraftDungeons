#pragma once

#include "Component.h"

NS_BEGIN(Engine)

class ENGINE_DLL CUIProgressBar final : public CComponent
{
public:
	typedef struct tagUIProgressBarDesc{
		_float fMin{}, fMax{ 1.f }, fValue{ 0.5f };
	}PROGRESSBARDESC;
private:
	CUIProgressBar(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CUIProgressBar(const CUIProgressBar& rhs);
	virtual ~CUIProgressBar() = default;

public:
	_float Get_Ratio(_float fValue);

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	_float m_fMin = {};
	_float m_fMax = { 1.f };
	_float m_fValue = { 0.5f };

public:
	static CUIProgressBar* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CComponent* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END