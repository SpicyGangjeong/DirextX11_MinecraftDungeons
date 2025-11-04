#pragma once

#include "Client_Define.h"
#include "GameInstance.h"

NS_BEGIN(Client)

class CItem final : public CBase
{
public:
	typedef struct tagItemDesc {
		_uint iSerialCode;
		_uint iNumItem;
	}ITEMDESC;
protected:
	CItem(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~CItem() = default;
	NO_COPY(CItem)

public:
	virtual void Update(_float fTimeDelta);
	HRESULT Bind_ShaderResource(class CShader* pShader, const _char* pConstantName);

	_uint Get_Code() { return m_iSerialCode; }
	_uint Get_ItemCount() { return m_iNumItem; }


	_bool Compare(_uint iItemCode);
	_bool Push_AdditionalItem(_uint iCount);

protected:
	ID3D11Device* m_pDevice = { nullptr };
	ID3D11DeviceContext* m_pContext = { nullptr };
	CGameInstance* m_pGameInstance = { nullptr };
	
	CTexture*	m_pTextureCom = { nullptr };

	_uint		m_iSerialCode = { UINT_MAX }; // 텍스쳐 인덱스에 쓰이는거
	_int		m_iNumItem = { 0 };

protected:
	virtual HRESULT Initialize(void* pArg);

public:
	static CItem* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg);
	virtual void Free() override;
	virtual void Describe_Entity();
};

NS_END