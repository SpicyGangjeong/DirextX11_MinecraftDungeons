#include "pch.h"
#include "VIBuffer.h"

CVIBuffer::CVIBuffer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CComponent(pDevice, pContext)
{
}

CVIBuffer::CVIBuffer(const CComponent& rhs)
	: CComponent(rhs)
{
}

void CVIBuffer::Free()
{
	__super::Free();
}
