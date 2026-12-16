#pragma once
#include "../includes.h"
#include "../game/game.h"
#include <string>

#undef max

class CCSGOInput
{
public:
	char pad_0[0x228]; //0x0000
	bool bBlockShot; //0x0228
	bool bInThirdPerson; //0x0229
	char pad_1[0x6]; //0x022A
	QAngle vecThirdPersonAngles; //0x0230
	char pad_2[0x14]; //0x023C
	int64_t nButtonPressed; //0x0250
	int64_t nButtonCpy; //0x0258
	int64_t nButtonUnpressed; //0x0260
	char pad_3[0x8]; //0x0268
	float flForwardMove; //0x0270
	float flLeftMove; //0x0274
	float flUpMove; //0x0278
	int32_t nMouseDeltaX; //0x027C
	int32_t nMouseDeltaY; //0x0280
	int32_t nSubtickCount; //0x0284
	char pad_4[0x400]; //0x0288
	QAngle vecViewAngles; //0x0688
	int32_t nTargetEntityIdx; //0x0694
	int32_t nSwitchTick; //0x0698
	char pad_5[0xAC]; //0x069C
	int64_t nLastMoveKey; //0x0748
	bool bLastKeyPressing; //0x0750
	char pad_6[0x467]; //0x0751
	int32_t nInputState; //0x0BB8
	int32_t nAttackMask; //0x0BBC
	int32_t nAttackStartHistoryIndex1; //0x0BC0
	int32_t nAttackStartHistoryIndex2; //0x0BC4
	int32_t nAttackStartHistoryIndex3; //0x0BC8
};

enum ECommandButtons : std::uint64_t
{
	IN_ATTACK = 1 << 0,
	IN_JUMP = 1 << 1,
	IN_DUCK = 1 << 2,
	IN_FORWARD = 1 << 3,
	IN_BACK = 1 << 4,
	IN_USE = 1 << 5,
	IN_LEFT = 1 << 7,
	IN_RIGHT = 1 << 8,
	IN_MOVELEFT = 1 << 9,
	IN_MOVERIGHT = 1 << 10,
	IN_SECOND_ATTACK = 1 << 11,
	IN_RELOAD = 1 << 13,
	IN_SPRINT = 1 << 16,
	IN_JOYAUTOSPRINT = 1 << 17,
	IN_SHOWSCORES = 1ULL << 33,
	IN_ZOOM = 1ULL << 34,
	IN_LOOKATWEAPON = 1ULL << 35
};

class CMsgQAngle
{
public:
	class CBasePB* base;
	char pad_0008[16];
	QAngle angValue;
	char pad_0024[92];
};
class CBasePB
{
public:
	void* __vftable;
	uint32_t nHasBits;
	uint64_t nCachedBits;
	char pad_0014[48];
	void bit(uint32_t nBits) {
		nCachedBits |= nBits;
	}
};
class CCSGOInterpolationInfoPB
{
public:
	class CBasePB* base;
	char pad_0008[16];
	float flFraction;
	int32_t nSrcTick;
	int32_t nDstTick;
	char pad_0024[28];
};
class CInButtonStatePB
{
public:
	class CBasePB* base;
	int64_t nValue;
	int64_t nValueChanged;
	int64_t nValueScroll;
	char pad_0020[32];
};
class CSubtickMoveStep
{
public:
	class CBasePB* base;
	char pad_0008[16];
	int64_t nButton;
	bool nPressed;
	char pad_0021[3];
	float flWhen;
	float flAnalogForwardDelta;
	float flAnalogLeftDelta;
	char pad_0030[24];
};
class CSGOInputHistoryEntryPB
{
public:
	class CBasePB* base;
	char pad_0008[16];
	class CMsgQAngle* pViewCmd;
	class CMsgQAngle* pShootPosition;
	char pad_0028[24];
};
class CBaseUserCmdPB
{
public:
	void* __vftable;
	uint32_t nHasBits;
	int64_t nCachedBits;
	void* pArena;
	int32_t nCurrentSize;
	int32_t nTotalSize;
	class CSubtickMoveStep* pRep;
	char pad_002C[8];
	class CInButtonStatePB* pInButtonState;
	class CMsgQAngle* pViewAngles;
	int32_t nLegacyCommandNumber;
	int32_t nClientTick;
	float flForwardMove;
	float flSideMove;
	float flUpMove;
	int32_t nImpulse;
	int32_t nWeaponSelect;
	int32_t nRandomSeed;
	int32_t nMousedX;
	int32_t nMousedY;
	uint32_t nConsumedServerAngleChanges;
	int32_t nCmdFlags;
	uint32_t nPawnEntityHandle;
	char pad_0078[4];
};
template <typename T>
struct RepeatedPtrField_t
{
	struct Rep_t
	{
		int nAllocatedSize;
		T* tElements[(std::numeric_limits<int>::max() - 2 * sizeof(int)) / sizeof(void*)];
	};

