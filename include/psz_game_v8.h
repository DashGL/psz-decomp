/* Clean-room structs, domain constants, helper macros, and symbol bridges for
 * Phantasy Star Zero Batch 18D (ARM9 Thumb 0x0206d000..0x020b4fff, 120 funcs).
 */
#ifndef PSZ_GAME_V8_H
#define PSZ_GAME_V8_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* =========================================================================
 * Codegen-Neutral Helper Macros (keeps .c bodies free of E1/E2/E4/W7/W9)
 * ========================================================================= */
enum G8BoolEnum {
    G8_BOOL_FALSE = 0,
    G8_BOOL_TRUE  = 1
};

#define G8_SELECT_BOOL(cond)             ((cond) ? 1 : 0)
#define G8_SELECT_NZ(cond)               (((cond) ? 1 : 0) != 0)
#define G8_ENUM_BOOL(cond)               ((cond) ? G8_BOOL_TRUE : G8_BOOL_FALSE)
#define G8_AS_U8(v)                      ((u8)(v))
#define G8_AS_S8(v)                      ((s8)(v))
#define G8_AS_U16(v)                     ((u16)(v))
#define G8_AS_S16(v)                     ((s16)(v))
#define G8_AS_U32(v)                     ((u32)(v))
#define G8_AS_S32(v)                     ((s32)(v))
#define G8_AS_VOID_PTR(v)                ((void *)(v))
#define G8_AS_S8_PTR(v)                  ((s8 *)(v))
#define G8_AS_U8_PTR(v)                  ((u8 *)(v))
#define G8_AS_CHAR_PTR(v)                ((char *)(v))
#define G8_AS_U32_PTR(v)                 ((u32 *)(v))
#define G8_DEREF_U32_PTR(p)              ((u32 *)*(p))
#define G8_VOL_LOAD_U8(ref)              (*(volatile u8 *)&(ref))
#define G8_VOL_LOAD_U16(ref)             (*(volatile u16 *)&(ref))
#define G8_VOL_LOAD_S32(ref)             (*(volatile s32 *)&(ref))
#define G8_VOL_LOAD_PTR(ref)             (*(void *volatile *)&(ref))
#define G8_VOL_EDGE_PTR(edges, idx)      (((s32 *volatile *)(edges))[(idx)])
#define G8_BARRIER_LOAD_INT(var)         (*(int *)(((int)&(var)) & 0xFFFFFFFFFFFFFFFFULL))
#define G8_ThumbCpuFillFast(val, dst, sz) FUN_0206557c((void *)(val), (u32)(dst), (u32)(sz))

/* =========================================================================
 * Wave 1: Core Tables, Slots, Party Sync, Action/Combat Actors & Net Dispatch
 * ========================================================================= */

/* FUN_02099498: null-guarded target pointer holder */
typedef struct G8TargetHolder {
    void *target;             /* +0x00 */
} G8TargetHolder;

#define G8Target_Forward            FUN_020c13ec
#define PairTarget_ForwardIfValid   FUN_02099498
extern void FUN_020c13ec(void *target, void *payload);

/* FUN_020b236c: embedded 2-slot 8-byte record table at +0x58 */
#define G8_PAIR_SLOT_LIMIT          2
#define G8_PAIR_SLOT_ENTRY(owner, idx) ((u8 *)(owner) + 0x58 + (idx) * 8)

#define G8PairSlot_Copy8            FUN_020b2234
#define PairSlotTable_CopyEntry     FUN_020b236c
extern void FUN_020b2234(void *src_entry, void *dst);

/* FUN_0208efa8: 17-category game resource table-of-tables lookup */
#define G8_RES_CATEGORY_COUNT       17
#define G8_RES_ENTRY_ADDR(tbl, grp, idx) \
    ((u32)(tbl) + (*(u32 *)((u32)(tbl) + ((tbl)[(grp)] + (idx) * 4)) + 8))

#define ResourceTable_LookupEntry   FUN_0208efa8

/* FUN_0209ecc4: one-shot preset registration (up to 3 slots) */
#define G8_PRESET_SLOT_LIMIT        3

typedef struct G8PresetRegistry {
    u32 reserved_00;          /* +0x00 */
    u32 reserved_04;          /* +0x04 */
    u32 populated;            /* +0x08 */
    u32 slots[4];             /* +0x0c */
} G8PresetRegistry;

#define G8Preset_Validate           FUN_0209efc8
#define G8Preset_FindFreeSlot       FUN_0209ef64
#define G8Preset_Apply              FUN_0209ecf0
#define PresetReg_TryRegister       FUN_0209ecc4
extern u32 FUN_0209efc8(void *reg, void *preset);
extern u32 FUN_0209ef64(void *reg);
extern void FUN_0209ecf0(void *dst_slot, void *preset);

/* FUN_020b054c: indexed 16-byte slot table activator */
typedef struct G8SlotTableEntry {
    u8 state;                 /* +0x00 */
    u8 pad_01[15];            /* +0x01..+0x0f */
} G8SlotTableEntry;

typedef struct G8SlotTable {
    u32 reserved_00;          /* +0x00 */
    G8SlotTableEntry *entries;/* +0x04 */
    u32 *flags;               /* +0x08 */
    s16 entry_count;          /* +0x0c */
} G8SlotTable;

#define G8_SLOT_FLAG_ACTIVE         1u
#define G8_SLOT_ENTRY_STATE(tbl, idx) (*(u8 *)((u32)(tbl)->entries + (idx) * 16))
#define G8_SLOT_FLAG_REF(tbl, idx)    (*(u32 *)((u8 *)(tbl)->flags + (idx) * 4))

#define G8SlotTable_Prepare         FUN_020b057c
#define SlotTable_ActivateEntry     FUN_020b054c
extern u32 FUN_020b057c(void *tbl, u32 state);

/* FUN_0209c888: item descriptor kind filter & ID check */
#define G8_ITEM_DESC_KIND_1         1
#define G8_ITEM_DESC_KIND_2         2
#define G8_ITEM_DESC_KIND_3         3
#define G8_ITEM_DESC_KIND_5         5

typedef struct G8ItemKindInfo {
    s8 kind;                  /* +0x00 */
    s8 sub_kind;              /* +0x01 */
} G8ItemKindInfo;

typedef struct G8ItemDesc {
    u8 header[4];             /* +0x00..+0x03 */
    G8ItemKindInfo info;      /* +0x04..+0x05 */
} G8ItemDesc;

#define G8ItemId_IsValid            FUN_020b7c5c
#define ItemDesc_ResolveValidId     FUN_0209c888
extern int FUN_020b7c5c(int item_id);

/* FUN_02073c14 & FUN_02073de4: network event dispatch registry & manager */
#define G8_NET_EVENT_GROUP_COUNT    16
#define G8_NET_DISPATCH_CHANNELS    4
#define G8_NET_DISPATCH_CHAN_STRIDE 60
#define G8_NET_TRANSPORT_SIZE       3940u
#define G8_NET_TRANSPORT_ARG_A      4
#define G8_NET_TRANSPORT_ARG_B      6144
#define G8_NET_TRANSPORT_ARG_C      10240

typedef struct G8NetEventHeader G8NetEventHeader;
typedef void (*G8NetEventCallback)(G8NetEventHeader *evt);
typedef void (*G8NetTransportHook)(int a, int b);

typedef struct G8NetEventEntry {
    u32 reserved_00;          /* +0x00 */
    G8NetEventCallback callback; /* +0x04 */
} G8NetEventEntry;

typedef struct G8NetEventRegistry {
    u32 reserved_00[2];       /* +0x00..+0x07 */
    G8NetEventEntry **tables[16]; /* +0x08..+0x47 */
    u8 counts[16];            /* +0x48..+0x57 */
} G8NetEventRegistry;

struct G8NetEventHeader {
    u8 meta[2];               /* +0x00..+0x01 */
    u8 group;                 /* +0x02 */
    u8 index;                 /* +0x03 */
};

typedef struct G8NetTransport {
    u32 reserved_00[2];       /* +0x00..+0x07 */
    G8NetEventCallback on_packet; /* +0x08 */
    u8 body_0c[3936 - 12];    /* +0x0c..+0xf5f */
    G8NetTransportHook on_event;  /* +0xf60 (3936) */
} G8NetTransport;

typedef struct G8NetDispatchChannel {
    u8 opaque[60];            /* 60 bytes */
} G8NetDispatchChannel;

typedef struct G8NetDispatchMgr {
    void *vtable;             /* +0x00 */
    u8 base_04[8];            /* +0x04..+0x0b */
    s32 config_id;            /* +0x0c */
    u8 base_10[16];           /* +0x10..+0x1f */
    u8 active_flag;           /* +0x20 */
    u8 pad_21[3];             /* +0x21..+0x23 */
    s32 state_24;             /* +0x24 */
    s32 state_28;             /* +0x28 */
    G8NetTransport *transport;/* +0x2c (44) */
    s32 state_30;             /* +0x30 */
    s32 state_34;             /* +0x34 */
    s32 state_38;             /* +0x38 */
    s32 state_3c;             /* +0x3c */
    s32 state_40;             /* +0x40 */
    s32 state_44;             /* +0x44 */
    u8 sub_obj[40];           /* +0x48..+0x6f (72..111) */
    G8NetDispatchChannel channels[4]; /* +0x70..+0x15f (112..351) */
    u8 tail_flags[20];        /* +0x160..+0x173 (352..371) */
} G8NetDispatchMgr;

#define g_G8NetEventReg             DAT_0211a210
#define g_G8NetDispatchVtable       DAT_020f9b04
#define g_G8NetDispatchConfig       DAT_020f9ae4
#define G8BaseObj_Init              FUN_020b9cb0
#define G8NetDispatch_InitSub       FUN_02073da4
#define G8NetDispatch_InitChannel   FUN_02073dc4
#define G8NetDispatch_PostInit      FUN_02073678
#define G8NetTransport_Init         FUN_020bced4
#define G8NetTransport_OnEvent      FUN_02074520
#define NetEventTable_Dispatch      FUN_02073c14
#define NetDispatchMgr_Ctor         FUN_02073de4

extern G8NetEventRegistry *DAT_0211a210;
extern void *DAT_020f9b04;
extern int DAT_020f9ae4[];
extern void FUN_020b9cb0(void *obj, void *parent);
extern void FUN_02073da4(void *sub);
extern void FUN_02073dc4(void *channel);
extern void FUN_02073678(void);
extern void FUN_02073c14(G8NetEventHeader *evt);
extern void FUN_02074520(int a, int b);
extern void *FUN_020bced4(void *buf, int a, int b, int c);

/* ARM-mode MI_CpuFill8 declaration matching twin's #pragma thumb off */
#pragma thumb off
#define G8_ArmCpuFill8              FUN_020656b8
extern void FUN_020656b8(void *dest, u8 data, u32 size);
#pragma thumb on

/* FUN_0208eefc: 18-slot keyed record array allocator */
#define G8_KEY_SLOT_MAX_INDEX       17
#define G8_KEY_SLOT_DUPLICATE       (-10)
#define G8_KEY_SLOT_FULL            (-1)

typedef struct G8KeySlotRecord {
    s32 flags;                /* +0x00 */
    s32 slot_index;           /* +0x04 */
    s32 key;                  /* +0x08 */
} G8KeySlotRecord;

#define KeySlotArray_Allocate       FUN_0208eefc

/* FUN_02085914, FUN_020852fc, FUN_020853a8: 4-slot party manager */
#define G8_PARTY_SLOT_COUNT         4
#define G8_PARTY_SYNC_PKT_KIND      18

typedef struct G8PartyMemberPos {
    u8 pad_00[0x0c];          /* +0x00..+0x0b */
    u16 coord_x;              /* +0x0c */
    u16 coord_y;              /* +0x0e */
} G8PartyMemberPos;

typedef struct G8PartyMemberActor {
    u8 pad_00[0xfc];          /* +0x00..+0xfb */
    s32 actor_id;             /* +0xfc */
} G8PartyMemberActor;

typedef struct G8PartyMemberSlot {
    u8 node_a[0x10];          /* +0x00..+0x0f */
    u8 node_b_head[0x1c];     /* +0x10..+0x2b */
    G8PartyMemberPos pos_rec; /* +0x2c..+0x3b */
    u8 node_b_tail[0x48];     /* +0x3c..+0x83 */
    s32 status;               /* +0x84 */
    G8PartyMemberActor *actor;/* +0x88 */
    s8 sync_flag;             /* +0x8c */
    u8 pad_8d[7];             /* +0x8d..+0x93 */
} G8PartyMemberSlot;          /* 0x94 bytes */

typedef struct G8PartySyncOutput {
    u16 coord_x;              /* +0x00 */
    u16 coord_y;              /* +0x02 */
    u16 reserved_04;          /* +0x04 */
    u16 status_flag;          /* +0x06 */
} G8PartySyncOutput;          /* 0x08 bytes */

typedef struct G8PartySyncPacket {
    u32 header;               /* +0x00 */
    u16 field_04;             /* +0x04 */
    u16 field_06;             /* +0x06 */
    u16 kind;                 /* +0x08 */
    u16 actor_id;             /* +0x0a */
} G8PartySyncPacket;

typedef struct G8PartyMgr {
    void *vtable;             /* +0x00 */
    G8PartyMemberSlot slots[4]; /* +0x04..+0x253 */
    s32 active_index;         /* +0x254 */
    s32 active_count;         /* +0x258 */
    s16 state_25c;            /* +0x25c */
    s16 state_25e;            /* +0x25e */
    G8PartySyncOutput outputs[4]; /* +0x260..+0x27f */
    u8 pad_280[0x90];         /* +0x280..+0x30f */
    u8 sync_flags[0x10];      /* +0x310..+0x31f */
} G8PartyMgr;

#define g_G8PartyMgr                DAT_0211a52c
#define g_G8PartyMgrVtable          DAT_020fa97c
#define G8ListNode_Init             FUN_020c4434
#define G8SubTrack_Init             FUN_0207f3fc
#define G8PartyMgr_ResetGlobal      FUN_02085090
#define G8PartyMgr_Refresh          FUN_02085e34
#define G8PartyActor_PreSyncAll     FUN_0203bbfc
#define G8PartyActor_PreSyncSingle  FUN_0203bc28
#define G8PartySyncPkt_Init         FUN_02085380
#define G8NetPacket_Send            FUN_020bce3c
#define PartyMgr_Init               FUN_02085914
#define PartyMgr_SyncAllActiveSlots FUN_020852fc
#define PartyMgr_SyncUnflaggedSlots FUN_020853a8

extern G8PartyMgr *DAT_0211a52c;
extern void *DAT_020fa97c;
extern void FUN_020c4434(void *node);
extern void FUN_0207f3fc(void *track);
extern void FUN_02085090(void);
extern void FUN_02085e34(void *mgr);
extern void FUN_0203bbfc(void *actor);
extern void FUN_0203bc28(void *actor);
extern void FUN_02085380(void *pkt);
extern void FUN_020bce3c(void *pkt);

/* FUN_0206de4c: stage boss object group teardown */
#define G8_STAGE_BOSS_SLOTS         8
#define G8_STAGE_TEARDOWN_CHANNEL   4

typedef struct G8StageBossVtbl {
    void *reserved_00;        /* +0x00 */
    void (*destroy)(void *obj); /* +0x04 */
} G8StageBossVtbl;

typedef struct G8StageBossObj {
    G8StageBossVtbl *vtbl;    /* +0x00 */
} G8StageBossObj;

typedef struct G8StageBossPool {
    s32 reserved_00;          /* +0x00 */
    G8StageBossObj *slots[8]; /* +0x04..+0x23 */
    u8 pad_24[0x24];          /* +0x24..+0x47 */
    s32 reset_stage_flag;     /* +0x48 */
} G8StageBossPool;

typedef struct G8StageBossMgr {
    u8 pad_00[0x50];          /* +0x00..+0x4f */
    s32 active_id;            /* +0x50 */
    u8 pad_54[0x10];          /* +0x54..+0x63 */
    G8StageBossPool *pool;    /* +0x64 */
} G8StageBossMgr;

typedef struct G8StageSessionInfo {
    u8 pad_00[0x15];          /* +0x00..+0x14 */
    s8 area_id;               /* +0x15 */
    s8 sub_area_id;           /* +0x16 */
    u8 pad_17[13];            /* +0x17..+0x23 */
    s32 state_words[5];       /* +0x24..+0x37 (words 9..13) */
} G8StageSessionInfo;

#define g_G8StageSessionInfo        DAT_02108c64
#define g_G8StageOverlayCtx         DAT_02108d5c
#define G8BossHud_GetInstance       FUN_02129ed4
#define G8BossHud_ClearSlot         FUN_0212a9a0
#define G8BossObj_Detach            FUN_020357f4
#define G8StageFlow_GetInstance     FUN_02031a74
#define G8StageFlow_NotifyArea      FUN_02031f88
#define G8Sound_StopChannel         FUN_020c1b50
#define G8StageOverlay_ReleaseA     FUN_02074d9c
#define G8StageOverlay_ReleaseB     FUN_0203fde0
#define StageBossMgr_Teardown       FUN_0206de4c

extern G8StageSessionInfo *DAT_02108c64;
extern void *DAT_02108d5c;
extern void *FUN_02129ed4(void);
extern void FUN_0212a9a0(void *hud, int slot_idx);
extern void FUN_020357f4(void *obj);
extern void *FUN_02031a74(void);
extern void FUN_02031f88(void *flow, int area, int sub_area, int a, int b);
extern void FUN_020c1b50(int channel);
extern void FUN_02074d9c(void *ctx);
extern void FUN_0203fde0(void *ctx);

/* C++ actor & action sync globals + C prototypes (Wave 1 C++ families) */
#define G8_EQUIP_SLOT_LIMIT         0x50u
#define G8_UNIT_STATE_LOCKED        9
#define G8_PARTY_CMD_STATE_FACING   9
#define G8_COMBAT_TURN_STATE        10
#define G8_COMBAT_MODE_SYNC_TARGET  2

#define G8_COMBAT_ACT_TYPE_1        1
#define G8_COMBAT_ACT_TYPE_2        2
#define G8_COMBAT_ACT_TYPE_3        3
#define G8_COMBAT_ACT_TYPE_4        4
#define G8_COMBAT_ACT_TYPE_5        5
#define G8_COMBAT_ACT_TYPE_6        6
#define G8_COMBAT_ACT_TYPE_7        7
#define G8_COMBAT_ACT_TYPE_8        8
#define G8_COMBAT_ACT_TYPE_9        9
#define G8_COMBAT_ACT_TYPE_10       10

typedef struct G8PartyCmdRequest {
    s32 actor_id;             /* +0x00 */
    s32 cmd_state;            /* +0x04 */
} G8PartyCmdRequest;

typedef struct G8UnitCtrlHandle {
    s32 pad_00[5];            /* +0x00..+0x13 */
    s32 owner_handle;         /* +0x14 */
} G8UnitCtrlHandle;

typedef struct G8ActionMgr {
    u8 pad_00[0x10];          /* +0x00..+0x0f */
    u8 entry_table[4];        /* +0x10 */
} G8ActionMgr;

#define g_G8NetSyncChannel          D_0211a5c4
#define g_G8ActiveSessionPtr        UNK_02108c64
#define g_G8CombatNetMgr            UNK_0211a578

#define G8ActionActor_IsLocked      FUN_0203ae60
#define G8Action_NotifySlot         FUN_0204f0c4
#define G8ActionMgr_Get             FUN_02086e3c
#define G8ActionMgr_Commit          FUN_020b05f0
#define G8ActionMgr_LookupEntry     FUN_020b00ac
#define G8EquipSlot_Assign          FUN_02039534
#define G8ActionMgr_RecordPrimary   FUN_020b05bc
#define G8ActionMgr_RecordEquip     FUN_020b06d0
#define G8Actor_QuerySyncMode       FUN_0203bee0
#define G8Actor_ApplyHeading        FUN_0206f0dc
#define G8NetSync_SendActorPos      FUN_0208d4f0
#define G8OwnerHandle_IsBlocked     FUN_0204c5ec
#define G8Unit_IsBusy               FUN_020390f4
#define G8Unit_SetSubState          FUN_020391cc
#define G8PartyActor_FindById       FUN_0208555c
#define G8Vec3_Sub                  FUN_02036348
#define G8Math_Atan2                FUN_0205c9e4
#define G8FacingActor_CommitYaw     FUN_020947a0
#define G8Session_InitDesc          FUN_02032dfc
#define G8Session_IsBlocked         FUN_0206d36c
#define G8Combat_CanExecuteAction   FUN_0204ddd8
#define G8CombatActor_ApplyAction   FUN_0207088c
#define G8CombatNet_SendAction      FUN_0208d6d0
#define G8CombatAction_OnType6      FUN_0207a25c
#define G8CombatNet_SendTurn        FUN_0208d560
#define G8CombatActor_ApplyTurn     FUN_0206f1e0

#define ActionActor_ApplyActiveAndNotify FUN_020ac7b8
#define ActionActor_SetPrimaryItem       FUN_020ac768
#define ActionActor_EquipSlotItem        FUN_020ac8b8
#define FieldActor_SyncHeadingAndPos     FUN_02094594
#define FieldUnit_CommandFacing          FUN_0206ef9c
#define PartyCommand_FaceTargetPos       FUN_02098ae8
#define CombatActor_SyncHeadingTurn      FUN_0208f690
#define CombatActor_DispatchAction1      FUN_0208f724
#define CombatActor_DispatchAction2      FUN_0208f7a0
#define CombatActor_DispatchAction3      FUN_0208f81c
#define CombatActor_DispatchAction4      FUN_0208f898
#define CombatActor_DispatchAction5      FUN_0208f914
#define CombatActor_DispatchAction6      FUN_0208f990
#define CombatActor_DispatchAction7      FUN_0208fa10
#define CombatActor_DispatchAction8      FUN_0208fa8c
#define CombatActor_DispatchAction9      FUN_0208fb08
#define CombatActor_DispatchAction10     FUN_0208fb84

typedef struct G8SessionGlobal {
    u8 pad_00[0x14];          /* +0x00..+0x13 */
    u8 key_seed[0x10];        /* +0x14..+0x23 (20..35) */
    s32 state_words[5];       /* +0x24..+0x37 (36..55) */
} G8SessionGlobal;

extern int D_0211a5c4;
extern G8SessionGlobal *UNK_02108c64;
extern char UNK_0211a578[];

extern int FUN_0203ae60(void *actor);
extern void FUN_0204f0c4(int actor_id, void *slot, int count);
extern G8ActionMgr *FUN_02086e3c(void);
extern void FUN_020b05f0(void *mgr);
extern void *FUN_020b00ac(void *entry_table, int item_id);
extern void FUN_02039534(void *dst_slot, void *entry_val);
extern void FUN_020b05bc(void *mgr, int item_id);
extern void FUN_020b06d0(void *mgr, int item_id, u32 slot_idx);
extern int FUN_0203bee0(void *actor);
extern void FUN_0206f0dc(void *actor, u16 yaw, int mode);
extern void FUN_0208d4f0(void *channel, int actor_id, void *pos, u16 yaw);
extern int FUN_0204c5ec(int owner_handle);
extern int FUN_020390f4(void *unit);
extern void FUN_020391cc(void *unit, int sub_state);
extern void *FUN_0208555c(int actor_id);
extern void FUN_02036348(VecFx32 *out_delta, const VecFx32 *a, const VecFx32 *b);
extern u16 FUN_0205c9e4(fx32 x, fx32 z);
extern void FUN_020947a0(void *actor);
extern void FUN_02032dfc(void *desc, void *session);
extern int FUN_0206d36c(void *desc, void *out_mode);
extern int FUN_0204ddd8(int actor_id, int action_type);
extern void FUN_0207088c(void *actor, int param_a);
extern void FUN_0208d6d0(void *net_mgr, int actor_id, u16 yaw, int action_type, int a, int b, int c);
extern void FUN_0207a25c(int param_a);
extern void FUN_0208d560(void *net_mgr, int actor_id, u16 yaw);
extern void FUN_0206f1e0(void *actor, u16 yaw);

/* =========================================================================
 * Wave 2: Party/Boss Lifecycle, Net Rooms, Effects, Hazards & AI Sequencers
 * ========================================================================= */

/* Optional per-file ARM-mode SDK redeclarations (matching twin #pragma thumb off) */
#ifdef G8_USE_ARM_CRT_CLEAR
#pragma thumb off
extern u8 *FUN_0200c938(u8 *dst, int n);
#pragma thumb on
#endif

#ifdef G8_USE_ARM_ATAN2
#pragma thumb off
extern u16 FUN_0205c9e4(fx32 x, fx32 z);
#pragma thumb on
#endif

#ifdef G8_USE_ARM_CPUFILLFAST
#pragma thumb off
extern void FUN_0206557c(void *dest, u32 data, u32 size);
#pragma thumb on
#define G8_ArmCpuFillFast(val, dst, sz) FUN_0206557c((void *)(val), (u32)(dst), (u32)(sz))
#endif

