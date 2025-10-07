#pragma once
#include "VIBuffer.h"

NS_BEGIN(Engine)

class ENGINE_DLL CVIBuffer_Trail final :
	public CVIBuffer
{
protected:
	CVIBuffer_Trail(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CVIBuffer_Trail(const CVIBuffer_Trail& rhs);
	virtual ~CVIBuffer_Trail() = default;

public:
	void Initialize_Trail();
	void Update_Trail(_fmatrix matCurrentWorld);
	virtual HRESULT Bind_Resources() override;
	virtual HRESULT Render() override;

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	void Update_Resources(_float3& low, _float3& high);
	void CatMullrom_Resources(_float3& low, _float3& high);
	void MakeDaggerPair(_fmatrix matWorld, _float3& low, _float3& high);
	ID3D11Buffer* m_pVB_Trail = { nullptr };
	_float2* m_pTexCoord = { nullptr };
	_uint m_iNumPresentVtx = { 0 };
	_float3* m_pVtxPositions = {};
	_uint m_iEndIndex = {};
	_uint m_iNumCatmullrom = {};
	_uint m_iCatMullromIndex[4] = {};
public:
	static CVIBuffer_Trail* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CVIBuffer_Trail* Clone(void* pArg, class CGameObject* pOwner = nullptr) override;
	virtual void Free() override;
	virtual void Describe_Entity() override;
};

NS_END