	void* pArena;
	int nCurrentSize;
	int nTotalSize;
	Rep_t* pRep;
};
class CCSGOInputHistoryEntryPB : public CBasePB
{
public:
	CMsgQAngle* pViewAngles; // 0x18
	/*CMsgVector*/void* pShootPosition; // 0x20
	/*CMsgVector*/void* pTargetHeadPositionCheck; // 0x28
	/*CMsgVector*/void* pTargetAbsPositionCheck; // 0x30
	/*CMsgVector*/void* pTargetAngPositionCheck; // 0x38
	CCSGOInterpolationInfoPB* cl_interp; // 0x40
	CCSGOInterpolationInfoPB* sv_interp0; // 0x48
	CCSGOInterpolationInfoPB* sv_interp1; // 0x50
	CCSGOInterpolationInfoPB* player_interp; // 0x58
	int nRenderTickCount; // 0x60
	float flRenderTickFraction; // 0x64
	int nPlayerTickCount; // 0x68
	float flPlayerTickFraction; // 0x6C
	int nFrameNumber; // 0x70
	int nTargetEntIndex; // 0x74
};
class CCSGOUserCmdPB
{
public:
	std::uint32_t nHasBits; //0x0
	std::uint64_t nCachedSize; //0x4
	RepeatedPtrField_t<CCSGOInputHistoryEntryPB> inputHistoryField; //0xC
	CBaseUserCmdPB* pBaseCmd; //0x14 //0x40
	bool bLeftHandDesired; //0x1C
	bool bIsPredictingBodyShotFX;
	bool bIsPredictingHeadShotFX;
	bool bIsPredictingKillRagdolls;
	std::int32_t nAttack3StartHistoryIndex; //0x20
	std::int32_t nAttack1StartHistoryIndex; //0x24
	std::int32_t nAttack2StartHistoryIndex; //0x28

	void CheckAndSetBits(std::uint32_t nBits)
	{
		if (!(nHasBits & nBits))
			nHasBits |= nBits;
	}
};
class CInButtonState
{
public:
	void* __vftable;
	int64_t nValue;
	int64_t nValueChanged;
	int64_t nValueScroll;
	char pad_0020[32];
};
class CUserCmd
{
public:
	char pad_0000[0x18];
	class CCSGOUserCmdPB csgoUserCmd;
	class CInButtonState nButtons;
	char pad_0098[24];

	CCSGOInputHistoryEntryPB* GetInputHistoryEntry(int nIndex)
	{
		if (nIndex >= csgoUserCmd.inputHistoryField.pRep->nAllocatedSize || nIndex >= csgoUserCmd.inputHistoryField.nCurrentSize)
			return nullptr;

		return csgoUserCmd.inputHistoryField.pRep->tElements[nIndex];
	}

