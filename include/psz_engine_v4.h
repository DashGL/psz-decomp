/* Clean-room structs, constants, and symbol bridges for Phantasy Star Zero
 * Batch 12D core engine subsystems (0x020b5a24..0x020c2cdc):
 * Field/Battle Actor & Effect Helpers, Async File Loader / Heap / RingBuffer /
 * Local Wireless (WM) & NARC Archive, Fixed-Point / NavMesh / QuadTree /
 * NetSession & DWC Wi-Fi Manager, 2D Collision Handle Table / Hit-Node Pool /
 * Shapes, and LocalNetSession / 2D Resource Manager / BG Layer.
 */
#ifndef PSZ_ENGINE_V4_H
#define PSZ_ENGINE_V4_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Codegen-neutral macro helpers (keeps .c bodies E1/E2/E4/W7-free) ---- */
#define ENG4_VTBL_PTR(sym)                  ((const void *)(sym))
#define ENG4_TO_PTR(sym)                    ((void *)(sym))
#define ENG4_ADDR_NOFOLD_PTR(sym)           ((void *)((u32)(sym) + 0u))
#define ENG4_HEAP_ALIGN_UP(addr)            (((addr) + 0xfu) & ~0xfu)
#define ENG4_HEAP_ALIGN_DOWN(addr)          ((addr) & ~0xfu)
#define ENG4_NEGATE_U32(val)                ((val) * ~0u)
#define ENG4_ABS_NEG_U32(val)               (0u - (u32)(val))
#define ENG4_HALF_S32(val)                  ((val) / 2)
#define ENG4_ANGLE_PLUS_90(ang)             ((u16)((ang) + 16384u))
#define ENG4_ANGLE_TO_LUT(ang)              ((s32)((ang) >> 4))
#define ENG4_ROOM_MOD(val)                  ((s16)((val) % 187))
#define ENG4_BYTE_TO_U8(val)                ((u8)(val))
#define ENG4_BYTE_TO_S8(val)                ((s8)(val))
#define ENG4_PTR_SUB_BYTES(a, b)            ((s32)((const u8 *)(a) - (const u8 *)(b)))
#define ENG4_PTR_ADD_BYTES(base, off)       ((u8 *)(base) + (off))
#define ENG4_RELOC_ADD_BASE(data, off) \
    (*(u32 *)((u8 *)(data) + ((off) & ~3u)) += (u32)(data))
#define ENG4_IS_NULL_SLOT(ptr)              (!(*(const s32 *)&(ptr)))
#define ENG4_SLOT_IS_OCCUPIED(slot)         ((!(*(const s32 *)&(slot)->shape_obj)) == 0)
#define ENG4_SAFE_DELETE_2X(ptr, fn) \
    do { if (ptr) { if (ptr) (fn)(ptr); } } while (0)
#define ENG4_SAFE_DESTROY_V1_2X(obj) \
    do { if (obj) { if (obj) (obj)->vtbl->destroy(obj); } } while (0)
#define ENG4_SAFE_DELETE_WITH_DTOR(ptr, dtor_fn) \
    do { if (ptr) { if (ptr) { (dtor_fn)(ptr); psz_delete(ptr); } (ptr) = 0; } } while (0)
#define ENG4_SAFE_FREE_IF_2X(ptr) \
    do { if (ptr) { if (ptr) psz_delete_array(ptr); } } while (0)
#define ENG4_CLEAR_OBJ_BYTES(ptr, len)      crt_clear((u8 *)(ptr), (len))
#define ENG4_STRNCPY(dst, src, len)         crt_strncpy((char *)(dst), (const char *)(src), (len))

/* ---- Domain constants ---- */
#define EQUIP_DESC_CLASS_TYPE1              1
#define EQUIP_DESC_CLASS_TYPE2              0
#define EQUIP_DESC_CLASS_OTHER              3

#define ACTION_SLOT_COUNT                   20
#define ACTION_SLOT_NONE                    (-1)
#define STAGE_EFFECT_ID_NONE                65535u
#define STAGE_EFFECT_MODE_NONE              9
#define BATTLE_ANIM_KIND_SPECIAL            8
#define CHAR_STATUS_SLOT_COUNT              6
#define CHAR_COMBAT_MODE_EXTRA              2

#define REL_MAGIC_DSIF                      0x46495344u
#define REL_MAGIC_NOF0                      0x30464f4eu
#define REL_NOF0_HEADER_BYTES               16

#define ASYNC_MGR_ALLOC_SIZE                32u
#define ASYNC_FS_DMA_CHANNEL                3
#define ASYNC_TASK_STATE_PENDING            0u
#define ASYNC_TASK_STATE_READING            1u
#define ASYNC_TASK_STATE_ERROR              3u
#define ASYNC_TASK_STATE_CLOSED             4u
#define ASYNC_TASK_FLAG_ABORTED             1u

#define HEAP_SMALL_ARENA_SIZE               0x6000u
#define HEAP_DEFAULT_ALIGN                  16
#define HEAP_RINGBUF_ALIGN                  32

#define WM_PEER_QUEUE_COUNT                 3
#define WM_ERRCODE_OPERATING                2
#define WM_STATE_IDLE                       1
#define WM_STATE_STOPPING                   2
#define WM_AID_BROADCAST                    65535
#define WM_MP_PORT_GAME                     12
#define WM_MP_PRIO_NORMAL                   2

#define TOUCH_CALIB_CMD_A                   7
#define TOUCH_CALIB_PARAM_A                 0x1e
#define TOUCH_CALIB_WAIT_A                  8
#define TOUCH_CALIB_WAIT_B                  2
#define TOUCH_CALIB_TRIES                   5

#define QUADTREE_ALLOC_SIZE                 12u

#define NET_MAX_PACKET_WORDS                31
#define NET_PROTOCOL_VERSION                163
#define NET_MAX_PEERS                       4
#define NET_AID_NONE                        (-1)

#define DWC_STATE_IDLE                      0
#define DWC_STATE_LOGGED_IN                 3
#define DWC_STATE_READY                     4
#define DWC_STATE_HOST_MATCHING             6
#define DWC_STATE_CLIENT_MATCHING           8
#define DWC_STATE_IN_MATCH                  10
#define DWC_ERR_LOGIN_FAILED                1
#define DWC_ERR_MATCH_FAILED                2
#define DWC_PACKET_CAT_MAX                  0x10
#define DWC_PACKET_CAT_SYS                  0
#define DWC_PACKET_SUB_CONTROL              2
#define DWC_FRIEND_COUNT                    64
#define DWC_FRIEND_PAYLOAD_BYTES            20u
#define DWC_FRIEND_STATE_OFFLINE            0
#define DWC_FRIEND_STATE_ONLINE             1
#define DWC_FRIEND_STATE_PENDING            5
#define DWC_DIRTY_LIST_MIN                  1
#define DWC_DIRTY_LIST_MAX                  3

#define COL2D_MGR_ALLOC_SIZE                2480u
#define COL2D_SLOT_CAPACITY                 100
#define COL2D_HANDLE_INVALID                (-1)
#define COL2D_POOL_ALLOC_SIZE               16708u
#define COL2D_POOL_SHAPE_STRIDE             52
#define COL2D_POOL_OBJ_COUNT                96u
#define COL2D_POOL_OBJ_STRIDE               44u
#define COL2D_SHAPE_SEGMENT                 1u
#define COL2D_SHAPE_OBB                     2u

#define G2D_RES_MGR_ALLOC_SIZE              84u
#define G2D_RES_TABLE_BYTES                 0x120u
#define G2D_RES_SLOT_ALLOC_SIZE             36u
#define G2D_RES_SLOT_COUNT                  8
#define G2D_RES_BANK_COUNT                  3
#define G2D_RES_SLOT_INACTIVE               (~0u)
#define G2D_RES_LOAD_ALIGN                  (-32)
#define G2D_RES_HANDLE_INVALID              (-1)
#define G2D_OBJ_DEFAULT_PRIORITY            25u
#define G2D_BG_DATA_ALLOC_SIZE              92u

/* ---- Missing NitroSDK prototype (macro defined in nitro_sdk.h) ---- */
extern s32 FUN_0205a140(FSFile *file, void *dst, u32 len);