#ifdef G8_USE_ARM_ACOS
#pragma thumb off
extern u16 FUN_0205cc08(fx32 cos_val);
#pragma thumb on
#else
extern u16 FUN_0205cc08(fx32 cos_val);
#endif
#define G8Math_Acos                 FUN_0205cc08

/* Shared render/scene manager (DAT_02108c84) */
struct G8CameraObj;

typedef struct G8RenderSceneMgr {
    u8 pad_00[0x40];          /* +0x00..+0x3f */
    struct G8CameraObj *cameras[9]; /* +0x40..+0x63 */
    s32 active_camera_idx;    /* +0x64 */
} G8RenderSceneMgr;

#define g_G8RenderSceneMgr          DAT_02108c84
extern G8RenderSceneMgr *DAT_02108c84;

/* Shared max-distance sentinel (DAT_020fc988) and net mode state (DAT_0211a51c) */
#define g_G8MaxDistance             DAT_020fc988
#define g_G8NetModeState            DAT_0211a51c
extern s32 DAT_020fc988;
extern u8 DAT_0211a51c[];

/* FUN_02098cf4: party actor item-key equip request */
typedef struct G8ItemKey4 {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} G8ItemKey4;

#define G8Actor_IsActionActive      FUN_0203b3e4
#define G8ItemKey_Hash              FUN_02098d84
#define G8PartyCmd_CancelAction     FUN_02098a54
#define PartyCommand_EquipItemKey   FUN_02098cf4
extern int FUN_0203b3e4(void *actor);
extern u32 FUN_02098d84(void *key);
extern void FUN_02098a54(void *req);

/* FUN_02074a48, FUN_02074658, FUN_020747a4: net lobby & room sync manager */
#define G8_LOBBY_USER_BUF_SIZE      0x50
#define G8_LOBBY_USER_BUF_ALIGN     0x20
#define G8_LOBBY_TRANSPORT_SIZE     0x5c
#define G8_LOBBY_TRANSPORT_BUF_A    0x1000
#define G8_LOBBY_TRANSPORT_BUF_B    0x800
#define G8_LOBBY_SLOT_COUNT         4
#define G8_LOBBY_SYNC_INTERVAL      30
#define G8_LOBBY_STATUS_PKT_GROUP   6
#define G8_LOBBY_STATUS_PKT_SUB     7
#define G8_LOBBY_STATUS_PKT_SIZE    12

typedef struct G8LobbyTransport {
    u32 reserved_00[2];       /* +0x00..+0x07 */
    G8NetEventCallback on_packet; /* +0x08 */
} G8LobbyTransport;

typedef struct G8LobbyPair {
    s32 a;
    s32 b;
} G8LobbyPair;

typedef struct G8LobbyTriple {
    s32 words[3];
} G8LobbyTriple;

typedef struct G8LobbyMemberSlot {
    u8 state;                 /* +0x00 */
    u8 pad_01[3];             /* +0x01..+0x03 */
    G8LobbyPair net_id;       /* +0x04..+0x0b */
    G8LobbyTriple profile_id; /* +0x0c..+0x17 */
    u8 name_buf[0x14];        /* +0x18..+0x2b */
    u8 extra_buf[0x10];       /* +0x2c..+0x3b */
} G8LobbyMemberSlot;          /* 0x3c bytes */

typedef struct G8LobbySyncPacket {
    s32 header;               /* +0x00 */
    s32 slot_index;           /* +0x04 */
    G8LobbyPair net_id;       /* +0x08..+0x0f */
    G8LobbyTriple profile_id; /* +0x10..+0x1b */
    u8 name_buf[0x14];        /* +0x1c..+0x2f */
    u8 extra_buf[0x10];       /* +0x30..+0x3f */
} G8LobbySyncPacket;

typedef struct G8LobbyStatusPacket {
    u32 header;               /* +0x00 */
    s32 local_slot;           /* +0x04 */
    s8 flags[4];              /* +0x08..+0x0b */
} G8LobbyStatusPacket;

typedef struct G8LobbyMgr {
    void *vtable;             /* +0x00 */
    u8 base_04[8];            /* +0x04..+0x0b */
    s32 config_id;            /* +0x0c */
    u8 base_10[16];           /* +0x10..+0x1f */
    s32 state_20;             /* +0x20 */
    G8LobbyTransport *transport; /* +0x24 */
    u8 flag_28;               /* +0x28 */
    u8 flag_29;               /* +0x29 */
    u8 pad_2a[2];             /* +0x2a..+0x2b */
    s32 active_id;            /* +0x2c */
    void *profile_buf;        /* +0x30 */
    u16 profile_size;         /* +0x34 */
    u8 pad_36[0x3a];          /* +0x36..+0x6f */
    void *alloc_buf;          /* +0x70 */
} G8LobbyMgr;

typedef struct G8RoomSyncMgr {
    u8 pad_00[0x70];          /* +0x00..+0x6f */
    G8LobbyMemberSlot slots[4]; /* +0x70..+0x15f */
    s8 cur_status[4];         /* +0x160..+0x163 */
    s8 prev_status[4];        /* +0x164..+0x167 */
    u8 pad_168[8];            /* +0x168..+0x16f */
    s32 sync_timer;           /* +0x170 */
} G8RoomSyncMgr;

#define g_G8LobbyMgrVtable          DAT_020f9b3c
#define g_G8LobbyMgrConfig          DAT_020f9b18
#define g_G8LobbyProfileTemplate    DAT_020fc910
#define G8Lobby_InitProfileDesc     FUN_02074aec
#define G8Mem_AllocAligned          FUN_020ba8bc
#define G8ActionMgr_GetLocalSlot    FUN_020870c4
#define G8NetProfile_ReadLocalKey   FUN_020c0ca8
#define G8NetProfile_GetLocalId     FUN_020c0788
#define G8Lobby_PackUserData        FUN_020b3bd8
#define G8LobbyTransport_Init       FUN_020bab7c
#define G8Lobby_GetLocalSlot        FUN_02073fd8
#define G8NetMode_GetState          FUN_02084be4
#define G8FriendList_CheckProfile   FUN_020c0f50
#define G8Lobby_CopyName            FUN_02074504
#define G8Lobby_CopyExtra           FUN_020743fc
#define G8FriendList_UpdateEntry    FUN_020c0ed0
#define G8Lobby_IsStatusReady       FUN_020748ec
#define G8NetPkt_InitHeader         FUN_02036094
#define G8NetPkt_SetMeta            FUN_020360a4
#define LobbyMgr_Ctor               FUN_02074a48
#define RoomSyncMgr_ApplySlotPacket FUN_02074658
#define RoomSyncMgr_TickStatusSync  FUN_020747a4

extern int DAT_020f9b3c;
extern int DAT_020f9b18;
extern int DAT_020fc910;
extern void FUN_02074aec(void *dst, const void *src);
extern void *FUN_020ba8bc(u32 size, int align);
typedef struct G8PlayerProfile {
    u8 pad_00[0x34];          /* +0x00..+0x33 */
    u32 meseta;               /* +0x34 (52) */
    u8 pad_38[0xcbc];         /* +0x38..+0xcf3 */
    u32 bank_meseta;          /* +0xcf4 */
} G8PlayerProfile;

extern G8PlayerProfile *FUN_020870c4(void *mgr);
extern void FUN_020c0ca8(void *out_key);
extern int FUN_020c0788(void);
extern void FUN_020b3bd8(void *buf, int local_id, void *profile, void *key);
extern G8LobbyTransport *FUN_020bab7c(void *buf, void *profile_desc, int a, int b);
extern int FUN_02073fd8(void *mgr);
extern int FUN_02084be4(void *net_mode);
extern int FUN_020c0f50(void *profile_id);
extern void FUN_02074504(void *dst, void *src);
extern void FUN_020743fc(void *dst, void *src);
extern void FUN_020c0ed0(void *profile_id, int a, int b, void *extra);
extern int FUN_020748ec(void *mgr);
extern void FUN_02036094(void *pkt);
extern void FUN_020360a4(void *pkt, int group, int sub, int size);

/* FUN_020ae8c8: camera transition mode selector */
#define G8_CAM_MODE_LIMIT           0x0b
#define CameraCtrl_SetTransitionMode FUN_020ae8c8

/* FUN_02086a90: enemy/AI best target selector (4 party slots) */
typedef struct G8TargetEvalOwner {
    u8 pad_00[0x10];          /* +0x00..+0x0f */
    u8 *aggro_ctx;            /* +0x10 */
    u8 pad_14[0x24];          /* +0x14..+0x37 */
    VecFx32 pos;              /* +0x38..+0x43 */
} G8TargetEvalOwner;

typedef struct G8TargetActorPos {
    u8 pad_00[0x9c];          /* +0x00..+0x9b */
    VecFx32 pos;              /* +0x9c..+0xa7 */
} G8TargetActorPos;

#define G8_AGGRO_TABLE_PTR(owner)   ((owner)->aggro_ctx + 0x20)
#define G8Party_GetSlotActor        FUN_02086a1c
#define G8Vec3_Length               FUN_02037390
#define G8Aggro_GetSlotScore        FUN_0208e6a0
#define EnemyAI_SelectBestTarget    FUN_02086a90
extern G8TargetActorPos *FUN_02086a1c(int slot_idx);
extern void FUN_02037390(s32 *out_len, VecFx32 *vec);
extern int FUN_0208e6a0(void *aggro_table, int slot_idx);

/* FUN_0208d2e0: local player status/equip sync packet handler */
typedef struct G8ActorSyncStats {
    s16 stat_0;
    s16 stat_2;
    s16 stat_4;
    s16 stat_6;
    s16 stat_8;
    s8 byte_a;
    s8 byte_b;
    s8 byte_c;
    s8 byte_d;
    s8 byte_e;
    u8 byte_f;
    u8 byte_10;
    u8 byte_11;
    u8 byte_12;
    s8 byte_13;
    s8 byte_14;
    s8 byte_15;
    s8 byte_16;
    s8 byte_17;
} G8ActorSyncStats;

typedef struct G8ActorSyncPacket {
    s32 header;               /* +0x00 */
    s32 actor_id;             /* +0x04 */
    G8ActorSyncStats stats;   /* +0x08..+0x1f */
    char extra_data[12];      /* +0x20..+0x2b */
} G8ActorSyncPacket;

#define G8LocalPlayer_GetActor      FUN_02085640
#define G8ActorSyncStats_Finalize   FUN_02043a5c
#define LocalPlayer_ApplySyncPacket FUN_0208d2e0
extern void *FUN_02085640(void);
extern void FUN_02043a5c(G8ActorSyncStats *stats);

/* FUN_0206e2a4 & FUN_0206e344: stage boss lifecycle & radar sync */
#define G8_BOSS_FLAG_DEAD           1u
#define G8_BOSS_FLAG_REMOVE         0x10000u
#define G8_BOSS_FLAG_RADAR_VISIBLE  8u
#define G8_BOSS_KIND_SUBBOSS        3u

typedef struct G8StageBossInfo {
    s8 field_00;              /* +0x00 */
    s8 field_01;              /* +0x01 */
    s8 state_flags;           /* +0x02 */
} G8StageBossInfo;

typedef struct G8StageBossEntry {
    void *vtable;             /* +0x00 */
    s32 field_04;             /* +0x04 */
    u32 status_flags;         /* +0x08 */
    s32 spawn_id;             /* +0x0c */
    u8 pad_10[0x28];          /* +0x10..+0x37 */
    VecFx32 pos;              /* +0x38..+0x43 */
    u8 pad_44[0x4c];          /* +0x44..+0x8f */
    u32 boss_kind;            /* +0x90 */
    u32 radar_flags;          /* +0x94 */
} G8StageBossEntry;

typedef struct G8StageBossEntryPool {
    s32 reserved_00;          /* +0x00 */
    G8StageBossEntry *slots[8]; /* +0x04..+0x23 */
} G8StageBossEntryPool;

typedef struct G8StageBossRadarMgr {
    u8 pad_00[0x64];          /* +0x00..+0x63 */
    G8StageBossEntryPool *pool; /* +0x64 */
} G8StageBossRadarMgr;

#define G8StageBoss_FindInfo        FUN_020511f4
#define G8StageBoss_MarkCleared     FUN_02072964
#define G8BossHudOv4_GetInstance    FUN_overlay_4__02129ed4
#define G8BossHudOv4_ClearSlot      FUN_overlay_4__0212a9a0
#define G8BossHudOv4_SetRadarIcon   FUN_overlay_4__0212a294
#define G8StageBoss_UpdateBody      FUN_02035804
#define G8StageBoss_IsAlerted       FUN_020375f0
#define StageBossMgr_PruneDefeated  FUN_0206e2a4
#define StageBossMgr_UpdateRadar    FUN_0206e344

extern G8StageBossInfo *FUN_020511f4(void *mgr, int spawn_id);
extern void FUN_02072964(void *cleared_tbl, int spawn_id);
extern void *FUN_overlay_4__02129ed4(void);
extern void FUN_overlay_4__0212a9a0(void *hud, int slot_idx);
extern void FUN_overlay_4__0212a294(void *hud, u32 x, u32 z, int slot_idx, int icon_kind);
extern void FUN_02035804(void *boss);
extern int FUN_020375f0(void *boss);

/* FUN_0209f2e0: NARC model/effect loader */
#define G8_NARC_PATH_BUF_SIZE       0x40
#define G8_NARC_OBJ_SIZE            0x84u

typedef struct G8NarcModelSlot {
    char base_name[0x40];     /* +0x00..+0x3f */
    NARCArchive *archive;     /* +0x40 */
    u16 model_handle;         /* +0x44 */
    u16 anim_handle;          /* +0x46 */
    u16 tex_handle;           /* +0x48 */
    u16 pad_4a;               /* +0x4a */
    u32 extra_handle;         /* +0x4c */
} G8NarcModelSlot;

#define g_G8NarcMountPrefix         DAT_020fb7b8
#define g_G8NarcPathFmt             DAT_020fb7bc
#define g_G8TexPathFmt              DAT_020fb7d0
#define g_G8ModelEntryName          DAT_020fb7e4
#define g_G8AnimEntryName           DAT_020fb7e8
#define G8ModelSlot_LoadTex         FUN_0209f3a4
#define G8Scene_RegisterModel       FUN_02037adc
#define G8Scene_RegisterAnim        FUN_02037c88
#define G8Scene_BindModelTex        FUN_02033f30
#define NarcModelSlot_LoadAssets    FUN_0209f2e0

extern const char *DAT_020fb7b8;
extern const char DAT_020fb7bc[];
extern const char DAT_020fb7d0[];
extern const char DAT_020fb7e4[];
extern const char DAT_020fb7e8[];
extern void FUN_0209f3a4(char *path, void *out_extra, void *out_tex);
extern u16 FUN_02037adc(void *scene, void *model_data, int flags);
extern u16 FUN_02037c88(void *scene, void *anim_data, int a, int b);
extern void FUN_02033f30(void *scene, u16 model_handle, u16 tex_handle);

/* FUN_020ae450: combo timing window check & attack chain trigger */
#define G8_COMBO_INPUT_A            1
#define G8_COMBO_INPUT_B            2
#define G8_COMBO_INPUT_TECH         0x800
#define G8_COMBO_FLAG_WINDOW_CLEAR  0x80u

typedef struct G8ComboTimingEntry {
    u8 pad_00[4];             /* +0x00..+0x03 */
    u8 window_start;          /* +0x04 (frames << 12) */
    u8 window_end;            /* +0x05 (frames << 12) */
} G8ComboTimingEntry;

#define G8Combo_GetTimingEntry      FUN_020384a4
#define G8Anim_GetCurrentFrameFx    FUN_020424b4
#define G8CombatActor_ChainAttack   FUN_0208f09c
#define CombatActor_TryChainCombo   FUN_020ae450
extern G8ComboTimingEntry *FUN_020384a4(void *actor, int combo_id);
extern s32 FUN_020424b4(void *anim_ctrl, int track);
extern int FUN_0208f09c(void *actor, int chain_slot);

/* FUN_020b1504 & FUN_020b0aa0: skill/photon-blast effect actor */
#define G8_SKILL_FX_KIND_1          1
#define G8_SKILL_FX_KIND_2          2
#define G8_SKILL_FX_KIND_3          3
#define G8_SKILL_FX_KIND_4          4
#define G8_SKILL_CAM_BASE_DIST      0x5000
#define G8_SKILL_CAM_DIST_KIND1     0xc000
#define G8_SKILL_CAM_DIST_KIND3     0x7800
#define G8_SKILL_CAM_DIST_DEFAULT   0x8000
#define G8_SKILL_CAM_LEAD_FRAMES    0x0f
#define G8_SKILL_SPAWN_LIFETIME     0xbb8000
#define G8_SKILL_OWNER_STATE_4      4

typedef struct G8SkillModelDesc {
    u16 model_id;             /* +0x00 */
    u16 anim_a_id;            /* +0x02 */
    u16 anim_b_id;            /* +0x04 */
} G8SkillModelDesc;

typedef struct G8SkillRenderInst {
    u8 pad_00[0x18];          /* +0x00..+0x17 */
    u32 render_flags;         /* +0x18 */
} G8SkillRenderInst;

typedef struct G8SkillSubFx {
    u8 pad_00[0x48];          /* +0x00..+0x47 */
    s32 lifetime;             /* +0x48 */
} G8SkillSubFx;

typedef struct G8SkillFxActor {
    u8 pad_00[0x20];          /* +0x00..+0x1f */
    G8SkillRenderInst *render_inst; /* +0x20 */
    G8SkillModelDesc *model_desc;   /* +0x24 */
    u8 pad_28[4];             /* +0x28..+0x2b */
    s32 owner_id;             /* +0x2c */
    u8 model_slot_idx;        /* +0x30 */
    u8 alt_anim_flag;         /* +0x31 */
    u8 pad_32[0x1a];          /* +0x32..+0x4b */
    VecFx32 spawn_pos;        /* +0x4c..+0x57 */
    u8 pad_58[4];             /* +0x58..+0x5b */
    s16 skill_kind;           /* +0x5c */
    u8 pad_5e[0x16];          /* +0x5e..+0x73 */
    u16 elapsed_frames;       /* +0x74 */
    u16 blend_duration;       /* +0x76 */
    u16 pad_78;               /* +0x78 */
    u16 total_frames;         /* +0x7a */
    G8SkillSubFx *sub_fx;     /* +0x7c */
} G8SkillFxActor;

#define g_G8SkillModelBank          DAT_02108d08
#define G8SkillFx_TickKind1         FUN_020b15bc
#define G8SkillFx_TickKind2         FUN_020b179c
#define G8SkillFx_TickKind3         FUN_020b18c0
#define G8SkillFx_TickKind4         FUN_020b1ac8
#define G8LocalPlayer_GetId         FUN_0208546c
#define G8Math_DivS32               FUN_0200a3a0
#define G8SkillBank_GetModelDesc    FUN_0203f1f0
#define G8Scene_CreateRenderInst    FUN_02033d60
#define G8Actor_GetClassKind        FUN_0203b820
#define G8Scene_PlayAnimOnce        FUN_02033dec
#define G8SkillFx_SpawnSubFx        FUN_020b0ee0
#define G8SubFx_SetCallback         FUN_0204b3ac
#define G8SkillFx_OnSubFxDone       FUN_020b1cfc
#define G8Scene_PlayAnimLoop        FUN_02033e0c
#define SkillFxActor_TickAndZoom    FUN_020b1504
#define SkillFxActor_BindModel      FUN_020b0aa0

extern void *DAT_02108d08;
extern void FUN_020b15bc(void *actor);
extern void FUN_020b179c(void *actor);
extern void FUN_020b18c0(void *actor);
extern void FUN_020b1ac8(void *actor);
extern int FUN_0208546c(void);
extern int FUN_0200a3a0(int numer, int denom);
extern G8SkillModelDesc *FUN_0203f1f0(void *bank, u8 slot_idx);
extern G8SkillRenderInst *FUN_02033d60(void *scene, u16 model_id, int layer, int flags);
extern int FUN_0203b820(void *actor);
extern void FUN_02033dec(void *scene, void *inst, u16 anim_id);
extern G8SkillSubFx *FUN_020b0ee0(void *actor, int fx_id, void *pos, int scale);
extern void FUN_0204b3ac(void *sub_fx, void *callback, void *user_ctx, int flags);
extern void FUN_020b1cfc(void);
extern void FUN_02033e0c(void *scene, void *inst, u16 anim_id, int flags);

/* FUN_020a3164: party warp/entry checkpoint tracker */
#define G8_WARP_STATE_EXCLUDED      0x0f

#define g_G8PartyRoster             DAT_02108cf4
#define G8Warp_IsSlotTriggered      FUN_02044b60
#define G8Roster_GetActorId         FUN_020352a4
#define G8Actor_FindById            FUN_02039200
#define G8Actor_IsReadyForWarp      FUN_0203bf48
#define G8NetMode_GetLocalSlot      FUN_02084cc0
#define G8StageInput_SetLock        FUN_02033840
#define G8Actor_BeginWarp           FUN_020946a0
#define G8PartyHud_SetWarpReady     FUN_02080ae0
#define PartyWarp_CheckAndLatch     FUN_020a3164

extern void *DAT_02108cf4;
extern int FUN_02044b60(int zone_ctx, int slot_idx);
extern void *FUN_020352a4(void *roster, int slot_idx);
extern void *FUN_02039200(void *handle);
extern int FUN_0203bf48(void *actor);
extern int FUN_02084cc0(void *net_mode);
extern void FUN_02033840(int lock_flag);
extern void FUN_020946a0(void *actor);
extern void FUN_02080ae0(int slot_idx, int ready_flag);

/* FUN_020b2740: procedural room graph link builder */
#define G8_ROOM_BUILD_BUF_SIZE      0x60

typedef struct G8RoomGraphList {
    u8 pad_00[0x50];          /* +0x00..+0x4f */
    s32 node_count;           /* +0x50 */
} G8RoomGraphList;

typedef struct G8RoomGraphBuilder {
    void *graph_pool;         /* +0x00 */
    G8RoomGraphList *work_list; /* +0x04 */
    u32 max_nodes;            /* +0x08 */
    u32 cur_nodes;            /* +0x0c */
} G8RoomGraphBuilder;

typedef struct G8RoomGraphNode {
    s32 field_00;             /* +0x00 */
    s32 field_04;             /* +0x04 */
    s32 dir_id;               /* +0x08 */
} G8RoomGraphNode;

#define G8RoomWork_GetNodeIndex     FUN_020b2630
#define G8RoomPool_GetNode          FUN_020b23d4
#define G8RoomNode_GetNeighborIdx   FUN_02083308
#define G8RoomBuilder_CanConnect    FUN_020b2978
#define G8RoomDir_Opposite          FUN_020834c0
#define G8RoomBuilder_InitEdge      FUN_020b2868
#define G8RoomPool_FindMatch        FUN_020b245c
#define G8RoomBuilder_AllocLink     FUN_020b27ec
#define G8RoomBuilder_CommitLink    FUN_020b2920
#define G8RoomWork_MarkDone         FUN_020b257c
#define RoomGraph_BuildLinks        FUN_020b2740

extern int FUN_020b2630(void *work_list, int idx);
extern G8RoomGraphNode *FUN_020b23d4(void *pool, int node_idx);
extern int FUN_02083308(G8RoomGraphNode *node, int dir_id);
extern int FUN_020b2978(G8RoomGraphBuilder *builder, G8RoomGraphNode *a, G8RoomGraphNode *b);
extern int FUN_020834c0(int dir_id);
extern void FUN_020b2868(G8RoomGraphBuilder *builder, void *edge_buf, G8RoomGraphNode *node, int opp_dir);
extern void *FUN_020b245c(void *edge_buf, void *pool);
extern void *FUN_020b27ec(G8RoomGraphBuilder *builder, G8RoomGraphNode *node, int opp_dir, void *match);
extern void FUN_020b2920(G8RoomGraphBuilder *builder, void *edge_buf, void *link);
extern int FUN_020b257c(void *work_list, int idx, void *pool);

/* FUN_0208ce90: party teleport / sync arrival packet handler */
#define G8_ARRIVAL_PENDING_FLAG     0x04000000u
#define G8_ARRIVAL_SYNC_RESET_VAL   (-10)

typedef struct G8PartyArrivalPacket {
    s32 header;               /* +0x00 */
    fx32 pos_x;               /* +0x04 */
    fx32 pos_y;               /* +0x08 */
    fx32 pos_z;               /* +0x0c */
    u16 yaw;                  /* +0x10 */
    u16 sub_state;            /* +0x12 */
    s32 leader_id;            /* +0x14 */
    s8 member_ids[4];         /* +0x18..+0x1b */
} G8PartyArrivalPacket;

#define G8Party_IsMemberValid       FUN_02085880
#define G8Actor_TeleportToPos       FUN_02070020
#define G8Actor_ResetMovement       FUN_0203bca0
#define G8Party_IsLocalActorId      FUN_0204dab0
#define G8Hud_SetArrivalBanner      FUN_020a8e54
#define G8Hud_RefreshMemberSlot     FUN_020a8e2c
#define PartyNet_HandleArrival      FUN_0208ce90