	void SetSubTickAngle(const QAngle& angView)
	{
		for (int i = 0; i < this->csgoUserCmd.inputHistoryField.pRep->nAllocatedSize; i++)
		{
			CCSGOInputHistoryEntryPB* pInputEntry = this->GetInputHistoryEntry(i);
			if (!pInputEntry || !pInputEntry->pViewAngles)
				continue;

			pInputEntry->pViewAngles->angValue = angView;
			//pInputEntry->nCachedBits |= EInputHistoryBits::INPUT_HISTORY_BITS_VIEWANGLES;
		}
	}
};

/*struct CUtlSymbolLarge {
	char* m_pString;
};*/
class CUtlString {
public:
	const char* Get() {
		PTR* stra = *(PTR**)(this);
		return stra == nullptr ? "" : (const char*)stra;
	}
};

using namespace exitscam::schemas;

class CGameSceneNode {
public:
	char pad[client_dll::CGameSceneNode::m_vecAbsOrigin];
	Vector3 m_vecAbsOrigin;
};

class CEntityIdentity {
public:
	char pad[client_dll::CEntityIdentity::m_designerName];
	CUtlString m_designerName;
};
class CEntityInstance {
public:
	char pad[client_dll::CEntityInstance::m_pEntity];
	CEntityIdentity* m_pEntity;
};

class C_BaseEntity : public CEntityInstance {
public:
	char pad[client_dll::C_BaseEntity::m_pGameSceneNode - sizeof(CEntityInstance)];
	CGameSceneNode* m_pGameSceneNode;
};

class CBasePlayerController : public C_BaseEntity {
public:
	char pad[client_dll::CBasePlayerController::m_steamID - sizeof(C_BaseEntity)];
	uint64_t m_steamId;
};

class CCSPlayerController : public CBasePlayerController {
public:
	char pad[client_dll::CCSPlayerController::m_sSanitizedPlayerName - sizeof(CBasePlayerController)];
	CUtlString m_sSanitizedPlayerName;
};