/* ---- Shared polymorphic object vtable helper ---- */
typedef struct Eng4Vtbl {
    void (*dtor)(void *self);
    void (*destroy)(void *self);
} Eng4Vtbl;

typedef struct Eng4VtblObj {
    const Eng4Vtbl *vtbl;
} Eng4VtblObj;

/* ==========================================================================
 * Subsystem 1: Equipment, Field/Battle Actors, Effects & Status Helpers
 * ========================================================================== */

typedef struct ActionSlotEntry {
    u8 data[20];
} ActionSlotEntry;

typedef struct ActionSlotTable {
    u8 active;                          /* +0x00 */
    u8 _pad01[3];
    s32 selected_idx;                   /* +0x04 */
    s32 count;                          /* +0x08 */
    ActionSlotEntry entries[ACTION_SLOT_COUNT]; /* +0x0c..+0x19b (400B) */
} ActionSlotTable;

typedef struct BattleAnimState {
    u32 _unk00;                         /* +0x00 */
    s32 active_flag;                    /* +0x04 */
} BattleAnimState;

typedef struct BattleAnimOwner {
    u32 _pad00[2];
    BattleAnimState *anim;              /* +0x08 */
    s32 anim_arg;                       /* +0x0c */
    u32 _pad10[8];
    s32 running;                        /* +0x30 */
} BattleAnimOwner;

typedef struct BattleAnimTask {
    u32 _pad00;
    s16 kind;                           /* +0x04 */
    u16 _pad06;
    s32 remaining_frames;               /* +0x08 */
    BattleAnimOwner *owner;             /* +0x0c */
} BattleAnimTask;

typedef struct StageEffectMgr {
    u8 _pad00[100];
    s32 active_mode;                    /* +0x64 */
} StageEffectMgr;

typedef struct StageEffectObj {
    const void *vtbl;                   /* +0x00 */
    u8 _base[132];                      /* +0x04..+0x87 */
    void *alloc_buf;                    /* +0x88 */
    u16 effect_id;                      /* +0x8c */
    u16 _pad8e;
    void *handle;                       /* +0x90 */
    s32 saved_mode;                     /* +0x94 */
} StageEffectObj;

typedef struct ActorGaugeObj {
    u8 _pad00[24];
    s16 max_val;                        /* +0x18 */
    u8 _pad1a[26];
    s32 cur_val;                        /* +0x34 */
} ActorGaugeObj;

typedef struct ActorHpObj {
    u8 _pad00[92];
    u16 max_hp;                         /* +0x5c */
    u8 _pad5e[240];
    u16 cur_hp;                         /* +0x14e */
} ActorHpObj;

typedef struct CharStatusHolder {
    u8 _pad00[32];
    u8 status_block[36];                /* +0x20..+0x43 */
    s8 combat_mode;                     /* +0x44 */
} CharStatusHolder;

typedef struct ActionFlagPacket {
    s32 kind;                           /* +0x00 */
    s32 _pad04[11];
    s32 status_mask;                    /* +0x30 */
    s32 resist_mask;                    /* +0x34 */
    s32 special_mask;                   /* +0x38 */
} ActionFlagPacket;

/* Subsystem 1 globals */
#define g_StageEffectObjVtbl            DAT_020fc7d8
#define g_StageEffectMgr                UNK_02108c84
#define g_FieldActorMgr                 DAT_02108cf4

extern u8 DAT_020fc7d8[];
extern StageEffectMgr *UNK_02108c84;
extern void *DAT_02108cf4;

/* Subsystem 1 external callees */
#define EquipDesc_TestCategory          FUN_020465c4
#define ActionSlotEntry_Ctor            FUN_020b74a8
#define ActionSlotEntry_Reset           FUN_020b74cc
#define BattleAnimState_Step            FUN_02098bc8
#define BattleAnimState_FinishSpecial   FUN_02098aa4
#define BattleAnimState_FinishNormal    FUN_02098a54
#define StageObjBase_Ctor               FUN_020407cc
#define StageEffectMgr_DetachHandle     FUN_02033db0
#define StageEffectMgr_FreeId           FUN_02037b88
#define FieldActorId_IsValid            FUN_02078198
#define FieldActorMgr_FindSlot          FUN_020352a4
#define FieldActorSlot_GetActor         FUN_020352c0
#define ActorGauge_IsDisabled           FUN_020375f0
#define ActorHp_IsDead                  FUN_0203ae60
#define CharStatus_HasFlag              FUN_020b6d7c
#define CharStatus_HasResist            FUN_020b6da4
#define CharStatus_HasSpecial           FUN_020b6db0
#define CharStatus_ApplyAttackFlags     FUN_020b940c
#define CharStatus_ApplyTechFlags       FUN_020b95b8

extern s32 FUN_020465c4(void *ctx, s32 category, void *desc);
extern void FUN_020b74a8(ActionSlotEntry *entry);
extern void FUN_020b74cc(ActionSlotEntry *entry);
extern void FUN_02098bc8(BattleAnimState *anim);
extern void FUN_02098aa4(BattleAnimState *anim, s32 param, s32 mode);
extern void FUN_02098a54(BattleAnimState *anim);
extern void FUN_020407cc(StageEffectObj *obj);
extern void FUN_02033db0(StageEffectMgr *mgr, void *handle);
extern void FUN_02037b88(StageEffectMgr *mgr, u16 effect_id);
extern s32 FUN_02078198(s32 actor_id);
extern void *FUN_020352a4(void *mgr, s32 actor_id);
extern void *FUN_020352c0(void *slot);
extern s32 FUN_020375f0(ActorGaugeObj *actor);
extern s32 FUN_0203ae60(ActorHpObj *actor);
extern s32 FUN_020b6d7c(void *status_block, s32 idx);
extern s32 FUN_020b6da4(void *status_block);
extern s32 FUN_020b6db0(void *status_block);
extern void FUN_020b940c(CharStatusHolder *holder, ActionFlagPacket *pkt, s32 extra);
extern void FUN_020b95b8(CharStatusHolder *holder, ActionFlagPacket *pkt, s32 extra);

/* Batch 12D Subsystem 1 functions */
#define EquipSlot_ClassifyDescriptor    FUN_020b5a24
#define ActionSlotTable_Ctor            FUN_020b74f0
#define BattleAnimTask_TickFrame        FUN_020b789c
#define StageEffectObj_Ctor             FUN_020b78fc
#define StageEffectObj_Release          FUN_020b7a34
#define FieldActor_ResolveById          FUN_020b7c38
#define ActorGauge_IsBelowPercent       FUN_020b7e90
#define ActorHp_IsAtOrBelowPercent      FUN_020b7efc
#define CharStatus_PackActionFlags      FUN_020b9378
#define BattleAnimTask_Finalize         FUN_020b99c4

extern s32 FUN_020b5a24(void *unused, void *ctx, void *desc);
extern ActionSlotTable *FUN_020b74f0(ActionSlotTable *table);
extern void FUN_020b789c(BattleAnimTask *task);
extern StageEffectObj *FUN_020b78fc(StageEffectObj *obj);
extern void FUN_020b7a34(StageEffectObj *obj);
extern void *FUN_020b7c38(s32 actor_id);
extern s32 FUN_020b7e90(ActorGaugeObj *actor, s32 threshold);
extern s32 FUN_020b7efc(ActorHpObj *actor, s32 percent);
extern void FUN_020b9378(CharStatusHolder *holder, ActionFlagPacket *pkt, s32 extra);
extern void FUN_020b99c4(BattleAnimTask *task);

/* ==========================================================================
 * Subsystem 2: Async File Loader, Heap, RingBuffer, WM Transport & NARC
 * ========================================================================== */

typedef struct WordPair2 {
    s32 w0;
    s32 w1;
} WordPair2;

typedef struct WordQuad4 {
    s32 w[4];
} WordQuad4;

typedef struct WordHex6 {
    s32 w[6];
} WordHex6;

typedef struct FSFileCopyLayout {
    WordPair2 head_pair;                /* +0x00 (8B) */
    s32 field08;                        /* +0x08 */
    s32 field0c;                        /* +0x0c */
    s32 field10;                        /* +0x10 */
    s32 field14;                        /* +0x14 */
    WordPair2 mid_pair;                 /* +0x18 (8B) */
    WordQuad4 quad_block;               /* +0x20 (16B) */
    WordHex6 tail_block;                /* +0x30 (24B) */
} FSFileCopyLayout;                     /* 0x48 (72B) */

