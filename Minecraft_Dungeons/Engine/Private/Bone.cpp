#include "pch.h"
#include "Bone.h"

CBone::CBone()
{
}

CBone::CBone(const CBone& rhs) :
	m_TransformationMatrix{ rhs.m_TransformationMatrix },
	m_CombinedTransformationMatrix{ rhs.m_CombinedTransformationMatrix },
	m_iParentBoneIndex{ rhs.m_iParentBoneIndex }
{
	memcpy_s(m_szName, sizeof(_char) * MAX_PATH, rhs.m_szName, sizeof(_char) * MAX_PATH);
}

CBone& CBone::operator=(const CBone& rhs)
{
	if (this == &rhs) {
		return *this;
	}

	m_TransformationMatrix = rhs.m_TransformationMatrix;
	m_CombinedTransformationMatrix = rhs.m_CombinedTransformationMatrix;
	m_iParentBoneIndex = rhs.m_iParentBoneIndex;
	memcpy_s(m_szName, sizeof(_char) * MAX_PATH, rhs.m_szName, sizeof(_char) * MAX_PATH);

	return *this;
}

void CBone::Update_CombinedTransformationMatrix(const vector<CBone*>& Bones, _fmatrix PreTransformMatrix)
{
	if (-1 == m_iParentBoneIndex) {
		XMStoreFloat4x4(&m_CombinedTransformationMatrix, 
			XMLoadFloat4x4(&m_TransformationMatrix) * PreTransformMatrix);
	}
	else {
		XMStoreFloat4x4(&m_CombinedTransformationMatrix, 
			XMLoadFloat4x4(&m_TransformationMatrix) * Bones[m_iParentBoneIndex]->Get_CombinedTransformationMatrix());
	}
}
HRESULT CBone::SaveAsBinary(HANDLE hFile, DWORD& dwByte) 
{
	string strName = m_szName;
	strName.shrink_to_fit();
	DWORD iLength = (DWORD)strName.length();
	WriteFile(hFile, &iLength, sizeof(_uint), &dwByte, nullptr);
	WriteFile(hFile, strName.data(), iLength, &dwByte, nullptr);
	WriteFile(hFile, &m_iParentBoneIndex, sizeof(_int), &dwByte, nullptr);
	WriteFile(hFile, &m_TransformationMatrix, sizeof(_float4x4), &dwByte, nullptr);
	return S_OK;
}
CBone* CBone::Create(const aiNode* pAINode, _int iParentIndex)
{
	CBone* pInstance = new CBone();

	if (FAILED(pInstance->Initialize(pAINode, iParentIndex)))
	{
		MSG_BOX("Failed to Created : CBone");
		Safe_Release(pInstance);
	}

	return pInstance;
}

HRESULT CBone::Initialize(const aiNode* pAINode, _int iParentIndex)
{
	strcpy_s(m_szName, pAINode->mName.data);

	m_iParentBoneIndex = iParentIndex;

	memcpy(&m_TransformationMatrix, &pAINode->mTransformation, sizeof(_float4x4));
	XMStoreFloat4x4(&m_TransformationMatrix, XMMatrixTranspose(XMLoadFloat4x4(&m_TransformationMatrix)));

	XMStoreFloat4x4(&m_CombinedTransformationMatrix, XMMatrixIdentity());

	return S_OK;
}

HRESULT CBone::Initialize(HANDLE hFile, DWORD& dwByte)
{
	_uint iLength = { 0 };
	if (!ReadFile(hFile, &iLength, sizeof(_uint), &dwByte, nullptr)) {
		return E_FAIL;
	}
	if (!ReadFile(hFile, m_szName, iLength, &dwByte, nullptr)) {
		return E_FAIL;
	}
	if (!ReadFile(hFile, &m_iParentBoneIndex, sizeof(_int), &dwByte, nullptr)) {
		return E_FAIL;
	}
	if (!ReadFile(hFile, &m_TransformationMatrix, sizeof(_float4x4), &dwByte, nullptr)) {
		return E_FAIL;
	}

	XMStoreFloat4x4(&m_CombinedTransformationMatrix, XMMatrixIdentity());

	return S_OK;
}

CBone* CBone::Create(HANDLE hFile, DWORD& dwByte)
{
	CBone* pInstance = new CBone();

	if (FAILED(pInstance->Initialize(hFile, dwByte)))
	{
		MSG_BOX("Failed to Created : CBone");
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CBone::Free()
{
	__super::Free();
}
