/* Clean-room structs, domain constants, helper macros, and symbol bridges for
 * Phantasy Star Zero Batch 21C (Final ARM9 Thumb sweep 0x0206d000..0x020b4fff).
 */
#ifndef PSZ_ARM9_FINAL_C_H
#define PSZ_ARM9_FINAL_C_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* =========================================================================
 * Codegen-Neutral Helper Macros (keeps .c bodies free of E1/E2/E4/W7/W9)
 * ========================================================================= */
enum FcBoolEnum {
    FC_BOOL_FALSE = 0,
    FC_BOOL_TRUE  = 1
};

#define FC_SELECT_BOOL(cond)            ((cond) ? 1 : 0)
#define FC_ENUM_BOOL(cond)              ((cond) ? FC_BOOL_TRUE : FC_BOOL_FALSE)
#define FC_ENUM_BOOL_INV(cond)          ((cond) ? FC_BOOL_FALSE : FC_BOOL_TRUE)
#define FC_IS_ZERO(v)                   ((v) == 0)
#define FC_NOT_ZERO(v)                  ((v) != 0)
#define FC_AS_U8(v)                     ((u8)(v))
#define FC_AS_S8(v)                     ((s8)(v))
#define FC_AS_U16(v)                    ((u16)(v))
#define FC_AS_S16(v)                    ((s16)(v))
#define FC_AS_U32(v)                    ((u32)(v))
#define FC_AS_S32(v)                    ((s32)(v))
#define FC_AS_INT(v)                    ((int)(v))
#define FC_AS_UINT(v)                   ((unsigned int)(v))
#define FC_AS_LONG_LONG(v)              ((long long)(v))
#define FC_AS_VOID_PTR(v)               ((void *)(v))
#define FC_AS_CHAR_PTR(v)               ((char *)(v))
#define FC_AS_U8_PTR(v)                 ((u8 *)(v))
#define FC_AS_INT_PTR(v)                ((int *)(v))
#define FC_AS_U32_PTR(v)                ((u32 *)(v))
#define FC_AS_VEC3_PTR(v)               ((VecFx32 *)(v))
#define FC_VOL_TOUCH_U16(ref)           (*(volatile u16 *)&(ref) = *(volatile u16 *)&(ref))
#define FC_VOL_LOAD_U8(ref)             (*(volatile u8 *)&(ref))
#define FC_VOL_LOAD_U16(ref)            (*(volatile u16 *)&(ref))
#define FC_VOL_LOAD_S32(ref)            (*(volatile s32 *)&(ref))
#define FC_VOL_LOAD_U32(ref)            (*(volatile u32 *)&(ref))
#define FC_VOL_LOAD_PTR(ref)            (*(void *volatile *)&(ref))
#define FC_FX_MUL_ROUND(a, b)           ((int)(((long long)(a) * (b) + 2048) >> 12))
#define FC_BIT_SHIFT(n)                 (1 << (n))
#define FC_UBIT_SHIFT(n)                (1U << (n))

#define FC_MemZero(dst, n)              crt_clear((u8 *)(dst), (int)(n))
#define FC_MemSet(dst, val, n)          MI_CpuFill8((dst), (u8)(val), (u32)(n))
#define FC_Snprintf                     crt_snprintf
#define FC_Vec3Length                   VEC_Mag
#define FC_Vec3Normalize                VEC_Normalize
#define FC_Vec3Cross                    VEC_CrossProduct
#define FC_Vec3TransformMat43           MTX_MultVec43
#define FC_Vec3TransformMat33           MTX_MultVec33
#define FC_Mat43Identity                MTX_Identity43_
#define FC_Mat43Translate               MTX_TransApply43
#define FC_Mat43Concat                  MTX_Concat43
#define FC_ModelPartGetMatrixMtx(p, i, m43, m33) FUN_0204260c((p), (i), (int *)(m43), (int *)(m33))

/* =========================================================================
 * Wave 1 (FUN_0206d60c .. FUN_0207aa84)
 * ========================================================================= */

/* FUN_0206d60c: Stage encounter spawn-table builder */
typedef struct FcSpawnGroup {
    s16 first;
    s8 count;
    s8 state;
    s8 selected;
    s8 flags;
    s8 missing;
    s8 pad;
} FcSpawnGroup;

typedef struct FcSpawnEntry {
    s8 group;
    s8 count;
    s16 first;
    s8 actor;
    s8 flags;
    s8 option0;
    s8 option1;
    s8 special;
    s8 max_kind;
    s8 pad[2];
} FcSpawnEntry;

typedef struct FcSpawnMember {
    s8 id;
    s8 slot;
    s8 flags;
    s8 pad;
    s16 group;
    s16 pad2;
} FcSpawnMember;

typedef struct FcSpawnPack {
    int *ids;
    int count;
    s16 option0;
    s16 option1;
} FcSpawnPack;

typedef struct FcSpawnBuildCtx {
    FcSpawnGroup *groups;
    int count;
    FcSpawnEntry *spawns;
    int spawn_capacity;
    int *spawn_count;
    FcSpawnMember *members;
    int member_capacity;
    int *member_count;
} FcSpawnBuildCtx;

typedef struct FcSpawnMgr {
    FcSpawnGroup *groups;
    int *group_count;
    FcSpawnEntry *spawns;
    int *spawn_count;
    FcSpawnMember *members;
    int *member_count;
    int pad6;
    int quotas[4];
} FcSpawnMgr;

#define FC_StageObjMgr                  DAT_02108d5c
#define FC_StageAreaMgr                 DAT_02108c64
#define FC_SpawnNameFmt                 DAT_020f9780
#define FC_StageObjMgrLock              FUN_0204005c
#define FC_StageObjMgrUnlock            FUN_02040198
#define FC_StageObjGroupEnabled         FUN_02040218
#define FC_StageAreaHasSpecial          FUN_02032e30
#define FC_StageAreaGetMode             FUN_02032e78
#define FC_StageAreaReadInfo            FUN_02032c10
#define FC_SpawnFormatBaseName          FUN_0206d2e4
#define FC_StageObjFindTable            FUN_020401c8
#define FC_SpawnCountPacks              FUN_0206da04
#define FC_SpawnSelectPack              FUN_0206da1c
#define FC_EnemyGetKind                 FUN_02037584
#define FC_RngGetInstance               FUN_020780f4
#define FC_RngNextBound                 FUN_0207816c
#define FC_NewArray                     FUN_020ba8a0
#define FC_DeleteArray                  FUN_020ba8b4

extern void *DAT_02108d5c;
extern void *DAT_02108c64;
extern const char DAT_020f9780[];
extern void FUN_0204005c(void *);
extern void FUN_02040198(void *);
extern int FUN_02040218(void *, int);
extern int FUN_02032e30(void *, int);
extern int FUN_02032e78(void *, int);
extern void FUN_02032c10(void *, void *, int);
extern int FUN_0206d2e4(const int *, void *);
extern void *FUN_020401c8(void *, const char *, int);
extern int FUN_0206da04(void *, void *);
extern FcSpawnPack *FUN_0206da1c(void *, void *, unsigned int, unsigned int);
extern int FUN_02037584(int);
extern void *FUN_020780f4(void);
extern void *FUN_020ba8a0(int);
extern unsigned int FUN_0207816c(void *, unsigned int);
extern void FUN_020ba8b4(void *);
#define SpawnMgr_BuildTables            FUN_0206d60c
extern void FUN_0206d60c(FcSpawnMgr *mgr, FcSpawnBuildCtx *build);

/* FUN_0206dba8: Stage trigger proximity poll */
typedef struct FcTrigRecord {
    s16 base_idx;
    s8 count;
    s8 pad3;
    s8 field4;
    s8 flags;
    s16 pad6;
} FcTrigRecord;

typedef struct FcTrigItem {
    int field0;
    s8 obj_id;
    s8 flags;
    s16 field6;
    s8 type;
    s8 pad9[3];
} FcTrigItem;

typedef struct FcTrigObj {
    u8 pad00[0x60];
    int x;
    int z;
    int radius;
    s16 flags;
} FcTrigObj;

typedef struct FcTrigMgr {
    FcTrigRecord *records;
    void *field04;
    FcTrigItem *items;
    u8 pad0c[0x40];
    u32 cur_record;
    u8 pad50[0x10];
    u32 *flag_ptr;
} FcTrigMgr;

typedef struct FcTrigEvent {
    u32 hdr;
    s16 idx;
    u8 b6;
    u8 b7;
} FcTrigEvent;

typedef struct FcAreaMgrState {
    u8 pad00[0x14];
    u8 area_key[2];     /* +0x14 */
    s8 cur_room_idx;    /* +0x16 */
    u8 pad17[0x0d];
    int area_words[5];  /* +0x24..+0x34 */
} FcAreaMgrState;

typedef struct FcPlayerPosView {
    u8 pad00[0x9c];
    VecFx32 pos;
} FcPlayerPosView;

#define FC_FieldSessionState            DAT_0211a51c
#define FC_FieldIsHost                  FUN_02084d00
#define FC_StageAreaRoomReady           FUN_02032ea0
#define FC_StageObjFindById             FUN_02040320
#define FC_PlayerGetBySlot              FUN_0208555c
#define FC_NetEventInit                 FUN_02036094
#define FC_NetEventSetHeader            FUN_020360a4
#define FC_NetEventSend                 FUN_020bce3c
#define FC_STAGE_AREA_STATE             ((FcAreaMgrState *)DAT_02108c64)

extern u8 DAT_0211a51c[];
extern int FUN_02084d00(void *);
extern int FUN_02032ea0(void *, int);
extern FcTrigObj *FUN_02040320(void *, int);
extern FcPlayerPosView *FUN_0208555c(int);
extern void FUN_02036094(void *);
extern void FUN_020360a4(void *, int, int, int);
extern void FUN_020bce3c(void *);
#define StageTrigger_PollActivation     FUN_0206dba8
extern void FUN_0206dba8(FcTrigMgr *mgr);

/* FUN_02070174 & FUN_020703e8: Consumable item use dispatch and eligibility */
typedef struct FcItemKey {
    u8 bytes[4];
} FcItemKey;

typedef struct FcItemReceiver {
    u8 pad00[0x20];
    u8 equip_ctx[0x24];
    s8 race_type;       /* +0x44 */
    u8 pad45[0xb3];
    u32 status_flags;   /* +0xf8 */
    u8 padfc[0x106];
    u8 hp_ratio;        /* +0x202 */
} FcItemReceiver;

#define FC_ActorIsDead                  FUN_0203ae60
#define FC_ItemCheckCategory            FUN_0203a820
#define FC_ItemCheckSubtype             FUN_0203a1a8
#define FC_ActorRefreshEquip            FUN_0203b3b4
#define FC_ItemUseFallback              FUN_02070110
#define FC_ItemUseMonomate              FUN_02090078
#define FC_ItemUseDimate                FUN_020900e8
#define FC_ItemUseTrimate               FUN_02090158
#define FC_ItemUseMonofluid             FUN_02090238
#define FC_ItemUseDifluid               FUN_020902a8
#define FC_ItemUseTrifluid              FUN_02090318
#define FC_ItemUseSolAtomizer           FUN_02090388
#define FC_ItemUseMoonAtomizer          FUN_020903f8
#define FC_ItemUseStarAtomizer          FUN_020901c8
#define FC_ItemUseTelepipe              FUN_02090538
#define FC_ItemUseScapeDoll             FUN_02090470
#define FC_ItemUseHealTrap              FUN_02090634
#define FC_ItemUseBurnTrap              FUN_020906f4
#define FC_ItemUseFreezeTrap            FUN_02090694
#define FC_ItemUseLightTrap             FUN_020905d4
#define FC_ItemUseBlockedGlobal         FUN_0203382c
#define FC_ItemCheckRequirement         FUN_0204dad8
#define FC_ActorHpFull                  FUN_0203bf84
#define FC_ActorPpFull                  FUN_0203bf9c
#define FC_ActorHasAilment              FUN_0203bf68
#define FC_ActorActionLocked            FUN_0203b6c4
#define FC_PlayerSlotActive             FUN_02085880
#define FC_StageAllowsTelepipe          FUN_02032d40
#define FC_EquipCanApplyMaterial        FUN_020b707c
#define FC_EquipCanLearnTech            FUN_020b70e8

extern int FUN_0203ae60(void *);
extern int FUN_0203a820(FcItemKey *, int);
extern int FUN_0203a1a8(FcItemKey *, int);
extern void FUN_0203b3b4(void *);
extern void FUN_02070110(void *, void *, int);
extern void FUN_02090078(void *, int, int, int);
extern void FUN_020900e8(void *, int, int, int);
extern void FUN_02090158(void *, int, int, int);
extern void FUN_02090238(void *, int, int, int);
extern void FUN_020902a8(void *, int, int, int);
extern void FUN_02090318(void *, int, int, int);
extern void FUN_02090388(void *, int, int, int);
extern void FUN_020903f8(void *, int, int, int);
extern void FUN_020901c8(void *, int, int, int);
extern void FUN_02090538(void *, int, int, int);
extern void FUN_02090470(void *, int, int, int);
extern void FUN_02090634(void *, int, int, int);
extern void FUN_020906f4(void *, int, int, int);
extern void FUN_02090694(void *, int, int, int);
extern void FUN_020905d4(void *, int, int, int);
extern int FUN_0203382c(void);
extern int FUN_0204dad8(FcItemKey *, int);
extern int FUN_0203bf84(void *);
extern int FUN_0203bf9c(void *);
extern int FUN_0203bf68(void *);
extern int FUN_0203b6c4(void *);
extern int FUN_02085880(int);
extern int FUN_02032d40(void *);
extern int FUN_020b707c(void *, FcItemKey *);
extern int FUN_020b70e8(void *, FcItemKey *);
#define PlayerItem_UseDispatch          FUN_02070174
#define PlayerItem_CanUse               FUN_020703e8
extern int FUN_020703e8(FcItemReceiver *receiver, FcItemKey *item, int threshold);

/* FUN_0207137c: Field camera yaw tracking */
#define FC_CameraBaseUpdate             FUN_020712e8
#define FC_PadIsHeld                    FUN_020bbfa8
extern void FUN_020712e8(void *);
extern int FUN_020bbfa8(unsigned int);
#define FieldCamera_UpdateYaw           FUN_0207137c

/* FUN_02072474: Hitbox collision update loop */
typedef struct FcHitboxEntry {
    int handle;
    int parameter;
    int center[2];
    u16 angle;
    s8 flags;
    s8 hits;
    s8 attack;
    s8 pad;
    s16 cooldown;
    s16 remaining[5];
    u16 pad22;
    int shape;
    int width;
    int height;
    u16 rotation;
    u16 pad32;
} FcHitboxEntry;

typedef struct FcContactData {
    u8 pad00[0x30];
    int hit_param;      /* +0x30 */
    u32 contact_flags;  /* +0x34 */
    u8 pad38[0x08];
    int target_id;      /* +0x40 */
} FcContactData;

typedef struct FcContactNode {
    int reserved;               /* +0x00 */
    struct FcContactNode *next; /* +0x04 */
    FcContactData contact;      /* +0x08 */
} FcContactNode;

typedef struct FcHitboxCtrl {
    u8 pad00[0x0c];
    int owner_id;               /* +0x0c */
    u8 pad10[0x54];
    u8 state_ctx[0x30];         /* +0x64 */
    u32 active_flags;           /* +0x94 */
    u8 pad98[0x10];
    FcHitboxEntry *entries;     /* +0xa8 */
    int entry_count;            /* +0xac */
} FcHitboxCtrl;

#define FC_ColInitDesc                  FUN_020c0488
#define FC_ColSetMask                   FUN_020c0484
#define FC_ColMgrGetInstance            FUN_020be450
#define FC_ColMgrRegister               FUN_020beccc
#define FC_ColMgrSetGroup               FUN_020be4f8
#define FC_ColMgrUpdateShape            FUN_020be5d4
#define FC_ColShapeMakeCircle           FUN_020bf680
#define FC_ColShapeMakeBox              FUN_020bf6e0
#define FC_HitboxOwnerBusy              FUN_0207f770
#define FC_ActorIdIsPlayer              FUN_02078188
#define FC_ColMgrGetContacts            FUN_020be5ec
#define FC_CombatApplyHit               FUN_020437d8

extern void FUN_020c0488(void *);
extern void FUN_020c0484(void *, int);
extern void *FUN_020be450(void);
extern int FUN_020beccc(void *, void *, int, void *, void *);
extern void FUN_020be4f8(void *, int, int);
extern void FUN_020be5d4(void *, int, int, void *);
extern void FUN_020bf680(void *, void *, int);
extern void FUN_020bf6e0(void *, void *, int, int, unsigned short);
extern int FUN_0207f770(void *);
extern int FUN_02078188(int);
extern FcContactNode *FUN_020be5ec(void *, int);
extern void FUN_020437d8(int, int, int, int, int *);
#define HitboxCtrl_Update               FUN_02072474
extern void FUN_02072474(FcHitboxCtrl *ctrl);

/* FUN_0207404c: Wireless lobby state machine */
typedef void (*FcWifiCloseFn)(void *);
typedef int (*FcWifiStatusFn)(void *);

typedef struct FcShort7 {
    u16 v[7];
} FcShort7;

typedef struct FcWifiProfileData {
    u8 b0;
    u8 b1;
    FcShort7 extra;
    u8 rest[68];
} FcWifiProfileData;

typedef struct FcWifiProfile {
    u8 header[16];
    FcWifiProfileData data;
} FcWifiProfile;

typedef struct FcWifiPayload {
    u8 b0;
    u8 b1;
    FcShort7 extra;
    u16 pad16;
    s16 checksum; /* +18 */
} FcWifiPayload;

typedef struct FcWifiChildVtbl {
    void *slot0;
    void *slot1;
    FcWifiCloseFn close;
    void *slot3;
    void *slot4;
    void *slot5;
    FcWifiStatusFn poll;
} FcWifiChildVtbl;

typedef struct FcWifiChild {
    FcWifiChildVtbl *vtbl;
    u8 pad04[24];
    s8 link_state; /* +28 */
} FcWifiChild;

typedef struct FcWifiLobby {
    u8 pad00[44];
    FcWifiChild *child; /* +44 */
    int state;          /* +48 */
    int is_host;        /* +52 */
    int pad56;          /* +56 */
    int session_mode;   /* +60 */
    int idle_timer;     /* +64 */
    int tick_counter;   /* +68 */
} FcWifiLobby;

#define FC_WifiRngState                 UNK_0211c844
#define FC_HeapQueryStats               FUN_020ba8cc
#define FC_WifiBufReset                 FUN_020c4434
#define FC_WifiLobbyTickIdle            FUN_0207458c
#define FC_WifiNotifyHostStart          FUN_02073650
#define FC_WifiLobbyResetSub            FUN_02074568
#define FC_WifiNotifyJoinStart          FUN_02073664
#define FC_WifiChildStopScan            FUN_020bdec8
#define FC_WifiChildBeginSearch         FUN_020be3e0
#define FC_WifiNotifySessionEnd         FUN_02073678
#define FC_WifiChildDisconnect          FUN_020bdcc0
#define FC_WifiLobbyOnConnected         FUN_02074770
#define FC_WifiChildLeaveHost           FUN_020bdc90
#define FC_WifiChildStartGame           FUN_020bd884
#define FC_WifiLobbyTickActiveA         FUN_020745ac
#define FC_WifiLobbyTickActiveB         FUN_020747a4
#define FC_WifiChildEndSearch           FUN_020be3f0
#define FC_WifiSetErrorCode             FUN_02073bbc
#define FC_WifiPopCommand               FUN_02074024
#define FC_SaveReadProfile              FUN_020870e8
#define FC_SaveGetInstance              FUN_02086e3c
#define FC_ProfileCopyName              FUN_020c4500
#define FC_WifiCheckFlagA               FUN_020c5cec
#define FC_WifiCheckFlagB               FUN_020c5b1c
#define FC_WifiGetChannel               FUN_02090b68
#define FC_WifiChildStartLink           FUN_020bd4ec
#define FC_WifiChildHostRoom            FUN_020bd848
#define FC_WifiChildJoinRoom            FUN_020bd8ac
#define FC_WifiMapRoomSlot              FUN_02073c58
#define FC_WifiChildJoinMatched         FUN_020bd900
#define FC_WifiIsParent                 FUN_020e3514
#define FC_WifiHasLink                  FUN_020e14b4
#define FC_WifiCheckPeerAlive           FUN_02073218
#define FC_WifiGetPeerCount             FUN_02073fb0

extern unsigned long long UNK_0211c844[];
extern void FUN_020ba8cc(int *, int *, void *, void *);
extern void FUN_020c4434(void *);
extern void FUN_0207458c(void *);
extern void FUN_02073650(void);
extern void FUN_02074568(void *);
extern void FUN_02073664(void);
extern void FUN_020bdec8(void *);
extern void FUN_020be3e0(void *);
extern void FUN_02073678(void);
extern void FUN_020bdcc0(void *);
extern void FUN_02074770(void *);
extern void FUN_020bdc90(void *);
extern void FUN_020bd884(void *);
extern void FUN_020745ac(void *);
extern void FUN_020747a4(void *);
extern void FUN_020be3f0(void *);
extern void FUN_02073bbc(int, int);
extern int FUN_02074024(void *, int *, int *);
extern int FUN_020870e8(void *, void *);
extern int FUN_020c4500(void *, unsigned short *, int);
extern int FUN_020c5cec(int);
extern int FUN_020c5b1c(int);
extern int FUN_02090b68(void);
extern int FUN_020bd4ec(void *, unsigned short *, void *, int);
extern int FUN_020bd848(void *);
extern int FUN_020bd8ac(void *, int);
extern int FUN_02073c58(int);
extern int FUN_020bd900(void *, int, int, unsigned int, unsigned int);
extern int FUN_020e3514(void);
extern int FUN_020e14b4(void);
extern int FUN_02073218(int);
extern int FUN_02073fb0(void *);
extern void *FUN_02086e3c(void);
#define WifiLobby_Update                FUN_0207404c
extern void FUN_0207404c(FcWifiLobby *lobby);

/* FUN_020752bc & FUN_020756b0: Field actor movement / action state machine */
typedef void (*FcActorActionFn)(void *, int);

typedef union FcActorItemBuf {
    u32 words[4];
    u8 bytes[16];
} FcActorItemBuf;

typedef struct FcActorPart {
    u8 pad00[24];
    int part_flags; /* +24 */
} FcActorPart;

typedef struct FcMoveActor {
    u8 pad00[156];
    VecFx32 pos;        /* +156 */
    u8 padA8[24];
    u16 yaw;            /* +192 */
    u16 move_yaw;       /* +194 */
    u8 padC4[60];
    int move_speed;     /* +256 */
    u8 pad104[316];
    int action_state;   /* +576 */
    u8 pad244[8];
    VecFx32 target_pos; /* +588 */
    u16 target_yaw;     /* +600 */
    u8 arrival_mode;    /* +602 */
} FcMoveActor;

