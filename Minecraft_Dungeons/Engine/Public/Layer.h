#pragma once
#include "Base.h"

NS_BEGIN(Engine)

class ENGINE_DLL CLayer final : public CBase
{
private:
	CLayer();
	virtual ~CLayer();
public:
	virtual void Priority_Update(_float fTimeDelta);
	virtual void Update(_float fTimeDelta);
	virtual void Late_Update(_float fTimeDelta);
public:
	HRESULT Add_GameObject(class CGameObject* _pGameObject);
	void	Clear_DeadObj();
	HRESULT Clear_Layer();
	void Render_Describe();
public:
	virtual void Free() override;
	static CLayer* Create();

public:
	HRESULT Initialize();
	template<typename T>
	T* Get_Object()
	{
		for (auto& iter : m_ObjectList)
		{
			if (typeid(*iter) == typeid(T))
			{
				return dynamic_cast<T*>(iter);
			}
		}

		return nullptr;
	}

	template<typename T>
	T* Get_Object_Reverse()
	{
		for (auto& iter = m_ObjectList.rbegin(); iter != m_ObjectList.rend(); iter++)
		{
			if (typeid(**iter) == typeid(T))
			{
				return dynamic_cast<T*>(*iter);
			}
		}
		return nullptr;
	}
	template<typename T>
	vector<T*>* Get_Objects()
	{
		vector<T*>* objVector = (new vector<T*>);
		objVector->reserve(m_ObjectList.size());
		size_t index = 0;
		for (auto& iter : m_ObjectList)
		{
			if (typeid(*iter) == typeid(T))
			{
				objVector->push_back(dynamic_cast<T*>(iter));
				SAFE_ADDREF(iter);
			}
		}
		objVector->shrink_to_fit();
		return objVector;
	}
private:
	class CGameInstance* m_pGameInstance = { nullptr };
	list<class CGameObject*> m_ObjectList;
};

NS_END

