#pragma once
#include "Component.h"

NS_BEGIN(Engine)

class ENGINE_DLL CShader final:
    public CComponent
{
private:
    CShader(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
    CShader(const CShader& rhs);
    virtual ~CShader() = default;

public:
    HRESULT Bind_Resources();
    ID3DX11Effect* Get_Texture() { return m_pEffect; }

private:
    ID3DX11Effect* m_pEffect = { nullptr };
    ID3D11InputLayout* m_pInputLayout = { nullptr };
    _uint m_iTechniqueNum = {};
    _uint m_iPassNum = {};
private:
    virtual HRESULT Initialize_Prototype();
    virtual HRESULT Initialize(void* pArg);


public:
    static CShader* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
    virtual CComponent* Clone(void* pArg, class CGameObject* pOwner) override;
    virtual void Free() override;
    void Describe_Entity() override;
};

NS_END