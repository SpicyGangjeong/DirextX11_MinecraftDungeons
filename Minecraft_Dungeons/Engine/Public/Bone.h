#pragma once

#include "Base.h"

NS_BEGIN(Engine)

class ENGINE_DLL CBone final : public CBase
{
private:
	CBone();
	CBone& operator = (const CBone& rhs);
	virtual ~CBone() = default;
public:
	_matrix Get_CombinedTransformationMatrix() const {
		return XMLoadFloat4x4(&m_CombinedTransformationMatrix);
	}
	_bool Compare_Name(const _char* pBoneName) const {
		return !strcmp(pBoneName, m_szName);
	}

public:
	CBone(const CBone& rhs);
	void Update_CombinedTransformationMatrix(const vector<CBone*>& Bones, _fmatrix PreTransformMatrix);

#ifdef ASSIMP_IMPORT
public:
	HRESULT SaveAsBinary(HANDLE hFile, DWORD& dwByte);
	static CBone* Create(const aiNode* pAINode, _int iParentIndex);
private:
	HRESULT Initialize(const aiNode* pAINode, _int iParentIndex);
#endif // ASSIMP_IMPORT

private:
	_char m_szName[MAX_PATH] = {};
	_float4x4 m_TransformationMatrix = {};
	_float4x4 m_CombinedTransformationMatrix = {};
	_int m_iParentBoneIndex = { -1 };

private:
	HRESULT Initialize(HANDLE hFile, DWORD& dwByte);

public:
	static CBone* Create(HANDLE hFile, DWORD& dwByte);
	virtual void Free() override;
};

NS_END