/* Clean-room structs and symbol bridges for Phantasy Star Zero BitSet,
 * EnemySpawnMgr, AreaCoord, StatusTimers, StageTrigger, CanvasBitmap, and
 * StageData/StagePortal subsystems (0x0207f048..0x02080fc8).
 */
#ifndef PSZ_STATUS_H
#define PSZ_STATUS_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Constants */
#define BITSET_BITS_PER_WORD        32u
#define BITSET_WORD_BYTES           4u
#define BITSET_WORD_SHIFT           5
#define BITSET_BIT_MASK             31u
#define SPAWN_MGR_BITS_PER_GROUP    512u
#define SPAWN_MGR_GROUP_SHIFT       9
#define SPAWN_MGR_ENTRY_LIMIT       128
#define SPAWN_MGR_SUB_COUNT         4
#define SPAWN_MGR_ZONE_NONE         (-1)

#define STATUS_AILMENT_NONE         (-1)
#define STATUS_AILMENT_NONE_U32     (~0u)
#define STATUS_AILMENT_FREEZE       1
#define STATUS_AILMENT_SLOW         5
#define STATUS_AILMENT_COUNT        6
#define STATUS_LEVEL_MIN            1
#define STATUS_LEVEL_MAX            5
#define STATUS_BUFF_SLOTS           2
#define STATUS_TICK_DEFAULT_FX      0xbb8000
#define STATUS_SCALE_ONE_FX         4096
#define STATUS_SCALE_SLOW_FX        0xccd

#define STAGE_TRIGGER_OBJ_BYTES     76u
#define STAGE_TRIGGER_BASE_KIND     8
#define STAGE_TRIGGER_SUB_KIND      11
#define STAGE_TRIGGER_MASK_INIT     31
#define STAGE_TRIGGER_CHECK_CAT     5
#define STAGE_NET_READY_GROUP       7
#define STAGE_NET_READY_SUB         5
#define STAGE_NET_READY_SIZE        8
#define STAGE_ACTION_STATE_IDLE     0
#define STAGE_ACTION_STATE_ACTIVE   3

#define CANVAS_WIDTH                128
#define CANVAS_PIXELS_BYTES         768
#define CANVAS_BITMAP_BYTES         772u
#define CANVAS_NET_PKT_BYTES        780u
#define CANVAS_NET_OPCODE_INIT      1
#define CANVAS_NET_OPCODE_SEND      195
#define CANVAS_NET_TYPE_BITMAP      2
#define CANVAS_PLAYER_MAX           4
#define CANVAS_CATEGORY_MAX         3
#define STAGE_DATA_PRESET_COUNT     7
#define STAGE_DATA_PRESET_BYTES     0x151c
#define STAGE_DATA_TOTAL_BYTES      15440u
#define STAGE_PATH_BUF_BYTES        0x40
#define STAGE_PORTAL_OBJ_BYTES      192u

/* BitSet (16 bytes) */
typedef struct BitSet {
    u32 *words;                     /* +0x00: allocated bit word array */
    u32 bit_cap;                    /* +0x04: total bit capacity */
    u32 word_count;                 /* +0x08: number of 32-bit words */
    u32 set_count;                  /* +0x0c: count of currently set bits */
} BitSet;

/* EnemySpawnMgr (16 bytes) */
typedef struct EnemySpawnMgr {
    BitSet *bitset;                 /* +0x00: owned BitSet allocation */
    s32 group_count;                /* +0x04: number of 512-bit groups */
    s32 active_zone;                /* +0x08: active zone id (-1 = none) */
    u32 check_zone;                 /* +0x0c: non-zero to enforce zone filter */
} EnemySpawnMgr;

typedef struct SpawnZoneKey {
    s8 area_type;                   /* +0x00 */
    s8 zone_id;                     /* +0x01 */
} SpawnZoneKey;

typedef struct SpawnSingleDesc {
    s8 _unk00;                      /* +0x00 */
    s8 sub_idx;                     /* +0x01 */
    s8 _pad02[3];                   /* +0x02..+0x04 */
    s8 zone_id;                     /* +0x05 */
    s8 group_idx;                   /* +0x06 */
    s8 _pad07;                      /* +0x07 */
    s16 entry_id;                   /* +0x08 */
    s8 enable_mode;                 /* +0x0a */
} SpawnSingleDesc;

