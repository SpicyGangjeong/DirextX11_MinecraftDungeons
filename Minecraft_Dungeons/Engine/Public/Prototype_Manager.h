#pragma once

#include "Transform.h"
#include "Texture.h"   
#include "Shader.h"
#include "VIBuffer_Rect.h"
#include "VIBuffer_Terrain.h"
#include "Navigation.h"
#include "VIBuffer_Cube.h"
#include "UIButton.h"
#include "UIProgressBar.h"
#include "Model.h"
#include "Mesh.h"
#include "Bone.h"
#include "Animation.h"
#include "Channel.h"
#include "VIBuffer_ChunkTerrain.h"
#include "VIBuffer_CellDot.h"
#include "Collider.h"

NS_BEGIN(Engine)
class CGameInstance;

class CPrototype_Manager final : public CBase
{
	// 게임 내부의 고정된 타입을 찍어내기 위한 용도, 각 클래스에서 만들어지는 변형 타입을 좁힐 수 있음
private:
	CPrototype_Manager(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~CPrototype_Manager() = default;

public:
	HRESULT Clear_Resource(_uint _iLevelindex);

public:
	template<typename T>
	HRESULT Add_Prototype(_uint _iLevelNumber, T* _pPrototype)
	{
		assert(m_iLevelNumber > _iLevelNumber);
		if (nullptr == _pPrototype) {
			return E_FAIL;
		}

		if (nullptr != Find_Prototype<T>(_iLevelNumber)) {
			return E_FAIL;
		}

		m_pPrototypes[_iLevelNumber].emplace(typeid(T).hash_code(), _pPrototype);

		return S_OK;
	}
	template<typename T>
	T* Clone_Prototype(_uint _iLevelNumber, void* _pArg, class CGameObject* pOwner = nullptr)
	{
		assert(m_iLevelNumber > _iLevelNumber);

		T* pObject = { nullptr };
		pObject = CPrototype_Manager::Find_Prototype<T>(_iLevelNumber);


		if (pObject == nullptr) {
			_string out = "Failed to Cloned : No_Prototype : ";
			out.append(typeid(T).name());
			MessageBox(NULL, CMyTools::ToWstring(out).c_str(), L"System Message", MB_OK);

			return nullptr;
		}


		return dynamic_cast<T*>(pObject->Clone(_pArg, pOwner));
	}
private:
	_uint								m_iLevelNumber = { };
	ID3D11Device*						m_pDevice = { nullptr };
	ID3D11DeviceContext*				m_pContext = { nullptr };
	map<size_t, class CBase*>*			m_pPrototypes = { nullptr };
	CGameInstance*						m_pGameInstance = { nullptr };

private:
	HRESULT Initialize(_uint iNumLevels);
	HRESULT Ready_StaticComponents();
	HRESULT Ready_EngineAssets();

	template<typename T>
	T* Find_Prototype(_uint _iLevelNumber)
	{
		size_t ihash = typeid(T).hash_code();
		auto iter = m_pPrototypes[_iLevelNumber].find(ihash);

		if (iter != m_pPrototypes[_iLevelNumber].end()) {
			return dynamic_cast<T*>((*iter).second);
		}
		return nullptr;
	}

public:
	static CPrototype_Manager* Create(_uint iNumLevels, ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual void Free() override;
};

NS_END