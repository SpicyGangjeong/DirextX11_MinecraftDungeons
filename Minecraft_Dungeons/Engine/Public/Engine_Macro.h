#pragma once

#ifndef GUI
#define			GUI	ImGui
#endif // !GUI


#pragma region DINPUT
#ifndef DIK_MAX
#define DIK_MAX 0XFF
#endif // !DIK_MAX

#ifndef DIM_LBUTTON 
#define DIM_LBUTTON 0
#endif // !DIM_LBUTTON 
#ifndef DIM_RBUTTON
#define DIM_RBUTTON 1
#endif // !DIM_RBUTTON
#ifndef DIM_MBUTTON
#define DIM_MBUTTON 2
#endif // !DIM_MBUTTON
#ifndef DIM_3
#define DIM_3 3
#endif // !DIM_3
#ifndef DIM_4
#define DIM_4 4
#endif // !DIM_4
#ifndef DIM_5
#define DIM_5 5
#endif // !DIM_5
#ifndef DIM_6
#define DIM_6 6
#endif // !DIM_6
#ifndef DIM_7
#define DIM_7 7
#endif // !DIM_7
#pragma endregion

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

#define			FLT_EPSILON3 1.192092896e-03F
#define			FLT_EPSILON5 1.192092896e-05F

constexpr unsigned int g_iMaxShadowWidth = 8192 * 2;
constexpr unsigned int g_iMaxShadowHeight = 4608 * 2;

#define			GRAVITY		9.8f


#ifndef AI_TEXTURE_TYPE_MAX
#define AI_TEXTURE_TYPE_MAX 27
#endif // !AI_TEXTURE_TYPE_MAX

#ifndef EFFECT_TEXTURE_TYPE_MAX
#define EFFECT_TEXTURE_TYPE_MAX 3
#endif // EFFECT_TEXTURE_TYPE_MAX




#define			ENUM_CLASS(ENUM)		static_cast<unsigned int>(ENUM)

#ifndef			MSG_BOX
#define			MSG_BOX(_message)			MessageBox(NULL, TEXT(_message), L"System Message", MB_OK)
#endif

#define			NS_BEGIN(NAMESPACE)		namespace NAMESPACE {
#define			NS_END						}

#define			USING(NAMESPACE)	using namespace NAMESPACE;

#ifndef NOT
#define NOT(BOOLVALUE) !(BOOLVALUE)
#endif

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