typedef struct RelFileHeader {
    u32 magic;                          /* +0x00 ('DSIF') */
    u32 _pad04[2];
    s32 data_offset;                    /* +0x0c */
    u32 _pad10;
    s32 reloc_offset;                   /* +0x14 */
} RelFileHeader;

typedef struct RelDataHeader {
    u32 _pad00[2];
    s32 root_offset;                    /* +0x08 */
} RelDataHeader;

typedef struct RelNof0Header {
    u32 magic;                          /* +0x00 ('NOF0') */
    u32 _pad04;
    s32 entry_count;                    /* +0x08 */
    u32 _pad0c;
    u32 entries[1];                     /* +0x10 */
} RelNof0Header;

typedef struct AsyncTaskNode {
    const void *vtbl;                   /* +0x00 */
    u32 flags;                          /* +0x04 */
    u32 _pad08[3];
    struct AsyncTaskNode *next;         /* +0x14 */
    u32 _pad18;
    struct AsyncTaskNode *child_head;   /* +0x1c */
    u32 state;                          /* +0x20 */
    FSFile file;                        /* +0x24..+0x6b (72B) */
    void *dst_buf;                      /* +0x6c */
    u32 read_size;                      /* +0x70 */
    void *callback;                     /* +0x74 */
    void *target_owner;                 /* +0x78 */
    void *staging_buf;                  /* +0x7c */
    s32 buf_capacity;                   /* +0x80 */
    s32 extra_param;                    /* +0x84 */
    u32 request_id;                     /* +0x88 */
} AsyncTaskNode;

typedef struct HeapArenaState {
    u32 total_size;                     /* +0x00 */
    void *small_heap;                   /* +0x04 */
    u32 min_free_blocks;                /* +0x08 */
    void *main_heap;                    /* +0x0c */
} HeapArenaState;

typedef struct RingBuf {
    const void *vtbl;                   /* +0x00 */
    void *primary_buf;                  /* +0x04 */
    s32 capacity;                       /* +0x08 */
    s32 read_pos;                       /* +0x0c */
    s32 write_pos;                      /* +0x10 */
    s32 used_bytes;                     /* +0x14 */
    void *aux_buf;                      /* +0x18 */
    s32 aux_capacity;                   /* +0x1c */
    s32 overflow_flag;                  /* +0x20 */
} RingBuf;                              /* 0x24 (36B) */

typedef struct WirelessSession {
    const void *vtbl;                   /* +0x00 */
    u8 _pad04[24];
    RingBuf tx_ring;                    /* +0x1c..+0x3f (36B) */
    Eng4VtblObj *peer_queues[WM_PEER_QUEUE_COUNT]; /* +0x40..+0x4b */
    u32 _pad4c;
    void *work_buf;                     /* +0x50 */
} WirelessSession;

typedef struct WmTransportState {
    u8 _pad00[52];
    s32 send_error;                     /* +0x34 */
    u32 _pad38;
    s32 has_port_cb;                    /* +0x3c */
    u32 _pad40[4];
    s32 link_state;                     /* +0x50 */
    s32 _unk54;                         /* +0x54 */
    s32 port_id;                        /* +0x58 */
    s32 active_flag;                    /* +0x5c */
} WmTransportState;

/* Subsystem 2 globals (exact twin symbols preserved) */
#define g_AsyncFileMgr                  DAT_0211b280
#define g_AsyncFileMgrVtbl              DAT_020fc8a8
#define g_AsyncTaskVtbl                 DAT_020fc8c4
#define g_AsyncTaskVtblSym              UNK_020fc8c4
#define g_AsyncNextRequestId            UNK_0211b288
#define g_HeapArena                     DAT_0211b28c
#define g_HeapArenaBlk                  D_0211b28c
#define g_SmallHeapAlloc                DAT_0211b29c
#define g_MainHeapAlloc                 DAT_0211b2ac
#define g_HeapMinFreeBytes              D_020fc8d8
#define g_RingBufVtbl                   DAT_020fc8e4
#define g_WirelessSessionVtbl           D_020fc8f4
#define g_WirelessSessionPtr            D_0211b2bc
#define g_WirelessSession               DAT_0211b2bc
#define g_WmStateRec                    D_0211b2c0
#define g_WmState                       DAT_0211b2c0
#define g_WmActiveAid                   D_020fc950
#define g_TouchCalibParam               DAT_0211b378
#define g_NarcArchiveVtbl               DAT_020fc970

extern AsyncTaskNode *DAT_0211b280;
extern u8 DAT_020fc8a8[];
extern u8 DAT_020fc8c4[];
extern u8 UNK_020fc8c4[];
extern u32 UNK_0211b288;
extern HeapArenaState DAT_0211b28c;
extern HeapArenaState D_0211b28c;
extern s32 DAT_0211b29c;
extern s32 DAT_0211b2ac;
extern u32 D_020fc8d8;
extern u8 DAT_020fc8e4[];
extern u8 D_020fc8f4[];
extern void *D_0211b2bc;
extern void *DAT_0211b2bc;
extern WmTransportState D_0211b2c0;
extern WmTransportState DAT_0211b2c0;
extern s32 D_020fc950;
extern s32 DAT_0211b378;
extern u8 DAT_020fc970[];

/* Subsystem 2 external callees */
#define FS_Init                         FUN_02059cac
#define TaskNode_Ctor                   FUN_020b9cb0
#define TaskNode_Dtor                   FUN_020b9e28
#define TaskNode_FlushDeleted           FUN_020b9ebc
#define AsyncFileTask_MarkCancel        FUN_020ba730
#define HeapSys_FreeSmall               FUN_020ba940
#define OS_GetMainArenaLo               FUN_02067650
#define OS_GetMainArenaHi               FUN_0206763c
#define NNS_FndCreateExpHeapEx          FUN_02012168
#define NNS_FndAllocFromExpHeapEx       FUN_020121ac
#define NNS_FndInitAllocatorForExpHeap  FUN_02012890
#define HeapSys_QueryFreeStats          FUN_020ba8cc
#define OS_Terminate                    FUN_02068728
#define psz_new_aligned                 FUN_020ba8bc
#define WmTransport_Shutdown            FUN_020bbd78
#define NetSessionBase_Dtor             FUN_020bce18
#define WirelessSession_SendPacket      FUN_020bad70
#define WM_SetPortCallbackClear         FUN_02054c4c
#define WM_End                          FUN_02053d84
#define WmTransport_OnEndCallback       FUN_020bb538
#define WM_Disconnect                   FUN_02054210
#define WmTransport_OnDisconnectCb      FUN_020bb7b8
#define WM_SetMPDataToPort              FUN_02054680
#define WmTransport_OnSendMpCb          FUN_020bb9a4
#define TP_GetUserInfo                  FUN_0206aa10
#define TP_Init                         FUN_0206a998
#define TP_SetCalibrateParam            FUN_0206aaa4
#define TP_RequestAutoSamplingStart     FUN_0206ad64
#define TP_WaitBusy                     FUN_0206b280
#define TP_CheckError                   FUN_0206b298
#define TP_RequestSamplingAsync         FUN_0206abcc
#define TouchInput_ResetState           FUN_020bc150
#define ExpHeapWrap_Free                FUN_020c13ec