extern int FUN_02085880(int actor_id);
extern void FUN_02070020(void *actor, VecFx32 *pos, int yaw);
extern void *FUN_0203bca0(void *actor);
extern int FUN_0204dab0(int actor_id);
extern void FUN_020a8e54(int flag);
extern void FUN_020a8e2c(int actor_id);

/* FUN_020762ec: stage effect/gimmick spawn & placement */
typedef struct G8SpawnEffectDesc {
    char spawn_mode;          /* +0x00 */
    char effect_id;           /* +0x01 */
    char field_02;            /* +0x02 */
    char field_03;            /* +0x03 */
    char field_04;            /* +0x04 */
    char option_flags;        /* +0x05 */
    u8 pad_06[0x12];          /* +0x06..+0x17 */
    fx32 uniform_scale;       /* +0x18 */
} G8SpawnEffectDesc;

typedef struct G8SpawnEffectRequest {
    s32 field_00;             /* +0x00 */
    s32 field_04;             /* +0x04 */
    s32 field_08;             /* +0x08 */
    G8SpawnEffectDesc *desc;  /* +0x0c */
} G8SpawnEffectRequest;

typedef struct G8SpawnEffectInitBuf {
    u8 header[0x54];          /* +0x00..+0x53 */
    s32 effect_id;            /* +0x54 */
    u8 tail[0x0c];            /* +0x58..+0x63 */
} G8SpawnEffectInitBuf;       /* 0x64 bytes */

typedef struct G8SpawnedEffectObj {
    u8 pad_00[0x50];          /* +0x00..+0x4f */
    VecFx32 scale;            /* +0x50..+0x5b */
    VecFx32 pos;              /* +0x5c..+0x67 */
    u8 pad_68[8];             /* +0x68..+0x6f */
    MtxFx33 rot_mtx;          /* +0x70..+0x93 */
} G8SpawnedEffectObj;

#define G8_EFFECT_OPT_PROP_A        0x10
#define G8_EFFECT_OPT_PROP_B        0x0e

#define G8EffectInitBuf_Reset       FUN_0203666c
#define G8Effect_SpawnFromInitBuf   FUN_02046d94
#define G8StageFx_AllocHandle       FUN_02074e9c
#define G8StageFx_GetInstance       FUN_02075040
#define G8StageFx_ComputeTransform  FUN_02076164
#define G8StageFx_SetProperty       FUN_020763a4
#define StageFx_SpawnAndPlace       FUN_020762ec

extern void FUN_0203666c(void *init_buf);
extern G8SpawnedEffectObj *FUN_02046d94(void *init_buf, int a, int b);
extern int FUN_02074e9c(void *owner, int effect_id, int a, int b);
extern G8SpawnedEffectObj *FUN_02075040(void *owner, int handle);
extern void FUN_02076164(void *owner, G8SpawnEffectDesc *desc, VecFx32 *out_pos, MtxFx33 *out_rot);
extern void FUN_020763a4(G8SpawnedEffectObj *obj, int prop_id, int val);

/* FUN_020865fc: range + cone angle visibility test */
#define G8_CONE_FLAG_MIN_DIST       1
#define G8_CONE_FLAG_MAX_DIST       2
#define G8_CONE_FLAG_ANGLE_CHECK    4
#define G8_ANGLE_HALF_TURN          32768
#define G8_ANGLE_FULL_TURN          65536

typedef struct G8RangeConeQuery {
    s32 target_id;            /* +0x00 */
    s32 min_dist;             /* +0x04 */
    s32 max_dist;             /* +0x08 */
    VecFx32 origin;           /* +0x0c..+0x17 */
    u16 center_yaw;           /* +0x18 */
    u16 half_cone_angle;      /* +0x1a */
    s32 flags;                /* +0x1c */
} G8RangeConeQuery;

#define G8Target_GetPosition        FUN_020866b4
#define G8Vec3_NormalizeInPlace     FUN_02036368
#define TargetQuery_TestRangeCone   FUN_020865fc

extern int FUN_020866b4(int target_id, VecFx32 *out_pos);
extern void FUN_02036368(VecFx32 *vec);

/* FUN_0209bf5c: random weapon/gear attribute & element roller */
#define G8_ATTR_HIT_DEFAULT         20
#define G8_ATTR_PCT_RAND_RANGE      0x0b
#define G8_ATTR_PCT_BASE            0x0f
#define G8_ELEM_RAND_RANGE          4
#define G8_ATTR_SLOT_NATIVE_MASK    0xfe03ffffu
#define G8_ATTR_SLOT_BEAST_MASK     0xfffc07ffu
#define G8_ATTR_SLOT_MACHINE_MASK   0xfffff80fu
#define G8_ATTR_SLOT_DARK_MASK      0x80ffffffu
#define G8_ATTR_ELEM_MASK           0x1cu

typedef struct G8RollableItem {
    u8 item_group;            /* +0x00 */
    u8 item_sub;              /* +0x01 */
    u8 item_flags;            /* +0x02 */
    u8 roll_tier;             /* +0x03 */
    union {
        u32 raw;
        struct {
            u32 lo : 4;
            u32 machine_pct : 7;
            u32 beast_pct : 7;
            u32 native_pct : 7;
            u32 hit_pct : 7;
        } bf;
    } attr_lo;                /* +0x04 */
    union {
        u32 raw;
        struct {
            u32 lo : 2;
            u32 element : 3;
            u32 mid : 19;
            u32 dark_pct : 7;
            u32 top : 1;
        } bf;
    } attr_hi;                /* +0x08 */
} G8RollableItem;

#define G8Item_InitBaseParams       FUN_020a7800
#define G8Rand_NextRange            FUN_0209beac
#define ItemGen_RollAttributes      FUN_0209bf5c

extern int FUN_020a7800(G8RollableItem *item, int tier, int flags);
extern int FUN_0209beac(int range);

/* FUN_02080f04: 20-slot field gimmick controller constructor */
#define G8_GIMMICK_TRACK_SLOTS      20
#define G8_GIMMICK_BASE_TYPE        9
#define G8_GIMMICK_HELPER_SIZE      8

typedef struct G8GimmickMeta {
    void *meta_id;            /* +0x00 */
} G8GimmickMeta;

typedef struct G8FieldGimmickCtrl {
    void *vtable_primary;     /* +0x00 */
    G8GimmickMeta *meta;      /* +0x04 */
    u8 pad_08[0x14];          /* +0x08..+0x1b */
    VecFx32 pos;              /* +0x1c..+0x27 */
    u8 pad_28[8];             /* +0x28..+0x2f */
    void *vtable_secondary;   /* +0x30 */
    u8 pad_34[0x0c];          /* +0x34..+0x3f */
    s16 phase;                /* +0x40 */
    s16 max_phase;            /* +0x42 */
    void *meta_id;            /* +0x44 */
    void *owner_handle;       /* +0x48 */
    void *helper_obj;         /* +0x4c */
    s32 state_50;             /* +0x50 */
    u8 active_slot;           /* +0x54 */
    u8 flag_55;               /* +0x55 */
    u8 pad_56[2];             /* +0x56..+0x57 */
    s32 state_58;             /* +0x58 */
    s32 state_5c;             /* +0x5c */
    s32 state_60;             /* +0x60 */
    s16 track_a[20];          /* +0x64..+0x8b */
    s16 track_b[20];          /* +0x8c..+0xb3 */
    s16 counter_b4;           /* +0xb4 */
    u8 pad_b6[2];             /* +0xb6..+0xb7 */
    s32 state_b8;             /* +0xb8 */
    fx32 base_y;              /* +0xbc */
} G8FieldGimmickCtrl;

#define g_G8GimmickVtablePrimary    DAT_020fa718
#define g_G8GimmickVtableSecondary  DAT_020fa740
#define G8StageObj_BaseCtor         FUN_0203020c
#define G8StageObj_GetGroupId       FUN_0203068c
#define G8StageObj_InitSubBase      FUN_02076f0c
#define G8StageObj_GetOwnerHandle   FUN_02030dd0
#define G8Rand_NextU8               FUN_02033644
#define G8StageHelper_Init          FUN_020306e4
#define FieldGimmickCtrl_Ctor       FUN_02080f04

extern void *DAT_020fa718;
extern void *DAT_020fa740;
extern void FUN_0203020c(void *obj, void *param_ptr, int base_type);
extern int FUN_0203068c(void *obj);
extern void FUN_02076f0c(void *sub, int group_id, int mode);
extern void *FUN_02030dd0(void *obj);
extern u8 FUN_02033644(int range);
extern void *FUN_020306e4(void *buf, void *meta_id, int a, int b);

/* FUN_02083068: room exit edge finder */
#define G8_ROOM_DIR_COUNT           4
#define G8_ROOM_EDGE_BLOCKED_MASK   7

typedef struct G8RoomLayoutEntry {
    u8 pad_00[28];            /* +0x00..+0x1b */
    u8 dir_flags[4];          /* +0x1c..+0x1f (28..31) */
    s32 reserved_20;          /* +0x20 */
    s32 rotation;             /* +0x24 (36) */
} G8RoomLayoutEntry;

#define g_G8RoomEdgeMgr             UNK_02108d64
#define G8RoomLayout_GetEntry       FUN_02082fac
#define G8RoomEdgeMgr_GetEdges      FUN_02041b2c
#define RoomLayout_FindOpenExit     FUN_02083068

extern void *UNK_02108d64;
extern G8RoomLayoutEntry *FUN_02082fac(void *layout, int room_idx);
extern s32 **FUN_02041b2c(void *edge_mgr);

/* FUN_02098154: target slot distance classifier (-1, 0, +1) */
#define G8_TARGET_SLOT_COUNT        5

typedef struct G8TargetSlot {
    s32 target_id;            /* +0x00 */
    s32 param_04;             /* +0x04 */
} G8TargetSlot;

typedef struct G8TargetSlotMgr {
    u8 pad_00[0x28];          /* +0x00..+0x27 */
    G8TargetSlot slots[5];    /* +0x28..+0x4f */
} G8TargetSlotMgr;

#define G8TargetId_IsEntity         FUN_02078198
#define G8TargetEntity_Find         FUN_020b7c38
#define G8TargetSlot_GetSubIndex    FUN_020983f8
#define G8TargetId_IsPoint          FUN_02078188
#define G8TargetSlot_GetPointPos    FUN_020980dc
#define TargetSlotMgr_ClassifyDist  FUN_02098154

extern int FUN_02078198(int target_id);
extern void *FUN_020b7c38(int target_id);
extern int FUN_020983f8(void *mgr, int slot_idx);
extern int FUN_02078188(int target_id);
extern int FUN_020980dc(void *mgr, int slot_idx, VecFx32 *out_pos);

/* FUN_0209dde8: AI combo sequence controller */
#define G8_AI_COMBO_STEP_LIMIT      3
#define G8_AI_STATE_IDLE            0
#define G8_AI_STATE_READY           4
#define G8_AI_NEXT_ACT_SHORT        6
#define G8_AI_NEXT_ACT_LONG         14

typedef struct G8AiActionRunner {
    s32 field_00;             /* +0x00 */
    s32 state;                /* +0x04 */
} G8AiActionRunner;

typedef struct G8AiBrainCtx {
    s32 field_00;             /* +0x00 */
    s32 field_04;             /* +0x04 */
    G8AiActionRunner *runner; /* +0x08 */
    s32 target_slot;          /* +0x0c */
    u8 pad_10[0x20];          /* +0x10..+0x2f */
    s32 combo_active;         /* +0x30 */
    s32 next_action;          /* +0x34 */
    s32 next_delay;           /* +0x38 */
} G8AiBrainCtx;

typedef struct G8AiComboCtrl {
    s32 field_00;             /* +0x00 */
    s16 pattern_id;           /* +0x04 */
    s16 step_index;           /* +0x06 */
    s32 field_08;             /* +0x08 */
    G8AiBrainCtx *brain;      /* +0x0c */
} G8AiComboCtrl;

#define g_G8AiComboHeader           DAT_020f49b0
#define g_G8AiComboSteps            DAT_020f49b2
#define G8AiRunner_Update           FUN_02098bc8
#define G8AiCombo_CanAdvance        FUN_02098f20
#define G8AiCombo_GetAimTarget      FUN_02098ed0
#define G8AiRunner_StartAimed       FUN_02098960
#define G8AiRunner_StartDirect      FUN_0209885c
#define G8Rand_NextMod              FUN_02035b60
#define AiComboCtrl_Tick            FUN_0209dde8

extern const u8 DAT_020f49b0[2];
extern const s8 DAT_020f49b2[][3];
extern void FUN_02098bc8(G8AiActionRunner *runner);
extern int FUN_02098f20(G8AiComboCtrl *ctrl);
extern int FUN_02098ed0(G8AiComboCtrl *ctrl, void *out_pos);
extern void FUN_02098960(G8AiActionRunner *runner, void *cmd, void *target_pos, int target_slot);
extern void FUN_0209885c(G8AiActionRunner *runner, void *cmd, int target_slot, int flags);
extern int FUN_02035b60(int mod);

/* FUN_020b3e84: lock-on target marker updater */
#define G8_LOCKON_ID_NONE           0xffu
#define G8_LOCKON_Y_OFFSET          0x800

typedef struct G8LockOnActorBody {
    u8 pad_00[0x5c];          /* +0x00..+0x5b */
    VecFx32 pos;              /* +0x5c..+0x67 */
} G8LockOnActorBody;

typedef struct G8LockOnTargetObj {
    u8 pad_00[0x14];          /* +0x00..+0x13 */
    G8LockOnActorBody *body;  /* +0x14 */
} G8LockOnTargetObj;

typedef struct G8LockOnTableEntry {
    G8LockOnTargetObj *obj;   /* +0x00 */
    u8 pad_04[0x20];          /* +0x04..+0x23 */
    u8 id;                    /* +0x24 */
    u8 pad_25[3];             /* +0x25..+0x27 */
} G8LockOnTableEntry;

typedef struct G8BeaconFxObj {
    u8 pad_00[176];           /* +0x00..+0xaf */
    s32 param_b0;             /* +0xb0 (176) */
    s32 param_b4;             /* +0xb4 (180) */
} G8BeaconFxObj;

typedef struct G8LockOnTableHeader {
    u8 pad_00[8];             /* +0x00..+0x07 */
    void *beacon_marker;      /* +0x08 */
    u32 pad_0c;               /* +0x0c */
    s32 count;                /* +0x10 */
    G8BeaconFxObj *beacon_fx; /* +0x14 (20) */
    u8 pad_18[12];            /* +0x18..+0x23 */
    s32 beacon_owner;         /* +0x24 (36) */
    s16 beacon_type;          /* +0x28 (40) */
} G8LockOnTableHeader;

typedef struct G8LockOnState {
    s32 field_00;             /* +0x00 */
    void *marker;             /* +0x04 */
    s32 best_priority;        /* +0x08 */
    u8 target_id;             /* +0x0c */
} G8LockOnState;

#define g_G8LockOnEntries           DAT_0211aaa4
#define g_G8LockOnHeader            DAT_0211aa74
#define G8LockOnTarget_Evaluate     FUN_020b44f8
#define G8LockOnMarker_SetVisible   FUN_02048578
#define G8LockOnMarker_SetPos       FUN_02048540
#define G8LockOnMarker_TriggerPulse FUN_02048458
#define LockOnState_UpdateMarker    FUN_020b3e84

extern G8LockOnTableEntry DAT_0211aaa4[];
extern G8LockOnTableHeader DAT_0211aa74;
extern void FUN_020b44f8(G8LockOnTargetObj *obj);
extern void FUN_02048578(void *marker, int visible);
extern void FUN_02048540(void *marker, VecFx32 *pos);
extern void FUN_02048458(void *marker);

/* FUN_02071af8: 20-slot damage/status popup tick & render */
#define G8_POPUP_LAST_SLOT          0x13

typedef struct G8PopupSlot {
    s32 kind;                 /* +0x00 (-1 = inactive) */
    u8 pad_04[0x10];          /* +0x04..+0x13 */
    s32 timer;                /* +0x14 */
    u8 pad_18[8];             /* +0x18..+0x1f */
} G8PopupSlot;                /* 0x20 bytes */

typedef struct G8PopupMgr {
    G8PopupSlot slots[20];    /* +0x000..+0x27f */
    s32 font_handle;          /* +0x280 */
    s32 font_ready;           /* +0x284 */
} G8PopupMgr;

#define G8PopupFont_GetBank         FUN_02077f3c
#define G8PopupFont_Prepare         FUN_02078064
#define G8PopupFont_GetHandle       FUN_020780b0
#define G8Render2D_Begin            FUN_020144f0
#define G8Render2D_End              FUN_02014714
#define G8Popup_DrawKind4           FUN_02071d18
#define G8Popup_DrawKind5           FUN_02071cbc
#define G8Popup_DrawKind8           FUN_02071eb0
#define G8Popup_DrawKind6           FUN_02071f6c
#define G8Popup_DrawKind7           FUN_02071fc8
#define G8Popup_DrawKind9           FUN_02071e18
#define G8Popup_DrawKind10          FUN_02072020
#define G8Popup_DrawDefault         FUN_02071d68
#define G8Popup_DrawCommon          FUN_02071bcc
#define G8Popup_ResetSlot           FUN_02071948
#define PopupMgr_TickAndRender      FUN_02071af8

extern int FUN_02077f3c(void);
extern void FUN_02078064(int bank);
extern int FUN_020780b0(int bank);
extern void FUN_020144f0(void);
extern void FUN_02014714(void);
extern void FUN_02071d18(void *mgr, void *slot);
extern void FUN_02071cbc(void *mgr, void *slot);
extern void FUN_02071eb0(void *mgr, void *slot);
extern void FUN_02071f6c(void *mgr, void *slot);
extern void FUN_02071fc8(void *mgr, void *slot);
extern void FUN_02071e18(void *mgr, void *slot);
extern void FUN_02072020(void *mgr, void *slot);
extern void FUN_02071d68(void *mgr, void *slot);
extern void FUN_02071bcc(void *mgr, void *slot);
extern void FUN_02071948(void *slot);

/* FUN_02081cf8: 20-slot rotating gimmick angle updater */
#define G8_ROT_GIMMICK_FLAG_ACTIVE  8
#define G8_ROT_GIMMICK_SLOTS        20
#define G8_ROT_ENTRY_STATE_DONE     4
#define G8_ROT_DATA_MODE_DECAY      5

typedef struct G8RotGimmickActor {
    u8 pad_00[106];           /* +0x00..+0x69 */
    u16 angle;                /* +0x6a (106) */
} G8RotGimmickActor;

typedef struct G8RotGimmickEntry {
    u8 pad_00[4];             /* +0x00..+0x03 */
    u8 state;                 /* +0x04 */
    u8 pad_05[15];            /* +0x05..+0x13 */
    G8RotGimmickActor *actor; /* +0x14 (20) */
} G8RotGimmickEntry;

typedef struct G8RotGimmickParam {
    u8 pad_00[16];            /* +0x00..+0x0f */
    u16 mode;                 /* +0x10 (16) */
    u16 pad_12;               /* +0x12 */
} G8RotGimmickParam;          /* 20 bytes */

typedef struct G8RotGimmickCtrl {
    u8 pad_00[0x48];          /* +0x00..+0x47 */
    u8 *flags;                /* +0x48 */
    u8 pad_4c[8];             /* +0x4c..+0x53 */
    u8 base_idx;              /* +0x54 */
    u8 pad_55[7];             /* +0x55..+0x5b */
    s32 count;                /* +0x5c */
    G8RotGimmickParam *params;/* +0x60 */
    u16 cur_speed[20];        /* +0x64..+0x8b */
    u16 decel_step[20];       /* +0x8c..+0xb3 */
} G8RotGimmickCtrl;

#define G8StageKey_FromSession      FUN_020316e8
#define G8StageObjReg_GetInstance   FUN_0204f3b8
#define G8StageObjReg_FindEntry     FUN_0204f4c0
#define G8RotActor_ApplyTransform   FUN_0204bf88
#define RotGimmickCtrl_TickAngles   FUN_02081cf8

extern void FUN_020316e8(void *out_key, void *seed);
extern void *FUN_0204f3b8(void);
extern G8RotGimmickEntry *FUN_0204f4c0(void *reg, void *key, int slot_id);
extern void FUN_0204bf88(void *actor);

/* FUN_0206e7a0: ZARC stage data & table loader */
#define G8_ZARC_OBJ_SIZE            88u
#define G8_ZARC_DATA_ALIGN          16
#define G8_ZARC_META_ENTRY_INDEX    14

typedef struct G8StageDataSlotMgr {
    u8 pad_00[0x194];         /* +0x000..+0x193 */
    void *raw_buf;            /* +0x194 */
    void *decoded_data;       /* +0x198 */
    u8 meta_record[8];        /* +0x19c..+0x1a3 */
} G8StageDataSlotMgr;

#define g_G8StageDataMgr            DAT_0211a1f4
#define g_G8StageDataZarcPath       DAT_020f9854
#define G8StageDesc_ToEntryIndex    FUN_0209e350
#define G8StageData_ReleaseSlot     FUN_0206e874
#define G8RelTable_Decode           FUN_020ba440
#define G8StageData_CopyMeta        FUN_0206e88c
#define StageDataMgr_LoadFromZarc   FUN_0206e7a0

extern G8StageDataSlotMgr *DAT_0211a1f4;
extern const char *DAT_020f9854;
extern int FUN_0209e350(const s8 *desc);
extern void FUN_0206e874(void *slot_ptr);
extern void *FUN_020ba440(void *raw_buf);
extern void FUN_0206e88c(void *dst, const void *src);

/* FUN_0206fe30: field actor mode & paired aura effect activation */
#define G8_AURA_MODE_MIN            1u
#define G8_AURA_MODE_LIMIT          5u
#define G8_AURA_FX_PRIMARY          70
#define G8_AURA_FX_SECONDARY        71
#define G8_AURA_SFX_ID              19
#define G8_AURA_TARGET_STATE        19u

typedef struct G8AttachedFx {
    u8 pad_00[0x108];         /* +0x00..+0x107 */
    u32 mode;                 /* +0x108 */
} G8AttachedFx;

typedef struct G8AuraModeActor {
    u8 pad_00[0xfc];          /* +0x00..+0xfb */
    u32 actor_id;             /* +0xfc */
    u8 pad_100[0x4a];         /* +0x100..+0x149 */
    u8 active_mode;           /* +0x14a */
    u8 pad_14b[0x6d];         /* +0x14b..+0x1b7 */
    G8AttachedFx *fx_primary; /* +0x1b8 */
    G8AttachedFx *fx_secondary; /* +0x1bc */
    u8 pad_1c0[0x14];         /* +0x1c0..+0x1d3 */
    u32 history_ids[4];       /* +0x1d4..+0x1e3 */
    u8 pad_1e4[0x5c];         /* +0x1e4..+0x23f */
    u32 actor_state;          /* +0x240 */
} G8AuraModeActor;

#define G8AttachedFx_Destroy        FUN_020472bc
#define G8AttachedFx_Spawn          FUN_0203b8a0
#define G8Sound_PlaySfx             FUN_020c193c
#define FieldActor_ActivateAuraMode FUN_0206fe30

extern void FUN_020472bc(void *fx);
extern G8AttachedFx *FUN_0203b8a0(void *actor, int fx_id, const void *pos, int flags);
extern void FUN_020c193c(int group, int sfx_id, int a, u32 b, int c);

/* FUN_0207d5a8: field hazard/trap tick & collision report */
#define G8_HAZARD_EVENT_KIND        72
#define G8_HAZARD_EVENT_SUB         3
#define G8_HAZARD_RESET_TICKS       8

typedef struct G8HazardEventDesc {
    s32 words[13];
} G8HazardEventDesc;

typedef struct G8HazardTrapObj {
    u8 pad_00[92];            /* +0x00..+0x5b */
    s32 pos_x;                /* +0x5c (92) */
    s32 pos_y;                /* +0x60 (96) */
    s32 pos_z;                /* +0x64 (100) */
    u8 pad_68[124];           /* +0x68..+0xe3 */
    s32 owner_tag;            /* +0xe4 (228) */
    s32 shape_id;             /* +0xe8 (232) */
    u8 pad_ec[20];            /* +0xec..+0xff */
    s32 range_val;            /* +0x100 (256) */
    u8 pad_104[28];           /* +0x104..+0x11f */
    u8 bounds_buf[12];        /* +0x120..+0x12b (288..299) */
    s32 bounds_radius;        /* +0x12c (300) */
    u8 pad_130[72];           /* +0x130..+0x177 */
    s32 col_handle;           /* +0x178 (376) */
    s32 tick_counter;         /* +0x17c (380) */
} G8HazardTrapObj;