typedef struct SpawnBatchDesc {
    s8 _unk00;                      /* +0x00 */
    s8 sub_idx;                     /* +0x01 */
    s8 _pad02[3];                   /* +0x02..+0x04 */
    s8 zone_id;                     /* +0x05 */
    s8 group_idx;                   /* +0x06 */
    s8 _pad07;                      /* +0x07 */
    s16 entry_ids[4];               /* +0x08..+0x0f */
    s8 enable_mode;                 /* +0x10 */
    u8 apply_all_flag;              /* +0x11 */
} SpawnBatchDesc;

/* AreaCoord (4 bytes) */
typedef struct AreaCoord {
    s8 is_field;                    /* +0x00: 1 = field/dungeon, 0 = city */
    s8 sub_zone;                    /* +0x01 */
    s8 block_idx;                   /* +0x02 */
    s8 _pad03;                      /* +0x03 */
} AreaCoord;

typedef struct AreaCoordVol {
    volatile s8 is_field;           /* +0x00 */
    volatile s8 sub_zone;           /* +0x01 */
    volatile s8 block_idx;          /* +0x02 */
    volatile s8 _pad03;             /* +0x03 */
} AreaCoordVol;

/* StatusTimers (36 bytes) */
typedef struct StatusAilment {
    s32 type;                       /* +0x00: active ailment id (-1 = none) */
    fx32 tick_timer;                /* +0x04: periodic DoT countdown */
    fx32 duration;                  /* +0x08: remaining ailment duration */
    s32 level;                      /* +0x0c: ailment strength level (1..5) */
} StatusAilment;

typedef struct StatusBuff {
    fx32 duration;                  /* +0x00: remaining buff/debuff duration */
    s32 level;                      /* +0x04: signed level (-5..+5) */
} StatusBuff;

typedef struct StatusTimers {
    u32 owner_id;                   /* +0x00: owning actor id */
    StatusAilment ailment;          /* +0x04..+0x13 */
    StatusBuff buffs[2];            /* +0x14..+0x23 */
} StatusTimers;

typedef struct StatusBuffSync {
    s8 level;                       /* +0x00: signed level (-5..+5) */
    u8 _pad01[3];                   /* +0x01..+0x03 */
    fx32 duration;                  /* +0x04 */
} StatusBuffSync;

typedef struct StatusSyncState {
    s8 ailment_type;                /* +0x00 */
    s8 ailment_level;               /* +0x01 */
    u8 _pad02[2];                   /* +0x02..+0x03 */
    fx32 ailment_duration;          /* +0x04 */
    StatusBuffSync buffs[2];        /* +0x08..+0x17 */
} StatusSyncState;

/* StageTrigger & StageNet */
typedef struct StageTriggerMeta {
    s32 pos_id;                     /* +0x00 */
    s32 req_flag;                   /* +0x04 */
    s8 zone_id;                     /* +0x08 */
    u8 _pad09[3];                   /* +0x09..+0x0b */
} StageTriggerMeta;

typedef struct StageTriggerSource {
    StageTriggerMeta *meta;         /* +0x00 */
} StageTriggerSource;

typedef struct StageTriggerObj {
    void *vtable;                   /* +0x00 */
    StageTriggerSource *source;     /* +0x04 */
    u8 _pad08[0x28];                /* +0x08..+0x2f */
    void *sub_vtable;               /* +0x30 */
    u8 _pad34[0x0c];                /* +0x34..+0x3f */
    u16 state_flags;                /* +0x40 */
    u16 trigger_mask;               /* +0x42 */
    StageTriggerMeta *meta;         /* +0x44 */
    s32 ready;                      /* +0x48 */
} StageTriggerObj;                  /* 76 (0x4c) bytes */

typedef struct StageZoneGlobal {
    u8 _pad00[0x20];                /* +0x00..+0x1f */
    s32 active_zone;                /* +0x20 */
} StageZoneGlobal;

typedef struct StageNetReadyPacket {
    u32 header;                     /* +0x00 */
    u32 session_val;                /* +0x04 */
} StageNetReadyPacket;

typedef struct StageActionArg {
    u32 _unk00;                     /* +0x00 */
    u32 _unk04;                     /* +0x04 */
    u32 mode;                       /* +0x08 */
} StageActionArg;

/* CanvasBitmap, CanvasNet, StageData & StagePortal */
typedef struct CanvasBitmap {
    u8 pixels[CANVAS_PIXELS_BYTES]; /* +0x000..+0x2ff: 128x48 1bpp bitmap */
    u32 meta;                       /* +0x300..+0x303 */
} CanvasBitmap;                     /* 772 (0x304) bytes */