#define FC_ActorIdleUpdate              FUN_0206fd10
#define FC_ActorStepTowardTarget        FUN_020756b0
#define FC_ActorApplyVelocity           FUN_0203ab7c
#define FC_ActorStepAction              FUN_02075ce4
#define FC_Vec3Assign                   FUN_02034680
#define FC_ActorSetFacingYaw            FUN_0206f090
#define FC_ActorFinishWarp              FUN_0206fe30
#define FC_ActorPostUpdate              FUN_020397d4
#define FC_ActorTryStartWarp            FUN_0206fdc0
#define FC_ActorIsAnimating             FUN_02038774
#define FC_ModelPartGetFrame            FUN_020424b4
#define FC_ModelPartCheckEvent          FUN_02042418
#define FC_ModelPartIsDone              FUN_02042460
#define FC_ModelPartGetMatrix           FUN_0204260c

extern void FUN_0206fd10(void *);
extern void FUN_020756b0(FcMoveActor *);
#define FC_AS_MOVE_ACTOR(p)             ((FcMoveActor *)(p))
extern void FUN_0203ab7c(void *);
extern void FUN_02075ce4(void *);
extern void FUN_02034680(void *, void *);
extern void FUN_0206f090(void *, unsigned short);
extern void FUN_0206fe30(void *, VecFx32 *, unsigned short, int);
extern void FUN_020397d4(void *);
extern int FUN_0206fdc0(void *, VecFx32 *, unsigned short, int);
extern int FUN_02038774(void *);
extern int FUN_020424b4(void *, int);
extern int FUN_02042418(void *, int);
extern int FUN_02042460(void *, int);
extern int FUN_0204260c(void *, int, int *, int *);
#define FieldActor_UpdateState          FUN_020752bc

#define FC_MoveCurveGuards              UNK_0211a390
#define FC_MoveCurveTable               UNK_020f9f80
#define FC_ActorIsImmobilized           FUN_020390f4
#define FC_ActorAngleToTarget           FUN_02070870
#define FC_ActorGetWalkSpeed            FUN_0203bee0
#define FC_Fix12Mul                     FUN_020bc5cc
#define FC_Fix12Div                     FUN_020bc610
#define FC_ActorMoveWalk                FUN_0206f0dc
#define FC_ActorEnterArrivalA           FUN_0206f7b8
#define FC_ActorEnterArrivalB           FUN_0206f7e4

extern unsigned int UNK_0211a390[];
extern int FUN_020390f4(void *);
extern unsigned short FUN_02070870(void *, void *);
extern int FUN_0203bee0(void *);
#ifndef FC_USE_CPP_SPLINE_RET
extern void FUN_020bc5cc(void *, const void *, const void *);
extern void FUN_020bc610(void *, const void *, const void *);
#endif
extern void FUN_0206f0dc(void *, unsigned short, int);
extern void FUN_0206f7b8(void *);
extern void FUN_0206f7e4(void *);

/* FUN_020759f0: Field actor area-entry initialization */
typedef struct FcAreaInfo5 {
    int words[5];
} FcAreaInfo5;

typedef struct FcSpawnEffectDesc {
    u16 h0;
    u16 h1;
    u16 h2[5];
    u16 pad;
    int w4;
    int w5;
    int w6;
    int flags;
    VecFx32 pos;
    VecFx32 scale;
    u16 rot0;
    u16 rot1;
    u16 rot2;
    u16 rot3;
    int w16;
    int w17;
    int w18;
    int w19;
    int w20;
    int effect_id;
    int owner_slot;
    int w23;
    int w24;
} FcSpawnEffectDesc;

typedef struct FcAttachedEffect {
    u8 pad00[0xe4];
    int flags; /* +0xe4 */
} FcAttachedEffect;

typedef struct FcAreaActor {
    u8 pad00[0x9c];
    VecFx32 pos;                  /* +0x9c */
    u8 padA8[0x24];
    int target_id;                /* +0xcc */
    int padD0;
    int model_id;                 /* +0xd4 */
    u8 padD8[0x08];
    FcAttachedEffect *indicator;  /* +0xe0 */
    u8 padE4[0x14];
    int status_flags;             /* +0xf8 */
    int player_slot;              /* +0xfc */
    u8 pad100[0x08];
    int walk_speed;               /* +0x108 */
    u8 pad10C[0x74];
    u8 equip_data_a[0x20];        /* +0x180 */
    u8 equip_data_b[0x5f];        /* +0x1a0 */
    s8 combo_step;                /* +0x1ff */
    u8 pad200[0x40];
    int action_state;             /* +0x240 */
    u8 pad244[0x17];
    u8 initialized;               /* +0x25b */
} FcAreaActor;

#define FC_OverheadFxEnabled            DAT_0210e234
#define FC_ActorBaseEnterArea           FUN_020380d4
#define FC_ActorInitStatsOnce           FUN_0203acc0
#define FC_ActorResetState              FUN_0203ae04
#define FC_ActorApplyEquipB             FUN_0203a850
#define FC_ActorApplyEquipA             FUN_0203a6f8
#define FC_AreaIsLobbyMode              FUN_0206d36c
#define FC_ActorBindModel               FUN_020391f8
#define FC_EffectSpawn                  FUN_02046d94

extern int DAT_0210e234;
extern void FUN_020380d4(void *);
extern void FUN_0203acc0(void *);
extern void FUN_0203ae04(void *);
extern void FUN_0203a850(void *, void *, int);
extern void FUN_0203a6f8(void *, void *);
extern int FUN_0206d36c(FcAreaInfo5 *, int);
extern void FUN_020391f8(void *, int, int);
extern FcAttachedEffect *FUN_02046d94(FcSpawnEffectDesc *, int, int);
#define FieldActor_EnterArea            FUN_020759f0
extern void FUN_020759f0(FcAreaActor *actor);

/* FUN_02075fa4: Hitbox world transform computation */
typedef struct FcModelNodeSlot {
    void *part_ptr;
    u8 pad04[108];
} FcModelNodeSlot; /* 112 bytes */

typedef struct FcHitboxOwner {
    u8 pad00[56];
    int pos_x;                /* +56 */
    int pos_y;                /* +60 */
    int pos_z;                /* +64 */
    u16 yaw;                  /* +68 */
    u8 pad46[82];
    FcModelNodeSlot *models;  /* +152 */
} FcHitboxOwner;

typedef struct FcHitboxCfgData {
    s8 pad0;
    s8 attach_mode; /* +1 */
    s8 model_idx;   /* +2 */
    s8 node_idx;    /* +3 */
    int offset_x;   /* +4 */
    int offset_z;   /* +8 */
} FcHitboxCfgData;

typedef struct FcHitboxCfg {
    u8 pad00[12];
    FcHitboxCfgData *data; /* +12 */
} FcHitboxCfg;

typedef struct FcHitboxSlotRef {
    int pad0;
    int slot_id; /* +4 */
} FcHitboxSlotRef;

#define FC_UnitForwardZ                 DAT_020f2864
#define FC_SinCosTable                  DAT_020ed83c
#define FC_SinCosTableUnk               UNK_020ed83c
#define FC_AcosFx                       FUN_0205cc08
#define FC_HitboxSetCenter              FUN_02072760
#define FC_HitboxSetAngle               FUN_0207278c

extern VecFx32 DAT_020f2864;
extern short DAT_020ed83c[];
extern short UNK_020ed83c[];
extern unsigned short FUN_0205cc08(int);
extern void FUN_02072760(void *, int, int, int);
extern void FUN_0207278c(void *, int, int);
#define Hitbox_UpdateTransform          FUN_02075fa4
extern void FUN_02075fa4(FcHitboxOwner *owner, FcHitboxCfg *config, FcHitboxSlotRef *entry);

/* FUN_0207aa84: Arc projectile attack setup */
typedef struct FcProjSpec6 {
    u8 bytes[6];
} FcProjSpec6;

typedef struct FcProjCaster {
    u8 pad00[96];
    int power_param; /* +96 */
} FcProjCaster;

typedef struct FcProjAttack {
    u8 pad00[68];
    int warmup_ticks;    /* +68 */
    int total_ticks;     /* +72 */
    int tick_scale;      /* +76 */
    u8 pad50[12];
    VecFx32 pos;         /* +92 */
    u16 pad68;           /* +104 */
    u16 yaw;             /* +106 */
    u8 pad6C[124];
    int caster_id;       /* +232 */
    u8 padEC[20];
    int damage_param;    /* +256 */
    u8 pad104[16];
    int tech_level;      /* +276 */
    int tier_index;      /* +280 */
    u8 pad11C[96];
    u16 pitch_step;      /* +380 */
    u16 pad17E;
    VecFx32 origin;      /* +384 */
    int pad18C;          /* +396 */
    int fx_param;        /* +400 */
    int flight_steps;    /* +404 */
    u8 pad198[8];
    int arc_radius;      /* +416 */
} FcProjAttack;

#define FC_ProjFxParamTable             UNK_020f2a84
#define FC_ProjMarkerFxTable            UNK_020f2b74
#define FC_ProjBaseInit                 FUN_0207a514
#define FC_ProjOffsetStartPos           FUN_0207a1ec
#define FC_ProjGetTechSpec              FUN_0207a3f4
#define FC_ActorIdIsEnemy               FUN_02078198
#define FC_PlayerGetTargetHandle        FUN_0207a3ac
#define FC_PlayerGetTargetSub           FUN_0207a3d0
#define FC_TargetGetWorldPos            FUN_0204e8bc
#define FC_Vec3Sub                      FUN_02036348
#define FC_Atan2Fx                      FUN_0205c9e4
#define FC_ActorIdIsLocalPlayer         FUN_0204dab0
#define FC_ActorIdIsNpcAlly             FUN_0204dac4
#define FC_Mat43RotY                    FUN_0205b2c8
#define FC_HitDescInit                  FUN_02047ae8
#define FC_GroundMarkerSpawn            FUN_0204fc0c

extern int UNK_020f2a84[];
extern int UNK_020f2b74[];
extern void FUN_0207a514(void *, void *, int, int, int);
extern void FUN_0207a1ec(VecFx32 *, VecFx32 *, int);
extern void FUN_0207a3f4(FcProjSpec6 *, int, int, int);
extern int FUN_02078198(int);
extern int FUN_0207a3ac(int, int);
extern int FUN_0207a3d0(int, int);
extern int FUN_0204e8bc(VecFx32 *, int, int);
#if !defined(FC_USE_CPP_VEC_RET) && !defined(FC_USE_CPP_SPLINE_RET)
extern void FUN_02036348(VecFx32 *, VecFx32 *, VecFx32 *);
#endif
extern int FUN_0205c9e4(int, int);
extern int FUN_0204dab0(int);
extern int FUN_0204dac4(int);
extern void FUN_0205b16c(MtxFx43 *);
extern void FUN_0205b2c8(MtxFx43 *, int, int);
extern void FUN_02047ae8(int *);
extern void *FUN_0204fc0c(int, int *, VecFx32 *, int);
#define ArcProjectile_Setup             FUN_0207aa84
extern void FUN_0207aa84(FcProjAttack *proj, FcProjCaster *caster, int level, int supplied_dist);

/* =========================================================================
 * Wave 2 (FUN_0207b598 .. FUN_02081118)
 * ========================================================================= */

#define FC_VOL_INT                      volatile int

/* DS 3D Geometry Engine (GX) FIFO MMIO registers */
#define FC_REG_GX_MTX_MODE              (*(volatile u32 *)0x04000440)
#define FC_REG_GX_MTX_PUSH              (*(volatile u32 *)0x04000444)
#define FC_REG_GX_MTX_POP               (*(volatile u32 *)0x04000448)
#define FC_REG_GX_MTX_IDENTITY          (*(volatile u32 *)0x04000454)
#define FC_REG_GX_MTX_SCALE             (*(volatile u32 *)0x0400046c)
#define FC_REG_GX_MTX_TRANS             (*(volatile u32 *)0x04000470)
#define FC_REG_GX_PLTT_BASE             (*(volatile u32 *)0x040004ac)
#define FC_REG_GX_BEGIN                 (*(volatile u32 *)0x04000500)
#define FC_REG_GX_END                   (*(volatile u32 *)0x04000504)

static inline void fc_gx_translate(int x, int y, int z)
{
    FC_REG_GX_MTX_TRANS = (u32)x;
    FC_REG_GX_MTX_TRANS = (u32)y;
    FC_REG_GX_MTX_TRANS = (u32)z;
}

static inline void fc_gx_scale(int x, int y, int z)
{
    FC_REG_GX_MTX_SCALE = (u32)x;
    FC_REG_GX_MTX_SCALE = (u32)y;
    FC_REG_GX_MTX_SCALE = (u32)z;
}

/* Shared Wave 2 externs & symbols */
typedef struct FcActorYawPos {
    u8 pad00[156];
    VecFx32 pos;    /* +156 */
    u8 padA8[24];
    u16 yaw;        /* +192 */
} FcActorYawPos;

typedef struct FcTechEffectBuf {
    u32 words[25];
} FcTechEffectBuf;

typedef struct FcTechEffectLayout {
    u32 words0[4];
    int delay_frames;       /* +16 (w4) */
    int w5;                 /* +20 */
    int scale_val;          /* +24 (w6) */
    int w7;                 /* +28 */
    VecFx32 pos;            /* +32 */
    VecFx32 scale;          /* +44 */
    u32 words14[7];
    int effect_id;          /* +84 (w21) */
    int caster_id;          /* +88 (w22) */
    int w23;
    int w24;
} FcTechEffectLayout;

typedef union FcTechEffectDesc {
    FcTechEffectLayout f;
    u32 words[25];
} FcTechEffectDesc;

typedef struct FcTechKey4 {
    int w[4];
} FcTechKey4;

typedef struct FcBlock5U16 {
    u16 h[5];
} FcBlock5U16;

typedef struct FcEffectBaseDesc {
    u16 h0;
    u16 h1;
    FcBlock5U16 sub5;
    u16 pad0e;
    int w16;
    int w20;
    int w24;
    int w28;
    VecFx32 pos;        /* +32 */
    VecFx32 vel;        /* +44 */
    u16 rot0;           /* +56 */
    u16 rot1;           /* +58 */
    u16 rot2;           /* +60 */
    u16 rot3;           /* +62 */
    int w64;
    int w68;
    int w72;
    int w76;
    int w80;
    int w84;
    int caster_id;      /* +88 */
    int w92;
    int power_param;    /* +96 */
} FcEffectBaseDesc;

#define FC_EffectSpawnDesc(d, a, b)     FUN_02046d94((FcSpawnEffectDesc *)(d), (a), (b))

#define FC_RngStateUnk                  UNK_0211c844
#define FC_RngStateDat                  DAT_0211c844
#define FC_SinCosTableDat               DAT_020ed83c
#define FC_GfxCtxFlag                   DAT_02108c84
#define FC_ZondeBoltCountTable          UNK_020fa3cc
#define FC_ZondeScaleTable              UNK_020f2ac0
#define FC_ZondeScaleVarTable           UNK_020f2ad8
#define FC_ZondeSpreadTable             UNK_020f29f8
#define FC_ZondeKeyMode1                DAT_020f2c34
#define FC_ZondeKeyMode0                DAT_020f2c44
#define FC_ZondeWidthTable              DAT_020f2aa8
#define FC_GizondeChainTable            UNK_020f2ae4
#define FC_GrantsScaleTable             DAT_020f2afc
#define FC_GrantsVScaleTable            DAT_020f2b2c
#define FC_MegidScaleTable              DAT_020f2b20
#define FC_MegidHitOpDefault            DAT_020f2a9c
#define FC_DebrisScaleTable             UNK_020f2b38
#define FC_DebrisVarTable               UNK_020f2b50
#define FC_DebrisAng0Table              UNK_020f29fe
#define FC_DebrisAng1Table              UNK_020f2a04
#define FC_BartaScaleTable              UNK_020f2bf8
#define FC_BartaRangeTable              UNK_020f2b80
#define FC_BartaSpinTable               UNK_020f2a22
#define FC_BartaYawTable                UNK_020f2a28
#define FC_BartaPitchTable              UNK_020f2a10
#define FC_BartaHitOpDefault            UNK_020f2ab4
#define FC_SparkScaleTable              UNK_020f2bd4
#define FC_SparkStepTable               UNK_020f2be0
#define FC_SparkRadiusTable             UNK_020f2bec
#define FC_SparkHeightTable             UNK_020f2c10
#define FC_SparkCountTable              UNK_020f2b44

#define FC_EffectBaseInit               FUN_020473e8
#define FC_Vec3Add                      FUN_0203647c
#define FC_RngNextMod                   FUN_0207b860
#define FC_ActorFindById                FUN_0204daa8
#define FC_EffectBaseTick               FUN_02047440
#define FC_EffectIsActive               FUN_0204771c
#define FC_ChildSetRenderCb             FUN_0206e730
#define FC_ChildSetOwner                FUN_0206e740
#define FC_ZondeRenderCb                FUN_0207bb18
#define FC_EffectLoadTex                FUN_020464d4
#define FC_SfxPlayAtPos                 FUN_0204a8c4
#define FC_EffectDescInit               FUN_0203666c
#define FC_EffectDescLoadRes            FUN_020472cc
#define FC_EffectDescSetKind            FUN_020456bc
#define FC_ZondeSpawnBeam               FUN_0207edbc
#define FC_EffectSpawnRaw               FUN_02046d94
#define FC_GfxSetActiveCtx              FUN_02034478
#define FC_CamGetActiveId               FUN_0204a580
#define FC_CamGetSinCosYaw              FUN_0204a9bc
#define FC_CamGetSinCosPitch            FUN_0204a9ac
#define FC_Mat33RotY                    FUN_0205abac
#define FC_Vec3AddMat33                 FUN_0204a954
#define FC_GxSetMatColorA               FUN_0207be00
#define FC_GxSetMatColorB               FUN_0207be20
#define FC_GxSetTexImageParam           FUN_0207be40
#define FC_GxSetPolygonAttr             FUN_0207be7c
#define FC_GxSetTexMode                 FUN_0207bea0
#define FC_GxTexCoord                   FUN_0207becc
#define FC_GxVtx16                      FUN_0207beec
#define FC_GxLoadCamMtx                 FUN_0205e6b0
#define FC_GxMultRotY                   FUN_0205eb28
#define FC_EffectSetPhase               FUN_0204b450
#define FC_EffectSpawnChild             FUN_02047314
#define FC_GrantsChildCb                FUN_0207cb24
#define FC_EffectAttachCb               FUN_0204b3ac
#define FC_DivS32Helper                 FUN_0200a3a0
#define FC_ProjBuildColShape            FUN_0207a5b4
#define FC_SoftIntToFloat               FUN_02009c84
#define FC_SoftFloatMul                 FUN_0200923c
#define FC_SoftFloatDiv                 FUN_02009f00
#define FC_SoftFloatToInt               FUN_02009c50
#define FC_Fix12Inv                     FUN_020bc648
#define FC_EffectUpdateAngles           FUN_0204bf88

extern u8 DAT_0211c844[];
extern int DAT_02108c84;
extern const int UNK_020fa3cc[];
extern const int UNK_020f2ac0[];
extern const int UNK_020f2ad8[];
extern const short UNK_020f29f8[];
extern const FcTechKey4 DAT_020f2c34, DAT_020f2c44;
extern int DAT_020f2aa8[];
extern const int UNK_020f2ae4[];
extern int DAT_020f2afc[], DAT_020f2b2c[];
extern int DAT_020f2b20[];
extern VecFx32 DAT_020f2a9c;
extern int UNK_020f2b38[], UNK_020f2b50[];
extern u16 UNK_020f29fe[], UNK_020f2a04[];
extern int UNK_020f2bf8[], UNK_020f2b80[];
extern u16 UNK_020f2a22[], UNK_020f2a28[], UNK_020f2a10[];
extern VecFx32 UNK_020f2ab4;
extern int UNK_020f2bd4[], UNK_020f2be0[], UNK_020f2bec[], UNK_020f2c10[], UNK_020f2b44[];

extern void FUN_020473e8(void *, void *, int);
#ifndef FC_USE_CPP_SPLINE_RET
extern void FUN_0203647c(VecFx32 *, VecFx32 *, VecFx32 *);
#endif
extern unsigned int FUN_0207b860(void *, unsigned int);
extern FcActorYawPos *FUN_0204daa8(int);
extern int FUN_02047440(void *);
extern int FUN_0204771c(void *);
extern void FUN_0206e730(void *, void (*)(void *));
extern void FUN_0206e740(void *, void *);
extern void FUN_0207bb18(void *);
extern void FUN_020464d4(void *, void *, int, void *, int);
extern void FUN_0204a8c4(int, int, void *, int);
extern void FUN_0203666c(void *);
extern void FUN_020472cc(void *, int);
extern void FUN_020456bc(void *, int);
extern void FUN_0207edbc(void *, int, void *, void *);
extern void FUN_02034478(int, int);
extern int FUN_0204a580(void);
extern void FUN_0204a9bc(int, short *, short *);
extern void FUN_0204a9ac(int, short *, short *);
extern void FUN_0205abac(MtxFx33 *, short, short);
extern void FUN_0204a954(VecFx32 *, VecFx32 *, MtxFx33 *, VecFx32 *);
extern void FUN_0207be00(int, int, int);
extern void FUN_0207be20(int, int, int);
extern void FUN_0207be40(unsigned int, unsigned int, unsigned int, unsigned int,
                         unsigned int, unsigned int, unsigned int, unsigned int);
extern void FUN_0207be7c(unsigned int, unsigned int, unsigned int, unsigned int,
                         unsigned int, unsigned int);
extern void FUN_0207bea0(int);
extern void FUN_0207becc(int, int);
extern void FUN_0207beec(short, short, short);
extern void FUN_0205e6b0(void);
extern void FUN_0205eb28(short, short);
extern void FUN_0204b450(void *, int);
extern void *FUN_02047314(void *, int);
extern void FUN_0207cb24(void *, void *);
extern void FUN_0204b3ac(void *, void (*)(void *, void *), void *, int);
extern int FUN_0200a3a0(int, int);
extern void FUN_0207a5b4(void *);
extern unsigned int FUN_02009c84(int);
extern unsigned int FUN_0200923c(unsigned int, unsigned int);
extern unsigned int FUN_02009f00(unsigned int, unsigned int);
extern int FUN_02009c50(unsigned int);
extern void FUN_020bc648(void *, void *);
extern void FUN_0204bf88(void *);

/* FUN_0207b598, FUN_0207b898, FUN_0207bb60: Zonde lightning effect */
typedef struct FcZondeEffect {
    u8 pad00[48];
    void *child;            /* +48 */
    u8 pad34[16];
    int warmup_ticks;       /* +68 */
    int total_ticks;        /* +72 */
    int tick_scale;         /* +76 */
    VecFx32 scale_vec;      /* +80 */
    VecFx32 pos;            /* +92 */
    u8 pad68[44];
    int elapsed_ticks;      /* +148 */
    u8 pad98[20];
    int render_layer;       /* +172 */
    u8 padB0[56];
    int caster_id;          /* +232 */
    u8 padEC[24];
    int tech_level;         /* +260 */
    int tier_index;         /* +264 */
    int started;            /* +268 */
    int tex_slot_a;         /* +272 (0x110) */
    int tex_slot_b;         /* +276 (0x114) */
    s16 seg_height;         /* +280 (0x118) */
    s16 bolt_width;         /* +282 (0x11a) */
    int seg_count;          /* +284 (0x11c) */
    int bolt_radius;        /* +288 (0x120) */
    int lane_steps[8];      /* +292 (0x124) */
    int bolt_count;         /* +324 */
    s16 lane_tapers[8];     /* +328 */
    int lane_start[8];      /* +344 */
    int lane_end[8];        /* +376 */
    int burst_scale;        /* +408 */
    int burst_spawned;      /* +412 */
    int alt_mode;           /* +416 */
    int target_handle;      /* +420 (0x1a4) */
    int target_sub;         /* +424 (0x1a8) */
} FcZondeEffect;