#define G8Hazard_BaseTick           FUN_0207a5dc
#define G8Hazard_IsActive           FUN_0204771c
#define G8Bounds_BuildFromXZ        FUN_020bf680
#define G8ColWorld_GetInstance      FUN_020be450
#define G8ColWorld_UpdateShape      FUN_020be5d4
#define G8HazardEvent_Init          FUN_02047ae8
#define G8HazardEvent_Submit        FUN_0204a9cc
#define G8SessionState_IsPaused     FUN_0206d45c
#define G8Hazard_SyncEffect         FUN_0207d67c
#define G8Hazard_FlushPeriodic      FUN_0204ac48
#define HazardTrap_Tick             FUN_0207d5a8

extern int FUN_0207a5dc(void *obj);
extern int FUN_0204771c(void *obj);
extern void FUN_020bf680(void *out_bounds, void *xz_pair, int radius);
extern void *FUN_020be450(void);
extern void FUN_020be5d4(void *col_world, int col_handle, int flags, void *bounds);
extern void FUN_02047ae8(void *desc);
extern int FUN_0204a9cc(void *desc);
extern int FUN_0206d45c(void *state);
extern void FUN_0207d67c(void *obj);
extern void FUN_0204ac48(void);

/* FUN_02085e34: full PartyMgr reset layout */
#define G8_PARTY_EXTRA_ENTRY_COUNT  8

typedef struct G8PartyResetSlot {
    u8 sub_a[100];            /* +0x00..+0x63 */
    u8 sub_b[16];             /* +0x64..+0x73 */
    u8 sub_c[16];             /* +0x74..+0x83 */
    s32 status;               /* +0x84 */
    s32 actor_ptr;            /* +0x88 */
    u8 pad_8c[4];             /* +0x8c..+0x8f */
    u8 flag_90;               /* +0x90 */
    u8 flag_91;               /* +0x91 */
    u8 pad_92[2];             /* +0x92..+0x93 */
} G8PartyResetSlot;           /* 0x94 bytes */

typedef struct G8PartyExtraEntry {
    s32 id_a;                 /* +0x00 */
    s32 id_b;                 /* +0x04 */
    u8 flag_08;               /* +0x08 */
    u8 flag_09;               /* +0x09 */
    s16 value_0a;             /* +0x0a */
} G8PartyExtraEntry;          /* 0x0c bytes */

typedef struct G8PartyResetMgr {
    s32 vtable;               /* +0x00 */
    G8PartyResetSlot slots[4];/* +0x04..+0x253 */
    s32 active_index;         /* +0x254 */
    s32 active_count;         /* +0x258 */
    s16 state_25c;            /* +0x25c */
    s16 state_25e;            /* +0x25e */
    u8 block_8[4][8];         /* +0x260..+0x27f */
    u8 block_12[4][12];       /* +0x280..+0x2af */
    G8PartyExtraEntry extra[8]; /* +0x2b0..+0x30f */
    s32 tail_words[4];        /* +0x310..+0x31f */
} G8PartyResetMgr;

#define G8_AS_PARTY_RESET_MGR(p)    ((G8PartyResetMgr *)(p))
#define G8PartySub_ResetA           FUN_02038a84
#define G8PartySub_ResetBC          FUN_0203955c
#define PartyMgr_ResetAllSlots      FUN_02085e34

static inline int G8_RoomStatusChanged(const G8RoomSyncMgr *mgr)
{
    int idx;
    for (idx = 0; idx < G8_LOBBY_SLOT_COUNT; idx++) {
        if (mgr->cur_status[idx] != mgr->prev_status[idx])
            return 1;
    }
    return 0;
}

extern void FUN_02038a84(void *sub_a);
extern void FUN_0203955c(void *sub_bc);

/* =========================================================================
 * Wave 3: Sound Banks, Effects, Stage Objects, Traps, AI & Player Save Sync
 * ========================================================================= */

/* FUN_02090894: audio bank & mixer state initializer */
typedef struct G8SoundBankCtrl {
    s32 bank_handles[4];      /* +0x00..+0x0f */
    void *seq_player;         /* +0x10 */
    s32 reserved_14;          /* +0x14 */
    void *sub_handler;        /* +0x18 */
} G8SoundBankCtrl;

#define g_G8SoundBankArgA           DAT_020f43f0
#define g_G8SoundBankArgA_Arr       ARR_020f43f0
#define g_G8SoundBankArgB           DAT_020f4400
#define g_G8SoundSeqTable0          DAT_020fac44
#define g_G8SoundSeqTable3          DAT_020fac64
#define g_G8SoundSeqTable4          DAT_020fac80
#define g_G8SoundSeqTableDefault    DAT_020fac9c
#define G8SeqPlayer_Init            FUN_020c2b50
#define G8Audio_ConfigureMode       FUN_02090848
#define G8Audio_ConfigureChannels   FUN_02090870
#define G8SoundBankMgr_Get          FUN_020c1fc8
#define G8SoundBankMgr_Load         FUN_020c2438
#define G8SoundSubHandler_Init      FUN_020b3044
#define G8SeqPlayer_BindTable       FUN_020c2b84
#define SoundBankCtrl_Ctor          FUN_02090894

extern int DAT_020f43f0[];
extern int ARR_020f43f0[];
extern int DAT_020f4400[];
extern int DAT_020fac44[];
extern int DAT_020fac64[];
extern int DAT_020fac80[];
extern int DAT_020fac9c[];
extern void *FUN_020c2b50(void *buf);
extern void FUN_02090848(int mode);
extern void FUN_02090870(int a, int b, int c, int d);
extern void *FUN_020c1fc8(void);
extern int FUN_020c2438(void *mgr, int arg_a, int arg_b, int flags);
extern void *FUN_020b3044(void *buf);
extern void FUN_020c2b84(void *player, int *table, int a, int b, int c);

/* Shared 0x64-byte Effect Spawn Descriptor (02081900, 02074e9c, 02077370, 0207a864, 0208c208, 02076a3c) */
#define G8_FX_ID_NONE               0xffffu
#define G8_FX_FLAG_ENABLE           2u
#define G8_FX_DEFAULT_KIND          0x95

typedef struct G8FullEffectDesc {
    u16 res_id_0;             /* +0x00 */
    u16 res_id_1;             /* +0x02 */
    u16 sub_ids[5];           /* +0x04..+0x0d */
    u16 pad_0e;               /* +0x0e */
    s32 param_10;             /* +0x10 */
    s32 param_14;             /* +0x14 */
    fx32 play_rate;           /* +0x18 */
    u32 flags;                /* +0x1c */
    VecFx32 pos;              /* +0x20..+0x2b */
    VecFx32 scale;            /* +0x2c..+0x37 */
    u16 rot_x;                /* +0x38 */
    u16 rot_y;                /* +0x3a */
    u16 rot_z;                /* +0x3c */
    u16 rot_w;                /* +0x3e */
    s32 field_40;             /* +0x40 */
    s32 field_44;             /* +0x44 */
    s32 field_48;             /* +0x48 */
    s32 field_4c;             /* +0x4c */
    s32 field_50;             /* +0x50 */
    s32 effect_kind;          /* +0x54 */
    s32 owner_id;             /* +0x58 */
    s32 field_5c;             /* +0x5c */
    s32 field_60;             /* +0x60 */
} G8FullEffectDesc;           /* 0x64 bytes */

typedef struct G8StagePosOwner {
    u8 pad_00[0x1c];          /* +0x00..+0x1b */
    VecFx32 pos;              /* +0x1c..+0x27 */
} G8StagePosOwner;

#define StageObj_SpawnScaledEffect  FUN_02081900

/* FUN_0208cdbc: network aura-mode packet handler */
#define G8_AURA_STATE_ACTIVE        18
#define G8_AURA_FLAG_BLOCKED        0x08000000u
#define G8_AURA_FLAG_PENDING        0x04000000u

typedef struct G8AuraNetPacket {
    u8 header[16];            /* +0x00..+0x0f */
    u16 yaw;                  /* +0x10 (16) */
    u8 sub_cmd;               /* +0x12 (18) */
    u8 mode;                  /* +0x13 (19) */
    s32 actor_id;             /* +0x14 (20) */
} G8AuraNetPacket;

#define G8Party_FindActorById       FUN_02085684
#define G8Actor_IsStaggered         FUN_0203b41c
#define G8StageFx_NotifyPos         FUN_02075124
#define G8Actor_StartAuraMode       FUN_0206fdc0
#define G8Actor_EndAuraMode         FUN_0206ffbc
#define PartyNet_HandleAuraPacket   FUN_0208cdbc

extern void *FUN_02085684(int actor_id);
extern int FUN_0203b41c(void *actor);
extern void FUN_02075124(void *actor, void *pos);
extern int FUN_0206fdc0(void *actor, VecFx32 *pos, int yaw, int mode);
extern void FUN_0206fe30(G8AuraModeActor *actor, const void *spawn_pos, u32 unused_arg, u32 mode);
extern void FUN_0206ffbc(void *actor);

/* FUN_02079cbc & FUN_02079b20: stage gate/warp gimmick state & radar */
typedef struct G8GateMeta {
    u8 pad_00[0x12];          /* +0x00..+0x11 */
    s8 gate_kind;             /* +0x12 */
} G8GateMeta;

typedef struct G8GateGimmick {
    void *vtable;             /* +0x00 */
    G8GateMeta *meta;         /* +0x04 */
    u8 pad_08[0x26];          /* +0x08..+0x2d */
    u8 active_state;          /* +0x2e */
    u8 pad_2f[5];             /* +0x2f..+0x33 */
    u8 *status_byte_ptr;      /* +0x34 */
    u32 flags;                /* +0x38 */
    s32 lock_handle;          /* +0x3c */
    u8 pad_40[4];             /* +0x40..+0x43 */
    s32 cooldown;             /* +0x44 */
} G8GateGimmick;

typedef struct G8GlobalEventMgr {
    u32 field_00;             /* +0x00 */
    u32 field_04;             /* +0x04 */
    s32 current_event_id;     /* +0x08 */
} G8GlobalEventMgr;

#define G8StageFlag_Check           FUN_02078b6c
#define G8LockHandle_IsOpen         FUN_02030700
#define G8Gate_IsUnlocked           FUN_0207a050
#define G8Gate_IsInteractable       FUN_0207a0a0
#define G8QuestCond_Check           FUN_020bbf6c
#define G8GlobalEventMgr_Get        FUN_02072af0
#define G8GlobalEventMgr_Test       FUN_02072c20
#define G8NetMode_IsHost            FUN_02084ce8
#define G8Gate_NeedsSync            FUN_02079c48
#define G8StageObj_GetNetId         FUN_02030da8
#define G8GateSyncPkt_Init          FUN_02079c14
#define G8Gate_UpdateAnim           FUN_02079c7c
#define G8BossHud_ClearRadarIcon    FUN_0212a980
#define G8BossHud_SetRadarPos       FUN_0212a3cc
#define G8StageObj_GetPos           FUN_020302e8
#define G8StageObj_BaseTick         FUN_0203041c
#define GateGimmick_QueryCondition  FUN_02079cbc
#define GateGimmick_TickAndRadar    FUN_02079b20

extern int FUN_02078b6c(int flag_id);
extern int FUN_02030700(int handle);
extern int FUN_0207a050(void *gate);
extern int FUN_0207a0a0(void *gate);
extern int FUN_020bbf6c(int cond_id);
extern G8GlobalEventMgr *FUN_02072af0(void);
extern int FUN_02072c20(void *mgr, int evt_id, int mode);
extern int FUN_02084ce8(void *net_mode);
extern int FUN_02079c48(void *gate);
extern void FUN_02030da8(void *out_id, void *obj);
extern void FUN_02079c14(void *pkt, void *net_id, int mode);
extern void FUN_02079c7c(void *gate);
extern void FUN_0212a980(void *hud, int icon_id);
extern void FUN_0212a3cc(void *hud, int x, int z, int icon_id, int flags);
extern void FUN_020302e8(VecFx32 *out_pos, void *obj);
extern void FUN_0203041c(void *obj);

/* FUN_02086bd8: nearest actor finder across party + enemies */
typedef struct G8EnemyActorPos {
    u8 pad_00[56];            /* +0x00..+0x37 */
    VecFx32 pos;              /* +0x38..+0x43 */
} G8EnemyActorPos;

#define g_G8EnemySpawnMgr           UNK_0210e24c
#define g_G8ActorRoster             UNK_02108cf4
#define G8EnemyMgr_GetStartId       FUN_02051bd4
#define G8EnemyMgr_GetCount         FUN_02051c10
#define G8Roster_GetEnemyObj        FUN_020352c0
#define FieldActor_FindNearestOther FUN_02086bd8

extern void *UNK_0210e24c;
extern void *UNK_02108cf4;
extern int FUN_02051bd4(void *mgr, int group);
extern int FUN_02051c10(void *mgr);
extern G8EnemyActorPos *FUN_020352c0(void *handle);

/* FUN_020a0ea0 & FUN_020a0d10: player save achievement/stats sync */
typedef struct G8SaveTitleSub {
    u32 max_meseta;           /* +0x00 (offset +0x644 in stats) */
    u16 title_flags;          /* +0x04 */
    u8 pad_06[0x1e];          /* +0x06..+0x23 */
    u8 item_catalog[0xc8];    /* +0x24..+0xeb */
    u8 attr_records[0x10];    /* +0xec..+0xfb */
    u8 pad_fc[0x88];          /* +0xfc..+0x183 */
    u8 clear_mask;            /* +0x184 */
} G8SaveTitleSub;

typedef struct G8SaveStatsBlock {
    u8 pad_00[0x640];         /* +0x000..+0x63f */
    u32 extra_meseta;         /* +0x640 */
    G8SaveTitleSub title_sub; /* +0x644 */
} G8SaveStatsBlock;

typedef struct G8InventoryTable {
    u8 pad_00[8];             /* +0x00..+0x07 */
    s16 item_count;           /* +0x08 */
} G8InventoryTable;

typedef struct G8InventoryItemRaw {
    u8 item_group;            /* +0x00 */
    u8 item_sub;              /* +0x01 */
    u8 item_flags;            /* +0x02 */
    u8 item_tier;             /* +0x03 */
    s32 word_04;              /* +0x04 */
    s32 word_08;              /* +0x08 */
    s32 word_0c;              /* +0x0c */
} G8InventoryItemRaw;

typedef struct G8FieldObj76 {
    u8 pad_00[0x76];          /* +0x00..+0x75 */
    u8 multiplier;            /* +0x76 */
} G8FieldObj76;

typedef struct G8FieldObj45 {
    u8 pad_00[0x45];          /* +0x00..+0x44 */
    u8 factor;                /* +0x45 */
} G8FieldObj45;

typedef struct G8FieldObj04 {
    u32 field_00;             /* +0x00 */
    u8 product;               /* +0x04 */
} G8FieldObj04;

#define G8_INV_TABLE_OF(save)       ((G8InventoryTable *)((u8 *)(save) + 0x10))
#define G8_SAVE_TITLE_SUB(stats)    ((G8SaveTitleSub *)((u8 *)(stats) + 0x644))

#define g_G8AchievementPending      DAT_0211a658
#define g_G8FieldObj76              DAT_0211a624
#define g_G8FieldObj45              DAT_0211a50c
#define g_G8FieldObj04              DAT_0211a61c
#define g_G8QuestClearIds           DAT_020f4c34
#define g_G8DifficultyTable         DAT_0211a3c4
#define G8SaveStats_ResetCounters   FUN_020a0e1c
#define G8NetMode_IsMultiplayer     FUN_02084bf8
#define G8Party_GetMemberCount      FUN_02085438
#define G8SaveMgr_GetStats          FUN_0208724c
#define G8Session_GetQuestClearId   FUN_0206d3dc
#define G8SaveStats_RecordAreaClear FUN_020a1234
#define G8Item_CheckCategory        FUN_0203a820
#define G8SaveCatalog_RegisterItem  FUN_020a12a4
#define G8SaveStats_RecordAttrMax   FUN_020a145c
#define SaveStats_SyncQuestClear    FUN_020a0ea0
#define SaveStats_SyncInventoryRecs FUN_020a0d10

extern int DAT_0211a658;
extern G8FieldObj76 *DAT_0211a624;
extern G8FieldObj45 *DAT_0211a50c;
extern G8FieldObj04 *DAT_0211a61c;
extern int DAT_020f4c34[];
extern s8 DAT_0211a3c4[];
extern void FUN_020a0e1c(void);
extern int FUN_02084bf8(void *net_mode);
extern int FUN_02085438(void);
extern G8SaveStatsBlock *FUN_0208724c(void *save_mgr);
extern int FUN_0206d3dc(void *state_words, int *out_quest_id);
extern void FUN_020a1234(int area_idx, int difficulty);
extern int FUN_0203a820(void *item, int category);
extern void FUN_020a12a4(void *catalog, void *item);
extern void FUN_020a145c(void *attr_records, int stat_id, int value);

/* FUN_02099a80: shop/NPC weapon slot item generator */
typedef struct G8SessionDesc5 {
    s32 w[5];
} G8SessionDesc5;
typedef volatile G8SessionDesc5 G8VolSessionDesc5;

typedef struct G8GeneratedItem {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    union {
        u32 u_val;
        s32 s_val;
    } attr_lo;
    u32 attr_hi;
} G8GeneratedItem;

typedef struct G8ItemParamRow {
    u8 pad_00[5];             /* +0x00..+0x04 */
    u8 elem_packed;           /* +0x05 */
    u8 pad_06[2];             /* +0x06..+0x07 */
    u16 bits_lo : 6;
    u16 tier_nibble : 4;
    u16 bits_hi : 6;
} G8ItemParamRow;

typedef struct G8ItemTableOwner {
    u8 pad_00[28];            /* +0x00..+0x1b */
    u32 *entry_table;         /* +0x1c (28) */
} G8ItemTableOwner;

#define G8Item_CopyFromCode         FUN_02045990
#define G8ItemParam_Lookup          FUN_02084568
#define ItemTable_BuildSlotItem     FUN_02099a80

extern void FUN_02045990(void *dst_item, void *src_code);
extern G8ItemParamRow *FUN_02084568(void *item);

/* FUN_020b1d10: player buff applier with weapon grind scaling */
typedef struct G8BuffParamTable {
    u8 pad_00[0x6a];          /* +0x00..+0x69 */
    u8 base_secs;             /* +0x6a */
    u8 grind_bonus_secs;      /* +0x6b */
    u8 resist_a[4];           /* +0x6c..+0x6f */
    u8 resist_b[4];           /* +0x70..+0x73 */
    u8 resist_c[4];           /* +0x74..+0x77 */
    u8 resist_d[4];           /* +0x78..+0x7b */
} G8BuffParamTable;

typedef struct G8SkillModelBankExt {
    u8 pad_00[0x4c0];         /* +0x000..+0x4bf */
    G8BuffParamTable *buff_params; /* +0x4c0 */
} G8SkillModelBankExt;

typedef struct G8BuffWeaponInfo {
    s32 word_00;
    s32 word_04;
    s32 word_08;
    s32 word_0c;
} G8BuffWeaponInfo;

typedef struct G8BuffRequest {
    s32 vtable;
    u8 resist[4];
} G8BuffRequest;

#define G8_SKILL_BANK_EXT(p)        ((G8SkillModelBankExt *)(p))
#define G8Party_GetMemberKind       FUN_020855bc
#define G8Actor_GetBuffTargetId     FUN_0203b844
#define G8BuffReq_Init              FUN_0208deb4
#define G8BuffReq_Apply             FUN_0208dd10
#define G8BuffReq_Finish            FUN_0208dec0
#define PlayerBuff_ApplyByActorId   FUN_020b1d10

extern int FUN_020855bc(int actor_id);
extern int FUN_0203b844(void *actor);
extern void FUN_0208deb4(void *req);
extern void FUN_0208dd10(void *req, int target_id, void *resist, int duration, int level);
extern void FUN_0208dec0(void *req);

/* FUN_0207f690: status ailment DoT & buff timer tick */
typedef struct G8AilmentSubTimer {
    fx32 remaining;           /* +0x00 */
    s32 active;               /* +0x04 */
} G8AilmentSubTimer;

typedef struct G8StatusAilmentCtrl {
    s32 owner_slot;           /* +0x00 */
    s32 ailment_kind;         /* +0x04 (-1 = none) */
    fx32 tick_timer;          /* +0x08 */
    fx32 total_timer;         /* +0x0c */
    s32 ailment_level;        /* +0x10 */
    G8AilmentSubTimer sub[2]; /* +0x14..+0x23 */
} G8StatusAilmentCtrl;

typedef struct G8DotDamageSource {
    s32 attacker_slot;        /* +0x00 */
    s32 owner_slot;           /* +0x04 */
    s8 flag_08;               /* +0x08 */
    s8 flag_09;               /* +0x09 */
    s8 damage_kind;           /* +0x0a */
    s8 flag_0b;               /* +0x0b */
} G8DotDamageSource;

#define G8Ailment_GetTickPeriod     FUN_0207f7a4
#define G8Actor_FindDamageTarget    FUN_0206e748
#define G8Ailment_GetTickDamage     FUN_0207f808
#define G8DamagePayload_Reset       FUN_020360cc
#define G8Ailment_ClearPrimary      FUN_0207f4d4
#define StatusAilment_TickTimers    FUN_0207f690

extern int FUN_0207f7a4(void *ctrl, int kind, int level);
extern void *FUN_0206e748(void *handle);
extern int FUN_0207f808(void *ctrl, int kind, int level);
extern void FUN_020360cc(void *payload);
extern void FUN_0207f4d4(void *primary_state);

/* FUN_0207d67c, FUN_0207a864, FUN_0207e32c: extended hazard trap controllers */
#define G8_PULL_ACTOR_FIRST         4
#define G8_PULL_ACTOR_LAST          515
#define G8_PULL_STEP_NUMER          409

typedef struct G8HazardTrapExt {
    u8 pad_00[48];            /* +0x00..+0x2f */
    void *component;          /* +0x30 (48) */
    u8 pad_34[40];            /* +0x34..+0x5b */
    VecFx32 pos;              /* +0x5c..+0x67 (92..103) */
    u16 move_angle;           /* +0x68 (104) */
    u8 pad_6a[122];           /* +0x6a..+0xe3 */
    s32 owner_tag;            /* +0xe4 (228) */
    s32 shape_id;             /* +0xe8 (232) */
    u8 pad_ec[20];            /* +0xec..+0xff */
    s32 range_val;            /* +0x100 (256) */
    u8 pad_104[20];           /* +0x104..+0x117 */
    s32 radius_tier;          /* +0x118 (280) */
    u8 pad_11c[4];            /* +0x11c..+0x11f */
    u8 bounds_buf[12];        /* +0x120..+0x12b (288..299) */
    s32 bounds_radius;        /* +0x12c (300) */
    u8 pad_130[72];           /* +0x130..+0x177 */
    s32 col_handle;           /* +0x178 (376) */
    s32 tick_counter;         /* +0x17c (380) */
    s32 emit_period;          /* +0x180 (384) */
    s32 hook_bound;           /* +0x184 (388) */
    u16 has_hook_flag;        /* +0x188 (392) */
} G8HazardTrapExt;

#define G8_AS_HAZARD_TRAP(p)        ((G8HazardTrapExt *)(p))
#define G8_AS_CONTAINER_OBJ(p)      ((G8ContainerObj *)(p))
#define G8_AS_ARRIVAL_RAW(p)        ((G8ArrivalActorRaw *)(p))
#define G8_AS_INV_ITEM_RAW(p)       ((G8InventoryItemRaw *)(p))
#define G8_PICKUP_HEAD4(item)       (*(G8PickupHead4 *)&(item))
#define G8_IN_RANGE_U8_S8(v, lo, span) ((u8)(s8)((v) - (lo)) <= (span))
#define g_G8PullRadiusTable         UNK_020f2a6c
#define G8Sphere_ContainsPoint      FUN_0204e88c
#define G8Vec3_Add                  FUN_0203647c
#define G8EnemyActor_SetPos         FUN_02036384
#define G8Hazard_IsMovingActive     FUN_0204770c
#define G8Component_SetCallback     FUN_0206e728
#define G8Component_SetUserData     FUN_0206e738
#define G8HazardTrap_OnCallback     FUN_0207e42c
#define HazardTrap_PullActors       FUN_0207d67c
#define HazardTrap_TickEmitter      FUN_0207a864
#define HazardTrap_TickMover        FUN_0207e32c

extern int UNK_020f2a6c[];
extern int FUN_0204e88c(VecFx32 *center, VecFx32 *pt, int radius);
extern void FUN_0203647c(VecFx32 *out, VecFx32 *a, VecFx32 *b);
extern void FUN_02036384(void *actor, VecFx32 *pos);
extern int FUN_0204770c(void *trap);
extern void FUN_0206e728(void *comp, void (*cb)(void *));
extern void FUN_0206e738(void *comp, void *user_ctx);
extern void FUN_0207e42c(void *ctx);

