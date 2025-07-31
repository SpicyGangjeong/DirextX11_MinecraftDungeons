#pragma once
#include "Component.h"

NS_BEGIN(Engine)

class CVIBuffer abstract:
    public CComponent
{
protected:
	CVIBuffer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CVIBuffer(const CComponent& rhs);
	virtual ~CVIBuffer() = default;

protected:
	ID3D11Buffer* m_pVB = { nullptr };
	ID3D11Buffer* m_pIB = { nullptr };

public:
	virtual void Free();
};

NS_END