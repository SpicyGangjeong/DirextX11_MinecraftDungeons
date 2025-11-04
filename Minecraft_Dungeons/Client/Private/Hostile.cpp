#include "pch.h"
#include "Hostile.h"
#include "FSMPart.h"
#include "FontObject_Damage.h"
#include "State_Monster_Basic.h"
#include "DropItem.h"
#include "EffectGroup_Flamed.h"
#include "InfoInstance.h"
#include "BuffPart.h"

CHostile::CHostile(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CContainerObject(pDevice, pContext)
{
}

CHostile::CHostile(const CHostile& rhs)
	:CContainerObject(rhs),
	m_pInfoInstance(CInfoInstance::GetInstance())
{
	SAFE_ADDREF(m_pInfoInstance);
}

void CHostile::Priority_Update(_float fTimeDelta)
{
	m_pTransformCom->RewindMomentum();
	__super::Priority_Update(fTimeDelta);
}

void CHostile::Update(_float fTimeDelta)
{
	pair<CGameObject*, _float> pairTarget = m_pInfoInstance->Get_NearestPlayerForce(m_pTransformCom->Get_State(STATE::POSITION));
	if (nullptr == pairTarget.first) {

	}
	else {
		Set_Target(pairTarget.first);
		XMStoreFloat4(&m_vTargetPos, pairTarget.first->Find_Component<CTransform>("Main_CTransform")->Get_State(STATE::POSITION));
		m_fTargetDistance = pairTarget.second;
		if (m_pTarget->isDead()) {
			SAFE_RELEASE(m_pTarget);
		}
	}
	__super::Update(fTimeDelta);

	{ // 용암 셀 체크
		_ubyte ubyteCellInfo = m_pNavigationCom->Get_CellAttribute();
		if ((ubyteCellInfo & (_ubyte)CELL_ATTRIBUTE::DAMMAGABLE) > 0) {
			m_pBuffPart->Push_Buff(CBuffPart::BUFFID::FIRE);
		}
	}
}
void CHostile::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
}

HRESULT CHostile::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CHostile::Initialize(void* pArg)
{
	m_iCollisionID = ENUM_CLASS(COLLIDABLEOBJECT::MONSTER);
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_PartObjects())) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CHostile::Ready_PartObjects() 
{
	/* BuffPart */
	{
		CBuffPart::BUFFEFFECTS BuffEffects = {};
		BuffEffects.pParentTransform = m_pTransformCom;
		BuffEffects.funcEnterEvent[ENUM_CLASS(CBuffPart::BUFFID::FIRE)] = [this]() {
			if (nullptr != m_pFlameEffect) {
				m_pFlameEffect->Set_Dead();
				SAFE_RELEASE(m_pFlameEffect);
				assert(false);
			}
			CEffectGroup::EFFECTGROUP_DESC Desc = {};
			Desc.vScale = { 1.f, 1.f, 1.f };
			Desc.vEulerRadian = { 0.f, 0.f, 0.f };
			XMStoreFloat3(&Desc.vTranslation, m_pTransformCom->Get_State(STATE::POSITION));
			Desc.fMaximumLifeTime = Desc.fAnimDuration = FLT_MAX;
			Desc.fPlaySpeed = 1.f;
			if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_Flamed>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, nullptr, (CGameObject**)&m_pFlameEffect))) {
				assert(false);
			}
			SAFE_ADDREF(m_pFlameEffect);

			_uint iSound = SOUND::SD_KIND::ENV_Burn;
			m_pGameInstance->Sound_Play((SOUND::SD_KIND)iSound, SD_CHANNEL_GROUP::EFFECT, false, true);
			};
		BuffEffects.funcActiveEvent[ENUM_CLASS(CBuffPart::BUFFID::FIRE)] = [this](_float fStrength) {  Get_Dammage(fStrength, false); };
		BuffEffects.funcPassiveEvent[ENUM_CLASS(CBuffPart::BUFFID::FIRE)] = [this]() { m_pFlameEffect->Find_Component<CTransform>("Main_CTransform")->Set_State(STATE::POSITION, m_pTransformCom->Get_State(STATE::POSITION)); };
		BuffEffects.funcEndEvent[ENUM_CLASS(CBuffPart::BUFFID::FIRE)] = [this]() { m_pFlameEffect->Set_Dead(); SAFE_RELEASE(m_pFlameEffect); };

		BuffEffects.funcEnterEvent[ENUM_CLASS(CBuffPart::BUFFID::REGENERATION)] = nullptr;
		BuffEffects.funcActiveEvent[ENUM_CLASS(CBuffPart::BUFFID::REGENERATION)] = nullptr;
		BuffEffects.funcPassiveEvent[ENUM_CLASS(CBuffPart::BUFFID::REGENERATION)] = nullptr;
		BuffEffects.funcEndEvent[ENUM_CLASS(CBuffPart::BUFFID::REGENERATION)] = nullptr;
		if (FAILED(Add_PartObject<CBuffPart>("BUFF", g_iStaticLevel, &m_pBuffPart, &BuffEffects))) {
			return E_FAIL;
		}
	}
	return S_OK;
}