#define ZondeEffect_Setup               FUN_0207b598
#define ZondeEffect_Update              FUN_0207b898
#define ZondeEffect_DrawBolt            FUN_0207bb60
extern void FUN_0207b598(FcZondeEffect *fx, void *desc, int level, int mode);
extern int FUN_0207b898(FcZondeEffect *fx);
extern void FUN_0207bb60(FcZondeEffect *fx, int taper, int lane);

/* FUN_0207c080 & FUN_0207c4c0: Gizonde chain lightning effect */
typedef struct FcGizondeEffect {
    u8 pad00[68];
    int warmup_ticks;       /* +68 */
    int total_ticks;        /* +72 */
    int tick_scale;         /* +76 */
    VecFx32 scale_vec;      /* +80 */
    VecFx32 pos;            /* +92 */
    u8 pad68[68];
    int render_layer;       /* +172 */
    u8 padB0[56];
    int caster_id;          /* +232 */
    u8 padEC[24];
    VecFx32 origin;         /* +260 */
    int scale_x;            /* +272 */
    int scale_z;            /* +276 */
    int pad118;             /* +280 */
    int tex_slot_a;         /* +284 */
    int tex_slot_b;         /* +288 */
    s16 seg_step;           /* +292 */
    s16 bolt_width;         /* +294 */
    int seg_count;          /* +296 */
    int reach_radius;       /* +300 */
    int draw_steps;         /* +304 */
    int chain_count;        /* +308 */
    int slot_index;         /* +312 */
    u16 bolt_yaw;           /* +316 */
    u16 pad13E;
    int tech_level;         /* +320 */
    int tier_index;         /* +324 */
    int pad148;             /* +328 */
    int mid_ticks;          /* +332 */
    int target_handle;      /* +336 */
    int target_sub;         /* +340 */
} FcGizondeEffect;

#define GizondeEffect_Setup             FUN_0207c080
#define GizondeEffect_DrawBolt          FUN_0207c4c0
extern void FUN_0207c080(FcGizondeEffect *fx, void *desc, int level, int slot);
extern void FUN_0207c4c0(FcGizondeEffect *fx);

/* FUN_0207c7f4, FUN_0207d39c, FUN_0207e118: Grants / Megid / Barta tech setup */
typedef struct FcTechProjObj {
    u8 pad00[68];
    int warmup_ticks;       /* +68 */
    int total_ticks;        /* +72 */
    int tick_scale;         /* +76 */
    VecFx32 scale_vec;      /* +80 */
    VecFx32 pos;            /* +92 */
    u16 rot_x;              /* +104 */
    u16 rot_y;              /* +106 */
    u8 pad6C[48];
    int sfx_group;          /* +156 */
    int sfx_id;             /* +160 */
    int sfx_slot;           /* +164 */
    int padA8;              /* +168 */
    int render_layer;       /* +172 */
    u8 padB0[52];
    int effect_flags;       /* +228 */
    int caster_id;          /* +232 */
    u8 padEC[20];
    int damage_param;       /* +256 */
    u8 pad104[8];
    int active_flag;        /* +268 */
    int speed_div;          /* +272 */
    int tech_level;         /* +276 */
    int tier_index;         /* +280 */
    u16 saved_rot_x;        /* +284 */
    u16 saved_rot_y;        /* +286 */
    u8 pad120[36];
    u8 col_desc[52];        /* +324..+375 */
    int col_handle;         /* +376 */
    void *child_fx;         /* +380 */
    int target_handle;      /* +384 */
    u32 target_sub;         /* +388 */
    u16 spin_rate;          /* +392 */
} FcTechProjObj;

#define FC_TechFadeStep(p)              (*(int *)&(p)->child_fx)
#define FC_TechSpinTimer(p)             ((p)->target_handle)
#define GrantsProj_Setup                FUN_0207c7f4
#define MegidProj_Setup                 FUN_0207d39c
#define BartaProj_Setup                 FUN_0207e118
extern void FUN_0207c7f4(FcTechProjObj *proj, FcEffectBaseDesc *desc, int level);
extern void FUN_0207d39c(FcTechProjObj *proj, FcEffectBaseDesc *desc, int level);
extern void FUN_0207e118(FcTechProjObj *proj, FcEffectBaseDesc *desc, int level);

/* FUN_0207da8c: Randomized moving debris effect */
typedef struct FcDebrisEffect {
    u8 pad00[72];
    int total_ticks;        /* +72 */
    int tick_scale;         /* +76 */
    VecFx32 velocity;       /* +80 */
    u8 pad5C[168];
    VecFx32 decel;          /* +260 */
    int elapsed;            /* +272 */
    u16 spin_angle;         /* +276 */
    u16 pad116;
    int variant;            /* +280 */
} FcDebrisEffect;

#define DebrisEffect_Setup              FUN_0207da8c
extern void FUN_0207da8c(FcDebrisEffect *fx, FcEffectBaseDesc *desc, int index, int variant);

/* FUN_0207e904: Spark/ring burst effect */
typedef struct FcSparkEffect {
    u8 pad00[72];
    int total_ticks;        /* +72 */
    int tick_scale;         /* +76 */
    VecFx32 scale_vec;      /* +80 */
    u8 pad5C[168];
    u16 copy_h0;            /* +260 */
    u16 copy_h1;            /* +262 */
    FcBlock5U16 copy_sub5;  /* +264 */
    u16 pad10E;
    int copy_w16;           /* +276 */
    int copy_w20;           /* +280 */
    int copy_w24;           /* +284 */
    int copy_w28;           /* +288 */
    VecFx32 copy_pos;       /* +292 */
    VecFx32 copy_vel;       /* +304 */
    u16 copy_rot0;          /* +316 */
    u16 copy_rot1;          /* +318 */
    u16 copy_rot2;          /* +320 */
    u16 copy_rot3;          /* +322 */
    int copy_w64;           /* +324 */
    int copy_w68;           /* +328 */
    int copy_w72;           /* +332 */
    int copy_w76;           /* +336 */
    int copy_w80;           /* +340 */
    int copy_effect_id;     /* +344 */
    int copy_caster_id;     /* +348 */
    int copy_w92;           /* +352 */
    int copy_power;         /* +356 */
    int mode;               /* +360 */
    int slots[9];           /* +364..+399 */
    int burst_count;        /* +400 */
    int burst_flag;         /* +404 */
    int scale_param;        /* +408 */
    int step_param;         /* +412 */
    int height_param;       /* +416 */
} FcSparkEffect;

#define SparkEffect_Setup               FUN_0207e904
extern void FUN_0207e904(FcSparkEffect *fx, FcEffectBaseDesc *desc, int mode, int index);

/* FUN_02080578: Effect sprite/mesh object constructor */
typedef struct FcTripleInt {
    int a, b, c;
} FcTripleInt;

typedef struct FcFxObjKey {
    u8 kind;
    u8 flags;
    u8 lo : 7;
    u8 use_actor_tick : 1;
} FcFxObjKey;

typedef struct FcU16Vec3 {
    u16 a, b, c;
} FcU16Vec3;

typedef struct FcActorTickView {
    u8 pad00[0xd4];
    int tick_scale; /* +0xd4 */
} FcActorTickView;

typedef struct FcFxSpriteObj {
    u32 *vtable;            /* +0x00 */
    int obj_type;           /* +0x04 */
    u8 pad08[0x2c];
    u8 model_ctx[0x14];     /* +0x34 */
    int lifetime;           /* +0x48 */
    int tick_scale;         /* +0x4c */
    VecFx32 scale;          /* +0x50 */
    u8 pad5C[0x0c];
    u16 rot_x;              /* +0x68 */
    u16 rot_y;              /* +0x6a */
    u16 rot_z;              /* +0x6c */
    u8 pad6E[0x2e];
    int sfx_a;              /* +0x9c */
    int sfx_b;              /* +0xa0 */
    int sfx_c;              /* +0xa4 */
    u8 padA8[0x38];
    int active;             /* +0xe0 */
    u32 fx_flags;           /* +0xe4 */
    int owner_slot;         /* +0xe8 */
    u8 padEC[0x11];
    u8 key_flags;           /* +0xfd */
    s8 cfg_b3;              /* +0xfe */
    s8 cfg_b4;              /* +0xff */
    s8 cfg_b7;              /* +0x100 */
    u8 pad101;
    FcU16Vec3 extra_angles; /* +0x102 */
    u16 saved_rot_y;        /* +0x108 */
    u16 saved_rot_aux;      /* +0x10a */
    u8 item_b1;             /* +0x10c */
    u8 item_b3;             /* +0x10d */
    u8 item_b2;             /* +0x10e */
} FcFxSpriteObj;

#define FC_FxSpriteVtable               DAT_020fa6cc
#define FC_FxDefaultSfxTriple           DAT_020f2e4c
#define FC_FxSpriteBaseCtor             FUN_0204add0
#define FC_FxSpriteReset                FUN_0204b398
#define FC_FxResDescInit                FUN_0203fd88
#define FC_FxSpriteBindModel            FUN_0204b268
#define FC_FxResolveSfx                 FUN_02046724
#define FC_RngRandRange                 FUN_02035b60
#define FC_FxGetSfxChannel              FUN_02046828

extern u32 DAT_020fa6cc[];
extern FcTripleInt DAT_020f2e4c;
extern void FUN_0204add0(void *);
extern void FUN_0204b398(void *);
extern void FUN_0203fd88(void *);
extern void FUN_0204b268(void *, void *);
extern void FUN_02046724(FcTripleInt *, int, void *, int);
extern int FUN_02035b60(int);
extern int FUN_02046828(int);
#define FxSpriteObj_Init                FUN_02080578
extern void *FUN_02080578(FcFxSpriteObj *fx, s8 *cfg, FcFxObjKey *key, u16 *angles,
                          s16 *scale, const FcU16Vec3 *other, FC_VOL_INT owner, u8 *item);

/* FUN_02081118: Item box drop/open action handler */
typedef struct FcBoxParticle {
    int x, y, z;
    u32 delay;
    u16 state, pad;
} FcBoxParticle;

typedef struct FcItemBoxObj {
    u8 pad00[0x1c];
    VecFx32 pos;            /* +0x1c */
    u16 pad28[2];
    u16 yaw;                /* +0x2c */
    u8 pad2E[0x16];
    s8 *drop_cfg;           /* +0x44 */
    u8 *state_bits;         /* +0x48 */
    u32 pad4C;
    u32 flags;              /* +0x50 */
    u8 drop_slot_base;      /* +0x54 */
    u8 pad55[7];
    int drop_count;         /* +0x5c */
    FcBoxParticle *particles; /* +0x60 */
    u16 spin_rates[20];     /* +0x64 */
    u16 spin_accel[20];     /* +0x8c */
    u8 padB4[4];
    int fall_speed;         /* +0xb8 */
    int base_y;             /* +0xbc */
} FcItemBoxObj;

typedef struct FcStageAreaUnk {
    u8 pad00[20];
    u8 area_key[4];
} FcStageAreaUnk;

#define FC_StageAreaUnk                 UNK_02108c64
#define FC_DropItemMgr                  UNK_0210e240
#define FC_FieldInCutscene              FUN_02033704
#define FC_DropTableGetCount            FUN_0209af3c
#define FC_DropTableReadEntry           FUN_0209aea4
#define FC_DropMgrGetItemKind           FUN_020509bc
#define FC_DropMgrGetItemIndex          FUN_02050adc
#define FC_DropMgrIsRareKind            FUN_02050b8c
#define FC_StagePlaySfxAt               FUN_02033658
#define FC_StageObjSetPos               FUN_02030658
#define FC_ItemBoxStartAnim             FUN_02081900
#define FC_StageReadAreaKey             FUN_020316e8
#define FC_StageObjGetDropPos           FUN_020302e8
#define FC_FieldDropSpawn               FUN_0204f4a0
#define FC_FieldDropMgrGet              FUN_0204f3b8
#define FC_BoxParticleCtor              FUN_02081534
#define FC_VecNewArray                  FUN_0200c2dc
#define FC_AS_BOX_PARTICLES(p)          ((FcBoxParticle *)(p))
#define FC_AS_ACTOR_TICK_VIEW(p)        ((FcActorTickView *)(p))

extern FcStageAreaUnk *UNK_02108c64;
extern char *UNK_0210e240;
extern int FUN_02033704(void);
extern int FUN_0209af3c(int);
extern int FUN_0209aea4(int, int, void *);
extern int FUN_020509bc(void *, void *);
extern int FUN_02050adc(void *, void *);
extern int FUN_02050b8c(void *, int);
extern void FUN_02033658(int, int, VecFx32 *);
extern void FUN_02030658(void *, VecFx32 *);
extern void FUN_02081900(void *, int, int, int);
extern void FUN_020316e8(void *, void *);
extern void FUN_020302e8(VecFx32 *, void *);
extern void FUN_0204f4a0(void *, void *, VecFx32 *, void *, int);
extern void *FUN_0204f3b8(void);
extern void *FUN_02081534(void *);
extern void *FUN_0200c2dc(u32, u32, u32, void *(*)(void *), void *);
#define ItemBox_HandleAction            FUN_02081118
extern void FUN_02081118(FcItemBoxObj *box, int action);

/* =========================================================================
 * Wave 3 (FUN_02081554 .. FUN_0208a830)
 * ========================================================================= */

#define FC_CPU_FILL_FAST_ZERO(buf, sz)  MI_CpuFillFast((void *)0, (u32)(buf), (u32)(sz))
#define FC_VOL_STORE_INT(dst, val)      (*(volatile int *)&(dst) = (val))
#define FC_VOL_TOUCH_PTR(p)             ((void *)(void *volatile)(p))
#define FC_VOL_INT_AT(arr, i)           (((volatile int *)(arr))[i])
#define FC_UiDrawZero(p)                FUN_02071d0c((VecFx16 *)(p))

/* FUN_02081554 & FUN_020819d8: Item box update & instant scatter */
typedef struct FcDropEntitySub {
    u8 pad00[0x5c];
    VecFx32 pos;
} FcDropEntitySub;

typedef struct FcDropEntitySlot {
    u8 pad00[0x14];
    FcDropEntitySub *sub;
} FcDropEntitySlot;

typedef struct FcItemBoxFull {
    u8 pad00[0x1c];
    VecFx32 pos;              /* +0x1c */
    u16 pad28[2];
    u16 yaw;                  /* +0x2c */
    u8 mode;                  /* +0x2e */
    u8 pad2F[0x15];
    s8 *drop_cfg;             /* +0x44 */
    u8 *state_bits;           /* +0x48 */
    u32 pad4C;
    u32 flags;                /* +0x50 */
    u8 drop_slot_base;        /* +0x54 */
    u8 pad55[3];
    int ticks;                /* +0x58 */
    int drop_count;           /* +0x5c */
    FcBoxParticle *particles; /* +0x60 */
    u16 spin_rates[20];       /* +0x64 */
    u8 pad8C[0x28];
    u16 done_count;           /* +0xb4 */
    u16 padB6;
    int vel_y;                /* +0xb8 */
    int target_y;             /* +0xbc */
} FcItemBoxFull;

#define FC_StageClearMgr                DAT_0210e24c
#define FC_StageRoomIsCleared           FUN_0205136c
#define FC_ItemBoxInstantScatter        FUN_020819d8
#define FC_FieldDropFindSlot            FUN_0204f4c0
#define FC_StageGetMinimapFlags         FUN_02032854
#define FC_MinimapGetInstance           FUN_overlay_4__02129ed4
#define FC_MinimapRemoveIcon            FUN_overlay_4__0212a980
#define FC_MinimapAddIcon               FUN_overlay_4__0212a3cc
#define FC_ItemBoxUpdateVisual          FUN_02081cf8
#define FC_StageObjPostUpdate           FUN_0203041c

extern void *DAT_0210e24c;
extern int FUN_0205136c(void *, int, int);
extern void FUN_020819d8(FcItemBoxFull *);
extern FcDropEntitySlot *FUN_0204f4c0(void *, void *, int);
extern u16 FUN_02032854(void *);
extern void *FUN_overlay_4__02129ed4(void);
extern void FUN_overlay_4__0212a980(void *, int);
extern void FUN_overlay_4__0212a3cc(void *, int, int, int, u16);
extern void FUN_02081cf8(void *);
extern void FUN_0203041c(void *);
#define ItemBox_Update                  FUN_02081554
extern void FUN_02081554(FcItemBoxFull *box);

/* FUN_02082364 & FUN_02082c78: Dungeon room layout builder */
typedef struct FcRoomCandList {
    s8 *pairs;
    u32 count;
} FcRoomCandList;

typedef struct FcRoomHead {
    int a, b, c, d, e;
} FcRoomHead;

typedef struct FcDungeonRec {
    FcRoomHead head;    /* +0x00 (20B) */
    int seed;           /* +0x14 (20) */
    s8 exits[4];        /* +0x18 (24) */
    s8 exit_flags[4];   /* +0x1c (28) */
    s8 order[4];        /* +0x20 (32) */
    int room_dir;       /* +0x24 (36) */
    int cell_param;     /* +0x28 (40) */
    u8 sub_count;       /* +0x2c (44) */
    u8 special_count;   /* +0x2d (45) */
    s8 grid_x;          /* +0x2e (46) */
    s8 grid_y;          /* +0x2f (47) */
    s8 preset_id;       /* +0x30 (48) */
    s8 zone_id;         /* +0x31 (49) */
    s8 extra_tag;       /* +0x32 (50) */
    u8 room_flags;      /* +0x33 (51) */
} FcDungeonRec; /* 52 bytes */

typedef struct FcDungeonCell {
    s8 c0;
    s8 room_index;      /* +0x01 */
    s8 c2;
    s8 zone_key;        /* +0x03 */
    u8 special_count;   /* +0x04 */
    u8 sub_count;       /* +0x05 */
    s8 c6, c7;
    int cell_param;     /* +0x08 */
    s8 grid_x;          /* +0x0c */
    s8 grid_y;          /* +0x0d */
    s8 c0e, c0f;
    s8 exits[8];        /* +0x10 */
    s8 extra_tag;       /* +0x18 */
    s8 preset_id;       /* +0x19 */
} FcDungeonCell;

typedef struct FcDungeonGen {
    u8 pad00[0x60];
    u8 grid_ctx[0x50];  /* +0x60 */
    u32 cell_count;     /* +0xb0 */
    u8 padB4[0x7dc];
    int origin_x;       /* +0x890 */
    int pad894;
    int origin_y;       /* +0x898 */
} FcDungeonGen;

typedef struct FcFixedLayout {
    FcDungeonRec rooms[20]; /* +0..+1039 */
    int room_count;         /* +1040 */
    int boss_room;          /* +1044 */
} FcFixedLayout;

typedef struct FcLayoutSettings {
    u16 fields[16];
} FcLayoutSettings;

#define FC_GridGetCell                  FUN_02083534
#define FC_RoomResolveKind              FUN_020826ec
#define FC_CellHasExitFlag              FUN_020825f8
#define FC_DungeonRand                  FUN_020832b4
#define FC_DungeonMapZone               FUN_02082814
#define FC_SessionIsOnline              FUN_02084be8
#define FC_SessionIsLocalMulti          FUN_02084c4c
#define FC_RoomGetCandidates            FUN_020b748c
#define FC_RoomPickCandidate            FUN_02082628
#define FC_RoomInitPreset               FUN_0206d4bc
#define FC_RoomInitConfig               FUN_0206d1ec
#define FC_RoomSetExitFlag              FUN_02082614
#define FC_RoomResetRecord              FUN_0208286c
#define FC_StageReadSettings            FUN_02031ce8
#define FC_LayoutFinalize               FUN_020b2c94
#define FC_StageGetCurrentId            FUN_02031a74

extern FcDungeonCell *FUN_02083534(void *, unsigned int);
extern int FUN_020826ec(void *, int *, int *, FcDungeonCell *);
extern int FUN_020825f8(void *, int, int);
extern int FUN_020832b4(int);
extern int FUN_02082814(void *, int);
extern int FUN_02084be8(void *);
extern int FUN_02084c4c(void *);
extern FcRoomCandList *FUN_020b748c(int);
extern unsigned int FUN_02082628(void *, void *, int, void *, void *, int);
extern void FUN_0206d4bc(void *, int, int, int);
extern void FUN_0206d1ec(void *, int, int, int, int, int);
extern void FUN_02082614(void *, int, int);
extern void FUN_0208286c(void *);
extern void FUN_02031ce8(void *, int);
extern void FUN_020b2c94(void *, unsigned int, void *);
extern int FUN_02031a74(void);
#define DungeonGen_BuildRooms           FUN_02082364
#define DungeonLayout_InitFixed7        FUN_02082c78
extern int FUN_02082364(FcDungeonGen *gen, FcDungeonRec *records, int count, int *settings);
extern void FUN_02082c78(FcFixedLayout *layout, int stage_variant);

/* FUN_020859a8: Party HUD & minimap status refresh */
typedef struct FcPartyRow {
    int maximum;
    int current;
    u32 id : 3;
    u32 status : 2;
    u32 mode : 2;
    u32 : 25;
    int participant;
    int value;
    int active[2];
    u8 name[16];
} FcPartyRow;

typedef struct FcPartySummary {
    FcPartyRow row[3];
    int count;
} FcPartySummary;

typedef struct FcPartyTimerEntry {
    int a;
    int b;
    u8 c;
    u8 d;
    s16 timer;
} FcPartyTimerEntry;

#define FC_PartySlotSetOffline          FUN_02085488
#define FC_PartyGetOnlineCount          FUN_02085438
#define FC_PartyGetLocalCount           FUN_02085450
#define FC_PartyGetLocalSlotId          FUN_0208546c
#define FC_ActorIsHidden                FUN_020390d4
#define FC_StatusGetFlag                FUN_0207f79c
#define FC_PlayerGetLocal               FUN_02085640
#define FC_HudMgrGetInstance            FUN_02077930
#define FC_PartySummaryInit             FUN_02077794
#define FC_NameBufInit                  FUN_020c4560
#define FC_NameBufCopyFromActor         FUN_020743fc
#define FC_HudSetPbFull                 FUN_02077aa0
#define FC_HudClearPbFull               FUN_02077ad0
#define FC_MinimapUpdatePlayer          FUN_overlay_4__0212a010
#define FC_MinimapHidePlayer            FUN_overlay_4__0212a630
#define FC_StatusReadSnapshot           FUN_02085e0c
#define FC_HudApplyPartySummaryA        FUN_020779b0
#define FC_HudApplyPartySummaryB        FUN_02077a30
#define FC_HudNotifyPartyChanged        FUN_02077a84

