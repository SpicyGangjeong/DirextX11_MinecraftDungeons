#include "pch.h"
#include "EffectGroup_Zombie_Attacked.h"
#include "EffectParts.h"
#include "ParticlePart.h"
#include "InfoInstance.h"

CEffectGroup_Zombie_Attacked::CEffectGroup_Zombie_Attacked( ID3D11Device* pDevice, ID3D11DeviceContext* pContext )
	: CEffectGroup{ pDevice, pContext } {
}

CEffectGroup_Zombie_Attacked::CEffectGroup_Zombie_Attacked( const CEffectGroup_Zombie_Attacked& rhs )
	: CEffectGroup( rhs ) {
}

HRESULT CEffectGroup_Zombie_Attacked::Initialize_Prototype() {
	m_iClippingTextureIndex = m_pGameInstance->Get_FileNamesIndex( TEXT( "Clipping" ), "00Masking.png" );
	m_iDisolvingTextureIndex = m_pGameInstance->Get_FileNamesIndex( TEXT( "Disolving" ), "None.png" );
	return S_OK;
}
HRESULT CEffectGroup_Zombie_Attacked::Initialize( void* pArg ) {
	CTransform::TRANSFORM_DESC Desc{};
	Desc.fRotationPerSec = XMConvertToRadians( 180.0f );
	Desc.fSpeedPerSec = 10.f;

	if (FAILED( __super::Initialize( &Desc ) )) {
		return E_FAIL;
	}

	if (FAILED( Ready_Components( pArg ) )) {
		return E_FAIL;
	}
	if (FAILED( Ready_PartObjects( pArg ) )) {
		return E_FAIL;
	}
	if (FAILED( Ready_Subparts() )) {
		return E_FAIL;
	}


	return S_OK;
}

HRESULT CEffectGroup_Zombie_Attacked::Ready_Components( void* pArg ) {
	if (FAILED( __super::Ready_Components( pArg ) )) {
		return E_FAIL;
	}

	return S_OK;
}

void CEffectGroup_Zombie_Attacked::Priority_Update( _float fTimeDelta ) {
	__super::Priority_Update( fTimeDelta );
}

void CEffectGroup_Zombie_Attacked::Update( _float fTimeDelta ) {
	__super::Update( fTimeDelta );
}

void CEffectGroup_Zombie_Attacked::Late_Update( _float fTimeDelta ) {
	__super::Late_Update( fTimeDelta );
}

HRESULT CEffectGroup_Zombie_Attacked::Ready_PartObjects( void* pArg ) {
	{
		CParticlePart::PARTICLEPART_DESC ParticleDesc{};
		ParticleDesc.pParentTransform = m_pTransformCom;
		ParticleDesc.pParticleDesc = m_pGameInstance->Find_Particle( CMyTools::ToWstring( CInfoInstance::GetInstance()->m_szParticleVariation[03] ) );
		ParticleDesc.vDeltaUV = { 1.f, 1.f };
		ParticleDesc.pIndexU = nullptr;
		ParticleDesc.pIndexV = nullptr;
		if (FAILED( Add_PartObject<CParticlePart>( "Attacked", g_iStaticLevel, &m_pAttackedPart, &ParticleDesc ) )) {
			return E_FAIL;
		}
	}
	m_StartList.sort( compare_StartList() );
	return S_OK;
}

HRESULT CEffectGroup_Zombie_Attacked::Ready_Subparts() {
	return S_OK;
}

void CEffectGroup_Zombie_Attacked::Additional_BlendingShaderResources( CEffectParts* pPart ) {
	CShader* pShader = pPart->Find_Component<CShader>( "Main_CShader" );
	m_pClippingTextureCom->Bind_ShaderResource( pShader, "g_ClippingTexture", m_iClippingTextureIndex );

	_float2 vClipBoxInfo = { 1.f, 0.25f };
	pShader->Bind_RawValue( "g_vClipBoxSize", &vClipBoxInfo, sizeof( _float2 ) );

	vClipBoxInfo = { 0.f, CMyTools::Lerp_f1D( 0.f, 0.75f, pPart->Get_ProgressRatio() ) };
	pShader->Bind_RawValue( "g_vClipBoxLTPos", &vClipBoxInfo, sizeof( _float2 ) );
}

CEffectGroup_Zombie_Attacked* CEffectGroup_Zombie_Attacked::Create( ID3D11Device* pDevice, ID3D11DeviceContext* pContext ) {
	CEffectGroup_Zombie_Attacked* pInstance = new CEffectGroup_Zombie_Attacked( pDevice, pContext );

	if (FAILED( pInstance->Initialize_Prototype() )) {
		MSG_BOX( "Failed to Created : CEffectGroup_Zombie_Attacked" );
		SAFE_RELEASE( pInstance );
	}

	return pInstance;
}

CGameObject* CEffectGroup_Zombie_Attacked::Clone( void* pArg, CGameObject* pOwner ) {
	CEffectGroup_Zombie_Attacked* pInstance = new CEffectGroup_Zombie_Attacked( *this );
	pInstance->m_pOwner = pOwner;
	if (FAILED( pInstance->Initialize( pArg ) )) {
		MSG_BOX( "Failed to Cloned : CEffectGroup_Zombie_Attacked" );
		SAFE_RELEASE( pInstance );
	}

	return pInstance;
}

void CEffectGroup_Zombie_Attacked::Free() {
	for (auto& Pair : m_PartObjects) {
		Pair.second->Set_Dead();
	}

	__super::Free();

	SAFE_RELEASE( m_pAttackedPart );
}

void CEffectGroup_Zombie_Attacked::Describe_Entity() {
}