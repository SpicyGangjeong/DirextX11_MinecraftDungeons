#pragma once
#include "Client_Define.h"
#include "GameInstance.h"

NS_BEGIN(Engine)
class CTexture;
NS_END

NS_BEGIN(Client)

class CSkill abstract : public CBase
{
public:
	enum SKILLKIND {
		SKILLKIND_ACTIVE = 0x01, // default = passive
		SKILLKIND_RANGE = 0x02, // default = melee
		SKILLKIND_MULTI_TARGET = 0x04, // default = single
		SKILLKIND_CASTING = 0x08, // default = immediate
		SKILLKIND_OTHER_TARGET = 0x10, // default = self
		SKILLKIND_NO_IMPL0 = 0x20,
		SKILLKIND_NO_IMPL1 = 0x40,
		SKILLKIND_NO_INITIALIZED  = 0x80, // 이게 기본값
	};

	typedef struct tagSkillDesc {
		_uint		iSerialCode;
		_float2		vSize;
	}SKILLDESC;

protected:
	CSkill(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~CSkill() = default;
	NO_COPY(CSkill)

public:
	virtual HRESULT Initialize(void* pArg);
	virtual void Update(_float fTimeDelta)PURE;
	virtual void Change_Level();
	virtual void Set_Equip(_int iKey) { m_iInputKey = iKey; m_bEquipped = true; }
	virtual void Set_UnEquip() { m_iInputKey = 0; m_bEquipped = false; }
	virtual HRESULT UseSkill()PURE;
	_uint		Get_SkillSerialCode() const;
	void Reduce_CoolTime(_float fTimeDelta);
	HRESULT Bind_ShaderResource(class CShader* pShader, const _char* pConstantName);
	HRESULT Render_CoolTime(class CTransform* pTransform, const _char* pConstantTransformName, class CShader* pShader, _uint iPassIndex, class CVIBuffer* pVIBuffer, const _char* pConstantTextureName);

protected:
	ID3D11Device* m_pDevice = { nullptr };
	ID3D11DeviceContext* m_pContext = { nullptr };
	CGameInstance* m_pGameInstance = { nullptr };
	CTexture* m_pTextureCom = { nullptr };
	CTexture* m_pCoverTextureCom = { nullptr };

	_int		m_iInputKey = { 0 };
	_uint		m_iKind = { 0x80 };
	_uint		m_iSerialCode = { UINT_MAX }; // 텍스쳐 인덱스에 쓰이는거
	_float		m_fRemainingCoolTime = { FLT_MAX };
	_float		m_fInitialCoolTime = { FLT_MAX };
	_bool		m_bEquipped = { false };
	_float		m_fSizeX = {};
	_float		m_fSizeY = {};


protected:
	virtual HRESULT Initialize_Prototype(void* pArg);

public:
	virtual void Free() override;
	virtual void Describe_Entity()PURE;
};

NS_END