extern int FUN_02085488(int, int);
extern int FUN_02085438(void);
extern int FUN_02085450(void);
extern int FUN_0208546c(void);
extern int FUN_020390d4(void *);
extern int FUN_0207f79c(void *, int);
extern void *FUN_02085640(void);
extern void *FUN_02077930(void);
extern void FUN_02077794(FcPartySummary *);
extern void FUN_020c4560(void *);
extern void FUN_020743fc(void *, void *);
extern void FUN_02077aa0(void *, int);
extern void FUN_02077ad0(void *, int);
extern void FUN_overlay_4__0212a010(void *, int, int, unsigned short, int);
extern void FUN_overlay_4__0212a630(void *, int);
extern void FUN_02085e0c(void *, void *);
extern void FUN_020779b0(void *, FcPartySummary *);
extern void FUN_02077a30(void *, FcPartySummary *);
extern void FUN_02077a84(void *);
#define PartyHud_UpdateSummary          FUN_020859a8
extern void FUN_020859a8(void);

/* FUN_02087964: Visual-chat speech bubble billboard setup */
typedef struct FcChatBubble {
    u8 pad00[72];
    int total_ticks;        /* +72 */
    int tick_scale;         /* +76 */
    u8 pad50[152];
    int owner_slot;         /* +232 */
    u8 padEC[16];
    s8 layer_id;            /* +252 */
    u8 padFD[7];
    int state;              /* +260 */
    int display_mode;       /* +264 */
    int active_handle;      /* +268 */
    int fallback_state;     /* +272 */
    int pad114;             /* +276 */
    int step_alpha;         /* +280 */
    int pad11C;             /* +284 */
    int anim_speed;         /* +288 */
    int pad124;             /* +292 */
    int anim_scale;         /* +296 */
    int draw_x;             /* +300 */
    int draw_y;             /* +304 */
    int draw_z;             /* +308 */
    int fade_frames;        /* +312 */
    int fade_counter;       /* +316 */
    int expired;            /* +320 */
    int has_screen_pos;     /* +324 */
    int screen_x;           /* +328 */
    int screen_y;           /* +332 */
    int pad150;             /* +336 */
    int bound_left;         /* +340 */
    int bound_right;        /* +344 */
    int bound_width;        /* +348 */
    int center_offset;      /* +352 */
    u8 pad164[8];
    int stacked_flag;       /* +364 */
    int visible_flag;       /* +368 */
    int tex_ready;          /* +372 */
    int pad178;             /* +376 */
    u8 *tex_buf;            /* +380 */
    int default_x;          /* +384 */
    int default_y;          /* +388 */
} FcChatBubble;

#define FC_ChatBubbleSlots              UNK_0211a540
#define FC_AllocAligned                 FUN_020ba8bc
#define FC_ChatDecodeImage              FUN_02080b74
#define FC_ChatMeasureBounds            FUN_02080c54
#define FC_ChatIsSuppressed             FUN_02080ed4
#define FC_ChatAcquireSlot              FUN_02087718
#define FC_ChatComputeScreenPos         FUN_020883c0
#define FC_ChatRefreshStack             FUN_020884f0
#define FC_ChatUploadTexture            FUN_02088638
#define FC_SfxPlay2D                    FUN_020c193c

extern FcChatBubble *UNK_0211a540[];
extern void *FUN_020ba8bc(unsigned int, unsigned int);
extern void FUN_02080b74(void *, void *);
extern void FUN_02080c54(void *, int *);
extern int FUN_02080ed4(void);
extern int FUN_02087718(int);
extern void FUN_020883c0(void *);
extern void FUN_020884f0(void);
extern void FUN_02088638(void *);
extern void FUN_020c193c(int, int, int, int, int);
#define ChatBubble_Setup                FUN_02087964
extern void FUN_02087964(FcChatBubble *bubble, void *desc, void *image, int mode);

/* FUN_02089074..FUN_0208a830: Item inspection / stat comparison UI */
typedef struct FcUiItem {
    u32 w[4];
} FcUiItem;

typedef struct FcUiDrawSprite {
    u16 glyph, b, c, pad;
    int x, y;
} FcUiDrawSprite;

typedef struct FcUiRow {
    u16 glyph, pad;
    int x, y;
} FcUiRow;

typedef struct FcUiPos {
    int x, y;
} FcUiPos;

typedef struct FcUiRow5 {
    FcUiRow row[5];
} FcUiRow5;

typedef struct FcUiRow10 {
    FcUiRow row[10];
} FcUiRow10;

typedef struct FcUiInt5 {
    int w[5];
} FcUiInt5;

typedef struct FcUiInt12 {
    int w[12];
} FcUiInt12;

typedef struct FcUiInt23 {
    int w[23];
} FcUiInt23;

typedef struct FcWeaponDef {
    u32 meta_lo : 12;
    u32 is_special_bit : 1;
    u32 meta_hi : 19;
    u16 pad4;
    s8 special_param;       /* +6 */
    u8 req_lv;              /* +7 */
    u16 kind : 6;           /* +8 */
    u16 pad8 : 10;
    u16 rarity_bits;        /* +10 */
} FcWeaponDef;

typedef struct FcArmorDef {
    u16 rank : 5;
    u16 pad0 : 11;
    u16 flags;
    u32 kind : 4;
    u32 pad4 : 28;
    u8 pad8[5];
    u8 req_lv;
} FcArmorDef;

typedef struct FcItemDefHdr {
    u16 rank : 5;
    u16 rest : 11;
    u16 flags;
} FcItemDefHdr;

typedef struct FcTechDiskReq {
    u8 bytes[14];
} FcTechDiskReq;

typedef struct FcPlayerSaveView {
    u8 pad00[0x34];
    int meseta;             /* +0x34 */
    u8 pad38[0x1e];
    u8 level;               /* +0x56 (86) */
} FcPlayerSaveView;

typedef struct FcItemInspectPanel {
    FcItemKey item_key;     /* +0x00 (bytes[0..3]) */
    int item_word1;         /* +0x04 */
    int item_word2;         /* +0x08 */
    int item_word3;         /* +0x0c */
    u8 pad10[0x10];
    int icon_sheet;         /* +0x20 (32) */
    int page_mode;          /* +0x24 (36) */
    int unequip_preview;    /* +0x28 (40) */
    int pad2C;              /* +0x2c (44) */
    void *text_box_a;       /* +0x30 (48) */
    void *text_box_b;       /* +0x34 (52) */
    int text_drawn;         /* +0x38 (56) */
    u8 pad3C[0x20];
    void *equip_ctx;        /* +0x5c (92) */
} FcItemInspectPanel;

#define FC_UiCoordTable                 UNK_020f3e04
#define FC_WeaponReqRow1                UNK_020f3ed4
#define FC_WeaponReqRow2                UNK_020f3ee0
#define FC_ElemLabelsTable              DAT_020f400c
#define FC_ElemIndicesTable             DAT_020f3f10
#define FC_WeaponElemNames              DAT_020f4100
#define FC_UiDashStr                    DAT_020faa44
#define FC_MagStatRows                  DAT_020f3f70
#define FC_MagGaugeRows                 DAT_020f415c
#define FC_MagPbLabels                  DAT_020f3f24
#define FC_MagNatureLabels              DAT_020f3fa0
#define FC_ArmorStatRows                UNK_020f4084
#define FC_ArmorResRows                 UNK_020f3fd0
#define FC_ArmorResIds                  UNK_020f3efc

#define FC_POS_AT(tbl, idx)             (*(FcUiPos *)((tbl) + (idx)))
#define FC_VOL_STORE_POS(dst, src)      (*(volatile FcUiPos *)&(dst) = (src))
#define FC_VOL_ROW_GLYPH(arr, i)        (((volatile FcUiRow *)(arr))[i].glyph)
#define FC_VOL_ROW_XPTR(arr, i)         ((void *)&((volatile FcUiRow *)(arr))[i].x)

#define FC_FontRendererGet              FUN_02079114
#define FC_UiCommonSheetGet             FUN_02077f3c
#define FC_UiCommonSheetId              FUN_02078038
#define FC_SaveGetWeapon                FUN_020b07b0
#define FC_SaveGetArmor                 FUN_020b0828
#define FC_SaveGetMag                   FUN_020b08a0
#define FC_SaveIsReady                  FUN_02087138
#define FC_SaveGetPlayer                FUN_020870c4
#define FC_WeaponDefFind                FUN_02084568
#define FC_ArmorDefFind                 FUN_020845a8
#define FC_ItemDefFind                  FUN_02084638
#define FC_TechDiskReqFind              FUN_02084778
#define FC_PhotonArtStatsFind           FUN_02084798
#define FC_WeaponBonusCalc              FUN_020848e0
#define FC_ItemGetPrice                 FUN_02084944
#define FC_StatCalcAtp                  FUN_020b5b64
#define FC_StatCalcDfp                  FUN_020b5e54
#define FC_StatCalcAta                  FUN_020b5c64
#define FC_StatCalcMst                  FUN_020b5d54
#define FC_StatCalcEvp                  FUN_020b5f5c
#define FC_StatCalcAtpWith              FUN_020b5be4
#define FC_StatCalcDfpWith              FUN_020b5eec
#define FC_StatCalcAtaWith              FUN_020b5ce4
#define FC_StatCalcMstWith              FUN_020b5dd4
#define FC_StatCalcEvpWith              FUN_020b5fdc
#define FC_StatCalcResist               FUN_020b6c68
#define FC_EquipReadUnits               FUN_020b6200
#define FC_ItemClearEmpty               FUN_0203955c
#define FC_UiCopyPos2                   FUN_0208971c
#define FC_UiDrawSpriteSubmit           FUN_020c32b4
#define FC_UiDrawNumber                 FUN_02079160
#define FC_UiDrawNumberXY               FUN_0207920c
#define FC_UiDrawLabelGlyph             FUN_020c331c
#define FC_UiTextBoxClear               FUN_020c38f0
#define FC_UiTextBoxDraw                FUN_020c3788
#define FC_UiDrawLocalizedStr           FUN_0208bbc0
#define FC_UiDrawArrow                  FUN_0207803c
#define FC_UiDrawClassIcons             FUN_0208b2a4
#define FC_UiDrawRarityStars            FUN_0208b3e4
#define FC_WeaponGetElemPct             FUN_02089928
#define FC_MsgMgrGetInstance            FUN_0208f068
#define FC_MsgMgrGetEntry               FUN_0208efa8
#define FC_HudGetLangTable              FUN_02077d98
#define FC_PhotonArtGetName             FUN_0209cbb8
#define FC_ItemIsEmpty                  FUN_0203a1fc
#define FC_MagGetLevel                  FUN_0208a094
#define FC_MagGetPhotonBlast            FUN_020a8bb0
#define FC_UiDrawMagGauge               FUN_0208b444
#define FC_ItemEquals                   FUN_02088d74
#define FC_ItemGetDescText              FUN_0209e180

extern int UNK_020f3e04[];
extern FcUiRow UNK_020f3ed4, UNK_020f3ee0;
extern const FcUiRow5 DAT_020f400c;
extern const FcUiInt5 DAT_020f3f10;
extern FcUiInt23 DAT_020f4100;
extern char DAT_020faa44[];
extern FcUiRow DAT_020f3f70[];
extern const FcUiRow10 DAT_020f415c;
extern const FcUiInt5 DAT_020f3f24;
extern const FcUiInt12 DAT_020f3fa0;
extern const FcUiRow5 UNK_020f4084;
extern const FcUiRow5 UNK_020f3fd0;
extern const FcUiInt5 UNK_020f3efc;

extern void *FUN_02079114(void);
extern void *FUN_02077f3c(void);
extern int FUN_02078038(void *);
extern FcUiItem *FUN_020b07b0(void *);
extern FcUiItem *FUN_020b0828(void *);
extern FcUiItem *FUN_020b08a0(void *);
extern int FUN_02087138(void *);
extern FcPlayerSaveView *FUN_020870c4(void *);
extern FcWeaponDef *FUN_02084568(void *);
extern FcArmorDef *FUN_020845a8(FcItemKey *);
extern FcItemDefHdr *FUN_02084638(FcItemKey *);
extern FcTechDiskReq *FUN_02084778(int, int);
extern u8 *FUN_02084798(int, int);
extern int FUN_020848e0(int, int);
extern int FUN_02084944(FcItemKey *);
extern int FUN_020b5b64(void *, void *, int);
extern int FUN_020b5e54(void *, void *, int);
extern int FUN_020b5c64(void *, void *, int);
extern int FUN_020b5d54(void *, void *, int);
extern int FUN_020b5f5c(void *, void *, int);
extern int FUN_020b5be4(void *, void *, void *, void *, void *);
extern int FUN_020b5eec(void *, void *, void *, void *, void *);
extern int FUN_020b5ce4(void *, void *, void *, void *, void *);
extern int FUN_020b5dd4(void *, void *, void *, void *, void *);
extern int FUN_020b5fdc(void *, void *, void *, void *, void *);
extern int FUN_020b6c68(void *, void *, int);
extern void FUN_020b6200(void *, void *);
extern void FUN_0203955c(void *);
extern void FUN_0208971c(void *, void *);
extern void FUN_020c32b4(void *, int);
extern void FUN_02079160(void *, void *, int, int, int, int, int, int, int);
extern void FUN_0207920c(void *, int, int, u16, int, int, int);
extern void FUN_020c331c(int, int, int, int);
extern void FUN_020c38f0(void *, int);
extern void FUN_020c3788(void *, void *, int, int, int);
extern void FUN_0208bbc0(void *, int, int, int, int, int);
extern void FUN_0207803c(void *, void *);
extern void FUN_0208b2a4(void *);
extern void FUN_0208b3e4(void *, int);
extern int FUN_02089928(void *, int);
extern void *FUN_0208f068(void);
extern void *FUN_0208efa8(void *, int, int, int);
extern int FUN_02077d98(void *);
extern int FUN_0209cbb8(void *, int, int);
extern int FUN_0203a1fc(void *);
extern int FUN_0208a094(void *);
extern int FUN_020a8bb0(void *);
extern void FUN_0208b444(void *, int, void *, int, int, int);
extern int FUN_02088d74(void *, void *);
extern void *FUN_0209e180(FcItemKey *, int);

#define ItemInspect_DrawWeaponStats     FUN_02089074
#define ItemInspect_DrawWeaponElems     FUN_02089728
#define ItemInspect_DrawWeaponPa        FUN_0208998c
#define ItemInspect_DrawMagStats        FUN_02089c30
#define ItemInspect_DrawArmorStats      FUN_0208a0bc
#define ItemInspect_DrawMiscItem        FUN_0208a830
extern void FUN_02089074(FcItemInspectPanel *panel);
extern void FUN_02089728(FcItemInspectPanel *panel);
extern void FUN_0208998c(FcItemInspectPanel *panel);
extern void FUN_02089c30(FcItemInspectPanel *panel);
extern void FUN_0208a0bc(FcItemInspectPanel *panel);
extern void FUN_0208a830(FcItemInspectPanel *panel);

/* =========================================================================
 * Wave 4 (FUN_0208ca44 .. FUN_0209b358)
 * ========================================================================= */

/* FUN_0208ca44: Remote player network action command dispatcher */
typedef struct FcStoredPos {
    int x;
    int z;
    u16 angle;
    u16 pad;
} FcStoredPos;

typedef struct FcNetPosPacket {
    u8 type;
    u8 zero;
    u8 mode;
    u8 kind;
    VecFx32 position;
    u16 angle;
    u8 flag;
    s8 actor;
    int id;
} FcNetPosPacket;

#define FC_INIT_NET_POS_PACKET(p) do { \
    (p).type = 1; \
    (p).zero = 0; \
    (p).mode = 0; \
    (p).kind = 0; \
    (p).mode = 2; \
    (p).kind = 12; \
    (p).type = 6; \
    (p).position.x = 0; \
    (p).position.y = 0; \
    (p).position.z = 0; \
    (p).angle = 0; \
    (p).flag = 0; \
    (p).actor = 0; \
    (p).id = -1; \
} while (0)

#define FC_ActorCanSendPos              FUN_0203b3e4
#define FC_NetCmdAttackCombo            FUN_0206f3f4
#define FC_NetCmdSpecialMove            FUN_0206f6bc
#define FC_NetCmdTechCast               FUN_0206f93c
#define FC_NetCmdGuard                  FUN_0206fa64
#define FC_NetCmdEvade                  FUN_0206fb84
#define FC_NetCmdCancelAction           FUN_0206fd64
#define FC_NetCmdEmoteA                 FUN_0207005c
#define FC_NetCmdEmoteB                 FUN_0207007c
#define FC_NetCmdRevive                 FUN_0206f670
#define FC_NetCmdCollapse               FUN_0206f810
#define FC_NetCmdFinishCb               FUN_0206f570
#define FC_ActorSetFinishCb             FUN_02039050
#define FC_ActorClearPbGauge            FUN_0203bca0
#define FC_ActorSetEmoteState           FUN_0203b6e4
#define FC_ActorSendPosSync             FUN_0203e4a0
#define FC_NetSendActorCmd              FUN_0208d7e4
#define FC_ActorFlushNetState           FUN_0203e43c
#define FC_PartyCacheActionA            FUN_02085198
#define FC_PartyCacheActionB            FUN_02085188
#define FC_PartyGetStoredPos            FUN_020865d0
#define FC_NetBroadcastWarpPos          FUN_02090780

extern int FUN_0203b3e4(void *);
extern void FUN_0206f3f4(void *, int, int, int);
extern void FUN_0206f6bc(void *, int, int);
extern void FUN_0206f93c(void *, int, int);
extern void FUN_0206fa64(void *, int);
extern void FUN_0206fb84(void *, int);
extern void FUN_0206fd64(void *);
extern void FUN_0207005c(void *);
extern void FUN_0207007c(void *);
extern void FUN_0206f670(void *);
extern void FUN_0206f810(void *);
extern void FUN_0206f570(void);
extern void FUN_02039050(void *, void (*)(void));
extern void FUN_0203bca0(void *);
extern void FUN_0203b6e4(void *, int);
extern void FUN_0203e4a0(void *, void *);
extern void FUN_0208d7e4(void *, int, int, int, int);
extern void FUN_0203e43c(void *);
extern void FUN_02085198(int, int);
extern void FUN_02085188(int, int);
extern void FUN_020865d0(FcStoredPos *, int);
extern void FUN_02090780(int, VecFx32 *, u16);
#define NetPlayerCmd_Dispatch           FUN_0208ca44
extern void FUN_0208ca44(s16 *command);

/* FUN_0208df30 & FUN_0208e334: Room warp / door node builders */
typedef struct FcVec2XZ {
    int x, z;
} FcVec2XZ;

typedef struct FcWarpNode {
    u8 *data;
    int x, y, z;
    u16 angle;
    s8 a;
    u8 b, c, d, e, pad;
} FcWarpNode;

typedef struct FcRoomExitTable {
    u8 pad00[36];
    int base_dir; /* +36 (0x24) */
} FcRoomExitTable;

typedef struct FcWarpListBuilder {
    int pad00;
    u32 count;          /* +4 */
    FcWarpNode *cur;    /* +8 */
    FcWarpNode *nodes;  /* +12 */
    u8 *payload_buf;    /* +16 */
} FcWarpListBuilder;

typedef struct FcExitPointPairs {
    FcVec2XZ *inner[4]; /* +0..+15 */
    FcVec2XZ *outer[4]; /* +16..+31 */
} FcExitPointPairs;

#define FC_StageGeoMgr                  DAT_02108d64
#define FC_StageAreaGetRoom             FUN_02032ca0
#define FC_RoomHasExitType              FUN_0208e1d4
#define FC_StageGeoGetExitPairs         FUN_02041b2c
#define FC_Vec2NormalizeXZ              FUN_0208e1f4
#define FC_Vec2ScaleXZ                  FUN_0208e25c
#define FC_RoomCheckExitMask            FUN_02032fc4
#define FC_DoorListAddNode              FUN_0208e514
#define FC_AS_WARP_NODES(p)             ((FcWarpNode *)(p))
#define FC_EXIT_OUTER(pts, i)           (((FcVec2XZ **)((char *)(pts) + 16))[i])

extern void *DAT_02108d64;
extern FcRoomExitTable *FUN_02032ca0(void *, int);
extern int FUN_0208e1d4(void *, int);
extern FcVec2XZ **FUN_02041b2c(void *);
extern void FUN_0208e1f4(FcVec2XZ *);
extern void FUN_0208e25c(FcVec2XZ *, int *);
extern int FUN_02032fc4(void *, int, unsigned int);
extern void FUN_0208e514(void *, int, int, int, int, int, int, int, int, void *);
#define RoomWarpNodes_Build             FUN_0208df30
#define RoomDoorNodes_Build             FUN_0208e334
extern int FUN_0208df30(FcWarpListBuilder *builder);
extern int FUN_0208e334(FcWarpListBuilder *builder);

/* FUN_02095120 & FUN_02095318: Actor root-motion clamp & melee hit sweep */
typedef union FcMeleeItemBuf {
    FcItemKey key;
    u32 words[4];
    u8 bytes[16];
} FcMeleeItemBuf;

typedef struct FcWeaponColBox {
    u8 pad00[272];
    u8 hit_count; /* +272 */
} FcWeaponColBox;

#define FC_StageSpawnMgr                DAT_02108c58
#define FC_ZeroVec3Const                DAT_020fc958
#define FC_MeleeBonusDuration           data_020fb084
#define FC_ModelPartHasRootMotion       FUN_0204243c
#define FC_StageSpawnGetDefaultPos      FUN_02031254
#define FC_StageFloorProbe              FUN_02034b8c
#define FC_WeaponGetMultiHitInfo        FUN_02084684
#define FC_WeaponColReadHit             FUN_020525b8
#define FC_ActorGetAttackId             FUN_0203aee0
#define FC_ActorHasChainBonus           FUN_0203c154
#define FC_CombatCheckChainTarget       FUN_02086464
#define FC_CombatGetTargetChainKey      FUN_020863d0
#define FC_WeaponColGetHitPoint         FUN_0205256c
#define FC_ActorGetHitStopFrames        FUN_0203bcac
#define FC_ActorStartChainBonus         FUN_0203c15c
#define FC_ActorClearChainBonus         FUN_0203c17c
#define FC_CombatNotifyChainHit         FUN_02086180
#define FC_ActorConsumeChainBonus       FUN_0203c170

extern void *DAT_02108c58;
extern VecFx32 DAT_020fc958;
extern int data_020fb084;
extern int FUN_0204243c(void *, int);
extern void FUN_02031254(void *, VecFx32 *, u16 *);
extern void *FUN_02034b8c(VecFx32 *, unsigned int);
extern int FUN_02084684(int, void *, void *);
extern int FUN_020525b8(void *, unsigned int, void *);
extern int FUN_0203aee0(void *);
extern int FUN_0203c154(void *);
extern int FUN_02086464(int, int);
extern int FUN_020863d0(int);
extern int FUN_0205256c(void *, int, void *);
extern int FUN_0203bcac(void *, int);
extern void FUN_0203c15c(void *, int, int);
extern void FUN_0203c17c(void *);
extern void FUN_02086180(int, int, int, int);
extern void FUN_0203c170(void *);
#define FieldActor_ClampRootMotion      FUN_02095120
#define FieldActor_SweepMeleeHits       FUN_02095318