extern void FUN_02059cac(s32 dma_channel);
extern void FUN_020b9cb0(void *node, void *parent);
extern void FUN_020b9e28(void *node);
extern void FUN_020b9ebc(void *node);
extern void FUN_020ba730(void *task);
extern void FUN_020ba940(void *ptr);
extern u32 FUN_02067650(s32 arena_id);
extern u32 FUN_0206763c(s32 arena_id);
extern void *FUN_02012168(u32 start, u32 size, s32 opt_flag);
extern void *FUN_020121ac(void *heap, u32 size, s32 align);
extern void FUN_02012890(void *allocator, void *heap, s32 align);
extern void FUN_020ba8cc(u32 *out_free_bytes, u32 *out_max_block, s32 flag_a, s32 flag_b);
extern void FUN_02068728(void);
extern void *FUN_020ba8bc(u32 size, s32 align);
extern void FUN_020bbd78(void);
extern void FUN_020bce18(void *session);
extern void FUN_020bad70(void *session, u32 target, void *buf, u32 size);
extern s32 FUN_02054c4c(s32 port);
extern s32 FUN_02053d84(void (*cb)(void));
extern void FUN_020bb538(void);
extern s32 FUN_02054210(void (*cb)(void));
extern void FUN_020bb7b8(void);
extern s32 FUN_02054680(void (*cb)(void *), s32 arg, void *buf, u32 size, s32 aid_mask, s32 port, s32 prio);
extern void FUN_020bb9a4(void *arg);
extern void FUN_0206aa10(void *calib_param);
extern void FUN_0206a998(void);
extern void FUN_0206aaa4(void *calib_param);
extern void FUN_0206ad64(s32 cmd, s32 param);
extern void FUN_0206b280(s32 mask);
extern s32 FUN_0206b298(s32 mask);
extern void FUN_0206abcc(s32 arg0, s32 arg1, s32 *out_buf, s32 retries);
extern void FUN_020bc150(void);
extern void FUN_020c13ec(void *heap, void *ptr);

/* Batch 12D Subsystem 2 functions (psz_alloc_aligned & NARC_* bridged in psz_core.h) */
#define AsyncFileMgr_Ctor               FUN_020ba038
#define AsyncFileMgr_Create             FUN_020ba088
#define RelFile_RelocateInPlace         FUN_020ba440
#define AsyncFileMgr_CancelByTarget     FUN_020ba494
#define AsyncFileMgr_CancelByRequestId  FUN_020ba4d8
#define AsyncFileTask_CtorDirect        FUN_020ba518
#define FSFile_CopyDescriptor           FUN_020ba574
#define AsyncFileTask_CtorBuffered      FUN_020ba5c0
#define AsyncFileTask_Dtor              FUN_020ba620
#define AsyncFileTask_Delete            FUN_020ba648
#define AsyncFileTask_BeginRead         FUN_020ba6f8
#define AsyncFileTask_Abort             FUN_020ba748
#define HeapSys_InitMainArenas          FUN_020ba784
#define HeapSys_AllocSmall              FUN_020ba918
#define RingBuf_Ctor                    FUN_020ba948
#define RingBuf_Dtor                    FUN_020ba984
#define RingBuf_Delete                  FUN_020ba9a4
#define WirelessSession_Dtor            FUN_020bac04
#define WirelessSession_SendToGlobal    FUN_020bad50
#define WmTransport_EndSession          FUN_020bbb18
#define WmTransport_StartDisconnect     FUN_020bbbc4
#define WmTransport_SetMPData           FUN_020bbc44
#define TouchInput_InitAndCalibrate     FUN_020bc0bc

extern AsyncTaskNode *FUN_020ba038(AsyncTaskNode *mgr, void *parent);
extern AsyncTaskNode *FUN_020ba088(void);
extern void *FUN_020ba440(RelFileHeader *hdr);
extern void FUN_020ba494(void *target);
extern s32 FUN_020ba4d8(u32 request_id);
extern AsyncTaskNode *FUN_020ba518(AsyncTaskNode *task, const FSFileCopyLayout *src_file, void *dst_buf, u32 read_size, void *callback, void *owner_target, void *parent);
extern FSFileCopyLayout *FUN_020ba574(FSFileCopyLayout *dst, const FSFileCopyLayout *src);
extern AsyncTaskNode *FUN_020ba5c0(AsyncTaskNode *task, const FSFileCopyLayout *src_file, u8 *dst_buf, u32 read_size, s32 buf_capacity, s32 extra_param, void *callback, void *owner_target, void *parent);
extern AsyncTaskNode *FUN_020ba620(AsyncTaskNode *task);
extern AsyncTaskNode *FUN_020ba648(AsyncTaskNode *task);
extern void FUN_020ba6f8(AsyncTaskNode *task);
extern void FUN_020ba748(AsyncTaskNode *task);
extern void FUN_020ba784(void);
extern void *FUN_020ba918(u32 size);
extern RingBuf *FUN_020ba948(RingBuf *ring, s32 capacity, s32 aux_capacity);
extern RingBuf *FUN_020ba984(RingBuf *ring);
extern RingBuf *FUN_020ba9a4(RingBuf *ring);
extern WirelessSession *FUN_020bac04(WirelessSession *session);
extern void FUN_020bad50(u32 target, void *buf, u32 size);
extern s32 FUN_020bbb18(void);
extern s32 FUN_020bbbc4(void);
extern s32 FUN_020bbc44(void *buf, u32 size);
extern void FUN_020bc0bc(void);

/* ==========================================================================
 * Subsystem 3: Fixed-Point, NavMesh, QuadTree, NetSession & DWC Wi-Fi
 * ========================================================================== */

typedef struct NavVec2 {
    fx32 x;                             /* +0x00 */
    fx32 z;                             /* +0x04 */
} NavVec2;

typedef struct NavTriIndices {
    u16 idx[4];                         /* +0x00..+0x07 */
} NavTriIndices;

typedef struct NavBufHeader {
    u32 count;                          /* +0x00 */
    u32 borrowed;                       /* +0x04 */
    u32 capacity;                       /* +0x08 */
    void *data;                         /* +0x0c */
} NavBufHeader;                         /* 0x10 (16B) */

typedef struct NavVertexArray {
    u32 count;                          /* +0x00 */
    u32 borrowed;                       /* +0x04 */
    u32 capacity;                       /* +0x08 */
    NavVec2 *verts;                     /* +0x0c */
    u32 bounds[4];                      /* +0x10..+0x1f */
} NavVertexArray;                       /* 0x20 (32B) */

typedef struct NavMesh {
    u32 _pad00[2];
    NavVertexArray vertices;            /* +0x08..+0x27 (verts ptr at +0x14) */
    NavBufHeader triangles;             /* +0x28..+0x37 (data ptr at +0x34) */
    Eng4VtblObj *quadtree;              /* +0x38 */
} NavMesh;

typedef struct QuadTree {
    const void *vtbl;                   /* +0x00 */
    u32 node_count;                     /* +0x04 */
    void *nodes;                        /* +0x08 */
} QuadTree;

typedef struct NetSessionVtbl {
    void *slots[4];
    void (*dispatch_packet)(void *session, void *packet);
} NetSessionVtbl;

typedef struct NetPacketHdr {
    u8 word_len;                        /* +0x00 (total bytes = word_len * 4) */
    s8 sender_aid;                      /* +0x01 */
    u8 category;                        /* +0x02 */
    u8 subtype;                         /* +0x03 */
} NetPacketHdr;

typedef struct NetSessionBase {
    const NetSessionVtbl *vtbl;         /* +0x00 */
    s32 max_packet_words;               /* +0x04 */
    s32 _unk08;                         /* +0x08 */
    s8 peer_active[NET_MAX_PEERS];      /* +0x0c..+0x0f */
    s32 protocol_ver;                   /* +0x10 */
    s32 tx_bytes;                       /* +0x14 */
    s32 _unk18;                         /* +0x18 */
} NetSessionBase;

typedef struct FriendStatusRec {
    s8 status;                          /* +0x00 */
    s8 sub_state;                       /* +0x01 */
    s8 dirty;                           /* +0x02 */
    s8 _pad03;                          /* +0x03 */
    u8 payload[14];                     /* +0x04..+0x11 */
    s16 room_code;                      /* +0x12 */
    u8 payload_tail[4];                 /* +0x14..+0x17 */
} FriendStatusRec;                      /* 0x18 (24B) */

typedef struct DwcFriendData {
    u8 raw[12];
} DwcFriendData;

