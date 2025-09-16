#pragma once
#include "VIBuffer.h"

NS_BEGIN(Engine)

class ENGINE_DLL CVIBuffer_CellDot final :
	public CVIBuffer
{
protected:
	CVIBuffer_CellDot(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CVIBuffer_CellDot(const CVIBuffer_CellDot& rhs);
	virtual ~CVIBuffer_CellDot() = default;

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;

public:
	static CVIBuffer_CellDot* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CVIBuffer_CellDot* Clone(void* pArg, class CGameObject* pOwner = nullptr) override;
	virtual void Free() override;
	virtual void Describe_Entity() override;
};

NS_END