/* FUN_02095f90: Save data factory reset & async write task submission */
typedef void (*FcSaveDoneFn)(void);

typedef struct FcSaveBlock1 {
    u8 item_slots[1600];    /* +0 (100 * 16B) */
    u32 header_flag;        /* +1600 */
    u8 sub_data[1328];      /* +1604 */
    u32 footer_flag;        /* +2932 */
} FcSaveBlock1; /* 2936 bytes */

#define FC_SaveTaskFlags                UNK_0211a5d8
#define FC_SaveTaskCtx                  UNK_02101dd4
#define FC_SaveCancelPending            FUN_020c4fb8
#define FC_SaveInitBlock2Sub            FUN_02091880
#define FC_SaveInitFriendCards          FUN_02080e7c
#define FC_SaveInitVisualChat           FUN_02080e90
#define FC_SaveAllocTask                FUN_020ba918
#define FC_SaveInitBlock1Sub            FUN_020a1264
#define FC_SaveInitTail                 FUN_020783b0
#define FC_SaveInitCardEntry            FUN_020963b0
#define FC_RtcGetDateTime               FUN_02068c9c
#define FC_SaveQueueWriteTask           FUN_020c5018
#define FC_SaveCbBlock2                 FUN_02095f18
#define FC_SaveCbBlock3                 FUN_02095f24
#define FC_SaveCbBlock4                 FUN_02095f30
#define FC_SaveCbBlock5                 FUN_02095f3c
#define FC_SaveCbBlock6                 FUN_02095f48
#define FC_SaveCbBlock7                 FUN_02095f54
#define FC_SaveCbBlock8                 FUN_02095f60
#define FC_SaveCbBlock9                 FUN_02095f6c
#define FC_SaveCbBlock10                FUN_02095f78
#define FC_SaveCbBlock11                FUN_02095f84
#define FC_AS_SAVE_BLOCK1(p)            ((FcSaveBlock1 *)(p))

extern int UNK_0211a5d8[];
extern void *UNK_02101dd4;
extern void FUN_020c4fb8(void);
extern void FUN_02091880(void *);
extern void FUN_02080e7c(void *);
extern void FUN_02080e90(void *);
extern void *FUN_020ba918(unsigned int);
extern void *FUN_020a1264(void *);
extern void *FUN_020783b0(void *);
extern void *FUN_020963b0(void *);
extern int FUN_02068c9c(unsigned int *, unsigned int *);
extern void *FUN_020c5018(void *, int, void *, FcSaveDoneFn, void *, int);
extern void FUN_02095f18(void), FUN_02095f24(void), FUN_02095f30(void), FUN_02095f3c(void);
extern void FUN_02095f48(void), FUN_02095f54(void), FUN_02095f60(void), FUN_02095f6c(void);
extern void FUN_02095f78(void), FUN_02095f84(void);
#define SaveData_FactoryReset           FUN_02095f90
extern void FUN_02095f90(void);

/* FUN_02096da4: Partner NPC AI action selector */
typedef struct FcAiPair2 {
    u8 b[2];
} FcAiPair2;

typedef struct FcNpcAiCtrl {
    int owner_idx;      /* +0x00 */
    void *action_mgr;   /* +0x04 */
    int *actor_id_ptr;  /* +0x08 */
    int default_arg;    /* +0x0c */
    u8 pad10[0x10];
    s8 queued_pair[4];  /* +0x20 */
    s16 queued_kind;    /* +0x24 */
    s16 queued_id;      /* +0x26 */
    int queued_param;   /* +0x28 */
    u8 pad2C[0x08];
    int idle_state;     /* +0x34 */
    int idle_timer;     /* +0x38 */
    void *sub_ctrl;     /* +0x3c */
    u8 actor_pos[16];   /* +0x40 */
} FcNpcAiCtrl;

#define FC_AiEmptyPair                  UNK_020f4510
#define FC_PartyReadActorPos            FUN_020866b4
#define FC_NpcAiPreTick                 FUN_02097998
#define FC_NpcAiSubTick                 FUN_02098e68
#define FC_NpcAiPostTick                FUN_02097088
#define FC_NpcAiIsEnabled               FUN_02097078
#define FC_NpcAiCheckBusy               FUN_020970c4
#define FC_NpcAiHasQueuedCmd            FUN_02097114
#define FC_NpcAiCanAct                  FUN_02097620
#define FC_NpcAiCheckCooldown           FUN_02097200
#define FC_NpcAiPickSkill               FUN_02097160
#define FC_NpcAiCalcCastDelay           FUN_0209757c
#define FC_NpcAiCheckRetreat            FUN_02097444
#define FC_NpcAiCanBasicAttack          FUN_020974c4
#define FC_NpcAiChooseComboPair         FUN_02097820
#define FC_NpcAiApplyParam              FUN_0209794c
#define FC_NpcAiGetActionLimit          FUN_02097320
#define FC_NpcAiCommitAction            FUN_0209785c
#define FC_NpcAiClearQueuedCmd          FUN_02096c64
#define FC_NpcAiReadSkillDesc           FUN_020972d4
#define FC_NpcAiSpendSkillCost          FUN_020971dc
#define FC_NpcAiNotifyActionMgr         FUN_02098214
#define FC_NpcAiSetComboPair            FUN_02096c84
#define FC_NpcAiQueueDelayedSkill       FUN_02097960

extern u8 UNK_020f4510[];
extern void FUN_020866b4(int, void *);
extern void FUN_02097998(void *);
extern void FUN_02098e68(void *);
extern void FUN_02097088(void *);
extern int FUN_02097078(void *);
extern int FUN_020970c4(void *);
extern int FUN_02097114(void *);
extern int FUN_02097620(void *);
extern int FUN_02097200(void *, int *);
extern int FUN_02097160(void *, int *);
extern int FUN_0209757c(void *, void *);
extern int FUN_02097444(void *);
extern int FUN_020974c4(void *);
extern int FUN_02097820(void *);
extern void FUN_0209794c(void *, int);
extern void FUN_02097320(int *, void *, void *);
extern void FUN_0209785c(void *, void *);
extern void FUN_02096c64(void *);
extern void FUN_020972d4(void *, void *, int);
extern void FUN_020971dc(void *, void *);
extern void FUN_02098214(void *, int, int);
extern void FUN_02096c84(void *, void *);
extern int FUN_02097960(void *, short, int, int);
#define NpcAiCtrl_DecideAction          FUN_02096da4
extern void FUN_02096da4(FcNpcAiCtrl *ai);

/* FUN_020997b8: Level stat/trait table loader */
typedef struct FcStatArchiveDesc {
    char a[16];
    char b[16];
    char tail[4];
} FcStatArchiveDesc;

#define FC_StatArchivePathTable         UNK_020f4640
#define FC_StatArchivePathPtr           (*(const char **)(UNK_020f4640 + 12))
#define FC_StatMgrFreeTable             FUN_02099498
#define FC_HeapAllocAligned16           FUN_020c13c8
#define FC_RelResolvePayload            FUN_020ba440
#define FC_StatMgrBuildName             FUN_0209999c
#define FC_StatDescLookupId             FUN_0209e350

extern char UNK_020f4640[];
extern void FUN_02099498(void *, void *);
extern void *FUN_020c13c8(void *, int, int);
extern void *FUN_020ba440(void *);
extern int FUN_0209999c(void *, FcStatArchiveDesc *, int);
extern int FUN_0209e350(FcStatArchiveDesc *);
#define CharStatMgr_LoadLevelTables     FUN_020997b8

/* FUN_02099f50 & FUN_0209b358: Stage trap hit-volume & floating mine trap */
typedef struct FcHitVolume {
    int id;               /* +0x00 */
    int pad04[3];
    VecFx32 origin;       /* +0x10 */
    int pad1C[4];
    u16 yaw;              /* +0x2c */
    u16 pad2E;
    int source;           /* +0x30 */
    int dmg_self;         /* +0x34 */
    int dmg_other;        /* +0x38 */
    int mode;             /* +0x3c */
    int target_mask;      /* +0x40 */
    int filter_mode;      /* +0x44 */
    int flags;            /* +0x48 */
    u16 cone;             /* +0x4c */
    u16 pad4E;
    int keys[15];         /* +0x50 */
    int max_cooldown;     /* +0x8c */
    int timers[15];       /* +0x90 */
    u8 hit_bits;          /* +0xcc */
    u8 padCD[3];
    int interval;         /* +0xd0 */
    int tick;             /* +0xd4 */
} FcHitVolume;

typedef struct FcContactRecordFull {
    u8 pad00[0x0c];
    u8 shape_ctx[0x24];   /* +0x0c */
    int hit_kind;         /* +0x30 */
    int contact_flags;    /* +0x34 */
    int hit_key;          /* +0x38 */
    int contact_type;     /* +0x3c */
    int target_id;        /* +0x40 */
} FcContactRecordFull;

typedef struct FcContactNodeFull {
    int reserved;
    struct FcContactNodeFull *next; /* +0x04 */
    FcContactRecordFull record;     /* +0x08 */
} FcContactNodeFull;

typedef struct FcTrapPacket {
    u32 w0, w1;
    int x, y, z;
    u8 b14, b15, b16, b17, b18, b19, b1a, b1b;
} FcTrapPacket;

typedef struct FcTrapDesc24 {
    u32 w[6];
} FcTrapDesc24;

typedef struct FcTrapMeta {
    u8 pad00[18];
    s8 trap_kind; /* +18 */
} FcTrapMeta;

typedef struct FcTrapTriggerInfo {
    u8 pad00[24];
    s8 trigger_state; /* +24 */
} FcTrapTriggerInfo;

typedef struct FcMineTrapObj {
    u32 pad00;
    FcTrapMeta *meta;             /* +4 */
    u8 pad08[20];
    VecFx32 pos;                  /* +28 */
    u16 pad28[2];
    u16 yaw;                      /* +44 */
    u8 state;                     /* +46 */
    u8 pad2F[25];
    FcTrapTriggerInfo *trig_info; /* +72 */
    u8 *net_flags;                /* +76 */
    FcHitVolume hit_vol;          /* +80 (0xd8 bytes -> +296) */
    u8 pad128[24];
    u32 trap_flags;               /* +320 */
    u32 sub_state;                /* +324 */
    int sub_timer;                /* +328 */
    VecFx32 hover_pos;            /* +332 */
    int cur_y;                    /* +344 */
    int base_y;                   /* +348 */
    int detonate_delay;           /* +352 */
} FcMineTrapObj;

#define FC_DefaultContactPt             DAT_020f5bfc
#define FC_EntityTableMgr               DAT_02108cf4
#define FC_LocalPlayerActor             UNK_02108d04
#define FC_ColShapeReadCenter           FUN_020bf818
#define FC_ActorIsAliveTarget           FUN_0203bf48
#define FC_ActorIsPlayerKind            FUN_0203bf3c
#define FC_EntityGetClassId             FUN_020375d8
#define FC_SessionGetLocalId            FUN_02084cc0
#define FC_PlayerGetSlotMode            FUN_020855bc
#define FC_EntityTableLookup            FUN_020352a4
#define FC_EntityAsActor                FUN_02039200
#define FC_EntityAsEnemy                FUN_020352c0
#define FC_HitVolMarkTargetBit          FUN_0209a39c
#define FC_HitVolOnContact              FUN_0209a300
#define FC_AS_CONTACT_NODE_FULL(p)      ((FcContactNodeFull *)(p))
#define FC_MineTrapFxMul(val)           ((int)(((long long)(val) * 410 + 2048) >> 12))
#define FC_VOL_ADD_INT(ref, delta)      (*(volatile int *)&(ref) = (delta) + *(volatile int *)&(ref))
#define FC_TRAP_DESC_KIND(d)            (((s8 *)&(d))[18])
#define FC_AS_TRAP_DESC24(p)            (*(FcTrapDesc24 *)(p))

#define FC_LocalPlayerCanTrigger        FUN_0203d02c
#define FC_StageObjReadIdentity         FUN_02030da8
#define FC_TrapBuildPacket              FUN_0209b680
#define FC_StageObjSyncCollision        FUN_020304c8
#define FC_HitVolumeUpdate              FUN_02099f50
#define FC_PlayerApplyStagger           FUN_0203d200

extern FcVec2XZ DAT_020f5bfc;
extern void *DAT_02108cf4;
extern u8 *UNK_02108d04;
extern void FUN_020bf818(void *, FcVec2XZ *);
extern int FUN_0203bf48(void *);
extern int FUN_0203bf3c(void *);
extern int FUN_020375d8(void *);
extern int FUN_02084cc0(void *);
extern int FUN_020855bc(int);
extern void *FUN_020352a4(void *, int);
extern void *FUN_02039200(void *);
extern void *FUN_020352c0(void *);
extern void FUN_0209a39c(void *, int);
extern void FUN_0209a300(void *);
extern int FUN_0203d02c(void);
extern void FUN_02030da8(void *, void *);
extern void *FUN_0209b680(void *, void *, int);
extern void FUN_020304c8(void *, void *, unsigned int);
extern void FUN_02099f50(FcHitVolume *vol);
extern void FUN_0203d200(void *, int);
#define HitVolume_Update                FUN_02099f50
#define MineTrap_Update                 FUN_0209b358
extern void FUN_0209b358(FcMineTrapObj *trap);

/* FUN_0209aba8: Drop table item roller */
typedef struct FcDropRecord {
    u8 enabled;
    u8 table1_row;
    u16 special_rate;
    u32 special_item;
    u32 direct_items[3];
    u16 direct_rates[3];
    u16 table1_rate;
    u16 table2_rate;
    u16 fallback_a;
    u16 fallback_b;
} FcDropRecord;

typedef struct FcDropTable1Row {
    u32 items[5];
    u16 rates[5];
    u16 pad1e;
} FcDropTable1Row;

typedef struct FcDropTable1 {
    u16 version;
    u16 count;
    u32 reserved;
    FcDropTable1Row *rows;
} FcDropTable1;

typedef struct FcDropTable2 {
    u32 *items;
    u16 *thresholds;
    u8 offsets[8];
} FcDropTable2;

typedef struct FcDropRollerCtx {
    u8 pad00[0x18];
    int area_tier;          /* +0x18 */
    u8 pad1C[0x88];
    FcDropTable1 *table1;   /* +0xa4 */
    FcDropTable2 *table2;   /* +0xa8 */
} FcDropRollerCtx;

#define FC_StageGetDropMultiplier       FUN_020322c0
#define FC_DropRngMod                   FUN_0209ad1c
#define FC_DropCopyItem                 FUN_02045990
#define FC_DropRollMesetaFallback       FUN_0209ae8c
#define FC_U16_PTR_DIFF_IDX(p, base)    (((u32)((char *)(p) - (char *)(base))) >> 1)

extern int FUN_020322c0(int);
extern u32 FUN_0209ad1c(u32);
extern void FUN_02045990(void *, void *);
extern void FUN_0209ae8c(void *, int, int);
#define DropTable_RollItem              FUN_0209aba8
extern int FUN_0209aba8(FcDropRollerCtx *ctx, FcDropRecord *record, int special, void *out);

/* =========================================================================
 * Wave 5 (FUN_0209bc64 .. FUN_020aa594)
 * ========================================================================= */

/* FUN_0209bc64: Trap network packet handler */
typedef struct FcArrVec3 {
    int v[3];
} FcArrVec3;

typedef struct FcTrapEffectDesc {
    u16 h0;
    u16 h1;
    u16 h2[5];
    u16 pad;
    int w4;
    int w5;
    int w6;
    u32 flags;
    FcArrVec3 pos;
    FcArrVec3 scale;
    u16 rot0;
    u16 rot1;
    u16 rot2;
    u16 rot3;
    int w16;
    int w17;
    int w18;
    int w19;
    int w20;
    int effect_id;
    int owner_slot;
    int w23;
    int w24;
} FcTrapEffectDesc;

#define FC_ArrVec3Set(v, x, y, z)       vec3_set((VecFx32 *)(v), (x), (y), (z))
#define FC_StagePlaySfxArr(a, b, v)     FC_StagePlaySfxAt((a), (b), (VecFx32 *)(v))

typedef struct FcTrapNetPacket {
    u32 header;             /* +0 */
    u8 obj_key[4];          /* +4 */
    int pos_x;              /* +8 */
    int pos_y;              /* +12 */
    int pos_z;              /* +16 */
    int target_id;          /* +20 */
    s8 pkt_type;            /* +24 */
    s8 trap_kind;           /* +25 */
    s8 slot_idx;            /* +26 */
} FcTrapNetPacket;

typedef struct FcTrapActorFlags {
    u8 pad00[320];
    int trap_flags; /* +320 */
} FcTrapActorFlags;

#define FC_StageFlagsMgr                DAT_02108c54
#define FC_StageObjDecodeKey            FUN_02030d5c
#define FC_StageObjGetFlagPtr           FUN_02030a98
#define FC_StageAreaMatchKey            FUN_0207f47c
#define FC_EntityAsTrapActor            FUN_0209b2a4
#define FC_AS_TRAP_ACTOR(p)             ((FcTrapActorFlags *)(p))

extern void *DAT_02108c54;
extern void FUN_02030d5c(FcItemKey *, void *);
extern u8 *FUN_02030a98(void *, FcItemKey *);
extern int FUN_0207f47c(void *, FcItemKey *);
extern FcTrapActorFlags *FUN_0209b2a4(void *);
#define MineTrap_HandleNetPacket        FUN_0209bc64
extern void FUN_0209bc64(FcTrapNetPacket *pkt);

/* FUN_020a0768 & FUN_020a0878: Rigged camera & cutscene archive loader */
typedef struct FcGfx3dCtx {
    u8 pad00[0x64];
    int draw_mode; /* +0x64 */
} FcGfx3dCtx;

#define FC_GFX_CTX_PTR                  ((FcGfx3dCtx *)DAT_02108c84)
#define FC_CutsceneArcNames             DAT_020fb944
#define FC_CutsceneAnimPaths            DAT_020fb94c
#define FC_Vec3RotateYaw                FUN_020bbfbc
#define FC_RigCamPostApply              FUN_02040744
#define FC_GfxRegisterModelRes          FUN_02037adc
#define FC_GfxRegisterAnimRes           FUN_02037c88
#define FC_GfxCreateAnimObj             FUN_02033d60
#define FC_GfxBindAnimSlot              FUN_02033e0c
#define FC_AS_NARC(p)                   ((NARCArchive *)(p))

extern const char *DAT_020fb944[];
extern const char *DAT_020fb94c[];
extern void FUN_020bbfbc(VecFx32 *, int);
extern void FUN_02040744(void *);
extern u16 FUN_02037adc(void *, void *, int);
extern u16 FUN_02037c88(void *, void *, int, int);
extern void *FUN_02033d60(void *, u16, int, u16);
extern void FUN_02033e0c(void *, void *, u16, int);
#define RigCamera_UpdateFromBone        FUN_020a0768
#define CutsceneModel_LoadArchives      FUN_020a0878

/* FUN_020a59c8, FUN_020a60f8, FUN_020a681c: Visual Chat UI editor & shortcut list */
typedef void (*FcPictoStrokeFn)(void *, int, int);

typedef struct FcOamAttr8 {
    u32 bits;
    u16 tile, pad;
} FcOamAttr8;

typedef struct FcUiTextDesc8 {
    int d[8];
} FcUiTextDesc8;

typedef struct FcShortcutPanelState {
    u8 pad00[24];
    int scroll_row;         /* +24 */
    int dirty_flag;         /* +28 */
} FcShortcutPanelState;

typedef struct FcShortcutListCtrl {
    u8 pad00[8];
    int top_row;            /* +8 */
    int pad0C;
    int dirty_flag;         /* +16 */
} FcShortcutListCtrl;

typedef struct FcShortcutScreen {
    void *vtable;           /* +0 */
    u8 pad04[28];
    void *sub_vtable;       /* +32 */
    u8 pad24[20];
    int res_handle;         /* +56 */
    int closed_flag;        /* +60 */
    u8 pad40[148];
    int drag_btn_id;        /* +212 */
    int padD8;              /* +216 */
    int drag_origin_x;      /* +220 */
    int drag_origin_y;      /* +224 */
    int drag_active_id;     /* +228 */
    int hovered_btn;        /* +232 */
    int clicked_flag;       /* +236 */
    int active_tab;         /* +240 */
    int screen_mode;        /* +244 */
    int sheet_handle;       /* +248 */
    FcShortcutListCtrl *list_ctrl; /* +252 */
    FcOamAttr8 oam_slots[6]; /* +256..+303 (6 * 8B) */
    int state_304;          /* +304 */
    int state_308;          /* +308 */
    int edit_enabled;       /* +312 */
    int sub_mode;           /* +316 */
    void *text_box;         /* +320 */
    int msg_handle;         /* +324 */
    int drag_state;         /* +328 */
    FcUiDrawSprite cursor_spr; /* +332..+347 (16B) */
    int quick_slots[2];     /* +348..+355 */
} FcShortcutScreen;

typedef struct FcPictoGlobals {
    u8 slot_mode3;          /* +0 */
    u8 slot_mode0;          /* +1 */
    u8 slot_mode2;          /* +2 */
    u8 pad03;
    void *active_screen;    /* +4 */
} FcPictoGlobals;

#define FC_SubOamMgrUnk                 UNK_0211c90c
#define FC_PictoGlobalsDat              ((FcPictoGlobals *)DAT_0211a994)
#define FC_PictoGlobalsUnk              UNK_0211a994
#define FC_PictoPendingSlotDat          DAT_020fc1dc
#define FC_PictoPendingSlotUnk          UNK_020fc1dc
#define FC_ShortcutIconGlyphs           UNK_020f4e5c
#define FC_ShortcutVtblMain             DAT_020fc1e8
#define FC_ShortcutVtblSub              DAT_020fc204
#define FC_ShortcutLayoutSpec           DAT_020fc2e0
#define FC_ShortcutAssetA               DAT_020fc2fc
#define FC_ShortcutAssetB               DAT_020fc31c
#define FC_ShortcutMsgPath              DAT_020fc338
#define FC_ShortcutBtns0                DAT_020f4f48
#define FC_ShortcutBtns1                DAT_020f5010
#define FC_ShortcutBtns2                DAT_020f4e80
#define FC_ShortcutBtnsEdit             DAT_020fc218
#define FC_ShortcutBtnEditRow           DAT_020fc238
#define FC_ShortcutTextDesc             DAT_020f4e60
#define FC_ShortcutSaveStr              DAT_020a7479
#define FC_SUB_OBJ_VRAM_BASE            ((u8 *)0x06600000)

