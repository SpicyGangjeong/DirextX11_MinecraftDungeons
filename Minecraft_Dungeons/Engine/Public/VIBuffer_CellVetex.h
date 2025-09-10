#pragma once
#include "VIBuffer.h"

NS_BEGIN(Engine)

class ENGINE_DLL CVIBuffer_CellVetex final :
	public CVIBuffer
{
protected:
	CVIBuffer_CellVetex(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CVIBuffer_CellVetex(const CVIBuffer_CellVetex& rhs);
	virtual ~CVIBuffer_CellVetex() = default;

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;

public:
	static CVIBuffer_CellVetex* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CVIBuffer_CellVetex* Clone(void* pArg, class CGameObject* pOwner = nullptr) override;
	virtual void Free() override;
	virtual void Describe_Entity() override;
};

NS_END