/// this class is a complete mess, please rewrite this as fast as you can
class CEntityList {
private:
	static inline bool m_bInitialized;
public:
	static inline PTR m_pEntityList;
	void Init(PTR* entlist) {
		m_pEntityList = (PTR)entlist;
		m_bInitialized = true;
		//TODO: something with m_bInitialized?? i dont know what to do with it lmao
	}
	/** @brief Gets a list of every entity currently ingame (default: not counting players)
	* @brief 
	* 
	* @param startidx: index to start from (64 is not players, 0-64 is player entities)
	* @param endidx: end index
	* 
	* @returns std::vector<C_BaseEntity> */
	std::vector<C_BaseEntity*> GetEntities(int startidx = 64, int endidx = 1024) const {
		std::vector<C_BaseEntity*> result;
		for (int i = startidx; i < endidx; i++) {
			PTR listEntry = mem::read<PTR>((PTR)m_pEntityList + static_cast<unsigned long long>(0x8) * (i >> 9) + 0x10);
			if (listEntry == NULL)
				continue;
			C_BaseEntity* entity = mem::read<C_BaseEntity*>(listEntry + static_cast<unsigned long long>(0x70) * (i & 0x1FF));
			if (entity == nullptr)
				continue;
			result.push_back(entity);
		}
		return result;
	}
	/** @brief Gets a list of every entity with the specified designer name
	* 
	* @param designerName: designer name from https://cs2.poggu.me/dumped-data/entity-list/
	* 
	* @returns std::vector<C_BaseEntity> */
	template <typename T>
	std::vector<T*> GetEntitiesByDesignerName(const char* designerName) {
		std::vector<T*> result;
		for (int i = 64; i < 1024 * 2; i++) {
			PTR listEntry = mem::read<PTR>((PTR)m_pEntityList + static_cast<unsigned long long>(0x8) * (i >> 9) + 0x10);
			if (listEntry == NULL)
				continue;
			C_BaseEntity* entity = mem::read<C_BaseEntity*>(listEntry + static_cast<unsigned long long>(0x70) * (i & 0x1FF));
			if (entity == nullptr)
				continue;
			CEntityIdentity* entIdentity = entity->m_pEntity;
			if (entIdentity == nullptr)
				continue;
			if (std::string(entIdentity->m_designerName.Get()) == designerName)
				result.push_back(reinterpret_cast<T*>(entity));
		}
		return result;
	}
	std::vector<C_BaseEntity*> GetEntitiesByDesignerName(const char* designerName) const {
		std::vector<C_BaseEntity*> result;
		for (int i = 64; i < 1024 * 2; i++) {
			PTR listEntry = mem::read<PTR>((PTR)m_pEntityList + static_cast<unsigned long long>(0x8) * (i >> 9) + 0x10);
			if (listEntry == NULL)
				continue;
			C_BaseEntity* entity = mem::read<C_BaseEntity*>(listEntry + static_cast<unsigned long long>(0x70) * (i & 0x1FF));
			if (entity == nullptr)
				continue;
			CEntityIdentity* entIdentity = entity->m_pEntity;
			if (entIdentity == nullptr)
				continue;
			if (std::string(entIdentity->m_designerName.Get()) == designerName)
				result.push_back(entity);
		}
		return result;
	}
	/* * @brief Gets the first entity found that has the specified designer name
	* 
	* @returns C_BaseEntity pointer of the entity found */
	template <typename T>
	T* GetFirstEntityByDesignerName(const char* designerName) {
		for (int i = 64; i < 1024 * 2; i++) {
			PTR listEntry = mem::read<PTR>((PTR)m_pEntityList + static_cast<unsigned long long>(0x8) * (i >> 9) + 0x10);
			if (listEntry == NULL)
				continue;
			C_BaseEntity* entity = mem::read<C_BaseEntity*>(listEntry + static_cast<unsigned long long>(0x70) * (i & 0x1FF));
			if (entity == nullptr)
				continue;
			CEntityIdentity* entIdentity = entity->m_pEntity;
			if (entIdentity == nullptr)
				continue;
			if (std::string(entIdentity->m_designerName.Get()) == designerName)
				return reinterpret_cast<T*>(entity);
		}
		return nullptr;
	}
	C_BaseEntity* GetFirstEntityByDesignerName(const char* designerName) const {
		for (int i = 64; i < 1024 * 2; i++) {
			PTR listEntry = mem::read<PTR>((PTR)m_pEntityList + static_cast<unsigned long long>(0x8) * (i >> 9) + 0x10);
			if (listEntry == NULL)
				continue;
			C_BaseEntity* entity = mem::read<C_BaseEntity*>(listEntry + static_cast<unsigned long long>(0x70) * (i & 0x1FF));
			if (entity == nullptr)
				continue;
			CEntityIdentity* entIdentity = entity->m_pEntity;
			if (entIdentity == nullptr)
				continue;
			if (std::string(entIdentity->m_designerName.Get()) == designerName)
				return entity;
		}
		return nullptr;
	}
};

template <typename T>
class C_Handle {
public:
	PTR m_CoolBitMask;
	T* Get() {
		if ((uint32_t)m_CoolBitMask == 0xFFFFFFFF)
			return nullptr;
		PTR entry = mem::read<PTR>(CEntityList::m_pEntityList + static_cast<unsigned long long>(0x8) * ((m_CoolBitMask & 0x7FFF) >> 9) + 0x10);
		if (!mem::valid(entry))
			return nullptr;
		return mem::read<T*>(entry + static_cast<unsigned long long>(0x70) * (m_CoolBitMask & 0x1FF));
	}
	template <typename TT = C_BaseEntity>
	TT* GetAs() {
		return static_cast<TT*>(Get());
	}
};

class C_CSPlayerPawn {
public:
	char pad[client_dll::C_BasePlayerPawn::m_hController];
	C_Handle<CBasePlayerController> m_hController;
};

class C_Chicken : public C_BaseEntity {
public:
	char pad[client_dll::C_Chicken::m_leader - sizeof(C_BaseEntity)]; //i fucked with this shit for an hour before i realized it inherits from C_BaseEntity
	C_Handle<C_CSPlayerPawn> m_leader;
};