#define FC_TouchOverlayMgrGet           FUN_0208bce4
#define FC_TouchOverlayTick             FUN_0208bd14
#define FC_TouchOverlayReset            FUN_0208bcf0
#define FC_OamSubmitSingle              FUN_02012f40
#define FC_OamSubmitArray               FUN_02012e70
#define FC_PictoUiTickBase              FUN_020a4be0
#define FC_NetChatBlocked               FUN_02073198
#define FC_PictoUiBackPressed           FUN_020a52e0
#define FC_PictoUiCloseWithCode         FUN_020a5148
#define FC_PictoUiCloseDefault          FUN_020a521c
#define FC_PictoUiHandleStroke          FUN_020a5dc8
#define FC_PictoStrokeDraw              FUN_020a76b4
#define FC_PictoStrokeStamp             FUN_020a7784
#define FC_PictoStrokeErase             FUN_020a7704
#define FC_PictoBaseCtor                FUN_020a49e4
#define FC_ShortcutStoreGet             FUN_02096488
#define FC_ShortcutStoreCount           FUN_020967a4
#define FC_ShortcutStoreGetA            FUN_020969fc
#define FC_ShortcutStoreGetB            FUN_02096a10
#define FC_GfxMgrGet                    FUN_020c1fc8
#define FC_GfxLoadSubAsset              FUN_020c2438
#define FC_PictoSetupLayout             FUN_020c2ad4
#define FC_OamInitAttr                  FUN_020a6020
#define FC_TextBoxCtor                  FUN_020c3564
#define FC_TextBoxSetMode               FUN_020c35ac
#define FC_TextBoxInitDesc              FUN_020c35d4
#define FC_MsgMgrLoadFile               FUN_0208ef48
#define FC_SessionGetMode               FUN_02084be4
#define FC_PictoHasEditDirty            FUN_020a5fdc
#define FC_PictoRegisterBtns            FUN_020a4c3c
#define FC_ShortcutListInit             FUN_020a65d8
#define FC_ShortcutSetHint              FUN_020a73a0
#define FC_PictoGetPanelState           FUN_020a5240
#define FC_PictoGetEditBuf              FUN_020a52d4
#define FC_PictoClearEditBuf            FUN_020a52dc
#define FC_ShortcutListGetSlot          FUN_020aff4c
#define FC_ShortcutListGetVisible       FUN_020aff68
#define FC_ShortcutListScrollTo         FUN_020affc0
#define FC_PictoSaveCardData            FUN_02080d20
#define FC_ShortcutShowNotice           FUN_020a7490
#define FC_PictoRefreshVisuals          FUN_020a4f28
#define FC_PictoClearClick              FUN_020a4ef4
#define FC_TouchReadPoint               FUN_020bc26c
#define FC_ShortcutTickMode0            FUN_020a74e8
#define FC_ShortcutRenderRow            FUN_020a7170
#define FC_ShortcutHandleMode0Click     FUN_020a6e68
#define FC_ShortcutCloseEdit            FUN_020a737c
#define FC_ShortcutStartDrag            FUN_020a73e8
#define FC_ShortcutCommitClick          FUN_020a7014
#define FC_ShortcutPanelGetEntry        FUN_020a9834

extern char UNK_0211c90c[];
extern s8 DAT_020fc1dc[], UNK_020fc1dc[];
extern u8 UNK_020f4e5c[];
extern u8 DAT_0211a994[];
extern void *UNK_0211a994[];
extern char DAT_020fc1e8[], DAT_020fc204[], DAT_020fc2e0[], DAT_020fc2fc[], DAT_020fc31c[], DAT_020fc338[];
extern char DAT_020f4f48[], DAT_020f5010[], DAT_020f4e80[], DAT_020fc238[], DAT_020fc218[];
extern FcUiTextDesc8 DAT_020f4e60;
extern char DAT_020a7479[];

extern void *FUN_0208bce4(void);
extern void FUN_0208bd14(void *);
extern void *FUN_0208bcf0(void);
extern void FUN_02012f40(void *, void *, u32);
extern void FUN_02012e70(void *, void *, int);
extern void FUN_020a4be0(void *);
extern int FUN_02073198(void);
extern int FUN_020a52e0(void *);
extern void FUN_020a5148(void *, int);
extern void FUN_020a521c(void);
extern void FUN_020a5dc8(void *, FcPictoStrokeFn);
extern void FUN_020a76b4(void *, int, int);
extern void FUN_020a7784(void *, int, int);
extern void FUN_020a7704(void *, int, int);
extern void *FUN_020a49e4(void *, void *);
extern void *FUN_02096488(void);
extern int FUN_020967a4(void *);
extern int FUN_020969fc(void *);
extern int FUN_02096a10(void *);
extern void *FUN_020c1fc8(void);
extern int FUN_020c2438(void *, void *, void *, int);
extern void FUN_020c2ad4(void *, void *, int, int, int);
extern void FUN_020a6020(void *, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
extern void *FUN_020c3564(void *);
extern void FUN_020c35ac(void *, int);
extern void FUN_020c35d4(void *, void *);
extern int FUN_0208ef48(void *, void *, int);
extern int FUN_02084be4(void *);
extern int FUN_020a5fdc(void);
extern void FUN_020a4c3c(void *, void *, int);
extern void FUN_020a65d8(void *);
extern void FUN_020a73a0(void *, int);
extern FcShortcutPanelState *FUN_020a5240(void);
extern void *FUN_020a52d4(void *);
extern void FUN_020a52dc(void *);
extern void *FUN_020aff4c(void *, int);
extern void *FUN_020aff68(void *, int);
extern void FUN_020affc0(void *, u32);
extern void FUN_02080d20(void *, void *);
extern void FUN_020a7490(void *, void *);
extern void FUN_020a4f28(void *);
extern void FUN_020a4ef4(void *);
extern int FUN_020bc26c(u16 *, u16 *);
extern void FUN_020a74e8(void *);
extern void FUN_020a7170(void *, void *, int, void *);
extern void FUN_020a6e68(void *);
extern void FUN_020a737c(void *);
extern void FUN_020a73e8(void *, int);
extern void FUN_020a7014(void *);
extern u8 *FUN_020a9834(void *, int);
#define PictoChatUi_Update              FUN_020a59c8
#define ShortcutUi_Create               FUN_020a60f8
#define ShortcutUi_Update               FUN_020a681c
extern void *FUN_020a60f8(FcShortcutScreen *scr, void *parent, int mode);
extern void FUN_020a681c(FcShortcutScreen *scr);

/* FUN_020a7a54, FUN_020a7ca4, FUN_020a8898: Mag nature, evolution, & feeding */
typedef union FcMagItem {
    u8 bytes[16];
    int words[4];
    u32 uwords[4];
} FcMagItem;

typedef struct FcUnitDef8 {
    u8 rank : 5;
    u8 rest : 3;
} FcUnitDef8;

#define FC_MagGetStage                  FUN_020a7c64
#define FC_MagCanEvolveNow              FUN_020a7bd8
#define FC_UnitDefFind                  FUN_020845fc
#define FC_ItemGetPrimaryStat           FUN_0204ef4c
#define FC_ItemHasFlagBit               FUN_0204edc8
#define FC_MagLookupFeedDeltas          FUN_0204573c

extern int FUN_020a7c64(int);
extern int FUN_020a7bd8(void *);
extern FcUnitDef8 *FUN_020845fc(const FcItemKey *);
extern int FUN_0204ef4c(void *, int);
extern int FUN_0204edc8(void *, int);
extern int FUN_0204573c(void *, int, int);
#define Mag_CheckNatureShift            FUN_020a7a54
#define Mag_CheckEvolution              FUN_020a7ca4
#define Mag_GetFeedStatDeltas           FUN_020a8898
extern int FUN_020a7a54(FcMagItem *mag, FcItemKey *fed_item);
extern int FUN_020a7ca4(FcMagItem *mag);
extern int FUN_020a8898(int *out0, int *out1, int *out2, int *out3, const FcItemKey *item, int grade);

/* FUN_020a98bc, FUN_020a9da0, FUN_020aa594: Combat damage receive & attack stat builders */
typedef struct FcCombatPacket {
    s16 amount;
    s16 second;
    s16 third;
    s16 fourth;
    s16 flags;
    s8 b0, b1, b2, b3, b4;
    u8 u0, u1, u2, u3;
    s8 b5, b6, b7, b8, b9;
} FcCombatPacket;

typedef struct FcFloatPopupEvent {
    int type;
    VecFx32 pos;
    int value;
    int timer;
    s16 a, b, c, pad;
} FcFloatPopupEvent;

typedef struct FcAttackStatOut {
    int attack_mode;        /* +0x00 */
    int range_type;         /* +0x04 */
    int tech_power;         /* +0x08 */
    int elem_pct[4];        /* +0x0c..+0x18 */
    int target_kind;        /* +0x1c */
    int pad20[2];
    u32 bonus_flags;        /* +0x28 */
    int hit_stop;           /* +0x2c */
    int pad30;
    int gun_range;          /* +0x34 */
    int charge_tier;        /* +0x38 */
    int tech_param_a;       /* +0x3c */
    int tech_param_b;       /* +0x40 */
    int tech_param_c;       /* +0x44 */
    int pad48;
    int tech_param_d;       /* +0x4c */
    u8 pad50[0x3c];
    int elem_id;            /* +0x8c */
    int elem_level;         /* +0x90 */
    int elem_rate;          /* +0x94 */
    u8 pad98[0x14];
    int special_val;        /* +0xac */
    int special_bits;       /* +0xb0 */
    int special_flags;      /* +0xb4 */
    int base_stat;          /* +0xb8 */
    int equip_stat;         /* +0xbc */
    int weapon_stat;        /* +0xc0 */
    int attack_mult;        /* +0xc4 */
    int pa_mult;            /* +0xc8 */
    int base_ata;           /* +0xcc */
    int equip_ata;          /* +0xd0 */
    int weapon_ata;         /* +0xd4 */
    int acc_mult;           /* +0xd8 */
    int actor_query;        /* +0xdc */
    int buff_a;             /* +0xe0 */
    int buff_b;             /* +0xe4 */
    int cur_hp;             /* +0xe8 */
} FcAttackStatOut;

#define FC_CombatCheckGuard             FUN_0203bcc4
#define FC_AbsInt                       FUN_02000ec4
#define FC_PlayerHandleLethal           FUN_020a9c9c
#define FC_CombatLogHpDelta             FUN_020a10c8
#define FC_StatusApplyPacket            FUN_0207f540
#define FC_PlayerDrainPp                FUN_020700d4
#define FC_PopupMgrGet                  FUN_020718e0
#define FC_ScreenProjMgrGet             FUN_02090c20
#define FC_WorldToScreen2D              FUN_02090f74
#define FC_PopupSpawnEvent              FUN_020719d8
#define FC_VOL_LOAD_S16(ref)            (*(volatile s16 *)&(ref))

#define FC_WeaponHasSpecialProp         FUN_0204dbc4
#define FC_ActorGetSpecialBase          FUN_020aa4b4
#define FC_StatusGetBuffFactor          FUN_0207f8dc
#define FC_EquipGetBaseAtp              FUN_020b60d8
#define FC_EquipGetArmorAtp             FUN_020b6100
#define FC_EquipGetUnitAtp              FUN_020b611c
#define FC_EquipGetMagAtp               FUN_020b6248
#define FC_EquipGetSetAtp               FUN_020b6264
#define FC_EquipGetWeaponAtp            FUN_020b62ac
#define FC_EquipGetWeaponGrindAtp       FUN_020b6388
#define FC_EquipGetBaseMst              FUN_020b6568
#define FC_EquipGetArmorMst             FUN_020b6590
#define FC_EquipGetMagMst               FUN_020b6b24
#define FC_EquipGetUnitMst              FUN_020b65ac
#define FC_EquipGetSetMst               FUN_020b65c8
#define FC_EquipGetWeaponMst            FUN_020b6610
#define FC_EquipGetWeaponGrindMst       FUN_020b66ec
#define FC_EquipGetWeaponTechMult       FUN_020b6724
#define FC_ActorGetPaTargetParam        FUN_020384c4
#define FC_ActorGetHitTargetParam       FUN_020384a4
#define FC_EquipCalcActionTarget        FUN_020b6e34
#define FC_EquipGetBaseAta              FUN_020b63d0
#define FC_EquipGetArmorAta             FUN_020b63e0
#define FC_EquipGetUnitAta              FUN_020b63fc
#define FC_EquipGetMagAta               FUN_020b6450
#define FC_EquipGetSetAta               FUN_020b646c
#define FC_EquipGetWeaponAta            FUN_020b64b4
#define FC_EquipGetElemBoost            FUN_020b6dd4
#define FC_EquipGetBuffA                FUN_020b7144
#define FC_EquipGetBuffB                FUN_020b71b0
#define FC_AttackClearElem              FUN_020aa4d8
#define FC_CelebElementMesetaCost       FUN_02043a24
#define FC_EquipGetTechRank             FUN_020b701c
#define FC_EquipGetTechPowerMult        FUN_020b6f3c
#define FC_EquipGetTechCastMult         FUN_020b6fa0
#define FC_EquipGetTechTarget           FUN_020b6f00
#define FC_EquipGetTechExtraParams      FUN_020b6b78

extern int FUN_0203bcc4(void *, void *, void *);
extern int FUN_02000ec4(int);
extern void FUN_020a9c9c(void *, FcCombatPacket *);
extern void FUN_020a10c8(int, int, int);
extern void FUN_0207f540(void *, FcCombatPacket *);
extern void FUN_020700d4(void *, int);
extern void *FUN_020718e0(void);
extern void *FUN_02090c20(void);
extern void FUN_02090f74(s16 *, void *, VecFx32 *, int);
extern void FUN_020719d8(void *, FcFloatPopupEvent *);

extern int FUN_0204dbc4(void *, int);
extern int FUN_020aa4b4(void *);
extern int FUN_0207f8dc(void *, int);
extern int FUN_020b60d8(void *, int);
extern int FUN_020b6100(void *, void *);
extern int FUN_020b611c(void *);
extern int FUN_020b6248(void *);
extern int FUN_020b6264(void *, void *, void *);
extern int FUN_020b62ac(void *, void *, int);
extern int FUN_020b6388(void *, void *);
extern int FUN_020b6568(void *, int);
extern int FUN_020b6590(void *, void *);
extern int FUN_020b6b24(void *);
extern int FUN_020b65ac(void *);
extern int FUN_020b65c8(void *, void *, void *);
extern int FUN_020b6610(void *, void *, int);
extern int FUN_020b66ec(void *, void *);
extern int FUN_020b6724(void *, void *, int);
extern int FUN_020384c4(void *);
extern int FUN_020384a4(void *, int);
extern int FUN_020b6e34(void *, int, int, int);
extern int FUN_020b63d0(void *);
extern int FUN_020b63e0(void *, void *);
extern int FUN_020b63fc(void *);
extern int FUN_020b6450(void *);
extern int FUN_020b646c(void *, void *, void *);
extern int FUN_020b64b4(void *, void *, int);
extern int FUN_020b7144(void *);
extern int FUN_020b71b0(void *);
extern int FUN_020b6dd4(void *);
extern void FUN_020aa4d8(void *);
extern int FUN_02043a24(int);
extern int FUN_020b701c(void *, int);
extern int FUN_020b6f3c(void *, int);
extern int FUN_020b6fa0(void *, int);
extern int FUN_020b6f00(void *, int);
extern int FUN_020b6b78(int *, int *, int *, int);
#define PlayerCombat_ReceivePacket      FUN_020a98bc
#define PlayerCombat_BuildWeaponAttack  FUN_020a9da0
#define PlayerCombat_BuildTechAttack    FUN_020aa594

#ifdef __cplusplus
}

/* =========================================================================
 * C++ Helper Classes / Inline Types for //cpp Twins
 * ========================================================================= */

/* FUN_0206dba8 */
struct FcCppVec3 {
    int x, y, z;
    FcCppVec3() {}
    FcCppVec3(int x_, int y_, int z_) : x(x_), y(y_), z(z_) {}
    int len_sq() const {
        return (int)(((long long)x * x + 2048) >> 12)
             + (int)(((long long)y * y + 2048) >> 12)
             + (int)(((long long)z * z + 2048) >> 12);
    }
};

static inline int fc_fx_mul_cpp(int a, int b) {
    return (int)(((long long)a * b + 2048) >> 12);
}

static inline int fc_vec3_len_sq_cpp(const VecFx32 &v) {
    return (int)(((long long)v.x * v.x + 2048) >> 12)
         + (int)(((long long)v.y * v.y + 2048) >> 12)
         + (int)(((long long)v.z * v.z + 2048) >> 12);
}

static inline VecFx32 fc_vec3_copy_ret(const VecFx32 *src) {
    VecFx32 dst;
    vec3_copy(&dst, src);
    return dst;
}

#ifdef FC_USE_CPP_VEC_RET
extern "C" FcCppVec3 FUN_02036348(const FcCppVec3 &, const FcCppVec3 &);
#define FC_CppVec3Sub(a, b)             FUN_02036348((a), (b))
#endif

/* FUN_02070174 */
struct FcItemActor {
    virtual int v0(void *); virtual int v1(void *); virtual int v2(void *); virtual int v3(void *);
    virtual int v4(void *); virtual int v5(void *); virtual int v6(void *); virtual int v7(void *);
    virtual int v8(void *); virtual int v9(void *); virtual int v10(void *); virtual int v11(void *);
    virtual int v12(void *); virtual int v13(void *); virtual int v14(void *); virtual int v15(void *);
    virtual int v16(void *); virtual int v17(void *); virtual int v18(void *); virtual int v19(void *);
    virtual int v20(void *); virtual int v21(void *); virtual int v22(void *); virtual int v23(void *);
    virtual int v24(void *); virtual int v25(void *); virtual int v26(void *); virtual int v27(void *);
    virtual int v28(void *); virtual int v29(void *); virtual int v30(void *); virtual int v31(void *);
    virtual int v32(void *); virtual int v33(void *); virtual int v34(void *); virtual int v35(void *);
    virtual int v36(void *); virtual int v37(void *); virtual int v38(void *); virtual int v39(void *);
    virtual int v40(void *); virtual int v41(void *); virtual int v42(void *);
    virtual int apply_material(void *);
    virtual int learn_tech_disk(void *);
};

/* FUN_0207137c */
struct FcFieldCamera {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void cancel_orbit();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual void v29();
    virtual void post_update();
    char pad04[116];
    u32 flags;          /* +120 */
    char pad7c[6];
    u16 yaw;            /* +130 */
    u16 pad84;
    u16 ref_yaw;        /* +134 */
    int state;          /* +136 */
    u32 timer;          /* +140 */
    u16 target_yaw;     /* +144 */
    u16 pad92;
    int limit;          /* +148 */
};

/* FUN_020752bc */
class FcEquipSub {
public:
    virtual void v0();
    virtual void v1();
    virtual int read_active_item(void *);
};

class FcFieldActor {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38();
    virtual int is_ready();
    u8 pad04[28];
    FcEquipSub equip_sub;       /* +32 */
    u8 pad24[104];
    FcActorPart *part;          /* +140 */
    u8 pad90[12];
    VecFx32 pos;                /* +156 */
    u8 padA8[12];
    VecFx32 prev_pos;           /* +180 */
    u16 yaw;                    /* +192 */
    u8 padC2[54];
    int status_flags;           /* +248 */
    int padFC;
    int move_speed;             /* +256 */
    u8 pad104[8];
    int base_speed;             /* +268 */
    u8 pad110[51];
    s8 warp_flag;               /* +323 */
    u8 pad144[10];
    u16 lock_timer;             /* +334 */
    u8 pad150[200];
    FcActorActionFn action_cb;  /* +536 */
    u8 pad21C[36];
    int action_state;           /* +576 */
    u8 pad244[8];
    VecFx32 target_pos;         /* +588 */
    u16 target_yaw;             /* +600 */
    u8 next_mode;               /* +602 */
};

/* FUN_020756b0 */
struct FcFix12 {
    int v;
    inline FcFix12() {}
    inline FcFix12(int x) : v(x) {}
    inline bool operator>=(const FcFix12 &o) const { return v >= o.v; }
    inline bool operator<(const FcFix12 &o) const { return v < o.v; }
    inline bool operator>(const FcFix12 &o) const { return o.v < v; }
    inline int sub(int o) const { return v - o; }
};

extern "C" {
extern FcFix12 UNK_020f9f80[];
}

#ifndef FC_USE_CPP_SPLINE_RET
static inline FcFix12 fc_fix12_mul(const FcFix12 &a, const FcFix12 &b) {
    FcFix12 r;
    FUN_020bc5cc(&r, &a, &b);
    return r;
}
#endif

/* FUN_020859a8 */
struct FcPartyActor {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual int get_actor_type();
    u8 pad04[32];
    u8 name_data[56];       /* +36 */
    u16 max_hp;             /* +92 */
    u8 pad5E[86];
    VecFx32 minimap_pos;    /* +180 */
    u16 yaw;                /* +192 */
    u8 padC2[54];
    u32 status_flags;       /* +248 */
    int participant_id;     /* +252 */
    u8 pad100[78];
    u16 cur_hp;             /* +334 */
    u8 pad150[4];
    s16 pb_gauge;           /* +340 */
    u16 pad156;
    u8 ailment_ctx[36];     /* +344 */

    bool is_type3() { return get_actor_type() == 3; }
};

struct FcPartySlot {
    char pad0[0x28];
    int id;
    FcPartyActor *actor;
    char pad1[4];
    u8 conn_state;
    u8 offline_flag;
    char pad2[0x94 - 0x36];
};

struct FcPartyMgr {
    char pad0[0x60];
    FcPartySlot slots[4];
    FcPartyTimerEntry timers[8];
};

extern "C" {
extern FcPartyMgr *DAT_0211a52c;
}
#define FC_PartyMgr                     DAT_0211a52c
#define FC_AS_PARTY_ACTOR(p)            ((FcPartyActor *)(p))

/* FUN_0208ca44: Network action actor */
struct FcNetActor {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual int get_type();
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26();
    virtual void trigger_action6c();
    u8 pad04[0x98];
    VecFx32 pos;            /* +0x9c */
    u8 padA8[0x18];
    u16 yaw;                /* +0xc0 */
    u8 padC2[0x3a];
    int participant_id;     /* +0xfc */
    u8 pad100[0x43];
    s8 warp_actor;          /* +0x143 */
    u8 pad144[0x10];
    s16 pb_gauge;           /* +0x154 */
    u8 pad156[0xf6];
    u8 net_ctx[16];         /* +0x24c */
};

static inline bool fc_actor_is_type2(FcNetActor *actor) {
    return actor->get_type() == 2;
}
#define FC_AS_NET_ACTOR(p)              ((FcNetActor *)(p))

/* FUN_02091ff0: 3D cubic spline evaluator */
#ifdef FC_USE_CPP_SPLINE_RET
struct FcSplineFx {
    int v;
    inline FcSplineFx() {}
    inline FcSplineFx(int n) : v(n << 12) {}
};

struct FcSplineState {
    u8 pad00[0x28];
    FcSplineFx last_dist;
    u8 pad2C[0x0c];
    VecFx32 *point;
    VecFx32 *coefficient;
    VecFx32 *rhs;
    VecFx32 *forward;
    FcSplineFx *distance;
    FcSplineFx *length;
    FcSplineFx *upper;
    FcSplineFx *lower;
    FcSplineFx *ratio;
    FcSplineFx *diagonal;
};

