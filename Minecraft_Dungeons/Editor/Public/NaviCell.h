#pragma once

#include "Editor_Define.h"
#include "GameObject.h"

NS_BEGIN(Engine)
class CVIBuffer_Cell;
class CShader;
NS_END

NS_BEGIN(Editor)

class CNaviCell final : public CGameObject
{
private:
	CNaviCell(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CNaviCell(const CNaviCell& rhs);
	virtual ~CNaviCell() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	CVIBuffer_Cell* m_pVIBufferCom = { nullptr };
	CShader* m_pShaderCom = { nullptr };
	class CMarker* m_pMarker = { nullptr };

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual HRESULT Ready_Components(void* pArg) override;
	virtual HRESULT Bind_ShaderResources() override;
	virtual void Spread_Dead();// 본인이 죽었다는걸 인접 삼각형들에게 알림?

public:
	static CNaviCell* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END