/* FUN_0207ec98: randomized particle/effect attachment */
typedef struct G8ParticleSource {
    u8 pad_00[84];            /* +0x00..+0x53 */
    s32 source_kind;          /* +0x54 (84) */
} G8ParticleSource;

typedef struct G8ParticleObj {
    u8 pad_00[72];            /* +0x00..+0x47 */
    s32 duration;             /* +0x48 (72) */
    s32 unit_time;            /* +0x4c (76) */
    VecFx32 scale;            /* +0x50..+0x5b (80..91) */
    VecFx32 pos;              /* +0x5c..+0x67 (92..103) */
    u8 pad_68[156];           /* +0x68..+0x103 */
    s16 anim_speed;           /* +0x104 (260) */
} G8ParticleObj;

#define g_G8RngState                UNK_0211c844
#define G8Particle_InitFromSource   FUN_020473e8
#define G8Rng_NextRangeU32          FUN_0207b860
#define G8CameraSys_GetInstance     FUN_0204a580
#define G8CameraSys_GetAngles       FUN_0204a9bc
#define G8Mtx33_FromAngles          FUN_0205abac
#define G8Vec3_AddRotatedOffset     FUN_0204a954
#define ParticleObj_InitRandomized  FUN_0207ec98

extern char UNK_0211c844[];
extern void FUN_020473e8(void *dst, void *src, int flags);
extern u32 FUN_0207b860(void *rng, u32 limit);
extern void *FUN_0204a580(void);
extern void FUN_0204a9bc(void *cam_sys, s16 *out_yaw, s16 *out_pitch);
extern void FUN_0205abac(void *out_mtx, int yaw, int pitch);
extern void FUN_0204a954(void *out_pos, void *base_pos, void *mtx, void *offset);

/* FUN_0207441c: peer status cache refresh */
typedef struct G8PeerStatusCache {
    s32 status;               /* +0x00 */
    u8 name_buf[20];          /* +0x04..+0x17 */
    u8 payload_buf[16];       /* +0x18..+0x27 */
} G8PeerStatusCache;          /* 40 bytes */

typedef struct G8PeerQueryMgr {
    u8 pad_00[44];            /* +0x00..+0x2b */
    void *transport;          /* +0x2c (44) */
    u8 pad_30[16];            /* +0x30..+0x3f */
    s32 refresh_timer;        /* +0x40 (64) */
    s32 force_mode;           /* +0x44 (68) */
    G8PeerStatusCache cache;  /* +0x48..+0x6f (72..111) */
} G8PeerQueryMgr;

typedef struct G8PeerRecord {
    u8 pad_00[16];            /* +0x00..+0x0f */
    u8 name_buf[20];          /* +0x10..+0x23 */
} G8PeerRecord;

#define G8Lobby_IsPeerConnected     FUN_02073218
#define G8Lobby_GetPeerNetId        FUN_02074a08
#define G8Transport_QueryPeers      FUN_020bdef0
#define G8Transport_PollPeerResult  FUN_020bdf28
#define G8FriendList_GetPeerRecord  FUN_020c1138
#define PeerQueryMgr_ReadStatus     FUN_0207441c

extern int FUN_02073218(int slot_idx);
extern int FUN_02074a08(void *mgr, int slot_idx);
extern void FUN_020bdef0(void *xport, void *peer_ids, int count);
extern int FUN_020bdf28(void *xport, int *out_selected, void *out_payload);
extern G8PeerRecord *FUN_020c1138(int peer_id);

/* FUN_02096c94: NPC/AI ally brain constructor */
typedef struct G8AiPairByte {
    u8 a;
    u8 b;
} G8AiPairByte;

typedef struct G8AiAllyInput {
    s32 reserved_00;          /* +0x00 */
    s32 ally_id;              /* +0x04 */
} G8AiAllyInput;

typedef struct G8AiAllyBrain {
    s32 ally_id;              /* +0x00 */
    void *manager;            /* +0x04 */
    void *handle;             /* +0x08 */
    s32 target_id;            /* +0x0c */
    u8 slot_buf[8];           /* +0x10..+0x17 */
    fx32 engage_dist;         /* +0x18 */
    fx32 follow_dist;         /* +0x1c */
    G8AiPairByte cmd_pair;    /* +0x20..+0x21 */
    u8 pad_22[2];             /* +0x22..+0x23 */
    u8 sub_state[12];         /* +0x24..+0x2f */
    s32 state_30;             /* +0x30 */
    s32 state_34;             /* +0x34 */
    s32 state_38;             /* +0x38 */
    void *child_ctrl;         /* +0x3c */
    VecFx32 home_pos;         /* +0x40..+0x4b */
    s32 personality_roll;     /* +0x4c */
    u32 flags;                /* +0x50 */
} G8AiAllyBrain;

#define g_G8AiDefaultPair           DAT_020f4510
#define g_G8ZeroVec3                DAT_020fc958
#define g_G8ZeroVec3_Unk            UNK_020fc958
#define G8AiSub_Init                FUN_02096c64
#define G8AiChild_Init              FUN_02098e04
#define G8AiPresetDB_Get            FUN_02099444
#define G8AiPresetDB_GetPrimary     FUN_02099b68
#define G8AiPresetDB_GetSlot        FUN_02099c4c
#define G8AiActor_SetPrimary        FUN_020959d0
#define G8AiActor_SetSlot           FUN_020959e0
#define AiAllyBrain_Ctor            FUN_02096c94

extern const u8 DAT_020f4510[];
extern const VecFx32 DAT_020fc958;
extern VecFx32 UNK_020fc958;
extern void FUN_02096c64(void *sub);
extern void *FUN_02098e04(void *buf, int mode, void *owner);
extern void *FUN_02099444(void);
extern int FUN_02099b68(void *db, void *out_item, int ally_id);
extern int FUN_02099c4c(void *db, void *out_item, int ally_id, int slot_idx);
extern void FUN_020959d0(void *actor, void *item);
extern void FUN_020959e0(void *actor, void *item, int slot_idx);
#ifdef G8_USE_AI_GET_ACTOR_2ARG
extern void *FUN_02098558(void *mgr, int kind);
#else
extern void *FUN_02098558(void *handle);
#endif
#define G8AiHandle_GetActor         FUN_02098558

/* FUN_02084dac: party member slot registration (UNK_0211a52c) */
typedef struct G8PartyProfileSrc {
    u8 pad_00[56];            /* +0x00..+0x37 */
    u16 coord_x;              /* +0x38 (56) */
    u16 coord_y;              /* +0x3a (58) */
} G8PartyProfileSrc;

typedef struct G8PartyRegEntry {
    u8 profile_copy[100];     /* +0x00..+0x63 */
    u8 equip_a[16];           /* +0x64..+0x73 */
    u8 equip_b[16];           /* +0x74..+0x83 */
    s32 slot_id;              /* +0x84 */
    u8 pad_88[4];             /* +0x88..+0x8b */
    u8 sub_track[5];          /* +0x8c..+0x90 */
    s8 member_type;           /* +0x91 */
    u8 pad_92[2];             /* +0x92..+0x93 */
} G8PartyRegEntry;

typedef struct G8PartyRegStats {
    s16 coord_x;
    s16 coord_y;
    s16 reserved;
    s16 status;
} G8PartyRegStats;

typedef struct G8PartyRegMgr {
    s32 vtable;               /* +0x00 */
    G8PartyRegEntry entries[4]; /* +0x04..+0x253 */
    s32 local_slot;           /* +0x254 */
    s32 reserved_258;         /* +0x258 */
    s16 member_count;         /* +0x25c */
    s16 peak_count;           /* +0x25e */
    G8PartyRegStats stats[4]; /* +0x260..+0x27f */
} G8PartyRegMgr;

#define g_G8PartyRegMgr             UNK_0211a52c
#define G8Lobby_GetCurrentSlot      FUN_02073198
#define G8PartyProfile_Copy         FUN_020381f4
#define G8PartySubTrack_Reset       FUN_0207f418
#define PartyMgr_RegisterMember     FUN_02084dac

extern G8PartyRegMgr *UNK_0211a52c;
extern int FUN_02073198(void);
extern void FUN_020381f4(void *dst, void *src);
extern void FUN_0207f418(void *track);

/* FUN_020990b8: AI predictive lead-target solver */
typedef struct G8AiLeadOwner {
    u8 pad_00[8];             /* +0x00..+0x07 */
    s32 lead_param;           /* +0x08 */
    G8AiBrainCtx *brain;      /* +0x0c */
} G8AiLeadOwner;

typedef struct G8AiYawActor {
    u8 pad_00[192];           /* +0x00..+0xbf */
    u16 yaw;                  /* +0xc0 (192) */
} G8AiYawActor;

#define g_G8AiLeadInitFlag          UNK_0211a614
#define g_G8AiLeadScaleWrite        UNK_020fb368
#define g_G8AiLeadScaleRead         DAT_020fb368
#define g_G8TrigTable               UNK_020ed83c
#define G8Ai_GetTargetPosition      FUN_02098ee8
#define G8EnemyActor_GetForward     FUN_02036f7c
#define G8EnemyActor_GetSpeed       FUN_02036c34
#define G8Vec3_ScaleByFx            FUN_020991c0
#define G8AiRunner_SolveLeadPoint   FUN_020986f0
#define G8AiRunner_MoveToward       FUN_020987d0
#define G8AiRunner_StopMove         FUN_0209882c
#define AiCtrl_UpdateLeadTarget     FUN_020990b8

extern int UNK_0211a614;
extern int UNK_020fb368;
extern int DAT_020fb368;
extern s16 UNK_020ed83c[];
extern int FUN_02098ee8(void *ctrl, VecFx32 *out_pos);
extern void FUN_02036f7c(void *actor, VecFx32 *out_dir);
extern int FUN_02036c34(void *actor);
extern void FUN_020991c0(VecFx32 *vec, int *scale_ptr);
extern int FUN_020986f0(void *runner, VecFx32 *out_pt, void *param, VecFx32 *target, VecFx32 *vel);
extern void FUN_020987d0(void *runner, VecFx32 *pt);
extern void FUN_0209882c(void *runner);

/* FUN_02074e9c: stage effect resource spawner */
typedef struct G8StageFxOwner {
    u8 pad_00[20];            /* +0x00..+0x13 */
    s8 **area_id_ptr;         /* +0x14 (20) */
} G8StageFxOwner;

typedef struct G8SpawnedFxByte {
    u8 pad_00[252];           /* +0x00..+0xfb */
    s8 fx_layer;              /* +0xfc (252) */
} G8SpawnedFxByte;

#define G8_AS_STAGE_FX_OWNER(p)     ((G8StageFxOwner *)(p))
#define G8_AS_FX_BYTE(p)            ((G8SpawnedFxByte *)(p))
#define G8StageFx_FindFreeSlot      FUN_02074f94
#define G8StageOverlay_GetFxTable   FUN_0203ffe8
#define G8StageFx_BindSlot          FUN_02074fc4
#define StageFx_SpawnByResource     FUN_02074e9c

extern int FUN_02074f94(void *owner);
extern u16 *FUN_0203ffe8(void *overlay_ctx, int area_id, int res_idx);
extern int FUN_02074fc4(void *owner, void *fx, int slot_idx, int extra);

/* FUN_0207a25c: local player action palette broadcast */
typedef struct G8PaletteOwner {
    u8 pad_00[0xfc];          /* +0x00..+0xfb */
    s32 actor_id;             /* +0xfc */
} G8PaletteOwner;

typedef struct G8PaletteActor {
    u8 pad_00[0x110];         /* +0x00..+0x10f */
    u8 entry_count;           /* +0x110 */
} G8PaletteActor;

typedef struct G8PaletteSyncPacket {
    u8 pkt_type;              /* +0x00 */
    u8 b1;                    /* +0x01 */
    u8 group;                 /* +0x02 */
    u8 sub_id;                /* +0x03 */
    s32 actor_id;             /* +0x04 */
    s32 entries[5];           /* +0x08..+0x1b */
    u8 flags[5];              /* +0x1c..+0x20 */
} G8PaletteSyncPacket;

#define g_G8LocalPaletteOwner       DAT_02108d04
#define g_G8PaletteEntryIds         DAT_0211a448
#define g_G8PaletteEntryFlags       DAT_0211a498
#define G8Player_GetSubActor        FUN_020ac3b4
#define G8PaletteActor_QueryEntry   FUN_020525b8
#define PlayerPalette_Broadcast     FUN_0207a25c

extern G8PaletteOwner *DAT_02108d04;
extern int DAT_0211a448[4][5];
extern int DAT_0211a498[4][5];
extern G8PaletteActor *FUN_020ac3b4(void *owner, int slot);
extern int FUN_020525b8(void *actor, u8 idx, void *out_query);

/* FUN_020ae7d4: camera transition curve interpolator */
typedef struct G8CamPresetEntry {
    s32 target_dist;          /* +0x00 */
    u16 target_yaw;           /* +0x04 */
    u16 pad_06;               /* +0x06 */
    s32 duration;             /* +0x08 */
    s32 commit_mode;          /* +0x0c */
} G8CamPresetEntry;

#define g_G8CamPresetTable          DAT_020f54d4
#define G8Camera_LerpAngle          FUN_020ae960
#define G8Camera_TickDefault        FUN_0207137c
#define CameraCtrl_TickTransition   FUN_020ae7d4

extern G8CamPresetEntry DAT_020f54d4[];
extern u16 FUN_020ae960(void *cam, u16 start_yaw, u16 end_yaw, int t_fx);
extern void FUN_0207137c(void *cam);

/* FUN_02077370: stage interactable box/switch constructor */
typedef struct G8BoxMeta {
    u8 pad_00[18];            /* +0x00..+0x11 */
    s8 box_type;              /* +0x12 (18) */
} G8BoxMeta;

typedef struct G8BoxGimmick {
    void *vtable_primary;     /* +0x00 */
    G8BoxMeta *meta;          /* +0x04 */
    u8 pad_08[40];            /* +0x08..+0x2f */
    void *vtable_secondary;   /* +0x30 (48) */
    u8 pad_34[8];             /* +0x34..+0x3b */
    s32 state_3c;             /* +0x3c (60) */
    u8 pad_40[4];             /* +0x40..+0x43 */
    s32 *config_ptr;          /* +0x44 (68) */
    void *glow_fx;            /* +0x48 (72) */
    u8 sub_obj[24];           /* +0x4c..+0x63 (76..99) */
    s32 state_64;             /* +0x64 (100) */
} G8BoxGimmick;

typedef struct G8BoxFxFlags {
    u8 pad_00[228];           /* +0x00..+0xe3 */
    s32 flags;                /* +0xe4 (228) */
} G8BoxFxFlags;

#define G8_AS_BOX_FX_FLAGS(p)       ((G8BoxFxFlags *)(p))
#define G8_BOX_CONFIG_PTR(box)      (*(s32 **)(box)->meta)
#define g_G8BoxVtablePrimary        UNK_020fa1dc
#define g_G8BoxVtableSecondary      UNK_020fa204
#define g_G8BoxTypeParamTable       UNK_020f2894
#define G8Box_InitSubBase           FUN_02076574
#define G8Box_InitSubObj            FUN_0207734c
#define G8Box_IsAlreadyOpened       FUN_02077664
#define G8StageObj_SetMotion        FUN_020304b8
#define G8StageObj_StopMotion       FUN_020304d8
#define G8Box_ConfigureParam        FUN_02076c58
#define BoxGimmick_Ctor             FUN_02077370

extern char UNK_020fa1dc[];
extern char UNK_020fa204[];
extern s8 UNK_020f2894[];
extern void FUN_02076574(void *sub, int group_id, int mode);
extern void FUN_0207734c(void *sub_obj);
extern int FUN_02077664(void *box);
extern void FUN_020304b8(void *obj, VecFx32 *motion);
extern void FUN_020304d8(void *obj);
extern void FUN_02076c58(void *sub, int slot, int val);

/* FUN_020b40a4: field item pickup collector (UNK_0211aa74 / UNK_0211aaa4) */
#define G8_MAX_MESETA               99999999

typedef struct G8PickupItem16 {
    s32 a, b, c, d;
} G8PickupItem16;

typedef struct G8PickupHead4 {
    u8 bytes[4];
} G8PickupHead4;

typedef struct G8PickupDropObj {
    u32 reserved_00;          /* +0x00 */
    G8PickupItem16 item;      /* +0x04..+0x13 */
    G8HazardTrapExt *visual;  /* +0x14 (20) */
} G8PickupDropObj;

#define g_G8PickupTableHeader       UNK_0211aa74
#define g_G8PickupTableEntries      UNK_0211aaa4
#define G8Pickup_GetDropObj         FUN_020b4324
#define G8PickupMgr_Get             FUN_020b3d04
#define G8Item_GetMesetaValue       FUN_020849d4
#define G8Inventory_AddItem         FUN_020b028c
#define G8PickupMgr_RemoveDrop      FUN_020b41a0
#define G8StageFx_PlayAtPos         FUN_0204a8c4
#define LockOnState_CollectPickup   FUN_020b40a4

extern G8LockOnTableHeader UNK_0211aa74;
extern G8LockOnTableEntry UNK_0211aaa4[];
extern G8PickupDropObj *FUN_020b4324(void *state);
extern void *FUN_020b3d04(void);
extern int FUN_020849d4(void *item);
extern int FUN_020b028c(void *inv, void *item, int flags);
extern void FUN_020b41a0(void *mgr, int drop_id);
extern void FUN_0204a8c4(int a, int b, VecFx32 *pos, int c);

/* FUN_02076890 & FUN_02076a3c: breakable stage prop / container events */
typedef struct G8ContainerDropMeta {
    u8 pad_00[2];             /* +0x00..+0x01 */
    s8 drop_chance;           /* +0x02 */
} G8ContainerDropMeta;

typedef struct G8ContainerObj {
    void *vtable;             /* +0x00 */
    G8BoxMeta *meta;          /* +0x04 */
    u8 pad_08[36];            /* +0x08..+0x2b */
    u16 yaw;                  /* +0x2c (44) */
    u8 pad_2e[22];            /* +0x2e..+0x43 */
    G8ContainerDropMeta *drop_meta; /* +0x44 (68) */
    u8 *flag_ptr;             /* +0x48 (72) */
    u8 drop_slot_id;          /* +0x4c (76) */
    u8 pad_4d[39];            /* +0x4d..+0x73 */
    s32 col_id;               /* +0x74 (116) */
} G8ContainerObj;

typedef struct G8StageColComp {
    u8 pad_00[12];            /* +0x00..+0x0b */
    u8 shape_data[4];         /* +0x0c (12) */
} G8StageColComp;

#define g_G8PropFxResourceMgr       UNK_0210e240
#define G8Stage_IsSilentBreak       FUN_02033704
#define G8Sound_PlayPosSfx          FUN_02033658
#define G8Container_SpawnBreakFx    FUN_02076a3c
#define G8Container_MarkBroken      FUN_02076a18
#define G8StageObj_GetColComp       FUN_02030540
#define G8Col_BuildQuery            FUN_02044c84
#define G8ColMgr_GetInstance        FUN_02034b78
#define G8ColMgr_Register           FUN_020350d0
#define G8DropTable_RollItem        FUN_0209af98
#define G8StageObjReg_SpawnDrop     FUN_0204f4a0
#define G8PropFxRes_BuildKey        FUN_02050948
#define G8PropFxRes_Lookup          FUN_020508ec
#define ContainerObj_HandleEvent    FUN_02076890

extern void *UNK_0210e240;
extern int FUN_02033704(void);
extern void FUN_02033658(int bank, int sfx_id, VecFx32 *pos);
extern void FUN_02076a3c(void *container, VecFx32 *pos);
extern void FUN_02076a18(void *container);
extern G8StageColComp *FUN_02030540(void *obj);
extern int FUN_02044c84(void *out_query, void *shape_data, VecFx32 *pos, u16 yaw);
extern void *FUN_02034b78(void);
extern int FUN_020350d0(void *col_mgr, void *query);
extern int FUN_0209af98(int group_id, void *out_item);
extern void FUN_0204f4a0(void *reg, void *item, VecFx32 *pos, void *stage_key, int slot_id);
extern void FUN_02050948(void *out_key, void *res_mgr, int res_id, int flags);
extern u16 *FUN_020508ec(void *res_mgr, void *key);

/* FUN_0208c208: stage switch activation + net broadcast + burst effect */
typedef struct G8StageNetId4 {
    s8 a, b, c;
    u8 d;
} G8StageNetId4;

typedef struct G8StageSwitchObj {
    u8 pad_00[0x44];          /* +0x00..+0x43 */
    s32 switch_val;           /* +0x44 */
    s32 activated;            /* +0x48 */
} G8StageSwitchObj;

#define StageSwitch_Activate        FUN_0208c208

/* FUN_0209885c: AI action callback table dispatcher */
typedef void (*G8AiActionCallback)(void *actor, int unused_arg, int target_slot, int flags);

#define g_G8AiActionTables          DAT_020fb1e4
#define g_G8AiActionCounts          DAT_020f45c4
#define G8AiActor_PrepareCmd        FUN_02095880
#define AiRunner_DispatchAction     FUN_0209885c

extern G8AiActionCallback *DAT_020fb1e4[];
extern int DAT_020f45c4[];
extern void FUN_02095880(void *actor, s8 *cmd);

/* FUN_020ad974: player interact / pickup / field action handler */
#define g_G8FieldMenuCtrl           DAT_02108c68
#define G8InteractPrompt_Get        FUN_02077930
#define G8InteractPrompt_Consume    FUN_02077d50
#define G8InteractPrompt_Clear      FUN_02077cb0
#define G8StageObjReg_HasNearby     FUN_0204f464
#define G8StageObjReg_TriggerNearby FUN_0204f4d4
#define G8Pickup_HasTarget          FUN_020b491c
#define G8Player_TryAttackAction    FUN_020ac93c
#define G8FieldMenu_OpenMode        FUN_02033400
#define G8Player_TrySpecialInteract FUN_0208f2f8
#define PlayerActor_HandleInteract  FUN_020ad974

extern void *DAT_02108c68;
extern void *FUN_02077930(void);
extern int FUN_02077d50(void *prompt);
extern int FUN_02077cb0(void *prompt, int val);
extern int FUN_0204f464(void *reg);
extern void FUN_0204f4d4(void *reg);
extern int FUN_020b491c(void);
extern int FUN_020ac93c(void *actor, int a, int b);
extern void FUN_02033400(void *menu_ctrl, int mode);
extern int FUN_0208f2f8(void *actor);

/* FUN_0208db58: party arrival packet builder & local applier */
typedef struct G8ArrivalMemberIds {
    s8 ids[4];
} G8ArrivalMemberIds;

typedef struct G8ArrivalSendPacket {
    s32 header;               /* +0x00 */
    VecFx32 pos;              /* +0x04..+0x0f */
    u16 yaw;                  /* +0x10 */
    u16 mode;                 /* +0x12 */
    s32 leader_id;            /* +0x14 */
    G8ArrivalMemberIds members; /* +0x18..+0x1b */
} G8ArrivalSendPacket;

typedef struct G8ArrivalActorRaw {
    u8 pad_00[248];           /* +0x00..+0xf7 */
    s32 flags;                /* +0xf8 (248) */
    u8 pad_fc[71];            /* +0xfc..+0x142 */
    s8 arrival_mode;          /* +0x143 (323) */
    u8 pad_144[188];          /* +0x144..+0x1ff */
    s8 sync_countdown;        /* +0x200 (512) */
} G8ArrivalActorRaw;

#define G8Vec3_CopyFromPtr          FUN_02034680
#define PartyNet_SendAndApplyArrival FUN_0208db58

extern void FUN_02034680(VecFx32 *dst, VecFx32 *src);

/* =========================================================================
 * Wave 4: Minimap HUD, Boss Cameras, Rewards, Combat Popups, 3D GX & AI
 * ========================================================================= */

/* FUN_0209bb5c: revival/heal pad proximity trigger */
typedef struct G8RevivePadSnap {
    u32 align_00[4];          /* +0x00..+0x0f (4-byte aligned, 24 bytes total) */
    u8 pad_10[2];             /* +0x10..+0x11 */
    s8 pad_mode;              /* +0x12 */
    u8 pad_13[3];             /* +0x13..+0x15 */
    u8 zone_code;             /* +0x16 */
    u8 pad_17;                /* +0x17 */
} G8RevivePadSnap;            /* 24 bytes */

typedef struct G8RevivePadSub {
    u8 pad_00[0x18];          /* +0x00..+0x17 */
    s8 active_flag;           /* +0x18 */
} G8RevivePadSub;

typedef struct G8RevivePadObj {
    void *vtable;             /* +0x00 */
    G8RevivePadSnap *snap;    /* +0x04 */
    u8 pad_08[0x14];          /* +0x08..+0x1b */
    VecFx32 pos;              /* +0x1c..+0x27 */
    u8 pad_28[0x20];          /* +0x28..+0x47 */
    G8RevivePadSub *sub;      /* +0x48 */
} G8RevivePadObj;