extern "C" {
extern FcSplineFx DAT_020fc988;
extern FcSplineFx DAT_020faf30;
extern FcSplineFx UNK_020faf30;
extern u32 DAT_0211a5b0[];
extern u8 DAT_020faf34[];
extern VecFx32 FUN_02036348(const VecFx32 &, const VecFx32 &);
extern VecFx32 FUN_0203647c(const VecFx32 &, const VecFx32 &);
extern FcSplineFx FUN_020bc610(const FcSplineFx &, const FcSplineFx &);
extern FcSplineFx FUN_020bc5cc(const FcSplineFx &, const FcSplineFx &);
extern void FUN_02092654(VecFx32 &, const FcSplineFx &);
extern VecFx32 FUN_02091cc0(const VecFx32 &, const FcSplineFx &);
extern void FUN_02091ad4(void *, int, const FcSplineFx *);
extern void FUN_02091ab0(void *, int, int, const FcSplineFx *);
}

static inline int fc_fx_le(int a, int b) { if (a <= b) return 1; return 0; }
static inline int fc_fx_eq(int a, int b) { if (a == b) return 1; return 0; }
static inline int fc_fx_ge(int a, int b) { if (a >= b) return 1; return 0; }
static inline int fc_fx_lt(int a, int b) { if (a < b) return 1; return 0; }
static inline FcSplineFx fc_fx_raw(int raw) { FcSplineFx r; r.v = raw; return r; }
static inline void fc_spline_set_ends(VecFx32 &a, VecFx32 &b, VecFx32 v) { a = v; b = v; }

#define FC_SplineZeroConst              DAT_020fc988
#define FC_SplineOneSixthDat            DAT_020faf30
#define FC_SplineOneSixthUnk            UNK_020faf30
#define FC_SplineInitGuards             DAT_0211a5b0
#define FC_SplineZeroVecCache           (*(VecFx32 *)DAT_020faf34)
#define FC_SplineVecSub                 FUN_02036348
#define FC_SplineVecAdd                 FUN_0203647c
#define FC_SplineFxDiv                  FUN_020bc610
#define FC_SplineFxMul                  FUN_020bc5cc
#define FC_SplineVecScaleInPlace        FUN_02092654
#define FC_SplineVecScale               FUN_02091cc0
#define FC_SplineRecordDist             FUN_02091ad4
#define FC_SplineRecordKnot             FUN_02091ab0
#define CubicSpline_Resample            FUN_02091ff0
#endif

/* FUN_02095120: Field actor root-motion clamp */
struct FcMotionActor {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
    virtual void v68();
    virtual int read_equip_item(void *);
    u8 pad04[136];
    FcActorPart *part;      /* +140 */
    u8 pad90[12];
    VecFx32 pos;            /* +156 */
    VecFx32 prev_pos;       /* +168 */
    u8 padB4[68];
    u32 status_flags;       /* +248 */
    u8 padFC[44];
    VecFx32 safe_pos;       /* +296 */
    u8 pad134[268];
    int action_state;       /* +576 */
};

/* FUN_02095318: Melee weapon sweep actor */
typedef struct FcVec3Union {
    union {
        struct { int x, y, z; };
        int w[3];
    };
} FcVec3Union;
#define FC_EFFECT_SET_POS_U(fx, pos)    (*(FcVec3Union *)((fx).words + 8) = (pos))

struct FcMeleeActor {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
    virtual void v68();
    virtual int read_equip_item(FcMeleeItemBuf *);
    u8 pad04[224];
    int hit_stop_frames;    /* +228 */
    u8 padE8[20];
    int participant_id;     /* +252 */
    u8 pad100[257];
    s8 hit_counter;         /* +513 */
    u8 pad202[62];
    int action_state;       /* +576 */
    u8 pad244[12];
    FcWeaponColBox *col;    /* +592 */
};

/* FUN_02095f90: Save factory reset helper classes */
struct FcSaveSlot {
    u32 flags;
    int id;
    inline FcSaveSlot() { flags = 0; id = -1; }
};

struct FcSaveSubCF4 {
    u32 header;
    FcSaveSlot slots[2][3];
    inline FcSaveSubCF4() : header(0) {
        int j, i;
        for (i = 0; i < 2; i++)
            for (j = 0; j < 3; j++) {
                slots[i][j].flags = 0;
                slots[i][j].id = -1;
            }
    }
};

struct FcSaveSub16 {
    u8 raw[16];
    inline FcSaveSub16() { FUN_020c4434(this); }
};

struct FcSaveSub64 {
    u8 flag_a;
    u8 pct_val;
    u8 reserved[2];
    u32 word_val;
    inline FcSaveSub64() {
        flag_a = 0;
        pct_val = 100;
        crt_clear(reserved, 2);
        word_val = 0;
    }
};

struct FcSaveTail {
    u8 raw[16];
    inline FcSaveTail() {
        raw[2] = 0;
        raw[3] = 0;
        raw[4] = 0;
        raw[5] = 0;
        raw[6] = 0;
        raw[7] = 0;
        raw[14] = 0;
        raw[15] = 0;
        FUN_020783b0(this);
    }
};

struct FcSaveBlock2 {
    FcSaveSub16 s0;
    FcSaveSub16 s1;
    u8 pad1[0x44];
    FcSaveSub64 s64;        /* +100 (+0x64): flag_a=100, pct=101, word=104 */
    u32 timestamp;          /* +108 (+0x6c) */
    u8 sub_body[1604];      /* +112..+1715 */
    u8 items[1600];         /* +1716..+3315 (100 * 16B) */
    FcSaveSubCF4 scf4;      /* +3316 (+0xcf4): 52 bytes -> +3368 */
    FcSaveTail tail;        /* +3368: 16 bytes -> +3384 */
    u32 extra_a;            /* +3384 */
    u32 extra_b;            /* +3388 */
    u8 extra_bytes[12];     /* +3392..+3403 */
    u32 extra_words[8];     /* +3404..+3435 */
    u16 extra_half;         /* +3436 */
    u8 tail_b0;             /* +3438 */
    u8 tail_b1;             /* +3439 */
    u8 tail_b2;             /* +3440 */
    u8 tail_b3;             /* +3441 */
    u8 tail_b4;             /* +3442 */
    u8 tail_b5;             /* +3443 */
    inline FcSaveBlock2() {}
};

inline void *operator new(unsigned long, void *p) { return p; }
#define FC_AS_SAVE_BLOCK2(p)            ((FcSaveBlock2 *)(p))
#define FC_PLACEMENT_NEW_BLOCK2(p)      new (p) FcSaveBlock2()

/* FUN_020997b8: Level stat/trait table loader */
struct FcCharLevelStats {
    u16 h[8];
    u8 b;
    u8 pad[3];
    int w;

    inline void operator=(const FcCharLevelStats &o) {
        h[0] = o.h[0]; h[1] = o.h[1]; h[2] = o.h[2]; h[3] = o.h[3];
        h[4] = o.h[4]; h[5] = o.h[5]; h[6] = o.h[6]; h[7] = o.h[7];
        b = o.b;
        w = o.w;
    }
};

struct FcCharTraits {
    s8 b[8];

    inline void operator=(const FcCharTraits &o) {
        b[0] = o.b[0]; b[1] = o.b[1]; b[2] = o.b[2]; b[3] = o.b[3];
        b[4] = o.b[4]; b[5] = o.b[5]; b[6] = o.b[6]; b[7] = o.b[7];
    }
};

struct FcZarcDeletable {
    virtual ~FcZarcDeletable();
};

struct FcCharStatMgr {
    void *heap;
    char pad04[0x38];
    FcCharLevelStats *stats;
    FcCharTraits *traits;
};

#define FC_AS_CHAR_STATS(p)             ((FcCharLevelStats *)(p))
#define FC_AS_CHAR_TRAITS(p)            ((FcCharTraits *)(p))
#define FC_AS_ZARC_DELETABLE(p)         ((FcZarcDeletable *)(p))
#define FC_ZARC_READ_SYNC(a, id, buf)   ZARC_ReadEntrySync((ZARCArchive *)(a), (id), (u8 *)(buf))

/* FUN_020a0768: Rigged cutscene camera */
struct FcRigCamera {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60();
    virtual void on_anim_done();
    u8 pad04[0x14];
    VecFx32 cam_pos;        /* +0x18 */
    VecFx32 cam_target;     /* +0x24 */
    VecFx32 cam_up;         /* +0x30 */
    u8 pad3C[0x60];
    void *anim_part;        /* +0x9c */
    int offset_x;           /* +0xa0 */
    int offset_y;           /* +0xa4 */
    int offset_z;           /* +0xa8 */
    u16 yaw;                /* +0xac */
};

/* FUN_020a0878: Cutscene model/animation loader */
struct FcCutsceneModel {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60();
    virtual void reset_resources();
    char pad0[0x88 - 4];
    NARCArchive *model_arc; /* +0x88 */
    NARCArchive *anim_arc;  /* +0x8c */
    u32 model_loaded;       /* +0x90 */
    u32 anim_loaded;        /* +0x94 */
    u16 model_res_id;       /* +0x98 */
    u16 anim_res_id;        /* +0x9a */
    void *anim_obj;         /* +0x9c */
    char pad1[0xb0 - 0xa0];
    int saved_draw_mode;    /* +0xb0 */
};

/* FUN_020a59c8: PictoChat / Visual Chat editor UI */
struct FcPictoEditorUi {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int can_interact();
    u8 pad04[52];
    int res_handle;         /* +56 */
    int closed_flag;        /* +60 */
    u16 affine_idx;         /* +64 */
    u8 pad42[22];
    u16 pen_flags;          /* +88 */
    u16 stamp_flags;        /* +90 */
    u8 pad5C[16];
    FcOamAttr8 canvas_oam[12]; /* +108..+203 */
    int oam_count;          /* +204 */
    u8 padD0[6200];
    int stroke_state;       /* +6408 */
    u8 pad190C[780];
    int ui_mode;            /* +7192 */
    FcUiDrawSprite pen_spr; /* +7196..+7211 */
    void *overlay_active;   /* +7212 */
};

/* FUN_020a98bc: Player combat packet receiver */
struct FcCombatPlayer {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36();
    virtual void add_exp(s16);
    virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41();
    virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45();
    virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53();
    virtual void v54();
    virtual void on_enemy_damage(int, int);
    u8 pad4[0x5c - 4];
    u16 max_hp;             /* +0x5c */
    u8 pad5E[0x7a - 0x5e];
    u8 level;               /* +0x7a */
    u8 pad7B[0x9c - 0x7b];
    VecFx32 pos;            /* +0x9c */
    u8 padA8[0xf8 - 0xa8];
    u32 flags;              /* +0xf8 */
    int id;                 /* +0xfc */
    u8 pad100[0x14e - 0x100];
    u16 cur_hp;             /* +0x14e */
    u8 pad150[0x158 - 0x150];
    u8 status_ctx[0x24c - 0x158]; /* +0x158 */
    u8 net_ctx[4];          /* +0x24c */
};

/* FUN_020a9da0 & FUN_020aa594: Player attack stat source actor */
struct FcEquipAccess {
    virtual void v0();
    virtual void v1();
    virtual void get_weapon(void *);
    virtual void get_armor(void *);
    virtual void get_mag(void *);
};

struct FcAttackSourceActor {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void v65();
    virtual int query_actor_bonus();
    u8 pad04[0x1c];
    FcEquipAccess equip;    /* +0x20 */
    u8 pad24[0x38];
    u16 max_hp;             /* +0x5c */
    u8 pad5E[0x72];
    int target_slot_id;     /* +0xd0 */
    u8 padD4[0x28];
    int participant_id;     /* +0xfc */
    u8 pad100[0x49];
    s8 crit_flag;           /* +0x149 */
    u8 pad14A[4];
    u16 cur_hp;             /* +0x14e */
    u8 pad150[8];
    u8 status_ctx[0xa9];    /* +0x158 */
    s8 combo_index;         /* +0x201 */
    u8 pad202[0x0e];
    int charge_mult;        /* +0x210 */
};

#endif /* __cplusplus */

/* ============================================================================
 * Wave 6 (0x020aa83c..0x020b4d28): PB stats, defense stats, palette slots,
 * lock-on scanner, field/action/PB pad handlers, charge gauge, list UI, VFX
 * ============================================================================ */

#ifdef FC_ENABLE_FX_PRAGMAS
#pragma always_inline on
#pragma block_assign on
#endif

/* Shared Wave 6 helpers & macros */
#define FC_DEG_TO_ANGLE(v)          ((u16)((int)(182.04443359375f * (float)((int)(v) << 12)) >> 12))
#define FC_EXTRACT_SYNCHRO(w)       ((((w) & (int)0xfe000000) >> 25) & 0x7f)
#define FC_SCALE_CHARGE_FAST(v)     ((int)(0.7 * (double)(v)))
#define FC_CHARGE_THRESHOLD(pct, d) ((int)((u32)(pct) * (u32)(d)) / 100)
#define FC_VOL_U16_WRITE(dst, val)  (*(volatile u16 *)&(dst) = (val))
#define FC_VOL_INT_WRITE(dst, val)  (*(volatile int *)&(dst) = (val))
#define FC_VOL_INT_READ(arr, idx)   (((volatile int *)(arr))[(idx)])
#define FC_CVOL_INT_READ(arr, idx)  (((const volatile int *)(arr))[(idx)])
#define FC_Vec3SetRaw(dst, x, y, z) FUN_02035408((VecFx32 *)(dst), (fx32)(x), (fx32)(y), (fx32)(z))
#define FC_Vec2NormalizeArr(p)      FUN_0208e1f4((FcVec2XZ *)(p))
#define FC_ActorGetHitTargetRec(a, idx)   ((FcActionTimingRec *)FUN_020384a4((a), (int)(idx)))
#define FC_ActorGetHitWindowBytes(a, idx) ((u8 *)FUN_020384a4((a), (int)(idx)))

typedef enum FcFlagBool {
    FC_FLAG_E0 = 0,
    FC_FLAG_E1 = 1
} FcFlagBool;

#define FC_FLAG_IS_SET(val, mask)   ((((val) & (mask)) ? FC_FLAG_E1 : FC_FLAG_E0) != FC_FLAG_E0)
#define FC_FLAG_IS_CLEAR(val, mask) ((((val) & (mask)) ? FC_FLAG_E1 : FC_FLAG_E0) == FC_FLAG_E0)

/* FUN_020aa83c: Photon Blast stat block */
typedef struct FcPbStatBlock {
    int type_kind;          /* +0x00 (0) */
    int attack_class;       /* +0x04 (4) */
    int pad08[5];
    int hit_mode;           /* +0x1c (28) */
    int pad20[7];
    int buff_kind;          /* +0x3c (60) */
    int buff_tier;          /* +0x40 (64) */
    int buff_chance;        /* +0x44 (68) */
    int buff_duration;      /* +0x48 (72) */
    int buff_apply;         /* +0x4c (76) */
    int debuff_level;       /* +0x50 (80) */
    int debuff_chance;      /* +0x54 (84) */
    int debuff_duration;    /* +0x58 (88) */
    int debuff_apply;       /* +0x5c (92) */
    int pad60[8];
    int damage_flat;        /* +0x80 (128) */
    int damage_scale;       /* +0x84 (132) */
    int damage_extra;       /* +0x88 (136) */
    int pad8c[3];
    int pb_variant;         /* +0x98 (152) */
    int mag_power_sum;      /* +0x9c (156) */
    int owner_id;           /* +0xa0 (160) */
    int chain_count;        /* +0xa4 (164) */
} FcPbStatBlock;

/* FUN_020aaae0: Player defense stat block */
typedef struct FcDefenseStatBlock {
    int pad00;
    int base_dfp;           /* [1] */
    int bonus_dfp;          /* [2] */
    int armor_dfp;          /* [3] */
    int pad04[2];
    int elem_resist[5];     /* [6..10] */
    int pad11[5];
    int base_evp;           /* [16] */
    int bonus_evp;          /* [17] */
    int armor_evp;          /* [18] */
    int trap_resist;        /* [19] */
    int status_resist;      /* [20] */
    int freeze_resist;      /* [21] */
    int pad22[3];
    int max_hp;             /* [25] */
    int max_pp;             /* [26] */
    int status_busy_a;      /* [27] */
    int status_busy_b;      /* [28] */
} FcDefenseStatBlock;

/* FUN_020aae80: Action palette slot range/angle/cost */
typedef struct FcPaletteSlotActor {
    u8 pad00[0xfc];
    int participant_id;     /* +0xfc */
    u8 pad100[0x80];
    u8 equip_key[4];        /* +0x180 */
    int equip_flags;        /* +0x184 */
    u8 pad188[0xb8];
    int action_state;       /* +0x240 */
    u8 pad244[0x2c];
    u16 pp_cost[2][3];      /* +0x270 */
    u8 pad27c[0x53c];
    int lock_range[2][4];   /* +0x7b8 */
    u16 lock_angle[2][4];   /* +0x7d8 */
    u8 target_count[2][4];  /* +0x7e8 */
    u8 slot_enabled[2][4];  /* +0x7f0 */
} FcPaletteSlotActor;

typedef struct FcWeaponRangeInfo {
    u8 pad00[8];
    u8 base_range;          /* +0x08 */
    u8 base_targets;        /* +0x09 */
    u8 pad0a[8];
    u16 angle_combo2;       /* +0x12 */
    u16 angle_combo1;       /* +0x14 */
    u16 angle_base;         /* +0x16 */
} FcWeaponRangeInfo;

/* FUN_020acdcc & FUN_020ad2c4: Field pad helper structs */
typedef struct FcHitSlotEntry {
    u8 pad00[64];
    void *target_handle;    /* +0x40 */
} FcHitSlotEntry;

typedef struct FcInteractObj {
    u8 pad00[12];
    int kind;               /* +0x0c */
} FcInteractObj;

/* FUN_020ad660: Action-state pad handler structs */
typedef struct FcActionTimingRec {
    u8 cancel_frame;        /* +0x00 */
    u8 pad01[3];
    u8 turn_start_frame;    /* +0x04 */
    u8 turn_end_frame;      /* +0x05 */
    u8 pad06[30];
    u32 lock_flag_a;        /* +0x24 (36) */
    u32 lock_flag_b;        /* +0x28 (40) */
} FcActionTimingRec;

typedef struct FcActionPadActor {
    u8 pad00[0x8c];
    void *anim_ctrl;        /* +0x8c */
    u8 pad90[0x30];
    u16 cur_yaw;            /* +0xc0 */
    u16 target_yaw;         /* +0xc2 */
    u8 padc4[0x0c];
    u32 action_id;          /* +0xd0 */
    u8 padd4[0x68];
    u16 saved_yaw_a;        /* +0x13c */
    u16 saved_yaw_b;        /* +0x13e */
    u8 pad140[0xbc];
    u8 lock_mode;           /* +0x1fc */
    u8 pad1fd[0x43];
    u32 action_state;       /* +0x240 */
    u8 pad244[0x4c];
    u16 input_mask;         /* +0x290 */
} FcActionPadActor;

/* FUN_020adb08: Area flags view */
typedef struct FcAreaFlagsView {
    u8 pad00[4];
    u16 flags;              /* +0x04 */
} FcAreaFlagsView;

#define FC_STAGE_AREA_FLAGS (((FcAreaFlagsView *)DAT_02108c64)->flags)

/* FUN_020add24: Charge-attack button hold & gauge */
typedef struct FcChargeRow {
    u16 slot0;
    u16 slot1;
    u16 slot2;
} FcChargeRow;

typedef struct FcChargeActor {
    u8 pad000[0x20];
    u8 equip_ctx[0x1d0];    /* +0x20 */
    int charge_base_frames; /* +0x1f0 (496) */
    u8 pad1f4[0x4c];
    int action_state;       /* +0x240 (576) */
    u8 pad244[0x14];
    u8 charge_frames_a;     /* +0x258 (600) */
    u8 charge_frames_b;     /* +0x259 (601) */
    u8 charge_pad;          /* +0x25a (602) */
    u8 charge_frames_x;     /* +0x25b (603) */
    u8 pad25c[0x14];
    FcChargeRow rows[2];    /* +0x270 (624) */
    u16 active_charge_mask; /* +0x27c (636) */
    u16 pad27e;
    int charge_state_a;     /* +0x280 (640) */
    int charge_state_b;     /* +0x284 (644) */
    int charge_state_x;     /* +0x288 (648) */
    u8 pad28c[0x08];
    void *charge_fx;        /* +0x294 (660) */
} FcChargeActor;

/* FUN_020ae168: Photon Blast hold/chain input actor */
typedef struct FcStageAreaRecordView {
    u8 pad00[0x24];
    u32 area_words[5];      /* +0x24..+0x34 */
} FcStageAreaRecordView;

#define FC_STAGE_AREA_UNK_REC ((FcStageAreaRecordView *)UNK_02108c64)

typedef struct FcPbInputActor {
    u8 pad00[0x9c];
    u8 pos_vec[0x24];       /* +0x9c */
    u16 cur_yaw;            /* +0xc0 */
    u16 target_yaw;         /* +0xc2 */
    u8 padc4[0x34];
    u32 status_flags;       /* +0xf8 */
    u32 participant_id;     /* +0xfc */
    u8 pad100[0x3c];
    u16 saved_yaw_a;        /* +0x13c */
    u16 saved_yaw_b;        /* +0x13e */
    u8 pad140[3];
    s8 pb_type;             /* +0x143 */
    u8 pad144[0x10];
    s16 pb_gauge;           /* +0x154 */
    u8 pad156[0x7e];
    u32 chain_peers[4];     /* +0x1d4 */
    u8 chain_flags[4];      /* +0x1e4 */
    u8 pad1e8[0x1b];
    u8 aim_step_timer;      /* +0x203 */
    u8 pad204[0x3c];
    u32 action_state;       /* +0x240 */
    u8 pad244[8];
    u8 aim_fx_ctx[0x14];    /* +0x24c */
    u32 pb_hold_frames;     /* +0x260 */
    u8 pad264[0xb90];
    u32 pb_ready_frames;    /* +0xdf4 */
    u8 paddf8[0x20];
    int chain_target_id;    /* +0xe18 */
} FcPbInputActor;

/* FUN_020af1ec: UI sprite descriptor */
typedef struct FcUiSpriteDesc {
    u16 attrs[4];
    int xy[2];
} FcUiSpriteDesc;

/* FUN_020b4d28: EffectPair C-compatible layout */
typedef struct FcEffectPair {
    s8 slot;
    s8 variant;
    s16 scale;
    u32 extra;
} FcEffectPair;

