#pragma once
#include "Engine_Define.h"

NS_BEGIN(Engine)
class CMyTools{
private:
	CMyTools() = delete;
	~CMyTools() = delete;
public:
	// wstring --> string 변환
	static _string ToString(const _wstring& var)
	{
		int size_needed = WideCharToMultiByte(CP_UTF8, 0, var.c_str(),
			(int)var.size(), nullptr, 0, nullptr, nullptr);

		std::string strTo(size_needed, 0);
		WideCharToMultiByte(CP_UTF8, 0, var.c_str(),
			(int)var.size(), &strTo[0], size_needed, nullptr, nullptr);

		return strTo;
	}

	// string --> wstring 변환
	static _wstring ToWstring(const _string& var)
	{
		int size_needed = MultiByteToWideChar(CP_UTF8, 0, var.c_str(),
			(int)var.size(), nullptr, 0);

		std::wstring wstrTo(size_needed, 0);
		MultiByteToWideChar(CP_UTF8, 0, var.c_str(),
			(int)var.size(), &wstrTo[0], size_needed);

		return wstrTo;
	}
};
NS_END