typedef struct DwcSession {
    const void *vtbl;                   /* +0x00 */
    s32 max_packet_words;               /* +0x04 */
    s32 _unk08;                         /* +0x08 */
    s8 peer_connected[NET_MAX_PEERS];   /* +0x0c..+0x0f */
    s32 protocol_ver;                   /* +0x10 */
    s32 tx_bytes;                       /* +0x14 */
    s32 _unk18;                         /* +0x18 */
    s8 state;                           /* +0x1c */
    s8 error_code;                      /* +0x1d */
    u8 _pad1e[2];
    void *peer_queues[NET_MAX_PEERS];   /* +0x20..+0x2f */
    s32 bitrate_shift;                  /* +0x30 */
    s32 bitrate_flags;                  /* +0x34 */
    u8 _pad38[20];
    s32 _unk4c;                         /* +0x4c */
    s32 _unk50;                         /* +0x50 */
    u8 _pad54[3700];
    s32 profile_id;                     /* +0xec8 (3784) */
    u8 _pad_ecc[76];
    u8 max_players;                     /* +0xf18 (3864) */
    s8 local_aid;                       /* +0xf19 (3865) */
    u8 _pad_f1a[2];
    s32 _unk_f1c;                       /* +0xf1c (3868) */
    s32 peer_timeout[NET_MAX_PEERS];    /* +0xf20..+0xf2f (3872) */
    u8 _pad_f30[8];
    void *dwc_heap;                     /* +0xf38 (3896) */
    u8 _pad_f3c[20];
    FriendStatusRec *friend_records;    /* +0xf50 (3920) */
} DwcSession;

typedef struct DwcGlobals {
    u32 _unk00;                         /* +0x00 */
    u32 _unk04;                         /* +0x04 */
    DwcSession *session;                /* +0x08 */
} DwcGlobals;

/* Subsystem 3 globals (exact twin symbols preserved) */
#define g_NavBoundsDefault              DAT_020fc990
#define g_QuadTreeVtbl                  DAT_020fc9a0
#define g_NetSessionBaseVtbl            UNK_020fc9bc
#define g_NetSessionRoot                UNK_0211b3b8
#define g_NetSessionActive              DAT_0211b3b8
#define g_DwcGlobals                    DAT_0211b3bc

extern u8 DAT_020fc990[];
extern u8 DAT_020fc9a0[];
extern u8 UNK_020fc9bc[];
extern void *UNK_0211b3b8;
extern NetSessionBase *DAT_0211b3b8;
extern DwcGlobals DAT_0211b3bc;

/* Subsystem 3 external callees */
#define psz_free_block                  FUN_020ba8b4
#define Fx32_MulInPlace                 FUN_020bc5e8
#define NavBounds_SetRange              FUN_020bc750
#define NavVec2_Copy                    FUN_020bc8c8
#define NetStat_ResetA                  FUN_020c5b1c
#define NetStat_ResetB                  FUN_020c5cec
#define FriendName_Reset                FUN_020c4434
#define DWC_ShutdownFriendsMatch        FUN_020e0544
#define DwcSession_ClearPeers           FUN_020bd198
#define ExpHeapWrap_Alloc               FUN_020c140c
#define RingBuf_PushPacket              FUN_020ba9cc
#define DwcSession_DropPeer             FUN_020bdd60
#define DWC_SendReliable                FUN_020e98e0
#define DWC_UpdateServersAsync          FUN_020e1140
#define DWC_SetConnectionClosedCallback FUN_020e13ac
#define DWC_SetUserRecvCallback         FUN_020e9968
#define DwcSession_OnBuddyDeletedThunk  FUN_020bd714
#define DwcSession_OnConnClosedThunk    FUN_020bd734
#define DwcSession_OnUserRecvThunk      FUN_020bd74c
#define DwcSession_OnFriendStatusChange FUN_020be14c
#define DwcSession_HandleControlPkt     FUN_020be3bc
#define NetSessionBase_DeliverPacket    FUN_020bce24
#define DWC_ConnectToAnybodyAsync       FUN_020e1208
#define DWC_ConnectToGameServerAsync    FUN_020e1268
#define DwcSession_OnEvalPlayerNoOp     FUN_020bd830
#define DwcSession_EnterMatch           FUN_020bda44
#define DwcSession_SetMatchFlag         FUN_020bddd8
#define DWC_CloseAllConnectionsHard     FUN_020e13cc
#define DwcSession_ClosePeerQueue       FUN_020bdd0c
#define DWC_ClearMatchState             FUN_020e34fc
#define FriendRoster_GetDwcFriendList   FUN_020c072c
#define DWC_IsValidFriendData           FUN_020dd6c4
#define DWC_IsBuddyFriendData           FUN_020dd250
#define FriendStatusRec_SetStatus       FUN_020be2f4

extern void FUN_020ba8b4(void *ptr);
extern fx32 *FUN_020bc5e8(fx32 *val, const fx32 *factor);
extern void FUN_020bc750(u32 *bounds, const void *min_v, const void *max_v);
extern void FUN_020bc8c8(NavVec2 *dst, const NavVec2 *src);
extern void FUN_020c5b1c(s32 val);
extern void FUN_020c5cec(s32 val);
extern void FUN_020c4434(void *buf);
extern void FUN_020e0544(void);
extern void FUN_020bd198(DwcSession *session);
extern void *FUN_020c140c(void *heap, u32 size, s32 align);
extern s32 FUN_020ba9cc(void *queue, void *packet);
extern void FUN_020bdd60(DwcSession *session, s32 aid);
extern s32 FUN_020e98e0(u8 aid, void *packet, s32 len);
extern void FUN_020e1140(s32 arg0, void (*cb0)(s32), s32 arg1, void (*cb1)(s32, u32, void *, u32), s32 arg2, void (*cb2)(void), s32 arg3);
extern void FUN_020e13ac(void (*cb)(void), s32 arg);
extern void FUN_020e9968(void (*cb)(void));
extern void FUN_020bd714(void);
extern void FUN_020bd734(void);
extern void FUN_020bd74c(void);
extern void FUN_020be14c(DwcSession *session, s32 index, u32 status, void *data, u32 len);
extern void FUN_020be3bc(DwcSession *session, NetPacketHdr *pkt);
extern void FUN_020bce24(void *session, void *pkt);
extern s32 FUN_020e1208(u8 max_players, void (*match_cb)(s32, u32, u32, u32, u32, u32), s32 arg0, void (*eval_cb)(void), s32 arg1);
extern s32 FUN_020e1268(s32 server_idx, void (*match_cb)(s32, u32, u32, u32, u32, u32), s32 arg0, void (*eval_cb)(void), s32 arg1);
extern void FUN_020bd830(void);
extern void FUN_020bda44(DwcSession *session);
extern void FUN_020bddd8(DwcSession *session, s32 flag);
extern void FUN_020e13cc(void);
extern void FUN_020bdd0c(DwcSession *session, s32 aid);
extern void FUN_020e34fc(void);
extern DwcFriendData *FUN_020c072c(void);
extern s32 FUN_020dd6c4(const DwcFriendData *friend_data);
extern s32 FUN_020dd250(const DwcFriendData *friend_data);
extern void FUN_020be2f4(FriendStatusRec *rec, s32 status);

/* Batch 12D Subsystem 3 functions */
#define Fx32_MulToDst                   FUN_020bc5cc
#define Fx32_AbsToDst                   FUN_020bc658
#define NavVertexArray_Ctor             FUN_020bc764
#define NavBuf_ReleaseVertices          FUN_020bc788
#define NavBuf_ReleaseTriangles         FUN_020bc7c4
#define NavMesh_Dtor                    FUN_020bc864
#define NavMesh_GetTriangleVertices     FUN_020bc894
#define QuadTree_Create                 FUN_020bcaf0
#define QuadTree_Ctor                   FUN_020bcb04
#define QuadTree_Dtor                   FUN_020bcb14
#define QuadTree_Delete                 FUN_020bcb38
#define NetSessionBase_Ctor             FUN_020bcdb4
#define NetSessionBase_Delete           FUN_020bce00
#define NetSession_DispatchPacket       FUN_020bce3c
#define FriendStatusRec_Ctor            FUN_020bceb4
#define DwcSession_ResetConnection      FUN_020bd1e8
#define DwcSession_AllocFromHeap        FUN_020bd2d4
#define DwcSession_BroadcastToQueues    FUN_020bd348
#define DwcSession_SendReliableAll      FUN_020bd3a0
#define DwcSession_OnLoginComplete      FUN_020bd670
#define DwcSession_OnFriendsUpdated     FUN_020bd6cc
#define DwcSession_OnFriendStatusThunk  FUN_020bd6ec
#define DwcSession_ProcessRecvBuffer    FUN_020bd76c
#define DwcSession_OnMatchCompleteThunk FUN_020bd800
#define DwcSession_StartHostMatch       FUN_020bd848
#define DwcSession_StartClientMatch     FUN_020bd8ac
#define DwcSession_OnMatchComplete      FUN_020bdb88
#define DwcSession_LeaveMatch           FUN_020bdcc0
#define DwcSession_ResetFriendStatuses  FUN_020bddf8
#define DwcSession_SyncFriendOnline     FUN_020bde30
#define DwcSession_MarkIdleFriendsPend  FUN_020bde84
#define DwcSession_FlagAllFriendsDirty  FUN_020bdec8
#define DwcSession_FlagFriendsDirtyList FUN_020bdef0
#define DwcSession_MarkFriendPairOnline FUN_020be1c4
#define FriendStatusRec_Reset           FUN_020be204
#define FriendStatusRec_GetRoomIndex    FUN_020be2d8
#define DwcSession_DisconnectAllPeers   FUN_020be37c

