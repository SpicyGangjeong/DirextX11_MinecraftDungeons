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

	template<typename T>
	T* Find_PartObject(const _string& strPartKey) {
		unordered_map<_string, class CPartObject*>::iterator iter = m_PartObjects.find(strPartKey);

		if (iter != m_PartObjects.end() && typeid(*(*iter).second) == typeid(T)) 
		{
			return dynamic_cast<T*>((*iter).second);
		}
		return nullptr;
	}

protected:
	unordered_map<_string, class CPartObject*>			m_PartObjects;
	
protected:
	template<typename T>
	HRESULT Add_PartObject(const _string& strPartKey, _uint iPrototypeLevelIndex, T** ppOut, void* pArg = nullptr) {
		if (nullptr != Find_PartObject<T>(strPartKey)) {
			return E_FAIL;
		}

		T* pPartObject = m_pGameInstance->Clone_Prototype<T>(iPrototypeLevelIndex, pArg, this);

		if (nullptr == pPartObject){
			return E_FAIL;
		}
		pair<unordered_map<_string, class CPartObject*>::iterator, _bool> pairResult = m_PartObjects.emplace(strPartKey, pPartObject);
		if (true != pairResult.second) { // 삽입 실패
			assert(false); // 해당 string은 이미 차지되어 있습니다.
			SAFE_RELEASE(pPartObject);
			return E_FAIL;
		}
		*ppOut = pPartObject;
		SAFE_ADDREF(pPartObject);

		return S_OK;
	}

	virtual HRESULT Initialize_Prototype();
	virtual HRESULT Initialize(void* pArg);

public:
	virtual void Free() override;
};

NS_END