typedef struct CanvasNetPacket {
    u8 opcode;                      /* +0x000 */
    s8 sender_id;                   /* +0x001 */
    u8 packet_type;                 /* +0x002 */
    u8 sub_type;                    /* +0x003 */
    s16 seq;                        /* +0x004 */
    u8 slot_id;                     /* +0x006 */
    u8 _pad07;                      /* +0x007 */
    u8 pixels[CANVAS_PIXELS_BYTES]; /* +0x008..+0x307 */
    u8 mode;                        /* +0x308 */
    u8 _pad309;                     /* +0x309 */
    u8 tail[2];                     /* +0x30a..+0x30b */
} CanvasNetPacket;                  /* 780 (0x30c) bytes */

typedef struct StagePortalObj {
    void *vtable;                   /* +0x00 */
    u8 _pad04[0x2c];                /* +0x04..+0x2f */
    void *sub_vtable;               /* +0x30 */
    u8 _pad34[0x18];                /* +0x34..+0x4b */
    void *child_obj;                /* +0x4c */
    u8 _pad50[0x10];                /* +0x50..+0x5f */
    void *extra_buf;                /* +0x60 */
    u8 _pad64[0x5c];                /* +0x64..+0xbf */
} StagePortalObj;                   /* 192 (0xc0) bytes */

/* Function bridges: Batch 4B targets (65 functions) */
#define BitSet_Ctor                     FUN_0207f048
#define BitSet_Dtor                     FUN_0207f060
#define BitSet_GetBit                   FUN_0207f078
#define BitSet_SetBit                   FUN_0207f0b4
#define BitSet_ClearBit                 FUN_0207f0ec
#define BitSet_ResolveBit               FUN_0207f12c
#define BitSet_Alloc                    FUN_0207f154
#define BitSet_ClearAll                 FUN_0207f178

#define EnemySpawnMgr_Ctor              FUN_0207f194
#define EnemySpawnMgr_Dtor              FUN_0207f1c4
#define EnemySpawnMgr_OnEnter           FUN_0207f1e4
#define EnemySpawnMgr_Reset             FUN_0207f1f8
#define EnemySpawnMgr_Query             FUN_0207f20c
#define EnemySpawnMgr_HandleA           FUN_0207f270
#define EnemySpawnMgr_HandleB           FUN_0207f2b0
#define EnemySpawnMgr_SetScale          FUN_0207f308
#define EnemySpawnMgr_MatchZone         FUN_0207f334

#define AreaCoord_Ctor                  FUN_0207f3fc
#define AreaCoord_Init                  FUN_0207f40c
#define AreaCoord_Reset                 FUN_0207f418
#define AreaCoord_EqualsBlock           FUN_0207f430
#define AreaCoord_Equals                FUN_0207f45c
#define AreaCoord_EqualsRaw             FUN_0207f47c
#define AreaCoord_IsValid               FUN_0207f4b4

#define StatusAilment_Reset             FUN_0207f4d4
#define StatusBuff_Reset                FUN_0207f4e4
#define StatusTimers_Ctor               FUN_0207f4ec
#define StatusTimers_Reset              FUN_0207f4fc
#define StatusTimers_ClearAilment       FUN_0207f51c
#define StatusTimers_ClearBuff          FUN_0207f528
#define StatusTimers_GetAilmentType     FUN_0207f770
#define StatusTimers_GetFreezeScale     FUN_0207f774
#define StatusTimers_GetBuffLevel       FUN_0207f79c
#define StatusTimers_GetTickInterval    FUN_0207f7a4
#define StatusTimers_GetAilmentDuration FUN_0207f7d8
#define StatusTimers_GetBuffDuration    FUN_0207f8b0
#define StatusTimers_GetBuffScale       FUN_0207f8dc
#define StatusTimers_GetSlowScale       FUN_0207f920
#define StatusTimers_ExportState        FUN_0207f934
#define StatusTimers_ImportState        FUN_0207f960

#define StageTrigger_Create             FUN_0207f9d0
#define StageTrigger_Ctor               FUN_0207f9e8
#define StageTrigger_Dtor               FUN_0207fa48
#define StageTrigger_Delete             FUN_0207fa5c
#define StageTrigger_CanActivate        FUN_0207fa78
#define StageTrigger_ApplyZone          FUN_0207faa8
#define StageTrigger_MarkReady          FUN_0207fac0
#define StageNet_SendReadyPacket        FUN_0207fde4
#define StageAction_SetStateFromArg     FUN_0207ffc4