extern void FUN_020bc5cc(fx32 *dst, const fx32 *src, const fx32 *factor);
extern void FUN_020bc658(u32 *dst, const u32 *src);
extern NavVertexArray *FUN_020bc764(NavVertexArray *arr, NavVec2 *verts, u32 capacity);
extern NavBufHeader *FUN_020bc788(NavBufHeader *buf);
extern NavBufHeader *FUN_020bc7c4(NavBufHeader *buf);
extern NavMesh *FUN_020bc864(NavMesh *mesh);
extern void FUN_020bc894(NavMesh *mesh, s32 tri_index, NavVec2 *out_a, NavVec2 *out_b, NavVec2 *out_c);
extern QuadTree *FUN_020bcaf0(void);
extern QuadTree *FUN_020bcb04(QuadTree *tree);
extern QuadTree *FUN_020bcb14(QuadTree *tree);
extern QuadTree *FUN_020bcb38(QuadTree *tree);
extern NetSessionBase *FUN_020bcdb4(NetSessionBase *session);
extern NetSessionBase *FUN_020bce00(NetSessionBase *session);
extern void FUN_020bce3c(void *packet);
extern FriendStatusRec *FUN_020bceb4(FriendStatusRec *rec);
extern void FUN_020bd1e8(DwcSession *session);
extern void *FUN_020bd2d4(void *unused, u32 size, s32 align);
extern void FUN_020bd348(DwcSession *session, void *packet);
extern void FUN_020bd3a0(DwcSession *session, NetPacketHdr *packet);
extern void FUN_020bd670(DwcSession *session, s32 err, s32 profile_id);
extern void FUN_020bd6cc(s32 status);
extern void FUN_020bd6ec(s32 index, u32 status, void *data, u32 len);
extern void FUN_020bd76c(DwcSession *session, s32 aid, u8 *buf, s32 len);
extern void FUN_020bd800(s32 err, u32 cancel, u32 self_close, u32 host_close, u32 arg4, u32 arg5);
extern s32 FUN_020bd848(DwcSession *session);
extern s32 FUN_020bd8ac(DwcSession *session, s32 server_idx);
extern void FUN_020bdb88(DwcSession *session, s32 err, u32 cancel, u32 self_close, u32 host_close, u32 arg4, u32 arg5);
extern s32 FUN_020bdcc0(DwcSession *session);
extern void FUN_020bddf8(DwcSession *session);
extern void FUN_020bde30(DwcSession *session);
extern void FUN_020bde84(DwcSession *session);
extern void FUN_020bdec8(DwcSession *session);
extern void FUN_020bdef0(DwcSession *session, const s32 *indices, s32 count);
extern void FUN_020be1c4(DwcSession *session, s32 idx_a, s32 idx_b, u32 unused);
extern void FUN_020be204(FriendStatusRec *rec);
extern s32 FUN_020be2d8(const FriendStatusRec *rec);
extern void FUN_020be37c(DwcSession *session);

/* ==========================================================================
 * Subsystem 4: 2D Collision Handle Table, Hit-Node Pool & Shapes
 * ========================================================================== */

typedef struct Col2DVec2 {
    fx32 x;                             /* +0x00 */
    fx32 y;                             /* +0x04 */
} Col2DVec2;

typedef struct Col2DHitNode {
    u8 active;                          /* +0x00 */
    u8 _pad01[3];
    struct Col2DHitNode *next;          /* +0x04 */
} Col2DHitNode;

typedef struct Col2DShape {
    u32 type;                           /* +0x00 */
    Col2DVec2 origin;                   /* +0x04 */
    Col2DVec2 end_or_axis_x;            /* +0x0c */
    Col2DVec2 axis_y;                   /* +0x14 */
    Col2DVec2 half_extents;             /* +0x1c */
} Col2DShape;

typedef struct Col2DShapeObj {
    s32 owner_id;                       /* +0x00 */
    u32 flags;                          /* +0x04 */
    u32 layer_mask;                     /* +0x08 */
    VecFx32 world_pos;                  /* +0x0c..+0x17 */
    u32 _pad18[2];
    Col2DShape shape;                   /* +0x20 */
} Col2DShapeObj;

typedef struct Col2DSlot {
    u8 active;                          /* +0x00 */
    u8 group;                           /* +0x01 */
    u8 pending_free;                    /* +0x02 */
    u8 hit_count;                       /* +0x03 */
    u32 handle;                         /* +0x04 */
    Col2DHitNode *hit_head;             /* +0x08 */
    Col2DShapeObj *shape_obj;           /* +0x0c */
    struct Col2DSlot *prev;             /* +0x10 */
    struct Col2DSlot *next;             /* +0x14 */
} Col2DSlot;                            /* 0x18 (24B) */

typedef struct Col2DMgr {
    Col2DSlot slots[COL2D_SLOT_CAPACITY]; /* +0x000..+0x95f (2400B) */
    s32 next_handle;                    /* +0x960 (2400) */
    s32 active_count;                   /* +0x964 (2404) */
    Col2DSlot list_heads[3];            /* +0x968..+0x9af (72B) */
} Col2DMgr;                             /* 0x9b0 (2480B) */

typedef struct Col2DHitOwner {
    Col2DSlot *slot;                    /* +0x00 */
    void *pos;                          /* +0x04 */
    void *extra;                        /* +0x08 */
    u8 flags;                           /* +0x0c */
} Col2DHitOwner;

typedef struct Col2DHitDesc {
    Col2DSlot *slot;                    /* +0x00 */
    void *_unk04;                       /* +0x04 */
    void *pos;                          /* +0x08 */
    u8 flags;                           /* +0x0c */
} Col2DHitDesc;

typedef struct Col2DPool {
    u8 shape_used[96];                  /* +0x0000..+0x005f */
    u8 shape_records[96 * 52];          /* +0x0060..+0x13df */
    u8 _pad13e0[96];                    /* +0x13e0..+0x143f */
    u8 obj_records[96 * 44];            /* +0x1440..+0x24bf */
    Col2DHitNode *free_hit_head;        /* +0x24c0 */
} Col2DPool;

/* Subsystem 4 globals (exact twin symbols preserved) */
#define g_Col2DMgr                      DAT_0211b3d0
#define g_Col2DPool                     DAT_0211b3d4
#define g_Col2DShapeDefault             DAT_020f5c04
#define g_FxSinCosTable                 UNK_020ed83c

extern Col2DMgr *DAT_0211b3d0;
extern Col2DPool *DAT_0211b3d4;
extern u8 DAT_020f5c04[];
extern s16 UNK_020ed83c[];

