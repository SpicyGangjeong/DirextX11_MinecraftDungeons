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

		string strTo(size_needed, 0);
		WideCharToMultiByte(CP_UTF8, 0, var.c_str(),
			(int)var.size(), &strTo[0], size_needed, nullptr, nullptr);

		return strTo;
	}

	// string --> wstring 변환
	static _wstring ToWstring(const _string& var)
	{
		int size_needed = MultiByteToWideChar(CP_UTF8, 0, var.c_str(),
			(int)var.size(), nullptr, 0);

		wstring wstrTo(size_needed, 0);
		MultiByteToWideChar(CP_UTF8, 0, var.c_str(),
			(int)var.size(), &wstrTo[0], size_needed);

		return wstrTo;
	}

	static _float Lerp_f1D(_float fA, _float fB, _float fRatio)
	{
		return fA + (fB - fA) * fRatio;
	}

	static _float InverseLerp_f1D(_float fA, _float fB, _float fValue)
	{
		if (fA == fB) return 0.0f;
		return (fValue - fA) / (fB - fA);
	}
	static void CorrectTriangleToUpHead(_float3& dotA, _float3& dotB, _float3& dotC) { // A -> B, A- >C 가 업벡터 방향으로 외적되도록 B C를 교정
		_vector vDotA = XMLoadFloat3(&dotA);
		_vector vDotB = XMLoadFloat3(&dotB);
		_vector vDotC = XMLoadFloat3(&dotC);
		_vector vCross = XMVector3Cross(vDotB - vDotA, vDotC - vDotA);
		if (0 > XMVectorGetY(vCross)) {
			swap(dotB, dotC);
		}
	}

	static _bool IntersectTri(
		const _fvector& vPos, const _fvector& vDir,
		const _fvector& vertexA,const _gvector& vertexB, const _hvector& vertexC, 
		_float& t, _float& u, _float& v )
	{
		_vector edge1 = vertexB - vertexA;
		_vector edge2 = vertexC - vertexA;
		_vector ray_cross_edge2 = XMVector3Cross(vDir, edge2);
		_float det = XMVectorGetX(XMVector3Dot(edge1, ray_cross_edge2));

		if (fabsf(det) <= FLT_EPSILON) {
			return false;
		}
		_float inverseDet = 1.f / det;
		_vector tv = XMVectorSubtract(vPos, vertexA);

		u = XMVectorGetX(XMVector3Dot(tv, ray_cross_edge2)) * inverseDet;
		if (u < 0.f || u > 1.f) return false;
		_vector q = XMVector3Cross(tv, edge1);
		v = XMVectorGetX(XMVector3Dot(vDir, q)) * inverseDet;
		if (v < 0.f || u + v > 1.f) return false;
		t = XMVectorGetX(XMVector3Dot(edge2, q)) * inverseDet;

		return t >= 0.f;
	}
	static _float3 WorldToScreen(const _float3& vWorld, _fmatrix matWorld, _cmatrix matView, _cmatrix matProj, const D3D11_VIEWPORT& vp)
	{
		_vector vNDCPos = XMLoadFloat3(&vWorld);
		vNDCPos = XMVector3TransformCoord(vNDCPos, matWorld);
		vNDCPos = XMVector3TransformCoord(vNDCPos, matView);
		vNDCPos = XMVector3TransformCoord(vNDCPos, matProj);

		_float3 ndc;
		XMStoreFloat3(&ndc, vNDCPos);

		_float3 screen;
		screen.x = vp.TopLeftX + (ndc.x + 1.0f) * 0.5f * vp.Width;
		screen.y = vp.TopLeftY + (1.0f - ndc.y) * 0.5f * vp.Height;
		screen.z = vp.MinDepth + ndc.z * (vp.MaxDepth - vp.MinDepth);

		return screen;
	}

};
NS_END