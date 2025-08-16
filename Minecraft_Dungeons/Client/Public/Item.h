#pragma once

#include "Client_Define.h"
#include "GameInstance.h"

NS_BEGIN(Client)

class CItem final : public CBase
{
public:
	typedef struct tagItemDesc {
		_uint iSerialCode;
	}ITEMDESC;
protected:
	CItem(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~CItem() = default;
	NO_COPY(CItem)

public:
	virtual void Update(_float fTimeDelta);
	HRESULT Bind_ShaderResource(class CShader* pShader, const _char* pConstantName);

protected:
	ID3D11Device* m_pDevice = { nullptr };
	ID3D11DeviceContext* m_pContext = { nullptr };
	CGameInstance* m_pGameInstance = { nullptr };
	
	CTexture*	m_pTextureCom = { nullptr };

	_uint		m_iSerialCode = { UINT_MAX }; // 텍스쳐 인덱스에 쓰이는거
	_int		m_iNumItem = { INT_MAX };
	_int		m_iMaxNumItem = { INT_MAX };

protected:
	virtual HRESULT Initialize(void* pArg);

public:
	static CItem* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg);
	virtual void Free() override;
	virtual void Describe_Entity();
};

NS_END