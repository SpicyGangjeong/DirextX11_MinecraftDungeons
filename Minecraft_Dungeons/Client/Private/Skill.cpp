#include "pch.h"
#include "Skill.h"

CSkill::CSkill(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: m_pDevice{ pDevice }
	, m_pContext{ pContext }
	, m_pGameInstance{ CGameInstance::GetInstance() }
{
	SAFE_ADDREF(m_pGameInstance);
	SAFE_ADDREF(m_pDevice);
	SAFE_ADDREF(m_pContext);
}

void CSkill::Reduce_CoolTime(_float fTimeDelta)
{
	GUI::Text("Remaining CoolTime : %f", m_fRemainingCoolTime);
	if (m_pGameInstance->Key_Up(DIK_L)) {
		m_fRemainingCoolTime = m_fInitialCoolTime;
	}
	if (m_fRemainingCoolTime > 0) {
		m_fRemainingCoolTime -= fTimeDelta;
	}
	if (m_fRemainingCoolTime < 0) {
		m_fRemainingCoolTime = 0.f;
	}
}

HRESULT CSkill::Bind_ShaderResource(CShader* pShader, const _char* pConstantName)
{
	return m_pTextureCom->Bind_ShaderResource(pShader, pConstantName, m_iSerialCode);
}

HRESULT CSkill::Render_CoolTime(class CTransform* pTransform, const _char* pConstantTransformName, class CShader* pShader, _uint iPassIndex, class CVIBuffer* pVIBuffer, const _char* pConstantTextureName)
{
	if (0.f == m_fRemainingCoolTime) {
		return S_OK;
	}

	_float4x4 pCoverTransform = *pTransform->Get_WorldMatrixPtr();
	pCoverTransform._43 *= 0.99f; // 스킬 슬롯 위치 가져옴, 쿨타임은 그보다 앞에있어야 해서 보정해줌

	_uint iOld = 0;
	m_pContext->RSGetScissorRects(&iOld, nullptr);
	vector<D3D11_RECT> rcOlds = {};

	if (iOld > 0) {
		rcOlds.resize(iOld);
		m_pContext->RSGetScissorRects(&iOld, &rcOlds[0]);
	}

	D3D11_VIEWPORT vp = { };
	_uint iA = 1;
	m_pContext->RSGetViewports(&iA, &vp);

	// 쿨타임에 비례해서 렉트 자르기 해줌
	D3D11_RECT rc = { 0, 0,
		(LONG)(pCoverTransform._41 + pCoverTransform._11 * 0.5f), 
		(LONG)(-pCoverTransform._42 + pCoverTransform._22 * 0.5f) 
	};
	rc.right += (LONG)(vp.Width * 0.5f);
	rc.bottom += (LONG)(vp.Height * 0.5f);
	rc.left = rc.right - (LONG)pCoverTransform._11;
	rc.top = rc.bottom - (LONG)(pCoverTransform._22 * ( m_fRemainingCoolTime / m_fInitialCoolTime ));
	m_pContext->RSSetScissorRects(1, &rc);

	GUI::Begin("SkillCoolTime");
	GUI::Text("L: %d, T: %d, R: %d, B: %d", rc.left, rc.top, rc.right, rc.bottom);
	GUI::End();

	ID3D11RasterizerState* pRsOld = {};
	m_pContext->RSGetState(&pRsOld); // 레스터라이즈 스테이지 백업

	// 시저렉트 스테이지로 변경
	m_pGameInstance->Set_RenderState(RENDERSTATE::RASTERIZE, TEXT("RS_SCISSOR"));

	if (FAILED(pShader->Bind_Matrix(pConstantTransformName, &pCoverTransform))) {
		return E_FAIL;
	}
	if (FAILED(m_pCoverTextureCom->Bind_ShaderResource(pShader, pConstantTextureName, 2))) {
		return E_FAIL;
	}
	if (FAILED(pShader->Begin(iPassIndex))) {
		return E_FAIL;
	}
	if (FAILED(pVIBuffer->Bind_Resources())) {
		return E_FAIL;
	}
	if (FAILED(pVIBuffer->Render())) {
		return E_FAIL;
	}

	if (iOld > 0) { // 이전 렉트가 있었으면 복구
		m_pContext->RSSetScissorRects(iOld, &rcOlds[0]);
	}
	else {
		m_pContext->RSSetScissorRects(iOld, nullptr);
	}
	m_pContext->RSSetState(pRsOld); // 이전 레스터라이즈 스테이트로 복귀
	SAFE_RELEASE(pRsOld);
	return S_OK;
}


HRESULT CSkill::Initialize(void* pArg) 
{
	if (nullptr == pArg) {
		return E_FAIL;
	}
	m_pTextureCom = m_pGameInstance->Clone_Prototype<CTexture>(ENUM_CLASS(LEVEL::STATIC), m_pGameInstance->Find_Textures(TEXT("Skill")));
	if (nullptr == m_pTextureCom) {
		return E_FAIL;
	}
	SAFE_ADDREF(m_pTextureCom); // 이거 해제하려면 맨 아래 텍스쳐 두번 해제해야함

	m_pCoverTextureCom = m_pGameInstance->Clone_Prototype<CTexture>(ENUM_CLASS(LEVEL::STATIC), m_pGameInstance->Find_Textures(TEXT("SkillSlot")));
	if (nullptr == m_pCoverTextureCom) {
		return E_FAIL;
	}
	SAFE_ADDREF(m_pCoverTextureCom); // 이거 해제하려면 맨 아래 텍스쳐 두번 해제해야함

	SKILLDESC* pDesc = static_cast<SKILLDESC*>(pArg);
	m_iSerialCode = pDesc->iSerialCode;
	m_fSizeX = pDesc->vSize.x;
	m_fSizeY = pDesc->vSize.y;

	return S_OK;
}

void CSkill::Free()
{
	SAFE_RELEASE(m_pGameInstance);
	SAFE_RELEASE(m_pDevice);
	SAFE_RELEASE(m_pContext);
	SAFE_RELEASE(m_pTextureCom);
	SAFE_RELEASE(m_pTextureCom);
	SAFE_RELEASE(m_pCoverTextureCom);
	SAFE_RELEASE(m_pCoverTextureCom);
}