/* Wave 6 semantic aliases */
#define FC_ActionLockOnFlags            DAT_020f5164
#define FC_DefaultSwingFxTable          DAT_020f5848
#define FC_MenuEventMgr                 UNK_02108c68
#define FC_UiRenderBegin                FUN_020144f0
#define FC_UiRenderEnd                  FUN_02014714
#define FC_MenuEventDispatch            FUN_02033400
#define FC_InteractObjFind              FUN_020335fc
#define FC_TargetDefaultHeightGet       FUN_020337d0
#define FC_ActorResetComboState         FUN_020391cc
#define FC_ActorGetActivePaId           FUN_0203a9d4
#define FC_ActorIsIncapacitated         FUN_0203b41c
#define FC_PbChainCountGet              FUN_0203b820
#define FC_ActorGetOwnerId              FUN_0203b874
#define FC_ActorGetTechId               FUN_0203c2c8
#define FC_ActorGetTechLevel            FUN_0203c338
#define FC_ActorCanStartPb              FUN_0203cfe0
#define FC_ActorIsLocalPlayer           FUN_0203d27c
#define FC_ActorIsFirstPersonAim        FUN_0203d2a4
#define FC_ActorDirPadToYaw             FUN_0203d388
#define FC_ActorStopMotion              FUN_0203df7c
#define FC_ActorUpdateMove              FUN_0203e038
#define FC_TargetGetBonePos             FUN_020447d4
#define FC_SwingFxLookup                FUN_020463b8
#define FC_ChargeFxDestroy              FUN_020472bc
#define FC_ReticlePlayPopAnim           FUN_02048458
#define FC_ReticleSetWorldPos           FUN_02048540
#define FC_ReticleSetVisible            FUN_02048578
#define FC_ReticleIsVisible             FUN_020485b0
#define FC_ReticleSetIconKind           FUN_020485c8
#define FC_ChargeFxSetVisible           FUN_02049138
#define FC_ChargeFxReset                FUN_02049228
#define FC_ChargeFxNotifyFull           FUN_020492fc
#define FC_ChargeFxSetSlot              FUN_02049468
#define FC_ActorPlayWeaponSfx           FUN_0204c4fc
#define FC_FieldDropPromptActive        FUN_0204f464
#define FC_FieldDropPromptConfirm       FUN_0204f4d4
#define FC_HitSlotGetEntry              FUN_02052630
#define FC_StageAreaBlocksPb            FUN_0206d5e8
#define FC_HudGetSlotAction             FUN_02077cb0
#define FC_HudGetPaletteAction          FUN_02077cc8
#define FC_HudGetActivePage             FUN_02077d50
#define FC_PbChainPeerFind              FUN_02085504
#define FC_PbAimFxUpdate                FUN_0208d638
#define FC_PlayerStartCancelAction      FUN_0208f09c
#define FC_PlayerTryInteract            FUN_0208f2f8
#define FC_UiDrawResetTransform         FUN_02090b44
#define FC_PlayerEnterIdle              FUN_020946a0
#define FC_PlayerEnterChargeIdle        FUN_020947a0
#define FC_PlayerEnterAimIdle           FUN_020947f4
#define FC_PbSummonBegin                FUN_02094890
#define FC_PbSummonReady                FUN_020948c0
#define FC_PbSummonRelease              FUN_020948f0
#define FC_PbSummonCancel               FUN_02094928
#define FC_PbChainJoin                  FUN_0209495c
#define FC_PbChainLeave                 FUN_020949e4
#define FC_PlayerStartDodge             FUN_02094a10
#define FC_ActorRefreshPaletteRanges    FUN_020ab554
#define FC_LockOnHitRecCopy             FUN_020abd28
#define FC_ActorGetHitSlot              FUN_020ac3b4
#define FC_PlayerTriggerPalette         FUN_020ac93c
#define FC_PlayerTriggerAltPalette      FUN_020aca34
#define FC_PlayerTriggerLockedPalette   FUN_020acb2c
#define FC_PlayerStartWalkDir           FUN_020acc34
#define FC_PlayerStartTurnDir           FUN_020acc8c
#define FC_PlayerHoldWalkDir            FUN_020accb8
#define FC_PlayerStopWalkDir            FUN_020accf8
#define FC_PlayerHandleConfuseWalk      FUN_020acd18
#define FC_PlayerHandlePrimaryBtn       FUN_020ad974
#define FC_PlayerHandleLockedPrimaryBtn FUN_020ada74
#define FC_PlayerBufferActionMask       FUN_020ae450
#define FC_ListRowRender                FUN_020aecec
#define FC_ListRowBindEntry             FUN_020aef3c
#define FC_FieldChatPromptActive        FUN_020b491c
#define FC_SpawnRangedAttackFx          FUN_020b4b54
#define FC_EffectPairAssign             FUN_020b51e8
#define FC_FieldDropMgrRegisterFx       FUN_020b5ab8
#define FC_StatsGetBaseDfp              FUN_020b67d8
#define FC_StatsGetArmorDfp             FUN_020b6800
#define FC_StatsGetWeaponDfp            FUN_020b681c
#define FC_StatsGetUnitDfp              FUN_020b6850
#define FC_StatsGetSetDfp               FUN_020b68f8
#define FC_StatsGetMagDfp               FUN_020b6940
#define FC_StatsGetBaseEvp              FUN_020b6984
#define FC_StatsGetArmorEvp             FUN_020b6994
#define FC_StatsGetWeaponEvp            FUN_020b6998
#define FC_StatsGetUnitEvp              FUN_020b69dc
#define FC_StatsGetSetEvp               FUN_020b6a48
#define FC_StatsGetMagEvp               FUN_020b6a90
#define FC_StatsGetElemResist           FUN_020b6d34
#define FC_StatsHasFastCharge           FUN_020b6df0
#define FC_StatsGetTrapResist           FUN_020b721c
#define FC_StatsGetStatusResist         FUN_020b7224
#define FC_StatsGetFreezeResist         FUN_020b72a0
#define FC_PadIsPressed                 FUN_020bbf6c
#define FC_PadIsReleased                FUN_020bbf80
#define FC_Vec2NormalizeInt             FUN_020bc674
#define FC_Str16Copy                    FUN_020c4450

#ifdef __cplusplus
extern "C" {
#endif

extern int DAT_020f5164[];
extern const int DAT_020f5848[];
extern void *UNK_02108c68;

extern int FUN_02033400(void *, int);
extern FcInteractObj *FUN_020335fc(void *);
extern void FUN_020337d0(int, int *);
extern int FUN_020391cc(void *, int);
extern int FUN_0203a9d4(void *);
extern int FUN_0203b41c(void *);
extern int FUN_0203b820(void *);
extern int FUN_0203b874(void *);
extern int FUN_0203c2c8(void *, int);
extern int FUN_0203c338(void *, int);
extern int FUN_0203cfe0(void *);
extern int FUN_0203d27c(void *);
extern int FUN_0203d2a4(void *);
extern u32 FUN_0203d388(void *, u32);
extern void FUN_0203df7c(void *);
extern void FUN_0203e038(void *);
extern int FUN_020447d4(void *, int, void *);
extern FcEffectPair FUN_020463b8(int, u32, u32, u32);
extern void FUN_020472bc(void *);
extern void FUN_02048458(void *);
extern void FUN_02048540(void *, const void *);
extern void FUN_02048578(void *, int);
extern int FUN_020485b0(void *);
extern void FUN_020485c8(void *, int);
extern void FUN_02049138(void *, int);
extern void FUN_02049228(void *);
extern void FUN_020492fc(void *);
extern void FUN_02049468(void *, int);
extern void FUN_0204c4fc(void *, int, int, int);
extern int FUN_0204f464(void *);
extern void FUN_0204f4d4(void *);
extern FcHitSlotEntry *FUN_02052630(void *, int);
extern int FUN_0206d5e8(void *);
extern int FUN_02077cb0(void *, int);
extern int FUN_02077cc8(void *, int, int);
extern int FUN_02077d50(void *);
extern int FUN_02085504(int);
extern void FUN_0208d638(void *, int, void *, u32, u8);
extern int FUN_0208f09c(void *, int);
extern int FUN_0208f2f8(void *);
extern void FUN_02090b44(void *);
extern void FUN_020946a0(void *);
extern void FUN_020947a0(void *);
extern void FUN_020947f4(void *);
extern void FUN_02094890(void *, int);
extern void FUN_020948c0(void *, int);
extern void FUN_020948f0(void *, int);
extern void FUN_02094928(void *, int);
extern void FUN_0209495c(void *, int);
extern void FUN_020949e4(void *, int);
extern void FUN_02094a10(void *, int);
extern void FUN_020ab554(void *);
extern void FUN_020abd28(void *, const void *);
extern void *FUN_020ac3b4(void *, int);
extern int FUN_020ac93c(void *, int, int);
extern void FUN_020aca34(void *, int, int);
extern int FUN_020acb2c(void *, int, int);
extern void FUN_020acc34(void *, u32);
extern void FUN_020acc8c(void *, u32);
extern void FUN_020accb8(void *, u32, int);
extern void FUN_020accf8(void *);
extern void FUN_020acd18(void *);
extern void FUN_020ad660(FcActionPadActor *);
extern int FUN_020ad974(void *, int);
extern int FUN_020ada74(void *);
extern int FUN_020add24(FcChargeActor *);
extern int FUN_020ae168(FcPbInputActor *);
extern void FUN_020ae450(void *, u32);
extern void FUN_020aecec(void *, int, void *, int *);
extern void FUN_020aef3c(void *, void *);
extern int FUN_020b491c(void);
extern void FUN_020b4b54(void *, int, void *, int, int, int, void *, void *, int, int);
#ifdef __cplusplus
extern void FUN_020b51e8(FcEffectPair *, const FcEffectPair &);
#else
extern void FUN_020b51e8(FcEffectPair *, const FcEffectPair *);
#endif
extern void FUN_020b5ab8(void *, int, int);
extern int FUN_020b67d8(void *, int);
extern int FUN_020b6800(void *, void *);
extern int FUN_020b681c(void *, void *);
extern int FUN_020b6850(void *);
extern int FUN_020b68f8(void *, void *, void *);
extern int FUN_020b6940(void *, void *);
extern int FUN_020b6984(void *);
extern int FUN_020b6994(void *, void *);
extern int FUN_020b6998(void *, void *);
extern int FUN_020b69dc(void *);
extern int FUN_020b6a48(void *, void *, void *);
extern int FUN_020b6a90(void *, void *);
extern int FUN_020b6d34(void *, void *, int);
extern int FUN_020b6df0(void *);
extern int FUN_020b721c(void *);
extern int FUN_020b7224(void *);
extern int FUN_020b72a0(void *);
extern int FUN_020bbf6c(u32);
extern int FUN_020bbf80(u32);
extern int FUN_020bc674(void *);
extern void FUN_020c4450(void *, const void *);

#pragma thumb off
extern void FUN_020144f0(void);
extern void FUN_02014714(void);
#pragma thumb on

#ifdef __cplusplus
}
#endif

#define FC_PlayerUpdateCharge(a)        FUN_020add24((FcChargeActor *)(a))
#define FC_PlayerUpdatePbInput(a)       FUN_020ae168((FcPbInputActor *)(a))
#define FC_PlayerHandleActionPad(a)     FUN_020ad660((FcActionPadActor *)(a))

#ifdef __cplusplus

/* FUN_020aa83c: Photon Blast equipment accessor & actor */
struct FcPbItemRecord {
    u8 key[4];
    int words[3];
};

struct FcPbEquipAccess {
    virtual void v0();
    virtual void v1();
    virtual int get_weapon(FcPbItemRecord *);
    virtual int get_mag(FcPbItemRecord *);
    virtual int get_armor(FcPbItemRecord *);
};

struct FcPbActor {
    u8 pad00[0x20];
    FcPbEquipAccess equip;      /* +0x20 */
    u8 pad24[0x7a - 0x24];
    u8 base_pb_power;           /* +0x7a */
    u8 pad7b[0xdf8 - 0x7b];
    u8 chain_power[4];          /* +0xdf8 */
    u8 buff_base;               /* +0xdfc */
    u8 buff_scale;              /* +0xdfd */
    u8 debuff_base;             /* +0xdfe */
    u8 debuff_scale;            /* +0xdff */
};

/* FUN_020aaae0: Player defense stat source actor */
struct FcDefenseSourceActor {
    u8 pad00[0x20];
    FcEquipAccess equip;        /* +0x20 */
    u8 pad24[0x5c - 0x24];
    u16 max_hp;                 /* +0x5c */
    u16 max_pp;                 /* +0x5e */
    u8 pad60[0x158 - 0x60];
    int status_ctx;             /* +0x158 */
};

/* FUN_020ab774: Lock-on reticle scanner structs & interfaces */
struct FcLockOnVec {
    union {
        struct { int x, y, z; };
        int coords[3];
    };
};

struct FcLockOnHitRec {
    int meta[12];
    int sub_part;
    int extra[3];
    int target_id;
};

struct FcCameraPose {
    u8 pad00[0x18];
    FcLockOnVec pos;            /* +0x18 */
};

struct FcCameraTableMgr {
    u8 pad00[0x40];
    FcCameraPose *cams[9];      /* +0x40 */
    int active_cam;             /* +0x64 */
};

struct FcHitSlotInfo {
    u8 pad00[0x110];
    u8 hit_count;               /* +0x110 */
};

struct FcLockOnActor {
    u8 pad00[0x9c];
    int pos_x;                  /* +0x9c */
    int pos_y;                  /* +0xa0 */
    int pos_z;                  /* +0xa4 */
    u8 pad0a8[0x1fc - 0xa8];
    u8 lock_mode;               /* +0x1fc */
    u8 pad1fd[0x240 - 0x1fd];
    int action_state;           /* +0x240 */
    u8 pad244[0x7b8 - 0x244];
    int slot_range[2][4];       /* +0x7b8 */
    u8 pad7d8[0x20];
    void *reticles[7];          /* +0x7f8 */
    u8 pad814[0xad0 - 0x814];
    u8 reticle_active[7];       /* +0xad0 */
    u8 padad7;
    int slot_order[2][3];       /* +0xad8 */
    int primary_x;              /* +0xaf0 */
    int primary_y;              /* +0xaf4 */
    int primary_z;              /* +0xaf8 */
    int primary_id;             /* +0xafc */
    int primary_range;          /* +0xb00 */
    FcLockOnHitRec primary_rec; /* +0xb04 */
    u8 padb48[0xbb0 - 0xb48];
    FcLockOnHitRec hit_recs[7]; /* +0xbb0 */
    s16 reticle_count;          /* +0xd8c */
    s8 candidate_count;         /* +0xd8e */
    s8 slot0_count;             /* +0xd8f */
};

struct FcLockOnTarget {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9();
    virtual void get_lock_height(int, int *);
};

#define FC_LOCKON_CAM_MGR           ((FcCameraTableMgr *)DAT_02108c84)
#define FC_ActorGetHitSlotInfo(a, i) ((FcHitSlotInfo *)FUN_020ac3b4((a), (i)))
#define FC_EntityAsLockOnTarget(e)  ((FcLockOnTarget *)FUN_020352c0(e))

/* FUN_020acdcc & FUN_020ad2c4: Field pad input actor */
struct FcFieldPadActor {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6c();
    virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7c();
    virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8c();
    virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9c();
    virtual void va0(); virtual void va4(); virtual void va8(); virtual void vac();
    virtual void vb0(); virtual void vb4(); virtual void vb8(); virtual void vbc();
    virtual void vc0();
    virtual int is_aim_mode();
    u8 pad04[0xc0 - 0x04];
    u16 cur_yaw;                /* +0xc0 (192) */
    u16 target_yaw;             /* +0xc2 (194) */
    u8 padc4[0xf8 - 0xc4];
    u32 status_flags;           /* +0xf8 (248) */
    u8 padfc[0x13c - 0xfc];
    u16 saved_yaw_a;            /* +0x13c (316) */
    u16 saved_yaw_b;            /* +0x13e (318) */
    u8 pad140[0x181 - 0x140];
    u8 weapon_category;         /* +0x181 (385) */
    u8 pad182[0x1ff - 0x182];
    s8 move_dir_latch;          /* +0x1ff (511) */
    u8 pad200[0x250 - 0x200];
    u32 input_flags;            /* +0x250 (592) */
    u8 pad254[2];
    u16 combo_timer;            /* +0x256 (598) */
    u8 pad258[0x264 - 0x258];
    u32 hold_timer;             /* +0x264 (612) */
    u8 pad268[0x27c - 0x268];
    u16 charge_mask;            /* +0x27c (636) */
    u8 pad27e[0x292 - 0x27e];
    u8 action_cooldown;         /* +0x292 (658) */
    u8 pad293[0xe1d - 0x293];
    s8 confuse_dir;             /* +0xe1d (3613) */
};

/* FUN_020adb08: Top-level player control tick actor */
struct FcTickItem {
    u32 words[4];
};

#define FC_TICK_ITEM_CAT(item) (((u8 *)&(item))[1])

struct FcPlayerTickActor {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void tick_non_local();
    u8 pad04[0xc2 - 0x04];
    u16 target_yaw;             /* +0xc2 (194) */
    u8 padc4[0xd4 - 0xc4];
    int move_speed;             /* +0xd4 (212) */
    int base_move_speed;        /* +0xd8 (216) */
    u8 paddc[0xf8 - 0xdc];
    u32 status_flags;           /* +0xf8 (248) */
    u8 padfc[0x13e - 0xfc];
    u16 saved_yaw_b;            /* +0x13e (318) */
    u8 pad140[0x180 - 0x140];
    FcTickItem equip_item;      /* +0x180 (384) */
    u8 pad190[0x1fc - 0x190];
    u8 lock_mode;               /* +0x1fc (508) */
    u8 pad1fd[0x240 - 0x1fd];
    int action_state;           /* +0x240 (576) */
    u8 pad244[0x254 - 0x244];
    u16 control_timer;          /* +0x254 (596) */
    u8 pad256[0x25c - 0x256];
    int lock_hold_frames;       /* +0x25c (604) */
    u8 pad260[0x290 - 0x260];
    u16 input_mask;             /* +0x290 (656) */
    u16 pad292;
    void *charge_fx;            /* +0x294 (660) */
    u8 pad298[0xe1d - 0x298];
    s8 confuse_dir;             /* +0xe1d (3613) */
    s16 confuse_timer;          /* +0xe1e (3614) */
};

extern "C" {
extern void FUN_020acdcc(FcFieldPadActor *);
extern void FUN_020ad2c4(FcFieldPadActor *);
}

#define FC_PlayerHandleFieldPad(a)      FUN_020acdcc((FcFieldPadActor *)(a))
#define FC_PlayerHandleLockedPad(a)     FUN_020ad2c4((FcFieldPadActor *)(a))

/* FUN_020af1ec: Scrollable 4-row UI list widget */
struct FcListWidget {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void *get_entry(int);
    virtual void get_status(int *, int);
    virtual int get_count();
    int selected, total, unused_slot, mode;
    int fields[16];
    int top, renderer, prior_top, prior_count;
    u32 flags;
    void *rows[4];
};

/* FUN_020b4d28: Weapon swing VFX & SFX spawner types */
struct FcFxItemKey {
    u8 bytes[4];
    int is_weapon() const {
        if (this->bytes[0] == 0) return 1;
        return 0;
    }
};

struct FcFxItemRecord {
    FcFxItemKey item;
    int attrs[3];
    FcFxItemKey get_item() const { return item; }
};

struct FcFxVec3 {
    int x, y, z;
    FcFxVec3() {}
    FcFxVec3(int a, int b, int c);
};

inline FcFxVec3::FcFxVec3(int a, int b, int c) {
    FC_Vec3SetRaw(this, a, b, c);
}

struct FcFxStr16 {
    u8 data[16];
    FcFxStr16() {}
    FcFxStr16(const FcFxStr16 &rhs);
};

inline FcFxStr16::FcFxStr16(const FcFxStr16 &rhs) {
    FC_Str16Copy(this, &rhs);
}

struct FcFxMetaSub2 {
    u8 bytes[8];
};

struct FcFxMetaSub3 {
    u32 words[14];
};

struct FcFxActorMeta {
    FcFxStr16 name_a;
    FcFxStr16 name_b;
    s8 race;
    s8 gender;
    s8 job;
    s8 body_flag;
    FcFxMetaSub2 sub2;
    FcFxMetaSub3 sub3;
};

struct FcFxAudioComp {
    u8 pad00[0x14];
    void *sound_source;         /* +0x14 */
};

struct FcFxOwnerActor {
    u8 pad00[0x24];
    FcFxActorMeta meta;         /* +0x24 */
    u8 pad88[0x1b0 - 0x88];
    FcFxAudioComp *audio_comp;  /* +0x1b0 */
};

struct FcAttackEffectDesc {
    u16 header[8];
    int slot;                   /* +0x10 */
    int variant;                /* +0x14 */
    int attachment;             /* +0x18 */
    u32 flags;                  /* +0x1c */
    FcFxVec3 pos;               /* +0x20 */
    FcFxVec3 scale;             /* +0x2c */
    u16 rot[4];                 /* +0x38 */
    int hit_flags;              /* +0x40 */
    int hit_param0;             /* +0x44 */
    int hit_param1;             /* +0x48 */
    int sfx_channel;            /* +0x4c */
    int reserved_50;            /* +0x50 */
    int kind;                   /* +0x54 */
    int owner;                  /* +0x58 */
    int reserved_5c;            /* +0x5c */
    int reserved_60;            /* +0x60 */
    FcAttackEffectDesc();
    void set_slot_variant(int slot_val, int var_val) {
        *(volatile int *)&slot = slot_val;
        int checked = var_val;
        if (checked < 0) checked = var_val;
        *(volatile int *)&variant = checked;
    }
};

inline FcAttackEffectDesc::FcAttackEffectDesc() {
    FC_EffectDescInit(this);
}

static inline int fc_fx_test_item(FcFxItemKey it, int subtype) {
    return FUN_0203a1a8((FcItemKey *)&it, subtype);
}

static inline int fc_fx_check_weapon(FcFxItemKey it) {
    return it.is_weapon();
}

static inline int fc_fx_in_range(int val, int lo, int hi) {
    return (val >= lo && val <= hi) ? 1 : 0;
}

static inline void fc_fx_play_swing_sfx(const FcFxItemKey &local, int owner, int action, int sound_param) {
    if (fc_fx_check_weapon(local) && fc_fx_test_item(local, 16) && action != 4) {
        FcFxOwnerActor *actor = (FcFxOwnerActor *)FUN_0204daa8(owner);
        if (actor && actor->audio_comp) {
            FcFxAudioComp *comp = actor->audio_comp;
            void *source = comp->sound_source;
            if (source) {
                int sound;
                switch (action) {
                default: sound = 18; break;
                case 1: sound = 2; break;
                case 2: sound = 3; break;
                case 5: sound = 4; break;
                case 6: sound = 5; break;
                case 7: sound = 6; break;
                }
                FC_ActorPlayWeaponSfx(source, sound, sound_param, 0);
            }
        }
    }
}

static inline void fc_fx_load_defaults(int *slots, int *variants, int *scales) {
    const volatile int *tbl = DAT_020f5848;
    int first = tbl[13], second = tbl[14];
    slots[0] = first;
    *(volatile int *)&slots[1] = second;
    first = tbl[7];
    second = tbl[8];
    variants[0] = first;
    variants[1] = second;
    first = tbl[9];
    second = tbl[10];
    scales[0] = first;
    scales[1] = second;
}

#define FC_ActorFindFxOwner(id)         ((FcFxOwnerActor *)FUN_0204daa8(id))
#define FC_CONST_VOL_META_PTR(actor)    ((const FcFxActorMeta *)(volatile const void *)&((actor)->meta))
#define FC_EffectSpawnInt(d, ex, fl)    ((int)FUN_02046d94((FcSpawnEffectDesc *)(d), (ex), (fl)))

#endif /* __cplusplus */

#endif /* PSZ_ARM9_FINAL_C_H */
