#pragma once

#ifndef GUI
#define			GUI	ImGui
#endif // !GUI

#ifndef VK_MAX
#define VK_MAX 0XFF
#endif // !VK_MAX


#ifndef PURE
#define PURE = 0
#endif

#define			CUBE_RIGHT			0
#define			CUBE_LEFT			1
#define			CUBE_TOP			2
#define			CUBE_BOTTOM			3
#define			CUBE_FRONT			4
#define			CUBE_BACK			5

#define			DIRECTION_UP		0
#define			DIRECTION_DOWN		1
#define			DIRECTION_LEFT		2
#define			DIRECTION_RIGHT		3

#define			SAFE_ADDREF(pInstance)		Safe_AddRef(pInstance)
#define			SAFE_RELEASE(pInstance)		Safe_Release(pInstance)

#define			ENUM_CLASS(ENUM)		static_cast<unsigned int>(ENUM)

#ifndef			MSG_BOX
#define			MSG_BOX(_message)			MessageBox(NULL, TEXT(_message), L"System Message", MB_OK)
#endif

#define			NS_BEGIN(NAMESPACE)		namespace NAMESPACE {
#define			NS_END						}

#define			USING(NAMESPACE)	using namespace NAMESPACE;


#ifdef	ENGINE_EXPORTS
#define ENGINE_DLL		_declspec(dllexport)
#else
#define ENGINE_DLL		_declspec(dllimport)
#endif

#define NO_COPY(CLASSNAME)								\
		private:										\
		CLASSNAME(const CLASSNAME&) = delete;			\
		CLASSNAME& operator = (const CLASSNAME&)= delete;		

#define DECLARE_SINGLETON(CLASSNAME)					\
		NO_COPY(CLASSNAME)								\
		private:										\
		static CLASSNAME*	m_pInstance;				\
		public:											\
		static CLASSNAME*	GetInstance( void );		\
		static unsigned int DestroyInstance( void );			

#define IMPLEMENT_SINGLETON(CLASSNAME)							\
		CLASSNAME*	CLASSNAME::m_pInstance = nullptr;			\
		CLASSNAME*	CLASSNAME::GetInstance( void )	{			\
			if(nullptr == m_pInstance) {						\
				m_pInstance = new CLASSNAME;					\
			}													\
			return m_pInstance;									\
		}														\
		unsigned int CLASSNAME::DestroyInstance( void ) {		\
			unsigned int iRefCnt = {};							\
			if(nullptr != m_pInstance)	{						\
				iRefCnt = m_pInstance->Release();				\
				if(0 == iRefCnt)								\
					m_pInstance = nullptr;						\
			}													\
			return iRefCnt;										\
		}