typedef struct G8ReviveActorPos {
    u8 pad_00[0xb4];          /* +0x00..+0xb3 */
    VecFx32 pos;              /* +0xb4..+0xbf */
} G8ReviveActorPos;

typedef struct G8RevivePadPacket {
    s32 words[5];             /* +0x00..+0x13 */
    s32 group_id;             /* +0x14 */
    s16 pad_18;               /* +0x18 */
    s8 slot_idx;              /* +0x1a */
    s8 pad_1b;                /* +0x1b */
} G8RevivePadPacket;

#define G8_REVIVE_PAD_ZONE_BASE     0x25
#define G8_REVIVE_PAD_RANGE         0x4000
#define G8Actor_IsDowned            FUN_0203bf3c
#define G8Actor_TriggerRevive       FUN_02095508
#define G8RevivePkt_Init            FUN_0209b680
#define RevivePad_CheckParty        FUN_0209bb5c

extern int FUN_0203bf3c(void *actor);
extern void FUN_02095508(void *actor, int action_id);
extern void FUN_0209b680(void *pkt, void *net_id, int mode);

/* FUN_020b47c8: warp/drop beacon effect spawner */
#define G8_AS_BEACON_FX(p)          ((G8BeaconFxObj *)(p))
#define G8_AS_PALETTE_OWNER(p)      ((G8PaletteOwner *)(p))
#define g_G8BeaconPos               UNK_0211aa8c
#define g_G8BeaconStageKey          UNK_0211aa9e
#define G8BeaconFx_Release          FUN_020b48d8
#define G8StageKey_Equals           FUN_0207f45c
#define G8StageKey_Copy             FUN_02032838
#define PickupBeacon_Spawn          FUN_020b47c8

extern VecFx32 UNK_0211aa8c;
extern u8 UNK_0211aa9e[];
extern void FUN_020b48d8(void *fx);
extern int FUN_0207f45c(void *a, void *b);
extern void FUN_02032838(void *dst, void *src);

/* FUN_02078504: mission completion reward claim */
typedef struct G8MissionPendingSlot {
    u8 pad_00[8];             /* +0x00..+0x07 */
    s32 mission_id;           /* +0x08 */
    s8 area_mode;             /* +0x0c (12) */
    s8 difficulty;            /* +0x0d (13) */
    u8 pad_0e[6];             /* +0x0e..+0x13 */
    s32 active_flag;          /* +0x14 (20) */
} G8MissionPendingSlot;

typedef struct G8MissionProfileView {
    u8 pad_00[52];            /* +0x00..+0x33 */
    s32 meseta;               /* +0x34 (52) */
    u8 pad_38[3368 - 56];     /* +0x38..+0xd27 */
    G8MissionPendingSlot pending; /* +0xd28 (3368) */
    u8 pad_d3c[3404 - 3388 - 4]; /* +0xd3c..+0xd4b */
    u32 completed_bits[8];    /* +0xd4c (3404) */
} G8MissionProfileView;

typedef struct G8MissionRow {
    u8 pad_00[46];            /* +0x00..+0x2d */
    s16 clear_bit_id;         /* +0x2e (46) */
} G8MissionRow;

typedef struct G8MissionRewardItem {
    u8 opaque[12];
} G8MissionRewardItem;

typedef struct G8MissionRewardDesc {
    s32 meseta_reward;        /* +0x00 */
    G8MissionRewardItem *items; /* +0x04 */
    u8 item_count;            /* +0x08 */
} G8MissionRewardDesc;

#define G8_AS_MISSION_PROFILE(p)    ((G8MissionProfileView *)(p))
#define G8_PROFILE_STORY_RANK(p)    (*((u8 *)(p) + 0x56))
#define g_G8MissionClearBanner      DAT_0211a3b8
#define G8MissionDB_FindRow         FUN_02031cb8
#define G8MissionRow_GetReward      FUN_020942dc
#define G8RewardItem_Unpack         FUN_02094338
#define G8MissionBits_CanSet        FUN_02078620
#define G8MissionPending_Clear      FUN_020783b0
#define Mission_ClaimReward         FUN_02078504

extern s16 DAT_0211a3b8[];
extern G8MissionRow *FUN_02031cb8(void *flow, int mission_id, int area_mode);
extern G8MissionRewardDesc *FUN_020942dc(void *mission, int difficulty);
extern void FUN_02094338(void *dst_item, void *src_reward);
extern int FUN_02078620(void *bits, int bit_id);
extern void FUN_020783b0(void *slot);

/* FUN_0209c034: drop item element, attributes & tier roller */
#define g_G8ItemRollTable           DAT_020f474c
#define G8ItemRoll_PickElement      FUN_0209c160
#define G8ItemRoll_PickAttrMask     FUN_0209c21c
#define G8ItemRoll_PickAttrValue    FUN_0209c260
#define ItemGen_RollDropStats       FUN_0209c034

extern char DAT_020f474c[];
extern int FUN_0209c160(void *tbl, int *out_grade, int mode);
extern int FUN_0209c21c(void *tbl, int *out_mask);
extern int FUN_0209c260(void *tbl, int count, int mode);

/* FUN_0206eb28: combat actor attack state transition */
typedef struct G8AttackAnimActor {
    u8 pad_00[0xc0];          /* +0x00..+0xbf */
    u16 facing_yaw;           /* +0xc0 */
    u8 pad_c2[0x12];          /* +0xc2..+0xd3 */
    u32 chain_param;          /* +0xd4 */
    u8 pad_d8[0x20];          /* +0xd8..+0xf7 */
    u32 action_flags;         /* +0xf8 */
    u8 pad_fc[0x45];          /* +0xfc..+0x140 */
    u8 attack_flag;           /* +0x141 */
    u8 pad_142[0x3f];         /* +0x142..+0x180 */
    u8 sub_state;             /* +0x181 */
    u8 pad_182[0xbe];         /* +0x182..+0x23f */
    s32 actor_state;          /* +0x240 */
} G8AttackAnimActor;

#define G8Actor_PlayAnim            FUN_02039108
#define G8Actor_SpawnActionFx       FUN_0203b8ec
#define G8Actor_SetStateCallback    FUN_02039050
#define G8Actor_OnAttackTick        FUN_0206ec38
#define FieldUnit_BeginAttackState  FUN_0206eb28

extern int FUN_02039108(void *actor, int anim_id, u32 param, int blend);
extern void *FUN_0203b8ec(void *actor, int fx_id, int flags);
extern void FUN_02039050(void *actor, void (*cb)(void));
extern void FUN_0206ec38(void);

/* FUN_020a0768: animated cutscene camera updater */
#define G8AnimCtrl_IsPlaying        FUN_0204243c
#define G8AnimCtrl_GetNodeMatrices  FUN_0204260c
#define G8Vec3_RotateYaw            FUN_020bbfbc
#define G8Camera_CommitLookAt       FUN_02040744
#define CutsceneCam_UpdateFromAnim  FUN_020a0768

extern int FUN_0204243c(void *anim_ctrl, int track);
extern int FUN_0204260c(void *anim_ctrl, int node_idx, MtxFx43 *out_m43, MtxFx33 *out_m33);
extern void FUN_020bbfbc(VecFx32 *vec, u16 yaw);
extern void FUN_02040744(void *cam);

/* FUN_02072e10: network event dispatch registry builder */
typedef struct G8NetEventStaticEntry {
    s16 category;             /* +0x00 */
    s16 index;                /* +0x02 */
    s32 handler;              /* +0x04 */
} G8NetEventStaticEntry;

typedef G8NetEventStaticEntry *volatile G8VolEventTablePtr;

typedef struct G8NetEventRegBuild {
    G8NetEventStaticEntry **storage; /* +0x00 */
    s32 total_count;          /* +0x04 */
    G8NetEventStaticEntry **groups[16]; /* +0x08..+0x47 */
    u8 counts[16];            /* +0x48..+0x57 */
} G8NetEventRegBuild;

#define g_G8NetEventRegBuild        UNK_0211a210
#define g_G8NetSubBufA              UNK_0211a214
#define g_G8NetSubBufB              UNK_0211a23c
#define g_G8NetStaticTables         UNK_020f9b50
#define G8NetSubA_Init              FUN_02072f2c
#define G8NetSubB_Init              FUN_02072f74
#define G8NetEventReg_Clear         FUN_02072f94
#define G8Crt_MemSet                FUN_02001540
#define G8Mem_NewArray              FUN_020ba8a0
#define NetEventReg_InitGlobal      FUN_02072e10

extern G8NetEventRegBuild *UNK_0211a210;
extern char UNK_0211a214[];
extern char UNK_0211a23c[];
extern G8VolEventTablePtr UNK_020f9b50[];
extern void FUN_02072f2c(void *buf);
extern void FUN_02072f74(void *buf);
extern void FUN_02072f94(void *reg);
extern void FUN_02001540(void *dst, int val, int size);
extern void *FUN_020ba8a0(int size);

/* FUN_020965cc: NPC ally party recruitment */
typedef struct G8NpcProfileBuf {
    s32 head_a[4];            /* +0x00..+0x0f */
    s32 head_b[5];            /* +0x10..+0x23 */
    s32 info_c[2];            /* +0x24..+0x2b */
    s32 body_d[14];           /* +0x2c..+0x63 (total 100B) */
} G8NpcProfileBuf;

typedef struct G8NpcSlotLink {
    s32 party_slot;           /* +0x00 */
    s32 npc_id;               /* +0x04 */
} G8NpcSlotLink;

typedef struct G8NpcRecruitMgr {
    s32 enabled;              /* +0x00 */
    s32 ally_count;           /* +0x04 */
    G8NpcSlotLink links[3];   /* +0x08..+0x1f */
    u8 pad_20[6];             /* +0x20..+0x25 */
    u16 guest_mask;           /* +0x26 (38) */
    s16 preset_vals[3];       /* +0x28..+0x2d (40..45) */
} G8NpcRecruitMgr;

typedef struct G8NpcAiRecord {
    s32 field_00;             /* +0x00 */
    s16 field_04;             /* +0x04 */
    s16 preset_val;           /* +0x06 */
} G8NpcAiRecord;

#define G8_AS_PARTY_PROFILE_SRC(p)  ((G8PartyProfileSrc *)(p))
#define G8_ROLL_NPC_EQUIP(db, dst, id, slot) \
    ItemTable_BuildSlotItem((G8ItemTableOwner *)(db), (G8GeneratedItem *)(dst), (id), (slot))
#define g_G8NetModeState_Unk        UNK_0211a51c
#define G8NetMode_CanRecruitNpc     FUN_02084be8
#define G8NpcRecruit_FindById       FUN_0209685c
#define G8NpcDB_FillInfoC           FUN_02099978
#define G8NpcDB_FillProfileHead     FUN_0209999c
#define G8NpcDB_FillBodyD           FUN_020999ec
#define G8NpcDB_FillExtra           FUN_02099c90
#define G8NpcAiRecord_Read          FUN_0208652c
#define G8NpcAiRecord_Write         FUN_02086500
#define NpcRecruitMgr_AddAlly       FUN_020965cc

extern char UNK_0211a51c[];
extern int FUN_02084be8(void *net_mode);
extern int FUN_0209685c(void *mgr, int npc_id);
extern void FUN_02099978(void *db, void *dst, int npc_id);
extern void FUN_0209999c(void *db, void *dst, int npc_id);
extern void FUN_020999ec(void *db, void *dst, int npc_id);
extern void FUN_02099c90(void *db, void *dst, int npc_id);
extern void FUN_0208652c(void *rec, int party_slot);
extern void FUN_02086500(void *rec, int party_slot);

/* FUN_0206fa64, FUN_0206f93c, FUN_0206f810: player revive, KO & level-up popup/SFX */
typedef struct G8PopupSpawnReq {
    s32 kind;                 /* +0x00 */
    VecFx32 pos;              /* +0x04..+0x0f */
    s32 value;                /* +0x10 */
    s32 duration;             /* +0x14 */
    s32 extra[2];             /* +0x18..+0x1f */
} G8PopupSpawnReq;

#define G8Actor_ResetAnimPhase      FUN_020391a0
#define G8StageTimer_Schedule       FUN_02050018
#define G8PopupReq_Init             FUN_0206f558
#define G8PopupMgr_GetInstance      FUN_020718e0
#define G8PopupMgr_Push             FUN_020719d8
#define G8Sound_PlayGlobalSfx       FUN_0204a88c
#define G8Cutscene_IsActive         FUN_020a4354
#define G8Player_OnReviveTimer      FUN_02070760
#define G8Actor_ClearCombatBuffs    FUN_0203bfb4
#define G8Actor_ResetKnockback      FUN_0203c004
#define G8AnimCtrl_SetPosition      FUN_0203807c
#define G8Actor_PlayDeathAnim       FUN_02039140
#define G8Sound_LookupWeaponHit     FUN_020467e8
#define G8AudioPos_GetInstance      FUN_02090c20
#define G8AudioPos_ProjectScreen    FUN_02090f74
#define PlayerActor_Revive          FUN_0206fa64
#define PlayerActor_EnterDefeat     FUN_0206f93c
#define PlayerActor_TriggerBurstFx  FUN_0206f810

extern void FUN_020391a0(void *actor, int phase);
extern void FUN_02050018(int delay, void *cb, void *ctx, int flags);
extern void FUN_0206f558(void *req);
extern void *FUN_020718e0(void);
extern void FUN_020719d8(void *mgr, void *req);
extern void FUN_0204a88c(int bank, int sfx_id, int a, int b, int c);
extern int FUN_020a4354(void);
extern void FUN_02070760(void *actor);
extern void FUN_0203bfb4(void *actor);
extern void FUN_0203c004(void *actor);
extern void FUN_0203807c(void *anim_ctrl, fx32 x, fx32 y, fx32 z);
extern void FUN_02039140(void *actor, int anim_id, int param, int blend);
extern int FUN_020467e8(void *out_pair, int actor_id, void *wpn_box);
extern void *FUN_02090c20(void);
extern void FUN_02090f74(s16 *out_scr, void *audio_pos, VecFx32 *world_pos, int flags);

/* FUN_02098bc8: AI action runner state machine */
#define G8AiActor_IsActionQueued    FUN_02095a8c
#define G8Actor_IsAttacking         FUN_02038774
#define G8Actor_IsUsingSkill        FUN_0203b3f8
#define G8Actor_ResetMotionMode     FUN_020945e0

extern int FUN_02095a8c(void *actor);
extern int FUN_02038774(void *actor);
extern int FUN_0203b3f8(void *actor);
extern void FUN_020945e0(void *actor, int mode);

/* FUN_020a1e2c, FUN_020a23b4, FUN_020a1f50: dungeon minimap HUD renderer */
#define G8_MINIMAP_ROW_COUNT        5
#define G8_MINIMAP_TILE_STEP        73728
#define G8_MINIMAP_BASE_Y           1056768

typedef struct G8MinimapSpriteDesc {
    u16 sprite_id;            /* +0x00 */
    u16 angle;                /* +0x02 */
    u16 field_04;             /* +0x04 */
    u16 pad_06;               /* +0x06 */
    fx32 pos_x;               /* +0x08 */
    fx32 pos_y;               /* +0x0c */
} G8MinimapSpriteDesc;

typedef struct G8MinimapStateMgr {
    s8 room_count;            /* +0x00 */
    u8 pad_01[7];             /* +0x01..+0x07 */
    s32 is_boss_map;          /* +0x08 */
} G8MinimapStateMgr;

typedef struct G8MinimapRoomRec {
    s32 room_id;              /* +0x00 */
    u16 exit_angles[6];       /* +0x04..+0x0f */
    s8 exit_count;            /* +0x10 (16) */
} G8MinimapRoomRec;

typedef struct G8MinimapCellInfo {
    u8 pad_00[46];            /* +0x00..+0x2d */
    s8 grid_x;                /* +0x2e (46) */
    s8 grid_y;                /* +0x2f (47) */
} G8MinimapCellInfo;

typedef struct G8MinimapHudObj {
    u8 pad_00[40];            /* +0x00..+0x27 */
    s32 sprite_bank;          /* +0x28 (40) */
    u8 pad_2c[12];            /* +0x2c..+0x37 */
    s32 label_id;             /* +0x38 (56) */
} G8MinimapHudObj;

#define G8_MINIMAP_DESC_INIT(desc)  vec16_zero((VecFx16 *)(desc))
#define g_G8MinimapScrollRow        DAT_020fbde4
#define g_G8MinimapScrollRow_Unk    UNK_020fbde4
#define g_G8MinimapLabelPos         DAT_020f4cc8
#define g_G8MinimapPartyIcons       UNK_020f4cb6
#define g_G8MinimapPartyOffsets     UNK_020f4cbe
#define g_G8MinimapPartyBasePos     UNK_020f4ce8
#define g_G8MinimapEventBasePos     UNK_020f4cd0
#define g_G8MinimapArrowBaseA       UNK_020f4cd8
#define g_G8MinimapArrowBaseB       UNK_020f4ce0
#define g_G8DifficultyTable_Unk     UNK_0211a3c4
#define G8Minimap_GetState          FUN_020b77e4
#define G8Minimap_GetRoomRec        FUN_020b7798
#define G8StageSession_GetRoomCell  FUN_02032ca0
#define G8TextHud_GetInstance       FUN_02079114
#define G8Sprite_Draw2D             FUN_020c324c
#define G8Minimap_DecorateRoom      FUN_020a2674
#define G8TextHud_DrawLabel         FUN_02079160
#define G8Party_GetMemberState      FUN_020856f4
#define G8Minimap_CopyBasePos       FUN_0208971c
#define G8Minimap_ResetArrowDesc    FUN_02090b44
#define G8SoundBank_GetSpriteRes    FUN_020c2680
#define G8Sprite_DrawRotated2D      FUN_020c3388
#define MinimapHud_DrawRooms        FUN_020a1e2c
#define MinimapHud_DrawPartyAndEvt  FUN_020a23b4
#define MinimapHud_DrawCorridors    FUN_020a1f50

extern int DAT_020fbde4;
extern int UNK_020fbde4;
extern char DAT_020f4cc8[];
extern u16 UNK_020f4cb6[];
extern s8 UNK_020f4cbe[];
extern char UNK_020f4ce8[];
extern char UNK_020f4cd0[];
extern char UNK_020f4cd8[];
extern char UNK_020f4ce0[];
extern int UNK_0211a3c4[];
extern G8MinimapStateMgr *FUN_020b77e4(void);
extern G8MinimapRoomRec *FUN_020b7798(void *state, int idx);
extern G8MinimapCellInfo *FUN_02032ca0(void *session, int room_id);
extern void *FUN_02079114(void);
extern void FUN_020c324c(void *desc, int bank);
extern void FUN_020a2674(void *hud, void *cell, void *rec, void *desc, int row);
extern void FUN_02079160(void *text_hud, void *pos, int a, int b, int label_id, int c, int d, int e, int f);
extern s8 *FUN_020856f4(int actor_id);
extern void FUN_0208971c(void *out_xy, void *src_xy);
extern void FUN_02090b44(void *desc);
extern void *FUN_020c2680(void *mgr, int bank);
extern void FUN_020c3388(void *desc, void *sprite_res);

/* FUN_0207e6a4: projectile/hazard object initializer */
typedef struct G8HazardParam6 {
    u8 bytes[6];
} G8HazardParam6;

typedef struct G8HazardProjectile {
    u8 pad_00[72];            /* +0x00..+0x47 */
    s32 lifetime;             /* +0x48 (72) */
    s32 unit_time;            /* +0x4c (76) */
    VecFx32 scale;            /* +0x50..+0x5b (80..91) */
    VecFx32 pos;              /* +0x5c..+0x67 (92..103) */
    u16 pad_68;               /* +0x68 (104) */
    u16 base_yaw;             /* +0x6a (106) */
    u8 pad_6c[64];            /* +0x6c..+0xab */
    s32 render_layer;         /* +0xac (172) */
    u8 pad_b0[92];            /* +0xb0..+0x10b */
    s32 active_mode;          /* +0x10c (268) */
    s32 speed_divisor;        /* +0x110 (272) */
    s32 sub_id;               /* +0x114 (276) */
    s32 tier_kind;            /* +0x118 (280) */
    u16 pitch_angle;          /* +0x11c (284) */
    u16 yaw_angle;            /* +0x11e (286) */
    u8 pad_120[92];           /* +0x120..+0x17b */
    s32 state_17c;            /* +0x17c (380) */
    s32 launch_speed;         /* +0x180 (384) */
} G8HazardProjectile;

#define g_G8ProjSpeedBase           DAT_020f2bbc
#define g_G8ProjSpeedRange          DAT_020f2bc8
#define g_G8ProjPitchSpread         DAT_020f2a16
#define g_G8ProjYawSpread           DAT_020f2a1c
#define g_G8RngState_Dat            DAT_0211c844
#define G8HazardProj_BaseInit       FUN_0207a514
#define G8HazardProj_LookupParam    FUN_0207a3f4
#define HazardProj_InitSpread       FUN_0207e6a4

extern int DAT_020f2bbc[];
extern int DAT_020f2bc8[];
extern u16 DAT_020f2a16[];
extern u16 DAT_020f2a1c[];
extern char DAT_0211c844[];
extern void FUN_0207a514(void *proj, void *src, int n, int a, int b);
extern void FUN_0207a3f4(void *out_param, int a, int sub_id, int b);

/* FUN_020994ac: NPC/AI database ZARC loader */
typedef struct G8NpcDbConfig {
    s32 field_00;
    s32 field_04;
    s32 field_08;
    s32 field_0c;
    const char *zarc_path;    /* +0x10 */
} G8NpcDbConfig;

typedef struct G8NpcDatabase {
    void *heap;               /* +0x00 */
    void *raw_0;              /* +0x04 */
    void *tbl_0;              /* +0x08 */
    void *raw_3;              /* +0x0c */
    void *tbl_3;              /* +0x10 */
    void *raw_4;              /* +0x14 */
    void *tbl_4;              /* +0x18 */
    void *field_1c;           /* +0x1c */
    void *field_20;           /* +0x20 */
    s32 story_rank;           /* +0x24 ([9]) */
    s32 extra_buf[5];         /* +0x28..+0x3b ([10..14]) */
    s32 field_3c;             /* +0x3c ([15]) */
    s32 field_40;             /* +0x40 ([16]) */
    s32 field_44;             /* +0x44 ([17]) */
} G8NpcDatabase;

#define g_G8NpcDbConfig             DAT_020f4640
#define G8SubHeap_Init              FUN_020c133c
#define G8SaveMgr_HasLoadedProfile  FUN_02087138
#define G8NpcDb_LoadRankTables      FUN_02099620
#define G8SubHeap_AllocAligned      FUN_020c13c8
#define G8NpcDb_BuildIndex          FUN_020997b8
#define G8NpcDb_Finalize            FUN_02099920
#define NpcDatabase_Ctor            FUN_020994ac

extern G8NpcDbConfig DAT_020f4640;
extern void *FUN_020c133c(void *buf, int size);
extern int FUN_02087138(void *save_mgr);
extern void FUN_02099620(void *db, void *zarc, int rank);
extern void *FUN_020c13c8(void *heap, int size, int align);
extern void FUN_020997b8(void *db, int rank);
extern void FUN_02099920(void *db);

/* FUN_020836bc, FUN_02083ad4, FUN_02084090: boss camera controllers */
typedef struct G8BossCamTargetActor {
    u8 pad_00[56];            /* +0x00..+0x37 */
    VecFx32 pos;              /* +0x38..+0x43 (56..67) */
    u16 yaw;                  /* +0x44 (68) */
    u8 pad_46[166];           /* +0x46..+0xeb */
    s32 cam_flags;            /* +0xec (236) */
} G8BossCamTargetActor;

typedef struct G8BossIntroOut {
    s32 lerp_timer;           /* +0x00 (+0x138) */
    VecFx32 start_eye;        /* +0x04 (+0x13c) */
    VecFx32 start_look;       /* +0x10 (+0x148) */
    VecFx32 end_eye;          /* +0x1c (+0x154) */
    VecFx32 end_look;         /* +0x28 (+0x160) */
} G8BossIntroOut;

typedef struct G8BossCamZoomState {
    s32 zoom_mode;            /* +0x00 (+0x16c) */
    s32 zoom_progress;        /* +0x04 (+0x170) */
    s32 zoom_start_dist;      /* +0x08 (+0x174) */
    u16 zoom_start_pitch;     /* +0x0c (+0x178) */
} G8BossCamZoomState;

typedef struct G8BossIntroCam {
    u8 pad_00[24];            /* +0x00..+0x17 */
    VecFx32 cur_eye;          /* +0x18..+0x23 (24..35) */
    VecFx32 cur_look;         /* +0x24..+0x2f (36..47) */
    u8 pad_30[76];            /* +0x30..+0x7b */
    s32 cam_dist;             /* +0x7c (124) */
    u16 cam_pitch;            /* +0x80 (128) */
    u8 pad_82[182];           /* +0x82..+0x137 */
    G8BossIntroOut out;       /* +0x138..+0x16b (312..363) */
    G8BossCamZoomState zoom;  /* +0x16c..+0x17b (364..379) */
} G8BossIntroCam;

