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

private:
    ID3DX11Effect* m_pEffect = { nullptr };

private:
    virtual HRESULT Initialize_Prototype(const _tchar* pShaderFilePath, const D3D11_INPUT_ELEMENT_DESC* pElements, _uint iNumElements);
    virtual HRESULT Initialize(void* pArg);


public:
    static CShader* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const _tchar* pShaderFilePath, const D3D11_INPUT_ELEMENT_DESC* pElements, _uint iNumElements);
    virtual CComponent* Clone(void* pArg, class CGameObject* pOwner) override;
    virtual void Free() override;

    void Describe_Entity() override;
};

NS_END