#pragma once
#include "GameObject.h"

NS_BEGIN(Engine)

class ENGINE_DLL CContainerObject abstract : public CGameObject
{
public:
	CContainerObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CContainerObject(const CContainerObject& rhs);
	~CContainerObject() = default;
public:
	virtual void Priority_Update(_float fTimeDelta);
	virtual void Update(_float fTimeDelta);
	virtual void Late_Update(_float fTimeDelta);
	virtual HRESULT Render();

protected:
	unordered_map<size_t, class CPartObject*>			m_PartObjects;

protected:
	virtual HRESULT Initialize_Prototype();
	virtual HRESULT Initialize(void* pArg);

	template<typename T>
	T* Find_PartObject(){
		size_t ihash = typeid(T).hash_code();
		auto iter = m_PartObjects.find(ihash);

		if (iter != m_PartObjects.end()) {
			return dynamic_cast<T*>((*iter).second);
		}
		return nullptr;
	}

	template<typename T>
	HRESULT Add_PartObject(_uint iPrototypeLevelIndex, T** ppOut, void* pArg = nullptr, _bool bNoSearch = false) {
		if (!bNoSearch) {
			if (nullptr != Find_PartObject<T>()) {
				return E_FAIL;
			}
		}

		T* pPartObject = m_pGameInstance->Clone_Prototype<T>(iPrototypeLevelIndex, pArg, this);

		if (nullptr == pPartObject){
			return E_FAIL;
		}

		m_PartObjects.emplace(typeid(T).hash_code(), pPartObject);

		*ppOut = pPartObject;
		SAFE_ADDREF(pPartObject);

		return S_OK;
	}

public:
	virtual void Free() override;
};

NS_END