HRESULT CHostile::Render()
{
	return S_OK;
}

void CHostile::Set_Target(CGameObject* pTarget)
{
	SAFE_RELEASE(m_pTarget);
	m_pTarget = pTarget;
	SAFE_ADDREF(m_pTarget);
}

void CHostile::Get_Dammage(_float fDamage, _bool bCritical)
{
	_uint iDamage = (_int)(fDamage + (fDamage * bCritical));
	_wstring wstrContents = to_wstring((_uint)fDamage);
	_wstring wstrFontKey = TEXT("HYHL");
	m_iHp -= iDamage;
	if (m_iHp <= 0.f) {
		DropItem();
		m_bDead = true;
	}
	CFontObject_Damage::FONTOBJECTDAMAGE_DESC FontDesc = {};
	XMStoreFloat3(&FontDesc.vInitialPos, m_pTransformCom->Get_State(STATE::POSITION));
	FontDesc.vInitialPos.y += m_pTransformCom->Get_Scale().y + 1.5f;
	FontDesc.fSpeedPerSec = 0.075f;
	FontDesc.fMaxDuration = 0.75f;
	FontDesc.fRotationPerSec = 0.f;
	FontDesc.fRadius = 10.f;
	FontDesc.bCritical = bCritical;
	FontDesc.pContents = &wstrContents;
	FontDesc.pFontKey = &wstrFontKey;
	{
		_vector vDir = m_pTransformCom->Get_State(STATE::POSITION) - XMLoadFloat4(&m_vTargetPos);
		_vector vUp = { 0.f, 1.f, 0.f, 0.f };
		XMVECTOR vTilted = XMVector3Normalize(
			XMVectorLerp(vDir, vUp, 0.78f)
		);
		XMStoreFloat3(&FontDesc.vInitialDirection, vTilted);
	}
	if (true == bCritical) {
		FontDesc.vColor = CMyTools::ColorRGBA_HEXtoFLOAT4(0xefa3b6ff);
	}
	else {
		FontDesc.vColor = CMyTools::ColorRGBA_HEXtoFLOAT4(0xd0be88ff);;
	}
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CFontObject_Damage>(g_iStaticLevel, CURRENT_LEVEL, LAYER_FONT, &FontDesc))) {
		assert(false);
	}
}

_float CHostile::ProccessMomentum(CFSMPart* pFSMPart, _float fTimeDelta)
{
	_vector vCurrentDir = m_pTransformCom->Get_CurrentMomentum();
	_vector vCurrentPos = m_pTransformCom->Get_State(STATE::POSITION);
	if (SUCCEEDED(m_pNavigationCom->isMove(vCurrentPos, vCurrentDir, vCurrentDir))) {
		if (SUCCEEDED(m_pGameInstance->IsMove(vCurrentPos, vCurrentDir, m_fObstacleRadius, vCurrentDir))) {
			_vector vDest = XMVectorSetW(vCurrentDir, 0.f) + vCurrentPos;
			if (SUCCEEDED(m_pNavigationCom->isIn(vDest))) {
				m_fDelayedTime = 0.f;
				m_pTransformCom->Set_State(STATE::POSITION, vDest);
				return XMVectorGetX(XMVector3Length(vCurrentDir));
			}
		}
		else {
			m_fDelayedTime += fTimeDelta;
			m_pTransformCom->BookMomentum(XMVectorGetX(XMVector3LengthSq(vCurrentDir)) * m_pTransformCom->Get_State(STATE::RIGHT));
			if (m_fDelayedTime > 0.4f) {
				//pFSMPart->ChangeState(CState_Monster_Basic::MONSTER_BASIC_STATE::IDLE);
			}
			return 0.f;
		}
	}
	return 0.f;
}

void CHostile::DropItem()
{
	CDropItem::DROPITEM_DESC Desc{};
	Desc.iItemCode = 0;
	Desc.vDeltaDirection = { 0.f, 0.f, 0.f };
	Desc.Desc.iCurrentCellIndex = m_pNavigationCom->Get_CurrentCellIndex();
	Desc.Desc.pCells = new vector<CCell*>(*m_pNavigationCom->Get_CellPtr());
	XMStoreFloat3(&Desc.vInitialPos, m_pTransformCom->Get_State(STATE::POSITION));
	m_pGameInstance->Add_GameObject_ToLayer<CDropItem>(g_iStaticLevel, CURRENT_LEVEL, LAYER_ITEM, &Desc);
}

void CHostile::Free()
{
	__super::Free();
	for (auto& Pair : m_PartObjects) {
		Pair.second->Set_Dead();
	}
	if (nullptr != m_pFlameEffect) {
		m_pFlameEffect->Set_Dead();
		SAFE_RELEASE(m_pFlameEffect);
	}
	SAFE_RELEASE(m_pBuffPart);
	SAFE_RELEASE(m_pTarget);
	SAFE_RELEASE(m_pNavigationCom);
	SAFE_RELEASE(m_pInfoInstance);
}

void CHostile::Describe_Entity()
{
}