typedef struct G8LocalPlayerPos {
    u8 pad_00[156];           /* +0x00..+0x9b */
    VecFx32 pos;              /* +0x9c..+0xa7 (156) */
} G8LocalPlayerPos;

#define g_G8MaxDistance_Unk         UNK_020fc988
#define g_G8LocalPlayerPos          UNK_02108d04
#define g_G8BossCamModeMap          DAT_020f2f2c
#define g_G8BossCamLerpInit         UNK_0211a4ec
#define g_G8BossCamLerpStep         UNK_020fa750
#define G8BossCam_GetTarget         FUN_020837e8
#define G8BossTarget_GetPhase       FUN_02198340
#define G8BossTarget_NeedsShake     FUN_02198354
#define G8Vec3_AddInPlace           FUN_02036848
#define G8Vec3_ScaleFixed           FUN_02083a70
#define BossCam_TickStateMachine    FUN_020836bc
#define BossCam_ComputeIntroPose    FUN_02083ad4
#define BossCam_TickZoomLerp        FUN_02084090

extern int UNK_020fc988;
extern G8LocalPlayerPos *UNK_02108d04;
extern int DAT_020f2f2c[];
extern int UNK_0211a4ec[];
extern int UNK_020fa750[];
extern G8BossCamTargetActor *FUN_020837e8(void *cam);
extern int FUN_02198340(void *target);
extern int FUN_02198354(void *target);
extern void FUN_02036848(VecFx32 *dst, VecFx32 *delta);
extern void FUN_02083a70(VecFx32 *vec, int scale);

/* FUN_0208d0f0: party buff/heal sync packet applier */
typedef struct G8PartyBuffStatsSnap {
    s32 words[0x21];          /* +0x00..+0x83 (inline ldm/stm copy, 0x21 words) */
} G8PartyBuffStatsSnap;

#define G8_BUFF_SNAP_STAT_7C(s)     (*(u16 *)((u8 *)&(s) + 0x7c))
#define G8_BUFF_SNAP_STAT_80(s)     (*(u8 *)((u8 *)&(s) + 0x80))

typedef struct G8LocalPlayerBuffView {
    u8 pad_00[0xfc];          /* +0x00..+0xfb */
    s32 actor_id;             /* +0xfc */
    u8 pad_100[0xc94];        /* +0x100..+0xd93 */
    G8PartyBuffStatsSnap snap; /* +0xd94 */
} G8LocalPlayerBuffView;

typedef struct G8PartyBuffNetPkt {
    u8 header[4];             /* +0x00..+0x03 */
    s8 target_ids[4];         /* +0x04..+0x07 */
    s16 power_val;            /* +0x08 */
    s16 effect_mode;          /* +0x0a */
} G8PartyBuffNetPkt;

#define G8_AS_LOCAL_BUFF_VIEW(p)    ((G8LocalPlayerBuffView *)(p))
#define G8Actor_ApplyBuffA          FUN_0203bb68
#define G8Actor_ApplyBuffB          FUN_0203bb88
#define G8Actor_ApplyBuffC          FUN_0203bb14
#define G8Actor_ApplyBuffD          FUN_0203bbac
#define PartyNet_ApplyBuffPacket    FUN_0208d0f0

extern void FUN_0203bb68(void *actor, s16 power);
extern void FUN_0203bb88(void *actor, u8 stat_a, s16 power);
extern void FUN_0203bb14(void *actor, u16 stat_b, s16 power);
extern void FUN_0203bbac(void *actor, s16 power);

/* FUN_0208e514: room portal marker geometry builder */
typedef struct G8Point2D {
    s32 x;
    s32 y;
} G8Point2D;

typedef struct G8PortalPointTable {
    G8Point2D *a[4];
    G8Point2D *b[4];
} G8PortalPointTable;

typedef struct G8PortalEntry {
    char *meta_bytes;         /* +0x00 */
    s32 pos_x;                /* +0x04 */
    s32 pos_y;                /* +0x08 */
    s32 pos_z;                /* +0x0c */
    u16 yaw;                  /* +0x10 (16) */
    s8 pad_12;                /* +0x12 (18) */
    s8 pad_13;                /* +0x13 (19) */
    s8 portal_kind;           /* +0x14 (20) */
    s8 portal_state;          /* +0x15 (21) */
    s8 portal_flags;          /* +0x16 (22) */
    s8 pad_17;                /* +0x17 (23) */
} G8PortalEntry;              /* 24 bytes */

typedef struct G8PortalTable {
    u32 reserved_00;          /* +0x00 */
    u32 capacity;             /* +0x04 */
    u32 reserved_08;          /* +0x08 */
    G8PortalEntry *entries;   /* +0x0c (12) */
    char *meta_pool;          /* +0x10 (16) */
} G8PortalTable;

#define G8_FX32_MUL_ROUND(a, b)     ((s32)(((s64)(a) * (b) + FX32_HALF) >> FX32_SHIFT))
#define g_G8PortalDistTable         DAT_020f4238
#define g_G8PortalKindTable         DAT_020f4244
#define PortalTable_ConfigureEntry  FUN_0208e514

extern int DAT_020f4238[];
extern int DAT_020f4244[];

/* FUN_0208f09c: combo/palette action command dispatcher */
typedef int (*G8CombatActionHandler)(void *actor, s8 slot_idx, int param_a, int param_b);

typedef struct G8ActionDispatchActor {
    u8 pad_00[0xf8];          /* +0x00..+0xf7 */
    u32 action_flags;         /* +0xf8 */
    u8 pad_fc[0x85];          /* +0xfc..+0x180 */
    u8 sub_state;             /* +0x181 */
    u8 pad_182[0x7b];         /* +0x182..+0x1fc */
    u8 combo_flag_a;          /* +0x1fd */
    u8 combo_flag_b;          /* +0x1fe */
    u8 pad_1ff[0x55];         /* +0x1ff..+0x253 */
    u16 queued_cmd;           /* +0x254 */
    u16 pad_256;              /* +0x256 */
    u8 input_hist[4];         /* +0x258..+0x25b */
    u8 pad_25c[0x38];         /* +0x25c..+0x293 */
    void *charge_fx;          /* +0x294 */
} G8ActionDispatchActor;

#define G8_AS_ACTION_DISPATCH(p)    ((G8ActionDispatchActor *)(p))
#define g_G8CombatActionTable       DAT_020f4340
#define G8PaletteActor_GetSlotData  FUN_02052630
#define G8ChargeFx_SetMode          FUN_02049138
#define G8ChargeFx_Reset            FUN_02049228
#define G8Input_IsHeld              FUN_020bbfa8

extern G8CombatActionHandler DAT_020f4340[];
extern s32 *FUN_02052630(void *sub_actor, int idx);
extern void FUN_02049138(void *fx, int mode);
extern void FUN_02049228(void *fx);
extern int FUN_020bbfa8(int mask);

/* FUN_020910bc: BGM track & sequence router */
typedef struct G8BgmRequest {
    s32 field_00;             /* +0x00 */
    s32 field_04;             /* +0x04 */
    s32 track_id;             /* +0x08 */
} G8BgmRequest;

#define g_G8BgmStreamNames          DAT_020fad88
#define g_G8BgmStreamDescs          DAT_020fad68
#define g_G8BgmJingleBank           DAT_020faee4
#define g_G8BgmSeqBank              DAT_020faf00
#define G8Sound_LoadArchive         FUN_020c1a08
#define G8StreamPlayer_Get          FUN_02070bfc
#define G8StreamPlayer_SetDesc      FUN_02070c08
#define G8StreamPlayer_Play         FUN_02070dd0
#define G8Sound_PlayJingle          FUN_020c1908
#define G8Sound_PrepareSeq          FUN_020c1aac
#define G8Sound_StartSeq            FUN_020c18d8
#define BgmRouter_PlayTrack         FUN_020910bc

extern int DAT_020fad88[];
extern void *DAT_020fad68[];
extern char DAT_020faee4[];
extern char DAT_020faf00[];
extern void FUN_020c1a08(void *name, int channel);
extern void *FUN_02070bfc(void);
extern void FUN_02070c08(void *player, void *desc);
extern void FUN_02070dd0(void *player, int fade_in, int flags);
extern void FUN_020c1908(int idx, int a, int channel);
extern void FUN_020c1aac(int idx, int channel);
extern void FUN_020c18d8(int idx, int channel);

/* FUN_0207ca00: tracking/following hazard trap */
typedef struct G8FollowTrapObj {
    u8 pad_00[92];            /* +0x00..+0x5b */
    VecFx32 pos;              /* +0x5c..+0x67 (92..103) */
    u8 pad_68[124];           /* +0x68..+0xe3 */
    s32 owner_tag;            /* +0xe4 (228) */
    s32 shape_id;             /* +0xe8 (232) */
    u8 pad_ec[20];            /* +0xec..+0xff */
    s32 range_val;            /* +0x100 (256) */
    u8 pad_104[20];           /* +0x104..+0x117 */
    s32 radius_tier;          /* +0x118 (280) */
    u8 pad_11c[4];            /* +0x11c..+0x11f */
    u8 bounds_buf[12];        /* +0x120..+0x12b (288..299) */
    u8 pad_12c[76];           /* +0x12c..+0x177 */
    s32 col_handle;           /* +0x178 (376) */
    G8HazardTrapExt *child_fx;/* +0x17c (380) */
    s32 target_id;            /* +0x180 (384) */
    s32 target_sub;           /* +0x184 (388) */
} G8FollowTrapObj;

#define g_G8FollowTrapRadii         DAT_020f2af0
#define G8Target_QueryWorldPos      FUN_0204e8bc
#define HazardTrap_TickFollower     FUN_0207ca00

extern int DAT_020f2af0[];
extern int FUN_0204e8bc(VecFx32 *out_pos, int target_id, int sub_id);

/* FUN_02087f98: 3D GX billboard quad renderer */
#pragma thumb off
#define G8_GX_RestoreMtxMode        FUN_0205e6b0
#define G8_MTX_Copy33               FUN_0205aaa4
#define G8_GX_LoadMtx43             FUN_0205e550
extern void FUN_0205e6b0(void);
extern void FUN_0205aaa4(const void *src, void *dst);
extern void FUN_0205e550(const void *mtx43);
#pragma thumb on

#define G8_GX_MTX_MODE              (*(vu32 *)0x04000440u)
#define G8_GX_MTX_PUSH              (*(vu32 *)0x04000444u)
#define G8_GX_MTX_POP               (*(vu32 *)0x04000448u)
#define G8_GX_MTX_IDENTITY          (*(vu32 *)0x04000454u)
#define G8_GX_MTX_TRANS             (*(vu32 *)0x04000470u)
#define G8_GX_TEXCOORD              (*(vu32 *)0x04000488u)
#define G8_GX_VTX_16                (*(vu32 *)0x0400048cu)
#define G8_GX_POLYGON_ATTR          (*(vu32 *)0x040004a8u)
#define G8_GX_DIF_AMB               (*(vu32 *)0x040004c0u)
#define G8_GX_SPE_EMI               (*(vu32 *)0x040004c4u)
#define G8_GX_BEGIN                 (*(vu32 *)0x04000500u)
#define G8_GX_END                   (*(vu32 *)0x04000504u)

typedef struct G8BillboardQuadObj {
    u8 pad_00[92];            /* +0x00..+0x5b */
    VecFx32 pos;              /* +0x5c..+0x67 (92..103) */
    u8 pad_68[8];             /* +0x68..+0x6f */
    MtxFx33 rot_mtx;          /* +0x70..+0x93 (112..147) */
    u8 pad_94[120];           /* +0x94..+0x10b */
    s32 poly_alpha_bits;      /* +0x10c (268) */
    s32 visible_state;        /* +0x110 (272) */
    u8 pad_114[64];           /* +0x114..+0x153 */
    s32 gauge_cur;            /* +0x154 (340) */
    s32 gauge_max;            /* +0x158 (344) */
    u8 pad_15c[20];           /* +0x15c..+0x16f */
    s32 sub_flag_a;           /* +0x170 (368) */
    s32 pad_174;              /* +0x174 (372) */
    s32 sub_flag_b;           /* +0x178 (376) */
} G8BillboardQuadObj;

#define g_G8BillboardTexParams      UNK_0211a534
#define G8GX_BindBillboardTex       FUN_02088134
#define G8Billboard_DrawOverlay     FUN_02088174
#define BillboardQuad_Draw3D        FUN_02087f98

extern int UNK_0211a534[];
extern void FUN_02088134(int a, int b, int c, int tex_id, int d, int e);
extern void FUN_02088174(void *obj);

/* FUN_02077800: action palette HUD controller constructor */
typedef struct G8PaletteSlotPair {
    s32 active;               /* +0x00 */
    s32 action_id;            /* +0x04 */
} G8PaletteSlotPair;

typedef struct G8ActionPaletteHud {
    u8 pad_00[0x24];          /* +0x00..+0x23 */
    u8 sub_ctrl[0xb0];        /* +0x24..+0xd3 */
    s32 state_d4;             /* +0xd4 */
    G8PaletteSlotPair slots[2][3]; /* +0xd8..+0x107 */
    s32 field_108;            /* +0x108 */
    s32 field_10c;            /* +0x10c */
    s32 field_110;            /* +0x110 */
    s32 field_114;            /* +0x114 */
    s32 field_118;            /* +0x118 */
    s32 field_11c;            /* +0x11c */
    s32 field_120;            /* +0x120 */
    s32 field_124;            /* +0x124 */
    s32 field_128;            /* +0x128 */
    s32 field_12c;            /* +0x12c */
    s32 field_130;            /* +0x130 */
    s32 field_134;            /* +0x134 */
    s32 field_138;            /* +0x138 */
} G8ActionPaletteHud;

typedef struct G8ProfilePaletteView {
    u8 pad_00[0xcfc];         /* +0x000..+0xcfb */
    G8PaletteSlotPair slots[2][3]; /* +0xcfc..+0xd2b */
} G8ProfilePaletteView;

typedef struct G8PaletteDefaults {
    s32 ids[2][3];
} G8PaletteDefaults;

#define G8_AS_PROFILE_PALETTE(p)    ((G8ProfilePaletteView *)(p))
#define g_G8PaletteDefaults         DAT_020f28ac
#define G8PaletteHud_BaseCtor       FUN_0207775c
#define G8PaletteHud_InitSub        FUN_02077794
#define ActionPaletteHud_Ctor       FUN_02077800

extern const G8PaletteDefaults DAT_020f28ac;
extern void FUN_0207775c(void *hud);
extern void FUN_02077794(void *sub);

/* FUN_020795c8: camera zoom/angle toggle controller */
#define g_G8CamToggleTimer          DAT_0211a444
#define G8CamToggle_SetPreset       FUN_0207970c
#define G8CamToggle_CopyPose        FUN_020796f4
#define G8CamToggle_LerpPose        FUN_0207975c
#define CameraToggle_TickInput      FUN_020795c8

extern int DAT_0211a444;
extern void FUN_0207970c(void *cam, int preset, int flags);
extern void FUN_020796f4(void *dst, void *src);
extern void FUN_0207975c(void *cam, void *dst, void *from_pose, void *to_pose, int t);

/* FUN_0209d7c8: stage switch/pillar prop constructor */
typedef struct G8PillarSpawnParams {
    s32 words[11];
    u16 angle;
    u16 pad;
} G8PillarSpawnParams;

typedef struct G8PillarMetaData {
    u8 part_a[8];             /* +0x00..+0x07 */
    u8 part_b[8];             /* +0x08..+0x0f */
    s8 prop_param;            /* +0x10 (16) */
} G8PillarMetaData;

typedef struct G8PillarPropObj {
    void *vtable_primary;     /* +0x00 */
    G8PillarMetaData **meta_ptr; /* +0x04 */
    u8 pad_08[20];            /* +0x08..+0x1b */
    VecFx32 pos;              /* +0x1c..+0x27 (28..39) */
    u8 pad_28[4];             /* +0x28..+0x2b */
    u16 yaw;                  /* +0x2c (44) */
    u16 pad_2e;               /* +0x2e */
    void *vtable_secondary;   /* +0x30 (48) */
    u8 pad_34[8];             /* +0x34..+0x3b */
    u16 state_3c;             /* +0x3c (60) */
    u16 state_3e;             /* +0x3e (62) */
    u8 pad_40[8];             /* +0x40..+0x47 */
    G8PillarMetaData *meta;   /* +0x48 (72) */
    u8 *flag_ptr;             /* +0x4c (76) */
    u8 sub_body[216];         /* +0x50..+0x127 (80..295) */
    s32 state_128;            /* +0x128 (296) */
    u8 helper_a[8];           /* +0x12c..+0x133 (300..307) */
    u8 helper_b[8];           /* +0x134..+0x13b (308..315) */
    s32 prop_flags;           /* +0x13c (316) */
    s32 state_140;            /* +0x140 (320) */
} G8PillarPropObj;

#define g_G8PillarVtablePrimary     DAT_020fb564
#define g_G8PillarVtableSecondary   DAT_020fb594
#define G8Pillar_InitSubBase        FUN_0209a3d4
#define G8PillarBody_Init           FUN_02099ec8
#define G8PillarParams_Init         FUN_020926d0
#define G8PillarBody_ApplyParams    FUN_02092700
#define G8Pillar_SetSubParam        FUN_0209a478
#define G8PillarBody_SetOffset      FUN_02044c08
#define G8PillarBody_BindGroup      FUN_0209a33c
#define PillarProp_Ctor             FUN_0209d7c8

extern char DAT_020fb564[];
extern char DAT_020fb594[];
extern void FUN_0209a3d4(void *sub, int group_id);
extern void FUN_02099ec8(void *body, VecFx32 *pos, u16 yaw);
extern void FUN_020926d0(G8PillarSpawnParams *out, VecFx32 *pos, int yaw, int id, int a, int b);
extern void FUN_02092700(void *body, G8PillarSpawnParams params);
extern void FUN_0209a478(void *sub, int param);
extern void FUN_02044c08(void *body, VecFx32 *offset, int flags);
extern void FUN_0209a33c(void *body, int group_id);

/* FUN_0207eaf0: multi-wave particle emitter tick */
typedef struct G8WaveEmitterObj {
    u8 pad_00[92];            /* +0x00..+0x5b */
    VecFx32 pos;              /* +0x5c..+0x67 (92..103) */
    u8 pad_68[156];           /* +0x68..+0x103 */
    u8 template_desc[100];    /* +0x104..+0x167 (260..359) */
    s32 emit_special_flag;    /* +0x168 (360) */
    void *spawned_ptrs[9];    /* +0x16c..+0x18f (364..399) */
    s32 waves_remaining;      /* +0x190 (400) */
    s32 per_wave_count;       /* +0x194 (404) */
    s32 scale_base;           /* +0x198 (408) */
    s32 scale_spread;         /* +0x19c (412) */
    s32 pos_spread;           /* +0x1a0 (416) */
    s32 special_emitted;      /* +0x1a4 (420) */
} G8WaveEmitterObj;

#define G8WaveEmitter_BaseTick      FUN_02047440
#define G8FxDesc_Copy               FUN_02046d00
#define G8FxDesc_ResolveA           FUN_020472cc
#define G8FxDesc_ResolveB           FUN_020456bc
#define G8Particle_SpawnChild       FUN_0207ec24
#define G8FxDesc_CommitSpecial      FUN_02047314
#define WaveEmitter_TickSpawn       FUN_0207eaf0

extern int FUN_02047440(void *obj);
extern void FUN_02046d00(void *dst, void *src);
extern void FUN_020472cc(void *desc, int kind);
extern void FUN_020456bc(void *desc, int kind);
extern void *FUN_0207ec24(void *desc, int scale_base, int scale_spread, int pos_spread);
extern void FUN_02047314(void *desc, int flags);

/* FUN_020809ac: animation-timeline event track runner (swap for FUN_020a0768) */
typedef struct G8AnimTrackEvent {
    u8 is_last;               /* +0x00 */
    u8 trigger_frame;         /* +0x01 */
    u8 pad_02[3];             /* +0x02..+0x04 */
    s8 param_a_idx;           /* +0x05 */
    s8 param_b_idx;           /* +0x06 */
    s8 param_c_idx;           /* +0x07 */
} G8AnimTrackEvent;           /* 8 bytes */

typedef struct G8AnimTrackDesc {
    s8 base_index;            /* +0x00 */
    s8 slot_count;            /* +0x01 */
} G8AnimTrackDesc;            /* 2 bytes */

typedef struct G8AnimTrackParam6 {
    u8 bytes[6];
} G8AnimTrackParam6;

typedef struct G8AnimTrackBase3 {
    u8 bytes[3];
} G8AnimTrackBase3;

typedef struct G8AnimTrackData {
    G8AnimTrackDesc descs[4]; /* +0x00..+0x07 */
    G8AnimTrackEvent *events; /* +0x08 */
    G8AnimTrackBase3 *bases;  /* +0x0c */
    G8AnimTrackParam6 *param_a; /* +0x10 */
    G8AnimTrackParam6 *param_b; /* +0x14 */
    G8AnimTrackParam6 *param_c; /* +0x18 */
} G8AnimTrackData;

typedef struct G8AnimTrackActor {
    u8 pad_00[140];           /* +0x00..+0x8b */
    void *anim_ctrl;          /* +0x8c (140) */
    u8 pad_90[68];            /* +0x90..+0xd3 */
    s32 frame_step;           /* +0xd4 (212) */
} G8AnimTrackActor;

typedef struct G8AnimTrackRunner {
    u32 reserved_00;          /* +0x00 */
    G8AnimTrackData *data;    /* +0x04 */
    fx32 cur_frame_fx;        /* +0x08 */
    s8 track_slots[6];        /* +0x0c..+0x11 (12..17) */
    s8 desc_index;            /* +0x12 (18) */
    s8 actor_id;              /* +0x13 (19) */
    u8 active;                /* +0x14 (20) */
    u8 pad_15;                /* +0x15 (21) */
    u8 user_ctx[2];           /* +0x16 (22) */
} G8AnimTrackRunner;

#define G8_AS_ANIM_TRACK_ACTOR(p)   ((G8AnimTrackActor *)(p))
#define G8_ANIM_BASE_OFFSET(idx)    (3 * (idx))
#define G8_ANIM_BASE_AT(tbl, off)   ((u8 *)(tbl) + (off))
#define G8_ANIM_EVENT_OBJ_SIZE      272u
#define G8AnimTrack_Stop            FUN_02080af4
#define G8AnimCtrl_IsAdvancing      FUN_02042520
#define G8AnimEvent_Init            FUN_02080578
#define AnimTrackRunner_Tick        FUN_020809ac

extern void FUN_02080af4(void *runner, int flags);
extern int FUN_02042520(void *anim_ctrl, int track);
extern void FUN_02080578(void *mem, void *evt, void *base, void *pa, void *pb, void *pc, int actor_id, void *ctx);

#ifdef __cplusplus
}

/* =========================================================================
 * C++ Virtual Interface Structs (Wave 1, Wave 2, Wave 3 & Wave 4)
 * ========================================================================= */

#define G8_VSLOT_PAD_4(p)  virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#define G8_VSLOT_PAD_16(p) G8_VSLOT_PAD_4(p##a) G8_VSLOT_PAD_4(p##b) G8_VSLOT_PAD_4(p##c) G8_VSLOT_PAD_4(p##d)

typedef struct G8EquipSlotRecord {
    u8 opaque[16];
} G8EquipSlotRecord;

/* Shared virtual actor layout for FUN_020ac768, FUN_020ac7b8, FUN_020ac8b8 */
struct G8ActionActor {
    G8_VSLOT_PAD_16(va)
    G8_VSLOT_PAD_16(vb)
    G8_VSLOT_PAD_16(vc)
    G8_VSLOT_PAD_16(vd)
    virtual void pad_v64();
    virtual void on_action_applied();          /* vslot 65 (+0x104) */
    u8 pad_04[0xf8];                           /* +0x04..+0xfb */
    s32 actor_id;                              /* +0xfc */
    u8 pad_100[0x1a8];                         /* +0x100..+0x2a7 */
    s32 active_slot;                           /* +0x2a8 (680) */
    u8 pad_2ac[0x0c];                          /* +0x2ac..+0x2b7 */
    G8EquipSlotRecord equip_slots[80];         /* +0x2b8 (696) */
};

/* FUN_02094594: heading/position sync actor */
struct G8HeadingSyncActor {
    G8_VSLOT_PAD_16(va)
    G8_VSLOT_PAD_16(vb)
    G8_VSLOT_PAD_16(vc)
    G8_VSLOT_PAD_4(vd)
    G8_VSLOT_PAD_4(ve)
    virtual int should_broadcast_pos();        /* vslot 56 (+0xe0) */
    virtual void on_heading_synced();          /* vslot 57 (+0xe4) */
    u8 pad_04[0x98];                           /* +0x04..+0x9b */
    VecFx32 pos;                               /* +0x9c..+0xa7 */
    u8 pad_a8[0x18];                           /* +0xa8..+0xbf */
    u16 current_yaw;                           /* +0xc0 */
    u16 target_yaw;                            /* +0xc2 */
    u8 pad_c4[0x38];                           /* +0xc4..+0xfb */
    s32 actor_id;                              /* +0xfc */
};