#define CanvasBitmap_Expand2Bpp         FUN_02080b74
#define CanvasBitmap_Expand1BppToBytes  FUN_02080bb0
#define CanvasBitmap_Expand1BppTo2Bpp   FUN_02080be4
#define CanvasBitmap_Clear              FUN_02080d10
#define CanvasBitmap_Copy               FUN_02080d20
#define CanvasBitmap_Unpack1Bpp         FUN_02080d34
#define CanvasBitmap_Pack1Bpp           FUN_02080d3c
#define CanvasBitmap_GetBytePtr         FUN_02080d4c
#define CanvasNet_SendBitmap            FUN_02080d78
#define CanvasNet_HandleBitmap          FUN_02080e04
#define CanvasNet_StoreBitmap           FUN_02080e34
#define StageData_ClearBuffer           FUN_02080e7c
#define StageData_LoadTables            FUN_02080e90
#define StageData_IsActiveGameState     FUN_02080ed4
#define StagePortal_Create              FUN_02080eec
#define StagePortal_Dtor                FUN_02080fc8

/* External helper bridges */
#define psz_new_array                   FUN_020ba8a0
#define psz_delete_buf                  FUN_020ba8b4
#define crt_abs                         FUN_02000ec4
#define EnemySpawnMgr_ApplyBits         FUN_0207f34c
#define StageObjBase_Ctor               FUN_0203020c
#define StageObjBase_Dtor               FUN_020303bc
#define StageObjBase_SetPos             FUN_020304b8
#define StageObjBase_GetOwner           FUN_0203068c
#define StageObjChild_Dtor              FUN_020306fc
#define StageFlagMgr_Check              FUN_02033430
#define NetPacket_InitHeader            FUN_02036094
#define NetPacket_SetMeta               FUN_020360a4
#define StageSubObj_Ctor                FUN_02076574
#define StageSubObj_Dtor                FUN_020765f8
#define StagePosTable_Lookup            FUN_02076c4c
#define StagePortalSub_Dtor             FUN_02076f90
#define CanvasBitmap_Pack1BppImpl       FUN_02080b7c
#define StagePortal_Ctor                FUN_02080f04
#define StagePortal_Cleanup             FUN_020819d8
#define CanvasStore_GetInstance         FUN_0208772c
#define CanvasStore_WriteEntry          FUN_02087748
#define StageAction_SetState            FUN_02093dbc
#define CanvasUI_NotifyUpdate           FUN_020a524c
#define File_ReadToBuf                  FUN_020ba2d4
#define NetSession_SendPacket           FUN_020bce3c
#define NetSession_HasFlag              FUN_020c2e14
#define NetSession_IsOffline            FUN_020c2e38

/* Batch 4B prototypes */
extern BitSet *FUN_0207f048(BitSet *bitset, u32 capacity);
extern BitSet *FUN_0207f060(BitSet *bitset);
extern int FUN_0207f078(BitSet *bitset, int *out_val, u32 bit_idx);
extern void FUN_0207f0b4(BitSet *bitset, u32 bit_idx);
extern void FUN_0207f0ec(BitSet *bitset, u32 bit_idx);
extern int FUN_0207f12c(BitSet *bitset, u32 *out_word, u32 *out_mask, u32 bit_idx);
extern void FUN_0207f154(BitSet *bitset, u32 bit_cap);
extern void FUN_0207f178(BitSet *bitset);

extern EnemySpawnMgr *FUN_0207f194(EnemySpawnMgr *mgr, int group_count, u32 check_zone);
extern EnemySpawnMgr *FUN_0207f1c4(EnemySpawnMgr *mgr);
extern void FUN_0207f1e4(EnemySpawnMgr *mgr, const SpawnZoneKey *key);
extern void FUN_0207f1f8(EnemySpawnMgr *mgr);
extern int FUN_0207f20c(EnemySpawnMgr *mgr, int *out_found, int entry_idx, int group_idx);
extern void FUN_0207f270(EnemySpawnMgr *mgr, const SpawnSingleDesc *desc);
extern void FUN_0207f2b0(EnemySpawnMgr *mgr, SpawnBatchDesc *desc);
extern void FUN_0207f308(EnemySpawnMgr *mgr, int zone_id, int group_idx, int entry_idx,
                         u32 sub_idx, u32 enable, u32 apply_all);