/* Subsystem 4 external callees */
#define crt_sdiv                        FUN_0200a5ac
#define crt_destroy_array               FUN_0200c4d4
#define Vec2Fx32_Copy2D                 FUN_02034e8c
#define Vec2Fx32_Scale2D                FUN_02034e98
#define Col2DShape_InitDefault          FUN_020525a8
#define Col2D_TestShapePair             FUN_020bf938
#define Col2DHitNode_Fill               FUN_020bec10
#define Col2DMgr_FindSlotByHandle       FUN_020bee50
#define Col2DMgr_GetShapeObjByIndex     FUN_020bee7c
#define Col2DMgr_InsertShapeObj         FUN_020bef44
#define Col2DMgr_ReleaseSlot            FUN_020bef74
#define Col2DMgr_LinkSlotActive         FUN_020befd0
#define Col2DMgr_UnlinkSlotActive       FUN_020beff8
#define Col2DSlot_Reset                 FUN_020bf060
#define Col2DPool_GetInstance           FUN_020bf12c
#define Col2DPool_Ctor                  FUN_020bf138
#define Col2DPool_AllocShapeObj         FUN_020bf244
#define Col2DPool_FreeHitNode           FUN_020bf2bc
#define Col2DShapeObj_Dtor              FUN_020bf2fc
#define Col2DShapeObj_Init              FUN_020bf3ac
#define Vec2Fx32_MagSq                  FUN_020bf7d8
#define Col2DShape_GetCenter2D          FUN_020bf818
#define Col2D_TestCircleVsShape         FUN_020bfb84