/* FUN_0206ef9c: field command unit */
struct G8CommandUnit {
    G8_VSLOT_PAD_16(va)
    G8_VSLOT_PAD_16(vb)
    G8_VSLOT_PAD_16(vc)
    virtual void on_facing_command(int yaw, int mode); /* vslot 48 (+0xc0) */
    u8 pad_04[0xbc];                           /* +0x04..+0xbf */
    s16 facing_yaw;                            /* +0xc0 */
    u8 pad_c2[0xee];                           /* +0xc2..+0x1af */
    G8UnitCtrlHandle *ctrl;                    /* +0x1b0 */
    u8 pad_1b4[0x8c];                          /* +0x1b4..+0x23f */
    s32 state;                                 /* +0x240 */
};

/* FUN_02098ae8: facing actor */
struct G8FacingActor {
    G8_VSLOT_PAD_16(va)
    G8_VSLOT_PAD_16(vb)
    G8_VSLOT_PAD_4(vc)
    virtual void pad_v36();
    virtual void pad_v37();
    virtual void pad_v38();
    virtual int can_face_target();             /* vslot 39 (+0x9c) */
    u8 pad_04[0x98];                           /* +0x04..+0x9b */
    VecFx32 pos;                               /* +0x9c..+0xa7 */
    u8 pad_a8[0x18];                           /* +0xa8..+0xbf */
    u16 current_yaw;                           /* +0xc0 */
    u16 target_yaw;                            /* +0xc2 */
};

/* FUN_0208f690..FUN_0208fb84: synchronized combat actor */
struct G8CombatActor {
    G8_VSLOT_PAD_16(va)
    G8_VSLOT_PAD_16(vb)
    G8_VSLOT_PAD_4(vc)
    virtual void pad_v36();
    virtual void pad_v37();
    virtual void on_turn_sync();               /* vslot 38 (+0x98) */
    virtual void pad_v39();
    G8_VSLOT_PAD_4(vd)
    G8_VSLOT_PAD_4(ve)
    virtual void pad_v48();
    virtual int is_remote_controlled();        /* vslot 49 (+0xc4) */
    virtual void pad_v50();
    virtual void pad_v51();
    virtual void pad_v52();
    virtual int set_action_state(int state, int a, int b); /* vslot 53 (+0xd4) */
    u8 pad_04[0xbe];                           /* +0x04..+0xc1 */
    s16 target_yaw;                            /* +0xc2 (194) */
    u8 pad_c4[0x38];                           /* +0xc4..+0xfb */
    s32 actor_id;                              /* +0xfc (252) */
    u8 pad_100[0x3c];                          /* +0x100..+0x13b */
    u16 input_yaw;                             /* +0x13c (316) */
    u16 action_yaw;                            /* +0x13e (318) */
    u8 pad_140[0xbc];                          /* +0x140..+0x1fb */
    u8 action_mode;                            /* +0x1fc (508) */
};

#define G8_AS_FACING_ACTOR(p)       ((G8FacingActor *)(p))

/* Wave 2 C++ Virtual Interfaces */

/* FUN_02098cf4: equip-key actor (vslot 24 = equip_item_key, vslot 39 = can_equip_key) */
struct G8EquipKeyActor {
    G8_VSLOT_PAD_16(va)
    G8_VSLOT_PAD_4(vb)
    G8_VSLOT_PAD_4(vc)
    virtual void equip_item_key(void *key);    /* vslot 24 (+0x60) */
    virtual void pad_v25();
    virtual void pad_v26();
    virtual void pad_v27();
    G8_VSLOT_PAD_4(vd)
    G8_VSLOT_PAD_4(ve)
    virtual void pad_v36();
    virtual void pad_v37();
    virtual void pad_v38();
    virtual int can_equip_key();               /* vslot 39 (+0x9c) */
    u8 pad_04[0x17c];                          /* +0x04..+0x17f */
    G8ItemKey4 equipped_key;                   /* +0x180 (384) */
};
#define G8_AS_EQUIP_KEY_ACTOR(p)    ((G8EquipKeyActor *)(p))

/* FUN_020ae8c8, FUN_020b1504 & FUN_020ae7d4: camera controller interface */
struct G8CameraObj {
    G8_VSLOT_PAD_4(va)
    virtual void pad_v4();
    virtual void set_pitch(u16 pitch);         /* vslot 5 (+0x14) */
    virtual void pad_v6();
    virtual void pad_v7();
    virtual void set_distance(s32 dist);       /* vslot 8 (+0x20) */
    virtual void set_target_pos(fx32 x, fx32 y, fx32 z); /* vslot 9 (+0x24) */
    virtual VecFx32 get_target_pos();          /* vslot 10 (+0x28) */
    virtual void pad_v11();
    G8_VSLOT_PAD_4(vb)
    G8_VSLOT_PAD_4(vc)
    G8_VSLOT_PAD_4(vd)
    G8_VSLOT_PAD_4(ve)
    virtual void pad_v28();
    virtual void pad_v29();
    virtual void commit_transition();          /* vslot 30 (+0x78) */
    u8 pad_04[0x78];                           /* +0x04..+0x7b */
    s32 cam_dist;                              /* +0x7c */
    u16 cam_yaw;                               /* +0x80 */
    u16 cam_pitch;                             /* +0x82 */
    u8 pad_84[0x24];                           /* +0x84..+0xa7 */
    s32 transition_mode;                       /* +0xa8 */
    s32 transition_timer;                      /* +0xac */
    s32 saved_dist;                            /* +0xb0 */
    u16 saved_yaw;                             /* +0xb4 */
    u16 pad_b6;                                /* +0xb6 */
    fx32 target_x;                             /* +0xb8 */
    fx32 target_y;                             /* +0xbc */
    fx32 target_z;                             /* +0xc0 */
    u16 target_pitch;                          /* +0xc4 */
};

/* FUN_0208d2e0: local player sync receiver (vslot 32 = +0x80) */
struct G8SyncRecvActor {
    G8_VSLOT_PAD_16(va)
    G8_VSLOT_PAD_16(vb)
    virtual void apply_sync_stats(G8ActorSyncStats *stats, char *extra); /* vslot 32 (+0x80) */
    u8 pad_04[0xf8];                           /* +0x04..+0xfb */
    s32 actor_id;                              /* +0xfc */
};
#define G8_AS_SYNC_RECV_ACTOR(p)    ((G8SyncRecvActor *)(p))

/* FUN_0206e2a4: destructible stage boss instance */
struct G8StageBossDeletable {
    virtual ~G8StageBossDeletable();
    s32 field_04;                              /* +0x04 */
    u32 status_flags;                          /* +0x08 */
    s32 spawn_id;                              /* +0x0c */
    u8 pad_10[0x84];                           /* +0x10..+0x93 */
    u32 remove_flags;                          /* +0x94 */
};

struct G8StageBossDeletePool {
    s32 field_00;                              /* +0x00 */
    G8StageBossDeletable *slots[8];            /* +0x04..+0x23 */
};

struct G8StageBossPruneMgr {
    u8 pad_00[0x64];                           /* +0x00..+0x63 */
    G8StageBossDeletePool *pool;               /* +0x64 */
    s32 field_68;                              /* +0x68 */
    s32 field_6c;                              /* +0x6c */
    s32 field_70;                              /* +0x70 */
    u8 cleared_tbl[4];                         /* +0x74 */
};

/* FUN_020ae450: combo-chaining actor (vslot 49 = +0xc4) */
struct G8ComboActor {
    G8_VSLOT_PAD_16(va)
    G8_VSLOT_PAD_16(vb)
    G8_VSLOT_PAD_16(vc)
    virtual void pad_v48();
    virtual int check_combo_state();           /* vslot 49 (+0xc4) */
    u8 pad_04[0x88];                           /* +0x04..+0x8b */
    void *anim_ctrl;                           /* +0x8c */
    u8 pad_90[0x40];                           /* +0x90..+0xcf */
    s32 combo_id;                              /* +0xd0 */
    s32 current_chain;                         /* +0xd4 */
    s32 next_chain;                            /* +0xd8 */
    u8 pad_dc[0x1c];                           /* +0xdc..+0xf7 */
    u32 action_flags;                          /* +0xf8 */
    u8 pad_fc[0x85];                           /* +0xfc..+0x180 */
    u8 sub_state;                              /* +0x181 */
    u8 pad_182[0x10e];                         /* +0x182..+0x28f */
    u16 queued_input;                          /* +0x290 */
};

/* FUN_020a3164: warp-capable party actor (vslot 45 = +0xb4) */
struct G8WarpActor {
    G8_VSLOT_PAD_16(va)
    G8_VSLOT_PAD_16(vb)
    G8_VSLOT_PAD_4(vc)
    G8_VSLOT_PAD_4(vd)
    G8_VSLOT_PAD_4(ve)
    virtual void pad_v44();
    virtual void on_warp_latched();            /* vslot 45 (+0xb4) */
    u8 pad_04[0xb0];                           /* +0x04..+0xb3 */
    VecFx32 pos;                               /* +0xb4..+0xbf */
    u8 pad_c0[0x180];                          /* +0xc0..+0x23f */
    s32 actor_state;                           /* +0x240 */
};

struct G8PartyWarpMgr {
    u8 pad_00[0x10];                           /* +0x00..+0x0f */
    s32 zone_ctx;                              /* +0x10 */
    u8 pad_14[0x128];                          /* +0x14..+0x13b */
    s32 latched[4];                            /* +0x13c..+0x14b */
    s32 reserved_14c;                          /* +0x14c */
    VecFx32 saved_pos[4];                      /* +0x150..+0x17f */
};
#define G8_AS_WARP_ACTOR(p)         ((G8WarpActor *)(p))

/* FUN_0208ce90: arrival target entity (vslot 16 = +0x40) */
struct G8ArrivalEntity {
    G8_VSLOT_PAD_16(va)
    virtual int is_arrival_blocked();          /* vslot 16 (+0x40) */
    u8 pad_04[0xf4];                           /* +0x04..+0xf7 */
    u32 flags;                                 /* +0xf8 */
    u8 pad_fc[0x47];                           /* +0xfc..+0x142 */
    s8 arrival_sub_state;                      /* +0x143 */
    u8 pad_144[0xbc];                          /* +0x144..+0x1ff */
    s8 sync_countdown;                         /* +0x200 */
};
#define G8_AS_ARRIVAL_ENTITY(p)     ((G8ArrivalEntity *)(p))
static inline bool G8_IsArrivalBlocked(G8ArrivalEntity *ent) { return ent->is_arrival_blocked() == 1; }

/* FUN_02098154: targetable entity (vslot 7 = +0x1c) */
struct G8TargetableEntity {
    G8_VSLOT_PAD_4(va)
    virtual void pad_v4();
    virtual void pad_v5();
    virtual void pad_v6();
    virtual int get_hit_sphere(VecFx32 *out_pos, s32 *out_radius, int sub_idx); /* vslot 7 (+0x1c) */
};
#define G8_AS_TARGETABLE_ENTITY(p)  ((G8TargetableEntity *)(p))

/* FUN_0206e7a0: deletable ZARC wrapper */
struct G8ZarcArchiveObj {
    virtual ~G8ZarcArchiveObj();
    u8 body[84];                               /* +0x04..+0x57 (total 88B) */
};
#define G8_ZARC_READ_SYNC(zarc, idx, buf) ZARC_ReadEntrySync((ZARCArchive *)(zarc), (idx), (u8 *)(buf))
#define G8_ZARC_META_ENTRY(tbl, idx)      ((u8 *)(tbl) + (idx) * 8)
#define G8_AS_ZARC_OBJ(p)           ((G8ZarcArchiveObj *)(p))
#define G8_CPP_BOOL_NZ(cond)        (((cond) ? true : false) != false)

/* Wave 3 C++ Virtual Interfaces */

/* FUN_0208cdbc: aura-mode sync actor (vslot 41 = +0xa4) */
struct G8AuraSyncActor {
    G8_VSLOT_PAD_16(va)
    G8_VSLOT_PAD_16(vb)
    G8_VSLOT_PAD_4(vc)
    G8_VSLOT_PAD_4(vd)
    virtual void pad_v40();
    virtual void set_aura_heading(int yaw, int mode); /* vslot 41 (+0xa4) */
    u8 pad_04[0x98];                           /* +0x04..+0x9b */
    VecFx32 pos;                               /* +0x9c..+0xa7 (156..167) */
    u8 pad_a8[0x50];                           /* +0xa8..+0xf7 */
    u32 flags;                                 /* +0xf8 (248) */
    u8 pad_fc[0x144];                          /* +0xfc..+0x23f */
    s32 actor_state;                           /* +0x240 (576) */
};
#define G8_AS_AURA_SYNC_ACTOR(p)    ((G8AuraSyncActor *)(p))
#define G8_AS_AURA_MODE_ACTOR(p)    ((G8AuraModeActor *)(p))

/* FUN_020b1d10: weapon sub-object at actor +0x20 (vslot 3 = +0x0c) */
struct G8WeaponQuerySub {
    virtual void pad_v0();
    virtual void pad_v1();
    virtual void pad_v2();
    virtual int get_equipped_weapon(G8BuffWeaponInfo *out_info); /* vslot 3 (+0x0c) */
};
#define G8_ACTOR_WEAPON_SUB(actor)  ((G8WeaponQuerySub *)((u8 *)(actor) + 0x20))

/* FUN_0207f690: DoT damage receiver (vslot 4 = +0x10) */
struct G8DotDamageTarget {
    G8_VSLOT_PAD_4(va)
    virtual void apply_dot_damage(void *payload, void *src); /* vslot 4 (+0x10) */
};
#define G8_AS_DOT_TARGET(p)         ((G8DotDamageTarget *)(p))

/* FUN_0209885c: AI action dispatch target (vslot 39 = +0x9c) */
struct G8AiActionActor {
    G8_VSLOT_PAD_16(va)
    G8_VSLOT_PAD_16(vb)
    G8_VSLOT_PAD_4(vc)
    virtual void pad_v36();
    virtual void pad_v37();
    virtual void pad_v38();
    virtual int can_accept_action();           /* vslot 39 (+0x9c) */
    u8 pad_04[0xf4];                           /* +0x04..+0xf7 */
    u32 action_flags;                          /* +0xf8 */
};
#define G8_AS_AI_ACTION_ACTOR(p)    ((G8AiActionActor *)(p))

/* FUN_020ad974: interactable player actor (vslot 50 = +0xc8) */
struct G8InteractPlayerActor {
    G8_VSLOT_PAD_16(va)
    G8_VSLOT_PAD_16(vb)
    G8_VSLOT_PAD_16(vc)
    virtual void pad_v48();
    virtual void pad_v49();
    virtual void on_special_interact();        /* vslot 50 (+0xc8) */
    u8 pad_04[0x24c];                          /* +0x04..+0x24f */
    s32 interact_flags;                        /* +0x250 */
    u8 pad_254[0x10];                          /* +0x254..+0x263 */
    u32 idle_timer;                            /* +0x264 */
    u8 pad_268[0xb27];                         /* +0x268..+0xd8e */
    s8 interact_locked;                        /* +0xd8f */
};

/* Wave 4 C++ Virtual Interfaces & Inline Helpers */

#define G8_AS_HEADING_SYNC_ACTOR(p) ((G8HeadingSyncActor *)(p))

/* FUN_020a0768: animated cutscene camera (vslot 25 = +0x64) */
struct G8CutsceneCamObj {
    G8_VSLOT_PAD_16(va)
    G8_VSLOT_PAD_4(vb)
    G8_VSLOT_PAD_4(vc)
    virtual void pad_v24();
    virtual void on_anim_finished();           /* vslot 25 (+0x64) */
    u8 pad_04[0x14];                           /* +0x04..+0x17 */
    VecFx32 eye_pos;                           /* +0x18..+0x23 */
    VecFx32 look_pos;                          /* +0x24..+0x2f */
    VecFx32 up_vec;                            /* +0x30..+0x3b */
    u8 pad_3c[0x60];                           /* +0x3c..+0x9b */
    void *anim_ctrl;                           /* +0x9c */
    VecFx32 anchor_offset;                     /* +0xa0..+0xab */
    u16 base_yaw;                              /* +0xac */
};

/* FUN_0206fa64: revivable player actor (vslot 23 = +0x5c, vslot 53 = +0xd4) */
struct G8RevivePlayerActor {
    G8_VSLOT_PAD_16(va)
    G8_VSLOT_PAD_4(vb)
    virtual void pad_v20();
    virtual void pad_v21();
    virtual void pad_v22();
    virtual void on_revive_hud();              /* vslot 23 (+0x5c) */
    G8_VSLOT_PAD_4(vc)
    G8_VSLOT_PAD_4(vd)
    G8_VSLOT_PAD_16(ve)
    G8_VSLOT_PAD_4(vf)
    virtual void pad_v52();
    virtual int set_action_state(int state, int a, int b); /* vslot 53 (+0xd4) */
    u8 pad_04[0xb0];                           /* +0x04..+0xb3 */
    VecFx32 pos;                               /* +0xb4..+0xbf */
    u8 pad_c0[0x10];                           /* +0xc0..+0xcf */
    s32 combo_id;                              /* +0xd0 */
    s32 current_chain;                         /* +0xd4 */
    s32 next_chain;                            /* +0xd8 */
    u8 pad_dc[0x1c];                           /* +0xdc..+0xf7 */
    u32 action_flags;                          /* +0xf8 */
    u8 pad_fc[0x52];                           /* +0xfc..+0x14d */
    s16 revive_hp;                             /* +0x14e */
    u8 pad_150[0xf0];                          /* +0x150..+0x23f */
    s32 actor_state;                           /* +0x240 */
};

/* FUN_02098bc8: AI runner controlled actor (vslot 39 = +0x9c) */
struct G8AiRunnerActor {
    G8_VSLOT_PAD_16(va)
    G8_VSLOT_PAD_16(vb)
    G8_VSLOT_PAD_4(vc)
    virtual void pad_v36();
    virtual void pad_v37();
    virtual void pad_v38();
    virtual int can_act();                     /* vslot 39 (+0x9c) */
    u8 pad_04[0x23c];                          /* +0x04..+0x23f */
    s32 actor_state;                           /* +0x240 */
};
#define G8_AS_AI_RUNNER_ACTOR(p)    ((G8AiRunnerActor *)(p))

/* FUN_020836bc: boss camera state machine (vslot 18 = +0x48) */
struct G8BossCamStateMachine {
    G8_VSLOT_PAD_16(va)
    virtual void pad_v16();
    virtual void pad_v17();
    virtual void trigger_shake(int power, int duration); /* vslot 18 (+0x48) */
    u8 pad_04[0xa4];                           /* +0x04..+0xa7 */
    s32 cur_state;                             /* +0xa8 */
    s32 next_state;                            /* +0xac */
};

typedef void (G8BossCamStateMachine::*G8BossCamStateFn)();

struct G8BossCamStateEntry {
    G8BossCamStateFn enter;
    G8BossCamStateFn update;
    G8BossCamStateFn exit;
};

extern "C" G8BossCamStateEntry DAT_020fa7ac[];
#define g_G8BossCamStates           DAT_020fa7ac

/* FUN_0208d0f0: buff-target actor (vslot 16 = +0x40) */
struct G8BuffTargetActor {
    G8_VSLOT_PAD_16(va)
    virtual int get_actor_kind();              /* vslot 16 (+0x40) */
};
#define G8_AS_BUFF_TARGET_ACTOR(p)  ((G8BuffTargetActor *)(p))

/* FUN_0206f93c: defeat/KO player actor (vslot 51 = +0xcc) */
struct G8DefeatPlayerActor {
    G8_VSLOT_PAD_16(va)
    G8_VSLOT_PAD_16(vb)
    G8_VSLOT_PAD_16(vc)
    virtual void pad_v48();
    virtual void pad_v49();
    virtual void pad_v50();
    virtual void on_enter_defeat();            /* vslot 51 (+0xcc) */
    u8 pad_04[0x88];                           /* +0x04..+0x8b */
    void *anim_ctrl;                           /* +0x8c */
    u8 pad_90[0x0c];                           /* +0x90..+0x9b */
    VecFx32 render_pos;                        /* +0x9c..+0xa7 */
    u8 pad_a8[0x0c];                           /* +0xa8..+0xb3 */
    VecFx32 world_pos;                         /* +0xb4..+0xbf */
    u8 pad_c0[0x18];                           /* +0xc0..+0xd7 */
    s32 next_chain;                            /* +0xd8 */
    u8 pad_dc[0x1c];                           /* +0xdc..+0xf7 */
    u32 action_flags;                          /* +0xf8 */
    s32 actor_id;                              /* +0xfc */
    u8 pad_100[0x4b];                          /* +0x100..+0x14a */
    s8 state_flag_14b;                         /* +0x14b */
    u8 pad_14c[2];                             /* +0x14c..+0x14d */
    s16 hp_delta;                              /* +0x14e */
    u8 pad_150[4];                             /* +0x150..+0x153 */
    s16 guard_timer;                           /* +0x154 */
    u8 pad_156[0xea];                          /* +0x156..+0x23f */
    s32 actor_state;                           /* +0x240 */
};

/* FUN_020795c8: toggleable zoom camera (vslot 30 = +0x78) */
struct G8ToggleZoomCam {
    G8_VSLOT_PAD_16(va)
    G8_VSLOT_PAD_4(vb)
    G8_VSLOT_PAD_4(vc)
    G8_VSLOT_PAD_4(vd)
    virtual void pad_v28();
    virtual void pad_v29();
    virtual void commit_pose();                /* vslot 30 (+0x78) */
    u8 pad_04[0x7e];                           /* +0x04..+0x81 */
    u16 yaw;                                   /* +0x82 */
    u8 pad_84[4];                              /* +0x84..+0x87 */
    s32 active_preset;                         /* +0x88 */
    s32 blend_state;                           /* +0x8c */
    u8 poses[2][16];                           /* +0x90..+0xaf */
    u8 cur_pose[16];                           /* +0xb0..+0xbf */
    s32 input_enabled;                         /* +0xc0 */
};

#define G8_AS_VEC3_PTR(v)           ((VecFx32 *)(v))

/* FUN_0206f810: burst-fx weapon sub-object (vslot 2 = +0x08) */
struct G8Vec3Union {
    union {
        struct {
            s32 x, y, z;
        };
        s32 v[3];
    };
};

struct G8BurstEffectDesc {
    u32 head[8];                               /* +0x00..+0x1f */
    G8Vec3Union pos;                           /* +0x20..+0x2b (words 8..10) */
    u8 pad_2c[0x0e];                           /* +0x2c..+0x39 */
    u16 rot_y;                                 /* +0x3a */
    u8 pad_3c[0x18];                           /* +0x3c..+0x53 */
    s32 effect_kind;                           /* +0x54 (word 21) */
    s32 owner_id;                              /* +0x58 (word 22) */
    s32 tail[2];                               /* +0x5c..+0x63 */
};

struct G8BurstWeaponSub {
    virtual void pad_v0();
    virtual void pad_v1();
    virtual int get_weapon_box(void *out_box); /* vslot 2 (+0x08) */
};

struct G8BurstPlayerActor {
    u8 pad_00[0x20];                           /* +0x00..+0x1f */
    G8BurstWeaponSub wpn_sub;                  /* +0x20 */
    u8 pad_24[0x90];                           /* +0x24..+0xb3 */
    G8Vec3Union pos;                           /* +0xb4..+0xbf */
    u16 yaw;                                   /* +0xc0 */
    u8 pad_c2[0x36];                           /* +0xc2..+0xf7 */
    u32 action_flags;                          /* +0xf8 */
    s32 actor_id;                              /* +0xfc */
};

extern "C" void FUN_02094594(G8HeadingSyncActor *actor);

/* FUN_020a23b4, FUN_02084090 & FUN_020809ac: inline predicates and fixed-point multiply */
static inline int G8_IsZeroState(s8 *state) { return (*state == 0) ? 1 : 0; }
static inline int G8_HasMapEvent(void) { return (UNK_0211a3c4[2] >= 0) ? 1 : 0; }
static inline s32 G8_Fx32Mul(s32 a, s32 b) { return (s32)(((s64)a * b + 0x800LL) >> 12); }
static inline int G8_ActorHasCamFlag(G8BossCamTargetActor *actor) { return (actor->cam_flags & 16) ? 1 : 0; }
static inline int G8_CamLerpActive(G8BossCamZoomState *zoom) { return (zoom->zoom_progress < 4096) ? 1 : 0; }
static inline int G8_AnimEventIsLast(G8AnimTrackEvent *evt) { return (evt->is_last != 0) ? 1 : 0; }

#endif /* __cplusplus */

#endif /* PSZ_GAME_V8_H */