extern int FUN_0207f334(EnemySpawnMgr *mgr, int zone_id);

extern void FUN_0207f3fc(AreaCoordVol *coord);
extern AreaCoord *FUN_0207f40c(AreaCoord *coord, u32 is_field, u32 sub_zone, u32 block_idx);
extern void FUN_0207f418(AreaCoordVol *coord);
extern int FUN_0207f430(AreaCoord *lhs, AreaCoord *rhs);
extern s32 FUN_0207f45c(AreaCoord *lhs, AreaCoord *rhs);
extern int FUN_0207f47c(AreaCoord *coord, const AreaCoord *raw_coord);
extern int FUN_0207f4b4(const AreaCoord *coord);

extern StatusAilment *FUN_0207f4d4(StatusAilment *ailment);
extern void FUN_0207f4e4(StatusBuff *buff);
extern StatusTimers *FUN_0207f4ec(StatusTimers *timers, u32 owner_id);
extern void FUN_0207f4fc(StatusTimers *timers);
extern StatusAilment *FUN_0207f51c(StatusTimers *timers);
extern void FUN_0207f528(StatusTimers *timers, int slot_idx);
extern int FUN_0207f770(StatusTimers *timers);
extern u32 FUN_0207f774(int ailment_kind, int level);
extern s32 FUN_0207f79c(StatusTimers *timers, int slot_idx);
extern int FUN_0207f7a4(StatusTimers *timers, int ailment_kind, int level);
extern u32 FUN_0207f7d8(StatusTimers *timers, int ailment_kind, int level);
extern int FUN_0207f8b0(StatusTimers *timers, int buff_slot, int level);
extern int FUN_0207f8dc(StatusTimers *timers, int buff_slot);
extern u32 FUN_0207f920(StatusTimers *timers);
extern void FUN_0207f934(StatusTimers *timers, StatusSyncState *out_state);
extern void FUN_0207f960(StatusTimers *timers, const StatusSyncState *in_state);

extern StageTriggerObj *FUN_0207f9d0(void *source_arg);
extern StageTriggerObj *FUN_0207f9e8(StageTriggerObj *trigger, void *source_arg);
extern StageTriggerObj *FUN_0207fa48(StageTriggerObj *trigger);
extern StageTriggerObj *FUN_0207fa5c(StageTriggerObj *trigger);
extern int FUN_0207fa78(StageTriggerObj *trigger, int mode);
extern void FUN_0207faa8(StageTriggerObj *trigger, int mode);
extern void FUN_0207fac0(StageTriggerObj *trigger);
extern void FUN_0207fde4(void);
extern void FUN_0207ffc4(void *actor, const StageActionArg *arg);

extern void FUN_02080b74(const u8 *src_bits, u8 *dst_2bpp);
extern void FUN_02080bb0(const u8 *src_bits, u8 *dst_bytes);
extern void FUN_02080be4(const u8 *src_bits, u8 *dst_2bpp);
extern void FUN_02080d10(CanvasBitmap *bitmap);
extern void FUN_02080d20(CanvasBitmap *dst_bitmap, const CanvasBitmap *src_bitmap);
extern void FUN_02080d34(const u8 *src_bits, u8 *dst_bytes);
extern int FUN_02080d3c(u8 *dst_bits, const u8 *src_bytes);
extern u8 *FUN_02080d4c(CanvasBitmap *bitmap, int px_x, int px_y);
extern int FUN_02080d78(void *unused_ctx, int slot_id, const void *pixels, int mode);
extern void FUN_02080e04(CanvasNetPacket *pkt);
extern int FUN_02080e34(int player_idx, int category_idx, void *pixels);
extern void FUN_02080e7c(void *stage_buf);
extern void FUN_02080e90(CanvasBitmap *presets);
extern int FUN_02080ed4(void);
extern StagePortalObj *FUN_02080eec(void *source_arg);
extern StagePortalObj *FUN_02080fc8(StagePortalObj *portal);

/* External helper prototypes */
extern void *FUN_020ba8a0(u32 size);
extern void FUN_020ba8b4(void *ptr);
extern void FUN_0207f34c(EnemySpawnMgr *mgr, int group_idx, int entry_idx,
                         int sub_idx, int enable, int apply_all);