extern s32 FUN_0200a5ac(s32 numer, s32 denom);
extern void FUN_0200c4d4(void *arr, u32 count, u32 stride, void *(*dtor)(void *));
extern void FUN_02034e8c(Col2DVec2 *dst, const Col2DVec2 *src);
extern void FUN_02034e98(Col2DVec2 *vec, fx32 scalar);
extern void FUN_020525a8(Col2DShape *shape, const void *default_cfg);
extern s32 FUN_020bf938(const Col2DShape *a, const Col2DShape *b, s32 out_mtv);
extern void FUN_020bec10(Col2DMgr *mgr, Col2DHitNode *node, u8 flags_a, void *pos_a, void *pos_b, u8 flags_b, Col2DShapeObj *shape_b);
extern Col2DSlot *FUN_020bee50(Col2DMgr *mgr, u32 handle);
extern Col2DShapeObj *FUN_020bee7c(Col2DMgr *mgr, s32 index);
extern s32 FUN_020bef44(Col2DMgr *mgr, Col2DShapeObj *obj);
extern void FUN_020bef74(Col2DMgr *mgr, Col2DSlot *slot);
extern void FUN_020befd0(Col2DMgr *mgr, Col2DSlot *slot);
extern void FUN_020beff8(Col2DMgr *mgr, Col2DSlot *slot);
extern void FUN_020bf060(Col2DSlot *slot);
extern Col2DPool *FUN_020bf12c(void);
extern Col2DPool *FUN_020bf138(Col2DPool *pool);
extern Col2DShapeObj *FUN_020bf244(Col2DPool *pool);
extern void FUN_020bf2bc(Col2DPool *pool, Col2DHitNode *node);
extern void *FUN_020bf2fc(void *obj);
extern void FUN_020bf3ac(Col2DShapeObj *obj, s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern u32 FUN_020bf7d8(const Col2DVec2 *vec);
extern void FUN_020bf818(const void *shape, Col2DVec2 *out_center);
extern s32 FUN_020bfb84(const void *circle, const void *shape, Col2DVec2 *out_mtv);

/* Batch 12D Subsystem 4 functions */
#define Col2DMgr_Create                 FUN_020be404
#define Col2DMgr_Destroy                FUN_020be428
#define Col2DMgr_Ctor                   FUN_020be45c
#define Col2DMgr_ActivateHandle         FUN_020be490
#define Col2DMgr_DeactivateHandle       FUN_020be4b4
#define Col2DMgr_SetSlotPosition        FUN_020be534
#define Col2D_CompareSlotShapes         FUN_020be758
#define Col2DMgr_RecordHitPair          FUN_020beb44
#define Col2DHitList_Append             FUN_020becac
#define Col2DMgr_RegisterObject         FUN_020beccc
#define Col2DMgr_MarkHandlePendingFree  FUN_020bed1c
#define Col2DMgr_InitSlots              FUN_020bedb4
#define Col2DMgr_ClearAllSlots          FUN_020bedf0
#define Col2DMgr_InsertIntoGroupList    FUN_020bef98
#define Col2DSlot_UnlinkFromList        FUN_020bf048
#define Col2DSlot_ClearHitList          FUN_020bf0b4
#define Col2DPool_Create                FUN_020bf0d8
#define Col2DPool_Destroy               FUN_020bf0f8
#define Col2DPool_FreeShapeRecord       FUN_020bf230
#define Col2DPool_AllocHitNode          FUN_020bf29c
#define Col2DShapeObj_Ctor              FUN_020bf2d8
#define Col2DSegment_Init               FUN_020bf694
#define Col2DObb_InitFromAngle          FUN_020bf6e0
#define Col2DShape_GetCenterVec3        FUN_020bf870
#define Vec2Fx32_Normalize              FUN_020bfa04
#define Col2D_TestShapeVsCircle         FUN_020bfdc8

extern s32 FUN_020be404(void);
extern void FUN_020be428(void);
extern Col2DMgr *FUN_020be45c(Col2DMgr *mgr);
extern void FUN_020be490(Col2DMgr *mgr, u32 handle);
extern void FUN_020be4b4(Col2DMgr *mgr, u32 handle);
extern void FUN_020be534(Col2DMgr *mgr, s32 index, const VecFx32 *pos);
extern s32 FUN_020be758(void *unused, const Col2DSlot *slot_a, const Col2DSlot *slot_b);
extern void FUN_020beb44(Col2DMgr *mgr, const Col2DHitOwner *owner, const Col2DHitDesc *desc);
extern void FUN_020becac(void *unused, Col2DSlot *slot, Col2DHitNode *node);
extern s32 FUN_020beccc(Col2DMgr *mgr, s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void FUN_020bed1c(Col2DMgr *mgr, u32 handle);
extern void FUN_020bedb4(Col2DMgr *mgr);
extern void FUN_020bedf0(Col2DMgr *mgr);
extern void FUN_020bef98(Col2DMgr *mgr, s32 group_idx, Col2DSlot *slot);
extern void FUN_020bf048(void *unused_mgr, Col2DSlot *slot);
extern void FUN_020bf0b4(Col2DSlot *slot);
extern s32 FUN_020bf0d8(void);
extern void FUN_020bf0f8(void);
extern void FUN_020bf230(Col2DPool *pool, const void *record);
extern Col2DHitNode *FUN_020bf29c(Col2DPool *pool);
extern Col2DShapeObj *FUN_020bf2d8(Col2DShapeObj *obj);
extern void FUN_020bf694(Col2DShape *shape, const Col2DVec2 *start_pt, const Col2DVec2 *end_pt);
extern void FUN_020bf6e0(Col2DShape *shape, const Col2DVec2 *center, fx32 width, fx32 height, u16 angle);
extern void FUN_020bf870(const void *shape, VecFx32 *out_pos);
extern void FUN_020bfa04(Col2DVec2 *vec);
extern s32 FUN_020bfdc8(const void *shape, const void *circle, Col2DVec2 *out_mtv);

/* ==========================================================================
 * Subsystem 5: LocalNetSession, 2D Resource Manager & BG Layer
 * ========================================================================== */

typedef struct G2dSlotPayload {
    void *data_buf;                     /* +0x00 */
    void *aux_buf;                      /* +0x04 */
} G2dSlotPayload;

typedef struct G2dSlotOwner {
    G2dSlotPayload *payload;            /* +0x00 */
} G2dSlotOwner;

typedef struct G2dResSlot {
    G2dSlotPayload *payload;            /* +0x00 */
    u32 _unk04;                         /* +0x04 */
    u32 state;                          /* +0x08 (~0u = inactive) */
    u32 _unk0c;                         /* +0x0c */
    u32 char_ready;                     /* +0x10 */
    u32 pltt_ready;                     /* +0x14 */
    u32 _unk18;                         /* +0x18 */
    u32 async_req_a;                    /* +0x1c */
    u32 async_req_b;                    /* +0x20 */
} G2dResSlot;                           /* 0x24 (36B) */

typedef struct G2dVramSlotMgr {
    u8 raw[20];
} G2dVramSlotMgr;

typedef struct G2dResMgr {
    G2dResSlot **slots;                 /* +0x00 */
    u32 bank_flags[G2D_RES_BANK_COUNT]; /* +0x04..+0x0f */
    G2dVramSlotMgr vram_mgrs[G2D_RES_BANK_COUNT]; /* +0x10..+0x4b (60B) */
    u32 _unk4c;                         /* +0x4c */
    u32 _unk50;                         /* +0x50 */
} G2dResMgr;                            /* 0x54 (84B) */

typedef struct G2dAnimChild {
    void *anim_ctx;                     /* +0x00 */
    u32 _pad04[4];
    u8 frame_state[4];                  /* +0x14 */
} G2dAnimChild;

typedef struct G2dAnimTask {
    G2dAnimChild *child;                /* +0x00 */
    u32 _pad04[4];
    u32 finished;                       /* +0x14 */
    u32 playing;                        /* +0x18 */
} G2dAnimTask;

typedef struct G2dObjBase {
    const void *vtbl;                   /* +0x00 */
    u32 _unk04;                         /* +0x04 */
    u32 priority;                       /* +0x08 */
    u32 _unk0c;                         /* +0x0c */
    u32 _unk10;                         /* +0x10 */
    u32 _unk14;                         /* +0x14 */
} G2dObjBase;

typedef struct G2dScrHeader {
    u32 _unk00;                         /* +0x00 */
    u32 _unk04;                         /* +0x04 */
    u32 data_bytes;                     /* +0x08 */
} G2dScrHeader;

typedef struct G2dPlttHeader {
    u32 _unk00[4];
    u32 data_bytes;                     /* +0x10 */
} G2dPlttHeader;

typedef struct G2dBgLayerData {
    u32 _unk00;                         /* +0x00 */
    u32 _unk04;                         /* +0x04 */
    u32 _unk08;                         /* +0x08 */
    u32 res_hdr[3];                     /* +0x0c..+0x17 */
    u32 char_res;                       /* +0x18 */
    G2dPlttHeader *pltt_res;            /* +0x1c */
    G2dScrHeader *scr_res;              /* +0x20 */
    u32 char_offset;                    /* +0x24 */
    u32 pltt_offset;                    /* +0x28 */
    u32 _res_tail[6];                   /* +0x2c..+0x43 */
    u32 vram_char_addr;                 /* +0x44 */
    u32 vram_scr_addr;                  /* +0x48 */
    u32 vram_pltt_addr;                 /* +0x4c */
    u32 scr_bytes;                      /* +0x50 */
    u32 pltt_bytes;                     /* +0x54 */
    u32 bg_id;                          /* +0x58 */
} G2dBgLayerData;                       /* 0x5c (92B) */

typedef struct G2dBgLayer {
    G2dBgLayerData *data;               /* +0x00 */
} G2dBgLayer;

/* Subsystem 5 globals (exact twin symbols preserved) */
#define g_LocalNetSessionVtbl           DAT_020fca7c
#define g_G2dResMgr                     DAT_0211c860
#define g_G2dObjBaseVtbl                DAT_020fcb00

extern u8 DAT_020fca7c[];
extern G2dResMgr *DAT_0211c860;
extern u8 DAT_020fcb00[];

/* Subsystem 5 external callees */
#define NNS_G2dInitImageProxy           FUN_0201347c
#define G2dResSlot_Ctor                 FUN_020c29bc
#define G2dResSlot_Reset                FUN_020c2a58
#define VramNodePool_GetInstance        FUN_020c3aec
#define VramNodePool_ResetAll           FUN_020c3be0
#define File_LoadSync                   FUN_020ba374
#define NNS_G2dGetUnpackedBGCharData    FUN_02012aa4
#define NNS_G2dGetUnpackedPaletteData   FUN_02012ae0
#define NNS_G2dGetUnpackedCellBank      FUN_02012b3c
#define NNS_G2dGetUnpackedScreenData    FUN_02012a24
#define NNS_G2dGetUnpackedPlttCompress  FUN_02012a60
#define NNS_G2dTickAnimController       FUN_020128d8
#define G2dBgResHdr_Init                FUN_020c2b30
#define NNS_G2dBGSetup                  FUN_02015c1c
#define G2dResMgr_ReleaseBgResources    FUN_020c2974

extern void FUN_0201347c(G2dVramSlotMgr *mgr);
extern G2dResSlot *FUN_020c29bc(G2dResSlot *slot);
extern void FUN_020c2a58(G2dResSlot *slot);
extern void *FUN_020c3aec(void);
extern void FUN_020c3be0(void *pool);
extern void *FUN_020ba374(const void *path, u32 *out_size, s32 align);
extern s32 FUN_02012aa4(void *raw_data, void **out_char);
extern s32 FUN_02012ae0(void *raw_data, void **out_pltt);
extern s32 FUN_02012b3c(void *raw_data, u32 out_bank);
extern s32 FUN_02012a24(void *raw_data, void **out_scr);
extern s32 FUN_02012a60(void *raw_data, void **out_pltt);
extern s32 FUN_020128d8(void *anim_ctx, void *frame_state);
extern void FUN_020c2b30(u32 *res_hdr);
extern void FUN_02015c1c(u32 bg_id, G2dScrHeader *scr, G2dPlttHeader *pltt, u32 char_res, u32 char_off, u32 pltt_off, u32 vram_scr, u32 vram_pltt);
extern void FUN_020c2974(G2dResMgr *mgr, u32 *res_hdr);

/* Batch 12D Subsystem 5 functions */
#define LocalNetSession_Ctor            FUN_020c1f3c
#define LocalNetSession_DispatchPacket  FUN_020c1f70
#define G2dResMgr_Ctor                  FUN_020c1f94
#define G2dResMgr_GetInstance           FUN_020c1fc8
#define G2dResMgr_InitInstance          FUN_020c1fe0
#define G2dResMgr_InitSlots             FUN_020c200c
#define G2dResMgr_ResetActiveSlots      FUN_020c20ec
#define G2dRes_LoadCharAndPlttSync      FUN_020c21a8
#define G2dRes_LoadCellSync             FUN_020c21f0
#define G2dRes_LoadScreenAndPlttSync    FUN_020c2228
#define G2dAnimTask_StepFrame           FUN_020c2524
#define G2dResMgr_IsSlotReady           FUN_020c2608
#define G2dResMgr_ReleaseHandle         FUN_020c2624
#define G2dSlotOwner_Delete             FUN_020c2a08
#define G2dObjBase_Ctor                 FUN_020c2aa8
#define G2dObjBase_Delete               FUN_020c2ac4
#define G2dBgLayer_Ctor                 FUN_020c2b50
#define G2dBgLayerData_Ctor             FUN_020c2ca8
#define G2dBgLayerData_CommitToHw       FUN_020c2cdc

extern NetSessionBase *FUN_020c1f3c(NetSessionBase *session);
extern void FUN_020c1f70(NetSessionBase *session, NetPacketHdr *packet);
extern G2dResMgr *FUN_020c1f94(G2dResMgr *mgr);
extern G2dResMgr *FUN_020c1fc8(void);
extern void FUN_020c1fe0(void);
extern void FUN_020c200c(G2dResMgr *mgr);
extern void FUN_020c20ec(G2dResMgr *mgr);
extern void *FUN_020c21a8(void *unused, void **out_char, void **out_pltt, const void *path);
extern void *FUN_020c21f0(void *unused, u32 out_bank, const void *path);
extern void *FUN_020c2228(void *unused, void **out_scr, void **out_pltt, const void *path);
extern void FUN_020c2524(G2dAnimTask *task);
extern s32 FUN_020c2608(G2dResMgr *mgr, s32 handle);
extern void FUN_020c2624(G2dResMgr *mgr, s32 *handle_ptr);
extern G2dSlotOwner *FUN_020c2a08(G2dSlotOwner *owner);
extern G2dObjBase *FUN_020c2aa8(G2dObjBase *obj);
extern G2dObjBase *FUN_020c2ac4(G2dObjBase *obj);
extern G2dBgLayer *FUN_020c2b50(G2dBgLayer *layer);
extern G2dBgLayerData *FUN_020c2ca8(G2dBgLayerData *data);
extern void FUN_020c2cdc(G2dBgLayerData *data);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_ENGINE_V4_H */