extern void FUN_0203020c(void *obj, void *source_arg, int kind);
extern void FUN_020303bc(void *obj);
extern void FUN_020304b8(void *obj, const VecFx32 *pos);
extern int FUN_0203068c(void *obj);
extern void FUN_020306fc(void *child);
extern int FUN_02033430(void *flag_mgr, int cat, int arg, int flag_id);
extern void FUN_02036094(void *pkt);
extern void FUN_020360a4(void *pkt, int group, int sub, int size);
extern void FUN_02076574(void *sub_obj, int owner, int kind);
extern void FUN_020765f8(void *sub_obj);
extern void FUN_02076c4c(VecFx32 *out_pos, int pos_id);
extern void FUN_02076f90(void *sub_obj);
extern int FUN_02080b7c(const u8 *src_bytes, u8 *dst_bits);
extern StagePortalObj *FUN_02080f04(StagePortalObj *portal, void *source_arg);
extern void FUN_020819d8(StagePortalObj *portal);
extern void *FUN_0208772c(void);
extern void FUN_02087748(void *store, int player_idx, void *pixels, int category_idx);
extern void FUN_02093dbc(void *actor, int state, int param);
extern void FUN_020a524c(void *pixels, u8 player_idx, u8 slot_id);
extern void FUN_020ba2d4(const char *path, void *dst_buf);
extern void FUN_020bce3c(void *pkt);
extern int FUN_020c2e14(int flag_bit);
extern int FUN_020c2e38(void);

#pragma thumb off
extern int FUN_02000ec4(int value);
#pragma thumb on

/* Global symbol bridges (exact twin relocation names) */
#define g_StatusBuffScaleTable      D_020f2c68
#define g_StatusBuffDurationTable   DAT_020f2c90
#define g_StatusDebuffScaleTable    D_020f2cb8
#define g_StatusTickIntervalTable   DAT_020f2ce0
#define g_StatusAilmentDurTable     UNK_020f2d58
#define g_StatusEffectScaleTable    DAT_020f2dd0
#define g_CanvasBitMaskTable        DAT_020f2e5c
#define g_CanvasBitMaskTableG       G_020F2E5C
#define g_StageTriggerVtable        UNK_020fa690
#define g_StageTriggerSubVtable     UNK_020fa6b4
#define g_StagePresetPathFmt        D_020fa6f8
#define g_StagePortalVtable         DAT_020fa718
#define g_StagePortalSubVtable      DAT_020fa740
#define g_StageZoneGlobal           DAT_02108c64
#define g_StageFlagMgr              DAT_02108c68
#define g_StageNetSessionData       D_0211a3c4
#define g_CanvasNetStoreFlag        DAT_0211a53c

extern const s32 D_020f2c68[2][5];
extern const s32 DAT_020f2c90[][5];
extern const s32 D_020f2cb8[2][5];
extern const s32 DAT_020f2ce0[6][5];
extern const u32 UNK_020f2d58[6][5];
extern const u32 DAT_020f2dd0[][5];
extern const u8 DAT_020f2e5c[];
extern const u8 G_020F2E5C[];
extern u8 UNK_020fa690[];
extern u8 UNK_020fa6b4[];
extern const char D_020fa6f8[];
extern u8 DAT_020fa718[];
extern u8 DAT_020fa740[];
extern StageZoneGlobal *DAT_02108c64;
extern void *DAT_02108c68;
extern u32 D_0211a3c4[];
extern void *DAT_0211a53c;

/* Codegen-preserving inline/macro helpers for clean zero-cast bodies */
#define BitSet_WordHasBit(bitset, word_idx, bit_mask) \
    (((bitset)->words[(word_idx)] & (bit_mask)) ? 1 : 0)

#define SpawnBatch_ApplyAllBit(desc) \
    (((desc)->apply_all_flag & 1) != 0)

#define CanvasBitmap_BitToByte(mask_val, byte_val) \
    (((mask_val) & (byte_val)) ? 1 : 0)

#define StageData_ZeroFast(buf, bytes) \
    MI_CpuFillFast((void *)0, (u32)(buf), (bytes))

#define StageData_IsGameStateInActiveRange(mgr) \
    (((u32)(mgr)->curr_state - 4u) <= 1u)

#define BitSet_DeleteOwned(ptr) do { \
    if (ptr) { \
        BitSet_Dtor(ptr); \
        psz_delete(ptr); \
    } \
} while (0)

#define StageObjChild_DeleteOwned(ptr) do { \
    if (ptr) { \
        StageObjChild_Dtor(ptr); \
        psz_delete(ptr); \
    } \
} while (0)

#ifdef __cplusplus
}
#endif

#endif /* PSZ_STATUS_H */
