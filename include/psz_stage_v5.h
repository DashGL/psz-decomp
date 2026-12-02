/* Clean-room structs, domain constants, helper macros, and symbol bridges for
 * Phantasy Star Zero Batch 13A:
 *   1. Stage Collider Hosts, Area Control, Map Mgr & Actor Steering (0x0203020c..0x020378c8)
 *   2. Player Actor Stats, Equipment, Combat Actions & Net Sync     (0x020380d4..0x0203e4e4)
 *   3. Stage Event Tracks, Model3D, Collider Shapes & Weapon/AnimFx (0x020401c8..0x02046d00)
 *   4. Aura/Tech Effect Nodes, Weapon FX Holders & Battle Combat FX (0x02047538..0x0204ff78)
 */
#ifndef PSZ_STAGE_V5_H
#define PSZ_STAGE_V5_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* =========================================================================
 * Helper Macros & Domain Constants
 * ========================================================================= */
#define STAGE_V5_U8_NONE                0xffu
#define STAGE_V5_U16_NONE               0xffffu
#define STAGE_V5_SENTINEL_NONE          (~0u)
#define STAGE_V5_HANDLE_NONE            (-1)

typedef enum StageBoolEnumV5 {
    STAGE_V5_E0 = 0,
    STAGE_V5_E1 = 1
} StageBoolEnumV5;

#define STAGE_V5_ASSIGN_VTABLE(dst, sym) \
    ((dst) = (void *)(sym))
#define STAGE_V5_HAS_FLAG(val, mask) \
    (((val) & (mask)) ? STAGE_V5_E1 : STAGE_V5_E0)
#define STAGE_V5_EQ_FLAG(val, mask) \
    ((((val) & (mask)) == (mask)) ? STAGE_V5_E1 : STAGE_V5_E0)
#define STAGE_V5_BOOL_U8(val) \
    ((u8)((val) ? 1 : 0))
#define STAGE_V5_IS_EQ_BOOL(a, b) \
    ((((a) == (b)) ? STAGE_V5_E1 : STAGE_V5_E0) != 0)
#define STAGE_V5_CALC_ACTIVE(pause_cnt, out_active) \
    do { \
        u32 _nz = ((pause_cnt) != 0); \
        (out_active) = (_nz == 0); \
    } while (0)
#define STAGE_V5_S16(val) \
    ((s16)(val))
#define STAGE_V5_U16(val) \
    ((u16)(val))
#define STAGE_V5_U8(val) \
    ((u8)(val))
#define STAGE_V5_U32(val) \
    ((u32)(val))
#define STAGE_V5_S32(val) \
    ((s32)(val))
#define STAGE_V5_FX_MUL(a, b) \
    ((s32)(((s64)(a) * (b) + FX32_HALF) >> FX32_SHIFT))
#define STAGE_V5_FX_MUL_U32(a, b) \
    ((u32)(((s64)(a) * (b) + FX32_HALF) >> FX32_SHIFT))
#define STAGE_V5_SUB_S32(a, b) \
    ((s32)((u32)(a) - (u32)(b)))
#define STAGE_V5_VEC_EQ(a, b) \
    (((a).x == (b).x && (a).y == (b).y && (a).z == (b).z) ? STAGE_V5_E1 : STAGE_V5_E0)
#define STAGE_V5_GE_BOOL(a, b) \
    (((a) >= (b)) ? STAGE_V5_E1 : STAGE_V5_E0)
#define STAGE_V5_EQ3_BOOL(val) \
    ((!((val) != 3)) != 0)

#define STAGE_V5_DELETE_MEMBER(holder, field, dtor_fn) \
    do { \
        void *_del_obj = (holder)->field; \
        if (_del_obj) { \
            if (_del_obj) { \
                (dtor_fn)(_del_obj); \
                psz_delete(_del_obj); \
            } \
            (holder)->field = 0; \
        } \
    } while (0)

#define STAGE_V5_CHECK_FIELD_MODE(mode_val, out_flag) \
    do { \
        (out_flag) = 0; \
        do { \
            if ((mode_val) < 1) break; \
            if ((mode_val) >= 9) break; \
            (out_flag) = 1; \
        } while (0); \
    } while (0)

#define STAGE_V5_CALL_VT25(obj) \
    (((StageV5VoidVfn)(*(void ***)(obj))[25])(obj))

#define STAGE_V5_AREA_SLOT_ACTIVE(item) \
    (((volatile StageAreaSlotV5 *)(item))->active)

#define STAGE_V5_LOAD_XZ_PAIR(pair_arr, pt) \
    do { \
        s32 _pz = *(volatile s32 *)&((pt)->z); \
        s32 _px = (pt)->x; \
        (pair_arr)[1] = _pz; \
        (pair_arr)[0] = _px; \
    } while (0)

#define STAGE_V5_DIV_QUOT(num, den) \
    ((u32)Arm_DivModU64V5((num), (den)))

#define STAGE_V5_DIV_REM(num, den) \
    ((u32)(Arm_DivModU64V5((num), (den)) >> 32))

/* Group 1 Domain Constants */
#define STAGE_OBJ_FLAG_COL_BOX          1u
#define STAGE_OBJ_FLAG_COL_TRIGGER      2u
#define STAGE_OBJ_FLAG_BANNER           4u
#define STAGE_STATE_FLAG_SOLID          1u
#define STAGE_STATE_FLAG_TRIGGER        64u
#define STAGE_STATE_FLAG_ZONE_GROUP     128u
#define STAGE_BANNER_ALLOC_SIZE         12u
#define STAGE_COL_BOX_ALLOC_SIZE        36u
#define STAGE_COL_TRIGGER_ALLOC_SIZE    32u
#define STAGE_PKT_CMD_INIT              1u
#define STAGE_PKT_CMD_TRIGGER           5u
#define STAGE_PKT_CAT_STAGE             7u
#define STAGE_PKT_KIND_STATE            2u
#define STAGE_PKT_SLOT_COUNT            4
#define STAGE_PRESET_MAX_SLOTS          6u
#define STAGE_PRESET_BIT_DEFAULT        32u
#define STAGE_PRESET_COUNT              5
#define STAGE_PRESET_SPECIAL            4
#define STAGE_MODE_LOBBY                0
#define STAGE_MODE_FIELD_MAX            8
#define STAGE_MAP_POOL_SIZE             20u
#define STAGE_MAP_POOL_CAP_A            704
#define STAGE_MAP_POOL_CAP_B            1024
#define STAGE_MAP_TRACK_SIZE            16u
#define STAGE_MAP_TRACK_CAP_A           20
#define STAGE_MAP_TRACK_CAP_B           4
#define STAGE_MAP_FILE_ALIGN            16
#define STAGE_MAP_ENTRY_STRIDE          20
#define STAGE_MAP_MODE_TOWER            8u
#define STAGE_MAP_FLAG_CLEARED          64u
#define STAGE_NET_FLAG_LOCKED           2u
#define STAGE_CLEAR_EVENT_ID            6
#define STAGE_WARP_MIN_DIST             0xa000
#define STAGE_SPAWN_FLAG_CHECK          7
#define STAGE_SPAWN_FLAG_UNIQUE         4
#define STAGE_SPAWN_FLAG_DOUBLE         2
#define STAGE_CMD_MODE_FIELD            1
#define STAGE_CMD_MODE_CITY             8
#define STAGE_CMD_TABLE_COUNT           15
#define STAGE_AREA_LINK_PAIR_COUNT      24
#define STAGE_AREA_BUF_UNIT_SIZE        32u
#define STAGE_AREA_BUF_ALIGN            16u
#define STAGE_AREA_CHILD_SLOTS          9
#define STAGE_FLOOR_ZONE_COUNT          11
#define STAGE_FLOOR_HIT_TOUCHED         1
#define STAGE_FLOOR_HIT_BLOCKED         2
#define STAGE_FLOOR_FLAG_TOUCHED        0x10000u
#define STAGE_ACTOR_FLAG_DIRTY_MOVE     0x20000u
#define STAGE_ATK_KIND_TECH             2
#define STAGE_ATK_ELEM_COUNT            5
#define STAGE_ATK_CLASS_SPECIAL         3
#define STAGE_KNOCKBACK_STEP            1024
#define STAGE_KNOCKBACK_SHIFT           4
#define STAGE_ACTOR_MOTION_FLAG_KB      2
#define STAGE_FX_REQ_DEFAULT_DUR        30u
#define STAGE_FX_REQ_ACTIVE_DUR         10u
#define STAGE_FX_REQ_SCALE              25u
#define STAGE_STEER_SMALL_STEP          256u
#define STAGE_STEER_NEG_STEP            65280u
#define STAGE_STEER_HALF_MIN            32512u
#define STAGE_STEER_HALF_CIRCLE         32768u
#define STAGE_STEER_HALF_MAX            33024u
#define STAGE_STEER_QUARTER_CIRCLE      16384u
#define STAGE_STEER_FULL_CIRCLE         65536u
#define STAGE_STEER_DOT_EPSILON         2

/* =========================================================================
 * Group 1 Types: Stage Colliders, Area Control, Map Mgr & Actor Steering
 * ========================================================================= */
typedef void (*StageV5VoidVfn)(void *self);
typedef void (*StageFloorHitCbV5)(void);

typedef struct StageObjDescV5 {
    u8 _pad00[4];               /* +0x00 */
    s8 col_params[3];           /* +0x04 */
    u8 flags;                   /* +0x07 */
} StageObjDescV5;

typedef struct StageObjStateEntryV5 {
    u8 _pad00[5];               /* +0x00 */
    u8 flags;                   /* +0x05 */
} StageObjStateEntryV5;

typedef struct StageObjBoundsV5 {
    u8 box_bounds[12];          /* +0x00 */
    u8 trigger_bounds[12];      /* +0x0c */
} StageObjBoundsV5;

typedef struct StageParentInfoV5 {
    u8 _pad00[16];              /* +0x00 */
    u16 group_id;               /* +0x10 */
} StageParentInfoV5;

typedef struct StageColliderHostV5 {
    void *vtable;               /* +0x00 */
    StageParentInfoV5 *parent;  /* +0x04 */
    u32 _unk08;                 /* +0x08 */
    void *banner;               /* +0x0c */
    void *col_box;              /* +0x10 */
    void *col_trigger;          /* +0x14 */
    u32 state_sub;              /* +0x18 */
    VecFx32 pos;                /* +0x1c */
    s32 kind;                   /* +0x28 */
    u16 group_id;               /* +0x2c */
    u8 state_idx;               /* +0x2e */
    u8 active_flag;             /* +0x2f */
} StageColliderHostV5;

typedef struct StageZoneEntryV5 {
    u8 _pad00[130];             /* +0x00 */
    u16 group_id;               /* +0x82 */
} StageZoneEntryV5;

typedef struct StageZoneMgrV5 {
    u8 _pad00[64];              /* +0x00 */
    StageZoneEntryV5 *zones[6]; /* +0x40..+0x57 */
    void *scene_obj;            /* +0x58 */
    u8 _pad5c[8];               /* +0x5c */
    u32 active_zone_idx;        /* +0x64 */
} StageZoneMgrV5;

typedef struct StageTriggerPktV5 {
    u8 cmd;                     /* +0x00 */
    u8 sub;                     /* +0x01 */
    u8 cat;                     /* +0x02 */
    u8 kind;                    /* +0x03 */
    u8 area_id[4];              /* +0x04 */
    s16 slots[4];               /* +0x08 */
    u8 enabled_flag;            /* +0x10 */
    u8 extra_flags;             /* +0x11 */
    u8 reserved_a;              /* +0x12 */
    u8 reserved_b;              /* +0x13 */
} StageTriggerPktV5;

typedef struct StageAreaSnapV5 {
    vu32 words[5];              /* +0x00 */
} StageAreaSnapV5;

typedef struct StageAreaMgrV5 {
    u8 _pad00[4];               /* +0x00 */
    u16 status_flags;           /* +0x04 */
    u8 _pad06[14];              /* +0x06 */
    s8 area_id[4];              /* +0x14: [0]=mode, [1]=floor_idx, [2]=zone_idx */
    u8 _pad18[12];              /* +0x18 */
    u32 snap_words[5];          /* +0x24..+0x37 */
} StageAreaMgrV5;

typedef struct StageAreaZoneDescV5 {
    u8 _pad00[49];              /* +0x00 */
    s8 preferred_preset;        /* +0x31 */
} StageAreaZoneDescV5;

typedef struct StagePresetEntryV5 {
    u32 active;                 /* +0x00 */
    u32 _unk04;                 /* +0x04 */
} StagePresetEntryV5;

typedef struct StagePresetListV5 {
    u32 count;                  /* +0x00 */
    StagePresetEntryV5 *entries;/* +0x04 */
} StagePresetListV5;

typedef struct StageLoaderV5 {
    u32 _pad00[2];              /* +0x00 */
    u32 loaded;                 /* +0x08 */
    void *res_sub_a;            /* +0x0c */
    void *res_sub_b;            /* +0x10 */
} StageLoaderV5;

typedef struct StageTowerTableV5 {
    u8 *entries;                /* +0x00 */
    u16 _unk04;                 /* +0x04 */
    u16 divisor;                /* +0x06 */
} StageTowerTableV5;

typedef struct StageAreaInfoV5 {
    u8 _pad00[44];              /* +0x00 */
    void *area_data;            /* +0x2c */
} StageAreaInfoV5;

typedef struct StageMapDescV5 {
    u8 _pad00[8];               /* +0x00 */
    u8 room_table[4];           /* +0x08 */
} StageMapDescV5;

typedef struct StageMapMgrV5 {
    void *pools[2];             /* +0x00 */
    u32 _unk08;                 /* +0x08 */
    void *slot_a[2];            /* +0x0c */
    void *slot_b[2];            /* +0x14 */
    void *table_hdr;            /* +0x1c */
    void *raw_file;             /* +0x20 */
    void *tracks[2];            /* +0x24 */
    u32 sub_obj[2];             /* +0x2c */
    u32 active_id;              /* +0x34 */
    u32 handle_a[2];            /* +0x38 */
    u32 handle_b[2];            /* +0x40 */
    u32 reserved_id;            /* +0x48 */
    StageTowerTableV5 *tower_tbl;/* +0x4c */
    u32 _unk50;                 /* +0x50 */
} StageMapMgrV5;

typedef struct StageLinkPairV5 {
    u16 src_id;                 /* +0x00 */
    u16 dst_id;                 /* +0x02 */
} StageLinkPairV5;

typedef struct StageLinkNodeV5 {
    struct StageLinkNodeV5 *next;/* +0x00 */
    StageLinkPairV5 pairs[STAGE_AREA_LINK_PAIR_COUNT]; /* +0x04 */
    s32 count;                  /* +0x64 */
} StageLinkNodeV5;

typedef struct StageLinkTargetV5 {
    u8 _pad00[13];              /* +0x00 */
    u8 triggered;               /* +0x0d */
} StageLinkTargetV5;

typedef struct StageAreaSlotV5 {
    u8 _pad00[24];              /* +0x00 */
    u16 active : 1;             /* +0x18 bit 0 */
    u16 pending : 1;            /* +0x18 bit 1 */
    u16 slot_arg : 14;          /* +0x18 bits 2..15 */
    u16 _pad1a;                 /* +0x1a */
} StageAreaSlotV5;              /* 28 bytes */

typedef struct StageAreaDynSlotV5 {
    u8 raw[16];                 /* +0x00 */
} StageAreaDynSlotV5;

typedef struct StageAreaBufDescV5 {
    u32 tex_id;                 /* +0x00 */
    u32 pal_id;                 /* +0x04 */
    u32 pltt_id;                /* +0x08 */
} StageAreaBufDescV5;

typedef struct StageAreaCtrlV5 {
    void *vtable;               /* +0x00 */
    StageAreaSlotV5 *slots;     /* +0x04 */
    u32 _unk08;                 /* +0x08 */
    StageAreaDynSlotV5 *dyn_slots;/* +0x0c */
    u16 slot_count;             /* +0x10 */
    u16 _pad12;                 /* +0x12 */
    u16 dyn_count;              /* +0x14 */
    u16 _pad16;                 /* +0x16 */
    StageLinkNodeV5 *link_head; /* +0x18 */
    u8 _pad1c[24];              /* +0x1c */
    StageAreaBufDescV5 fallback_desc;/* +0x34 */
    u8 _pad40[40];              /* +0x40 */
    u32 tex_buf_size;           /* +0x68 */
    void *tex_buf;              /* +0x6c */
    u32 pltt_buf_size;          /* +0x70 */
    void *pltt_buf;             /* +0x74 */
    s32 active_buf_idx;         /* +0x78 */
    s32 pending_buf_idx;        /* +0x7c */
} StageAreaCtrlV5;

typedef struct StageFloorZoneV5 {
    u8 raw[52];                 /* +0x00 */
} StageFloorZoneV5;

typedef struct StageFloorQueryV5 {
    u32 flags;                  /* +0x00 */
    u16 kind;                   /* +0x04 */
    u16 _pad06;                 /* +0x06 */
    u32 hit_count;              /* +0x08 */
    void *grid;                 /* +0x0c */
    StageFloorZoneV5 zones[STAGE_FLOOR_ZONE_COUNT]; /* +0x10 */
} StageFloorQueryV5;

typedef struct StageAtkMetaEntryV5 {
    u8 _unk00;                  /* +0x00 */
    s8 record_id;               /* +0x01 */
    u8 _pad02[22];              /* +0x02 */
} StageAtkMetaEntryV5;          /* 24 bytes */

typedef struct StageAtkMetaTableV5 {
    u8 _pad00[16];              /* +0x00 */
    StageAtkMetaEntryV5 *entries;/* +0x10 */
} StageAtkMetaTableV5;

typedef struct StageAtkRecordV5 {
    s32 power_scale;            /* +0x00 */
    s32 mag_scale;              /* +0x04 */
    s8 hit_kind;                /* +0x08 */
    s8 elem_kind;               /* +0x09 */
    s8 elem_rates[5];           /* +0x0a..+0x0e */
    s8 status_kind;             /* +0x0f */
    s8 status_rate;             /* +0x10 */
} StageAtkRecordV5;

typedef struct StageAtkStatsOutV5 {
    s32 atk_kind;               /* +0x00 [0] */
    s32 phys_power;             /* +0x04 [1] */
    s32 _pad08[2];              /* +0x08 [2..3] */
    s32 hit_kind;               /* +0x10 [4] */
    s32 elem_kind;              /* +0x14 [5] */
    s32 elem_power[5];          /* +0x18 [6..10] */
    s32 scaled_base;            /* +0x2c [11] */
    s32 status_kind;            /* +0x30 [12] */
    s32 status_override_a;      /* +0x34 [13] */
    s32 status_rate;            /* +0x38 [14] */
    s32 status_override_b;      /* +0x3c [15] */
    s32 tech_power;             /* +0x40 [16] */
    s32 _pad44[2];              /* +0x44 [17..18] */
    s32 accuracy;               /* +0x4c [19] */
    s32 _pad50[2];              /* +0x50 [20..21] */
    s32 actor_class_bonus;      /* +0x58 [22] */
    s32 _pad5c[2];              /* +0x5c [23..24] */
    s32 level;                  /* +0x64 [25] */
    s32 _pad68;                 /* +0x68 [26] */
    s32 buff_a;                 /* +0x6c [27] */
    s32 buff_b;                 /* +0x70 [28] */
} StageAtkStatsOutV5;

typedef struct StageActorBoneEntryV5 {
    u32 bone_id;                /* +0x00 */
    u8 _pad04[48];              /* +0x04 */
} StageActorBoneEntryV5;        /* 52 bytes */

typedef struct StageFxRequestV5 {
    u32 fx_id;                  /* +0x00 */
    VecFx32 pos;                /* +0x04 */
    u32 fx_kind;                /* +0x10 */
    u32 duration;               /* +0x14 */
    u16 rot_x;                  /* +0x18 */
    u16 rot_y;                  /* +0x1a */
    u16 scale;                  /* +0x1c */
    u16 _pad1e;                 /* +0x1e */
} StageFxRequestV5;

typedef struct StageActorV5 {
    void *vtable;               /* +0x00 */
    u32 _unk04;                 /* +0x04 */
    u32 pause_count;            /* +0x08 */
    u32 actor_id;               /* +0x0c */
    void *state_ctrl;           /* +0x10 */
    StageAtkMetaTableV5 *atk_meta;/* +0x14 */
    s16 stats[9];               /* +0x18: [0]=lvl, [3]=atp, [7]=mst, [8]=ata */
    u8 _pad2a[14];              /* +0x2a */
    VecFx32 pos;                /* +0x38 */
    u16 yaw;                    /* +0x44 */
    u8 _pad46[18];              /* +0x46 */
    u16 knockback_yaw;          /* +0x58 */
    u16 _pad5a;                 /* +0x5a */
    s32 knockback_rem;          /* +0x5c */
    s32 stagger_frames;         /* +0x60 */
    u8 status_comp[44];         /* +0x64 */
    s32 actor_class;            /* +0x90 */
    u32 _unk94;                 /* +0x94 */
    u32 move_flags;             /* +0x98 (unused placeholder; 0x94=148!) */
} StageActorV5;

/* Exact layout for StageActorTickV5 (0x08=pause, 0x10=state_ctrl, 0x8c=fx_node, 0x94=flags, 0xa0=bones) */
typedef struct StageActorTickV5 {
    void *vtable;               /* +0x00 */
    u32 _unk04;                 /* +0x04 */
    u32 pause_count;            /* +0x08 */
    u32 actor_id;               /* +0x0c */
    void *state_ctrl;           /* +0x10 */
    u8 _pad14[36];              /* +0x14 */
    VecFx32 pos;                /* +0x38 */
    u8 _pad44[72];              /* +0x44 */
    void *fx_node;              /* +0x8c */
    u32 _unk90;                 /* +0x90 */
    u32 flags;                  /* +0x94 */
    u8 _pad98[8];               /* +0x98 */
    StageActorBoneEntryV5 *bones;/* +0xa0 */
} StageActorTickV5;

/* =========================================================================
 * Group 1 Symbol Bridges (Functions & Globals)
 * ========================================================================= */
/* Target readable functions (Group 1) */
#define StageColliderHost_CtorV5            FUN_0203020c
#define StageColliderHost_BaseDtorV5        FUN_020303bc
#define StageColliderHost_InitShapesV5      FUN_02030434
#define StageColliderHost_ApplyStateV5      FUN_0203058c
#define StageNet_SendTriggerPacketV5        FUN_02030808
#define StageArea_SelectPresetV5            FUN_02031164
#define StageLoader_FlushAndTeardownV5      FUN_020314c4
#define StageMode_OnTransitionV5            FUN_02031560
#define StageMapMgr_CtorV5                  FUN_02031a80
#define StageMapMgr_DtorV5                  FUN_02031b34
#define StageMapMgr_GetAreaEntryV5          FUN_020320c8
#define StageMapMgr_CheckAreaClearV5        FUN_02032660
#define StageMapMgr_CanWarpV5               FUN_02032d40
#define StageMapMgr_GetSpawnQuotaV5         FUN_02032f3c
#define StageCmdQueue_DispatchV5            FUN_020332d0
#define StageActor_QueryTypeMetricV5        FUN_020337d0
#define StageAreaCtrl_ProcessLinksV5        FUN_02033eb4
#define StageAreaCtrl_UpdateSlotsV5         FUN_02034040
#define StageAreaCtrl_LoadAreaBuffersV5     FUN_020340d4
#define StageAreaCtrl_DtorV5                FUN_02034308
#define StageAreaCtrl_DeleteV5              FUN_0203435c
#define StageFloor_QueryPointV5             FUN_0203515c
#define StageActor_DtorV5                   FUN_02035410
#define StageActor_DeleteV5                 FUN_02035490
#define StageActor_BaseDtorV5               FUN_02035518
#define StageActor_UpdateTickV5             FUN_02035804
#define StageActor_BuildAttackStatsV5       FUN_02035bb8
#define StageActor_ApplyKnockbackStepV5     FUN_020363c4
#define StageActor_SpawnEffectAtBoneV5      FUN_020369c8
#define StageActor_SteerTowardDirV5         FUN_02036fbc
#define StageActor_ClampTurnDirV5           FUN_02037128
#define StageStateMachine_UpdateV5          FUN_020378c8

/* Group 1 Global Bridges */
#define g_StageColliderHostVtableV5         DAT_020f6bfc
#define g_StageAreaCtrlVtableV5             DAT_020f6d44
#define g_StageActorVtableV5                DAT_020f6f54
#define g_StageMapDataPathV5                DAT_020f6c90
#define g_StageAreaBufTableV5               DAT_020f6d30
#define g_StagePresetMaskTableV5            DAT_020ec288
#define g_StageCmdDispatchTableV5           DAT_020ec2f8
#define g_StageSinCosLutV5                  DAT_020ed83c
#define g_StageZeroVecV5                    DAT_020fc958
#define g_StageAreaMgrV5                    DAT_02108c64
#define g_StageMapMgrV5                     DAT_02108c60
#define g_StageEventQueueV5                 DAT_02108c68
#define g_StageAreaSlotsGlobalV5            DAT_02108c74
#define g_StageZoneMgrV5                    DAT_02108c84
#define g_StageActorRegistryV5              DAT_02108cf4
#define g_StageLocalPlayerV5                DAT_02108d04
#define g_StageEventMgrV5                   DAT_02108d5c
#define g_StageEnemyMgrV5                   DAT_0210e24c
#define g_StageRenderCtxV5                  DAT_02101dd4
#define g_StageNetSessionFlagsV5            DAT_0211a3b8
#define g_StageNetStateFlagsV5              DAT_0211a3c4
#define g_StageSaveContextV5                DAT_0211a51c

/* Group 1 Callee Bridges */
#define StageColliderHost_InitBaseV5        FUN_02030d74
#define StageColliderHost_CleanBaseV5       FUN_02030d94
#define StageColliderHost_SetSolidV5        FUN_02030d98
#define StageColliderHost_InitSubV5         FUN_020302dc
#define StageColliderHost_GetWorldPosV5     FUN_020302e8
#define StageColliderHost_GetBannerIdV5     FUN_020304f8
#define StageColliderHost_GetBoundsV5       FUN_02030540
#define StageColliderHost_GetStateEntryV5   FUN_02030574
#define StageColliderHost_GetShapeIdV5      FUN_0203068c
#define StageObjDesc_FindV5                 FUN_02034a70
#define StageBanner_CtorV5                  FUN_02034700
#define StageBanner_DtorV5                  FUN_02034714
#define StageBanner_BindIdV5                FUN_02034720
#define StageBanner_TransitionV5            FUN_020347b8
#define StageBanner_SetPosV5                FUN_020348e4
#define StageBanner_SetGroupV5              FUN_02034904
#define ColliderTrigger_CtorV5              FUN_02044858
#define ColliderTrigger_DtorV5              FUN_02044864
#define ColliderTrigger_BindIdV5            FUN_02044870
#define ColliderTrigger_SetActiveV5         FUN_020448d4
#define ColliderBox_CtorV5                  FUN_02044904
#define ColliderBox_DtorV5                  FUN_02044920
#define ColliderBox_BindShapeV5             FUN_020449cc
#define ColliderBox_SetFlagsV5              FUN_02044a98
#define ColliderShape_SetBoundsV5           FUN_02044c08
#define NetPkt_InitAreaIdV5                 FUN_0207f3fc
#define NetPkt_SendV5                       FUN_020bce3c
#define SaveCtx_HasSpecialFlagV5            FUN_02084bf8
#define SaveCtx_IsClearedV5                 FUN_02084c4c
#define StageAreaMgr_FindZoneV5             FUN_02032ca0
#define FsAsync_IsIdleV5                    FUN_020c4848
#define ResMgr_GetInstanceV5                FUN_02086e3c
#define ResMgr_HasPendingV5                 FUN_020872c4
#define ResMgr_TickPendingV5                FUN_020874b8
#define GfxSync_PollV5                      FUN_020ba0bc
#define GfxSync_IsBusyV5                    FUN_020ba234
#define GfxSync_WaitFrameV5                 FUN_020ba258
#define GfxCtx_FlushV5                      FUN_020b9f68
#define EnemyPool_ClearAllV5                FUN_02050db4
#define StageLoader_UnloadMainV5            FUN_0203196c
#define StageLoader_UnloadSubBV5            FUN_02031704
#define StageLoader_UnloadSubAV5            FUN_020315c8
#define StageMapMgr_GetInstanceV5           FUN_02031a74
#define StageMapMgr_ResetAllV5              FUN_020322d4
#define StageEventMgr_ResetV5               FUN_02040224
#define PlayerMgr_GetActiveV5               FUN_02085640
#define PlayerActor_ResetOnLobbyV5          FUN_0203df7c
#define EffectBank_ClearDynamicV5           FUN_020457f0
#define EffectBank_ResetStageV5             FUN_020459c8
#define StageMapSub_InitV5                  FUN_0209cf20
#define StageMapSub_DtorV5                  FUN_0209cf54
#define StageMapPool_CtorV5                 FUN_020797cc
#define StageMapPool_DtorV5                 FUN_020797fc
#define StageMapTrack_CtorV5                FUN_0207f194
#define StageMapTrack_DtorV5                FUN_0207f1c4
#define StageFile_LoadAlignedV5             FUN_020ba374
#define StageFile_ParseHeaderV5             FUN_020ba440
#define StageMapMgr_ClearActiveV5           FUN_0203208c
#define StageMapMgr_ReleaseAreasV5          FUN_02031ee4
#define StageMapMgr_ResetTablesV5           FUN_020322f8
#define StageMapMgr_GetCurrentAreaV5        FUN_02031c74
#define StageMapMgr_GetCurrentDescV5        FUN_02031c88
#define PlayerActor_IsInActionV5            FUN_0203ae60
#define MapDesc_GetFloorCountV5             FUN_02094270
#define EnemyMgr_IsZoneClearedV5            FUN_020513b4
#define StageAreaMgr_GetZoneFlagV5          FUN_02032d2c
#define MapDesc_FindClearSlotV5             FUN_02094224
#define StageMapMgr_ReadClearStateV5        FUN_02031f48
#define StageEventQueue_PushV5              FUN_02033400
#define StageAreaMgr_GetRecordV5            FUN_02032dfc
#define StageMapRecord_IsRestrictedV5       FUN_0206d45c
#define VecFx32_LengthV5                    FUN_0205c86c
#define StageZone_CheckSpawnFlagV5          FUN_02032fc4
#define EnemyMgr_CountActiveV5              FUN_0205136c
#define StageMapMgr_CountSpawnedV5          FUN_02032444
#define StageCmdQueue_PopV5                 FUN_0203339c
#define StageActorRegistry_FindV5           FUN_020352a4
#define StageActor_AsTypeAV5                FUN_0209a4b4
#define StageActor_AsTypeBV5                FUN_02076618
#define StageAreaCtrl_FindTargetV5          FUN_02033c9c
#define EnemyObj_IsDefeatedV5               FUN_02050c7c
#define StageAreaCtrl_ActivateDestV5        FUN_02033f70
#define StageAreaCtrl_FindDirectV5          FUN_02033c6c
#define StageAreaObj_TriggerV5              FUN_02033a24
#define StageAreaCtrl_PostProcessV5         FUN_02037e2c
#define StageAreaCtrl_DispatchPendingV5     FUN_02037d4c
#define StageAreaSlot_CleanupV5             FUN_020338e4
#define StageAreaCtrl_ClearSlotV5           FUN_02037ac0
#define StageAreaDynSlot_UpdateV5           FUN_02050c08
#define StageAreaCtrl_FreeBuffersV5         FUN_02034138
#define StageAreaCtrl_ReleaseTailV5         FUN_020c6944
#define StageAreaCtrl_BaseDtorV5            FUN_02037f8c
#define Heap_AllocAlignedV5                 FUN_020ba8bc
#define FloorGrid_GetShiftV5                FUN_020bc88c
#define FloorZone_TestPointV5               FUN_02034ee0
#define FloorGrid_QueryV5                   FUN_020bc8d4
#define FloorGrid_OnHitCbV5                 FUN_020351f4
#define EffectNode_SetParamsV5              FUN_0204b3ac
#define EffectNode_ReleaseV5                FUN_020472bc
#define StageActorRegistry_UnregisterV5     FUN_0203528c
#define StageActor_CleanMoveV5              FUN_02036eb8
#define StageActor_CleanEventsV5            FUN_02040b48
#define StageActor_CleanCombatV5            FUN_02074df4
#define StageActor_CleanAnimV5              FUN_02072430
#define StageActor_CleanCollidersV5         FUN_02044258
#define StageActor_CleanPartsV5             FUN_02043c5c
#define StageActor_PreUpdateMoveV5          FUN_0203649c
#define StageActor_TickEventsV5             FUN_02040e10
#define StageActor_TickPartsV5              FUN_02043ca8
#define StageActor_TickCollidersV5          FUN_0204429c
#define StageActor_TickAnimV5               FUN_02072474
#define StageActor_TickCombatV5             FUN_02074e30
#define StageActor_PostUpdateV5             FUN_02036d14
#define StageActor_GetAtkRecordV5           FUN_0203686c
#define StatusComp_GetStatMultV5            FUN_0207f8dc
#define FixedMath_MulFx32V5                 FUN_0205c520
#define StatusComp_GetBuffLevelV5           FUN_0207f770
#define StageActor_GetClassBonusV5          FUN_02035d04
#define ColliderList_GetPushVecV5           FUN_020446f8
#define VecFx32_AddV5                       FUN_0203647c
#define StageActor_SetPosV5                 FUN_02036384
#define StageActor_SetMotionFlagV5          FUN_02036a4c
#define StageActor_ClearMotionFlagV5        FUN_02036a88
#define BoneMgr_GetInstanceV5               FUN_020be450
#define BoneMgr_FindBoneV5                  FUN_020be5c0
#define BoneNode_GetXZV5                    FUN_020bf818
#define VecFx32_CopyRawV5                   FUN_02034680
#define FxQueue_GetInstanceV5               FUN_020718e0
#define FxQueue_SubmitV5                    FUN_020719d8
#define StageActor_GetHeadingVecV5          FUN_02036f7c
#define VecFx32_RotateYawV5                 FUN_020bbfbc
#define VecFx32_NormalizeXZV5               FUN_02036368
#define Arm_DivModU64V5                     FUN_0200a5ac
#define Arm_VramTexCalcSizeV5               FUN_02020a44
#define Arm_VramTexInitV5                   FUN_02020a4c
#define Arm_VramTexCommitV5                 FUN_02020ba8
#define Arm_VramPlttCalcSizeV5              FUN_02020da4
#define Arm_VramPlttInitV5                  FUN_02020dac
#define Arm_VramPlttCommitV5                FUN_02020f10
#define Arm_VecDotV5                        FUN_0205c7ac
#define Arm_Atan2YawV5                      FUN_0205c9e4

/* Group 1 Extern Declarations */
extern u8 DAT_020f6bfc[];
extern u8 DAT_020f6d44[];
extern u8 DAT_020f6f54[];
extern u8 DAT_020f6c90[];
extern const StageAreaBufDescV5 DAT_020f6d30[];
extern const u32 DAT_020ec288[];
extern const s16 DAT_020ed83c[];
extern VecFx32 DAT_020fc958;
extern StageAreaMgrV5 *DAT_02108c64;
extern void *DAT_02108c60;
extern void *DAT_02108c68;
extern u32 DAT_02108c74[];
extern StageZoneMgrV5 *DAT_02108c84;
extern void *DAT_02108cf4;
extern void *DAT_02108d5c;
extern void *DAT_0210e24c;
extern void *DAT_02101dd4;
extern u16 DAT_0211a3b8;
extern s8 DAT_0211a3c4[];
extern char DAT_0211a51c[];

extern void *FUN_02030d74(void *self, void *parent);
extern void FUN_02030d94(void *self);
extern void FUN_02030d98(void *self, int solid);
extern void FUN_020302dc(void *sub);
extern void *FUN_020302e8(VecFx32 *out_pos, void *self);
extern u32 FUN_020304f8(void *self);
extern StageObjBoundsV5 *FUN_02030540(void *self);
extern StageObjStateEntryV5 *FUN_02030574(StageObjDescV5 *desc, u32 state_idx);
extern u32 FUN_0203068c(void *self);
extern void FUN_0203058c(StageColliderHostV5 *host, u32 state_idx);
extern StageObjDescV5 *FUN_02034a70(s32 kind);
extern void *FUN_02034700(void *banner);
extern void FUN_02034714(void *banner);
extern void FUN_02034720(void *banner, u32 banner_id);
extern int FUN_020347b8(void *banner, u32 banner_id, StageObjStateEntryV5 *old_entry, StageObjStateEntryV5 *new_entry);
extern void FUN_020348e4(void *banner, VecFx32 *pos);
extern void FUN_02034904(void *banner, u32 group_id);
extern void *FUN_02044858(void *trigger, VecFx32 *pos, u32 group_id);
extern void FUN_02044864(void *trigger);
extern void FUN_02044870(void *trigger, u32 shape_id);
extern void FUN_020448d4(void *trigger, int active);
extern void *FUN_02044904(void *box, VecFx32 *pos, u32 group_id);
extern void FUN_02044920(void *box);
struct ColBoxObjV5;
extern void FUN_020449cc(struct ColBoxObjV5 *box, u32 shape_id, s8 *key);
extern void FUN_02044a98(struct ColBoxObjV5 *box, u32 flags);
extern void FUN_02044c08(void *shape, void *bounds, int flag);
extern void FUN_0207f3fc(void *id_dst);
extern void FUN_020bce3c(void *pkt);
extern int FUN_02084bf8(void *save_ctx);
extern int FUN_02084c4c(void *save_ctx);
extern void *FUN_02032ca0(void *mgr, s32 zone_idx);
extern int FUN_020c4848(void);
extern void *FUN_02086e3c(void);
extern int FUN_020872c4(void *res_mgr);
extern void FUN_020874b8(void *res_mgr);
extern int FUN_020ba0bc(void);
extern int FUN_020ba234(void);
extern void FUN_020ba258(void);
extern void FUN_020b9f68(void *ctx);
extern void FUN_02050db4(void);
extern void FUN_0203196c(void *loader);
extern void FUN_02031704(void *loader);
extern void FUN_020315c8(void *loader);
extern void *FUN_02031a74(void);
extern void FUN_020322d4(void *map_mgr);
extern void FUN_02040224(void *event_mgr);
extern void *FUN_02085640(void);
extern void FUN_0203df7c(void *player);
extern void FUN_020457f0(void);
extern void FUN_020459c8(void);
extern void FUN_0209cf20(void *sub);
extern void FUN_0209cf54(void *sub);
extern void *FUN_020797cc(void *pool, int cap);
extern void FUN_020797fc(void *pool);
extern void *FUN_0207f194(void *track, int cap, int mode);
extern void FUN_0207f1c4(void *track);
extern void *FUN_020ba374(void *path, u32 *out_size, int align);
extern void *FUN_020ba440(void *raw_buf);
extern void FUN_0203208c(void *map_mgr);
extern void FUN_02031ee4(void *map_mgr);
extern void FUN_020322f8(void *map_mgr);
extern StageAreaInfoV5 *FUN_02031c74(void *map_mgr);
extern StageMapDescV5 *FUN_02031c88(void *map_mgr);
extern int FUN_0203ae60(void *player);
extern int FUN_02094270(void *desc);
extern int FUN_020513b4(void *enemy_mgr, int zone_idx);
extern int FUN_02032d2c(void *area_mgr, int zone_idx);
extern int FUN_02094224(void *room_table, int floor_idx, int is_first, int flag);
extern int FUN_02031f48(void *map_mgr, int *out_state, s16 slot_idx);
extern int FUN_02033400(void *event_q, int event_id);
extern int FUN_02032fc4(void *zone, u32 arg, int flag);
extern int FUN_0205136c(void *enemy_mgr, u32 zone_id, int mode);
extern int FUN_02032444(void *map_mgr, u32 zone_id, u32 arg);
extern void *FUN_0203339c(void *queue);
extern void *FUN_020352a4(void *registry, u32 actor_id);
extern void *FUN_0209a4b4(void *actor);
extern void *FUN_02076618(void *actor);
extern StageLinkTargetV5 *FUN_02033c9c(void *ctrl, u32 target_id);
extern int FUN_02050c7c(void *target);
extern void FUN_02033f70(void *ctrl, u32 dst_id, u32 src_id);
extern void *FUN_02033c6c(void *ctrl, u32 dst_id);
extern void FUN_02033a24(void *obj);
extern void FUN_02037e2c(void *ctrl);
extern int FUN_02037d4c(void *ctrl, u32 slot_idx, u32 param);
extern void FUN_020338e4(void *slot);
extern void FUN_02037ac0(void *ctrl, u32 slot_idx);
extern void FUN_02050c08(void *dyn_slot);
extern void FUN_02034138(void *ctrl);
extern void FUN_020340d4(StageAreaCtrlV5 *ctrl);
extern void FUN_020c6944(void *tail);
extern void FUN_02037f8c(void *ctrl);
extern void *FUN_020ba8bc(u32 size, u32 align);
extern u32 FUN_020bc88c(void *grid);
extern int FUN_02034ee0(void *zone, s32 *xz_pair);
extern int FUN_020bc8d4(void *grid, s32 *xz_pair, StageFloorHitCbV5 cb, void *ctx);
extern void FUN_020351f4(void);
extern void FUN_0204b3ac(void *fx_node, u32 a, u32 b, u32 c);
extern void FUN_020472bc(void *fx_node);
extern void FUN_0203528c(void *registry, u32 actor_id);
extern void FUN_02036eb8(void *actor);
extern void FUN_02040b48(void *actor);
extern void FUN_02074df4(void *actor);
extern void FUN_02072430(void *actor);
extern void FUN_02044258(void *actor);
extern void FUN_02043c5c(void *actor);
extern void FUN_0203649c(void *actor);
#ifdef __cplusplus
extern void FUN_020363c4(void *actor);
#else
extern void FUN_020363c4(StageActorV5 *actor);
#endif
extern void FUN_02040e10(void *actor);
extern void FUN_02043ca8(void *actor);
extern void FUN_0204429c(void *actor);
extern void FUN_02072474(void *actor);
extern void FUN_02074e30(void *actor);
extern void FUN_02036d14(void *actor);
extern StageAtkRecordV5 *FUN_0203686c(void *actor, int record_id);
extern s32 FUN_0207f8dc(void *status_comp, int stat_kind);
extern s32 FUN_0205c520(s32 a, s32 b);
extern s32 FUN_0207f770(void *status_comp);
extern s32 FUN_02035d04(void *actor);
extern int FUN_020446f8(void *actor, VecFx32 *out_push);
extern void FUN_0203647c(VecFx32 *out_sum, VecFx32 *lhs, VecFx32 *rhs);
extern void FUN_02036384(void *actor, VecFx32 *pos);
extern void FUN_02036a4c(void *actor, int flag);
extern void FUN_02036a88(void *actor, int flag);
extern void *FUN_020be450(void);
extern void *FUN_020be5c0(void *bone_mgr, u32 bone_id, int mode);
extern void FUN_020bf818(void *bone_node, u32 *out_xz);
extern void *FUN_02034680(void *dst, const void *src);
extern void *FUN_020718e0(void);
extern void FUN_020719d8(void *fx_q, void *req);
extern int FUN_02036f7c(void *actor, VecFx32 *out_dir);
extern void FUN_020bbfbc(VecFx32 *vec, u32 angle);
extern void FUN_02036368(VecFx32 *vec);

#pragma thumb off
extern u64 FUN_0200a5ac(s32 num, s32 den);
extern u32 FUN_02020a44(u32 units);
extern void FUN_02020a4c(u32 tex_id, u32 pal_id, void *buf, u32 size, int mode);
extern void FUN_02020ba8(void);
extern u32 FUN_02020da4(u32 units);
extern void FUN_02020dac(u32 pltt_id, void *buf, u32 size, int mode);
extern void FUN_02020f10(void);
extern fx32 FUN_0205c7ac(const VecFx32 *a, const VecFx32 *b);
extern u32 FUN_0205c9e4(s32 x, s32 z);
#pragma thumb reset

#ifndef __cplusplus
extern void *DAT_02108d04;
#endif

/* =========================================================================
 * Group 2: Player Actor Stats, Equipment, Combat Actions & Net Sync
 * ========================================================================= */
#define PLAYER_V5_MODEL_FLAG_HIDDEN     1u
#define PLAYER_V5_ANIM_COUNT            22
#define PLAYER_V5_ANIM_FLAG_BLEND       32u
#define PLAYER_V5_ANIM_BLEND_MASK       4095u
#define PLAYER_V5_ANIM_BLEND_BIT        0x4000000u
#define PLAYER_V5_STATE_MOVE_MIN        4u
#define PLAYER_V5_STATE_MOVE_SPAN       1u
#define PLAYER_V5_STATE_ACTION          5
#define PLAYER_V5_VOICE_TYPE_COUNT      3
#define PLAYER_V5_VOICE_KIND_COUNT      2
#define PLAYER_V5_VOICE_SPECIAL_ID      27
#define PLAYER_V5_YAW_MODE_TURN         3
#define PLAYER_V5_ANGLE_HALF            0x8000
#define PLAYER_V5_ANGLE_FULL            0x10000
#define PLAYER_V5_YAW_SNAP_MAX          0x6000
#define PLAYER_V5_YAW_SNAP_MIN          0x800
#define PLAYER_V5_YAW_LOCK_EPS          128
#define PLAYER_V5_YAW_DIVISOR           6
#define PLAYER_V5_FLAG_NO_ROOT_SYNC     0x08000000u
#define PLAYER_V5_ROOT_FLOOR_RADIUS     0x100u
#define PLAYER_V5_STEP_CB_COUNT         8
#define PLAYER_V5_MODE_SPECIAL_CLEAN    18
#define PLAYER_V5_FLAG_BIT0             1u
#define PLAYER_V5_FLAG_BIT1             2u
#define PLAYER_V5_FLAG_BIT2             4u
#define PLAYER_V5_FLAG_BIT3             8u
#define PLAYER_V5_FLAG_RESET_GUARD      0x8000u
#define PLAYER_V5_FLAG_RESET_CHAIN      0x10000u
#define PLAYER_V5_FLAG_RESET_COMBO      0x20000u
#define PLAYER_V5_FLAG_RESET_CHARGE     0x40000u
#define PLAYER_V5_FLAG_RESET_LOCK       0x80000u
#define PLAYER_V5_FLAG_ALT_ACTION       0x200000u
#define PLAYER_V5_FLAG_CLEAR_PENDING    0x2000000u
#define PLAYER_V5_FLAG_BIT30            0x40000000u
#define PLAYER_V5_GUARD_INIT_VAL        10
#define PLAYER_V5_CHARGE_INIT_VAL       100u
#define PLAYER_V5_PP_PERCENT_BASE       100u
#define PLAYER_V5_ATK_REC_WORDS         25
#define PLAYER_V5_ATK_TYPE_WAVE         29u
#define PLAYER_V5_ATK_TYPE_SCAPE        28u
#define PLAYER_V5_SCAPE_FLAG            0x8000000u
#define PLAYER_V5_ALLOC_SIZE            0xe30u
#define PLAYER_V5_WEAPON_GUN_MIN        8
#define PLAYER_V5_WEAPON_GUN_MAX        13
#define PLAYER_V5_WEAPON_SLICER         6
#define PLAYER_V5_DIR_RIGHT             0x10
#define PLAYER_V5_DIR_LEFT              0x20
#define PLAYER_V5_DIR_UP                0x40
#define PLAYER_V5_DIR_DOWN              0x80
#define PLAYER_V5_CAM_OFF_UP_RIGHT      0xa000u
#define PLAYER_V5_CAM_OFF_DN_RIGHT      0xe000u
#define PLAYER_V5_CAM_OFF_RIGHT         0xc000u
#define PLAYER_V5_CAM_OFF_UP_LEFT       0x6000u
#define PLAYER_V5_CAM_OFF_DN_LEFT       0x2000u
#define PLAYER_V5_CAM_OFF_LEFT          0x4000u
#define PLAYER_V5_CAM_OFF_UP            0x8000u
#define PLAYER_V5_LOCKON_ACTIVE         2u
#define PLAYER_V5_PB_MAX                10000
#define PLAYER_V5_PB_SCALE              1000u
#define PLAYER_V5_PB_SCALE_MAX          1000
#define PLAYER_V5_PB_LEVEL_MAX          4
#define PLAYER_V5_PB_COMBO_TIERS        10
#define PLAYER_V5_PB_HIT_TIERS          6
#define PLAYER_V5_PB_NOTIFY_ID          15
#define PLAYER_V5_PKT_CMD_INIT          1u
#define PLAYER_V5_PKT_CMD_VITAL         3u
#define PLAYER_V5_PKT_CAT_PLAYER        2u
#define PLAYER_V5_PKT_KIND_VITAL        24u
#define PLAYER_V5_KILL_COMBO_MOD        10

#define PLAYER_V5_FLAGS_VOL(actor) \
    (*(vu32 *)&((actor)->flags))
#define PLAYER_V5_YAW_VOL(actor) \
    (*(vu16 *)&((actor)->yaw))
#define PLAYER_V5_FRAME_FX32(byte_val) \
    ((s32)((u32)(byte_val) << FX32_SHIFT))
#define PLAYER_V5_INC_S8(field) \
    ((field) = (u8)((s8)(field) + 1))
#define PLAYER_V5_LOCAL_PLAYER() \
    ((PlayerActorV5 *)g_StageLocalPlayerV5)
#define PLAYER_V5_KEY_IS_ZERO_EMPTY(k, sum_val) \
    (!(((!((((u32)(k).bytes[0] << 24) | ((u32)(k).bytes[1] << 16) | ((u32)(k).bytes[2] << 8) | (k).bytes[3]) != ~0u)) == 0) || ((sum_val) != 0)))
#define PLAYER_V5_NZ_BOOL(cond_val) \
    ((cond_val) != 0)
#define PLAYER_V5_CALL_CAM_YAW(cam_obj) \
    (((StageV5U32Vfn)(*(void ***)(cam_obj))[4])(cam_obj))
#define PLAYER_V5_RANGE_BOOL(val, lo, hi) \
    ((((val) >= (lo) && (val) <= (hi)) ? STAGE_V5_E1 : STAGE_V5_E0) != 0)
#define PLAYER_V5_ADD_S16(field, delta) \
    ((field) = (u32)(s16)(field) + (u32)(delta))
#define PLAYER_V5_NEG_SCALE_DIV(amt, mult, div) \
    Arm_DivS32V5((s32)((0u - (amt)) * (mult)), (div))
#define PLAYER_V5_MUL_DIV_100(a, b) \
    Arm_DivS32V5((s32)((u32)(a) * (u32)(b)), 100)
#define PLAYER_V5_MUL_DIV_100_C(a, b) \
    ((s32)((u32)(a) * (u32)(b)) / 100)
#define PLAYER_V5_SCALE_DIV_C(amt, div) \
    ((s32)((amt) * PLAYER_V5_PB_SCALE) / (div))
#define PLAYER_V5_PP_COST(val, pct) \
    Arm_DivS32V5((s32)((val) * (PLAYER_V5_PP_PERCENT_BASE - (pct))), 100)
#define PLAYER_V5_LOAD_ZERO_VEC() \
    (*(VecFx32 *)&g_StageZeroVecV5)

typedef u32 (*StageV5U32Vfn)(void *self);
typedef void (*PlayerStepCbV5)(void *actor, u32 arg);
typedef void (*PlayerDoneCbV5)(void *actor);

typedef struct PlayerModel3DV5 {
    u8 _pad00[24];              /* +0x00 */
    u32 render_flags;           /* +0x18 */
} PlayerModel3DV5;

typedef struct PlayerAnimCtrlV5 {
    u32 _unk00;                 /* +0x00 */
    u32 flags;                  /* +0x04 */
    u8 _pad08[32];              /* +0x08 */
    u32 blend_word;             /* +0x28 */
} PlayerAnimCtrlV5;

typedef struct PlayerAnimTableV5 {
    u32 _unk00;                 /* +0x00 */
    u16 anim_ids[PLAYER_V5_ANIM_COUNT]; /* +0x04 */
} PlayerAnimTableV5;

typedef struct PlayerAnimPartV5 {
    u8 _pad00[8];               /* +0x00 */
    u8 step_frames[PLAYER_V5_STEP_CB_COUNT]; /* +0x08 */
} PlayerAnimPartV5;

typedef struct PlayerVoiceRecV5 {
    u8 _pad00[32];              /* +0x00 */
    s8 voice_type;              /* +0x20 */
    s8 sub_a;                   /* +0x21 */
    s8 sub_b;                   /* +0x22 */
} PlayerVoiceRecV5;

typedef struct PlayerItemKeyV5 {
    u8 bytes[4];                /* +0x00 */
} PlayerItemKeyV5;

typedef struct PlayerInitDataV5 {
    PlayerItemKeyV5 key;        /* +0x00 */
    s32 vals[3];                /* +0x04 */
} PlayerInitDataV5;

typedef struct PlayerEquipSetV5 {
    u32 _unk00;                 /* +0x00 */
    u8 weapon_key[4];           /* +0x04 */
} PlayerEquipSetV5;

typedef struct PlayerVitalBlockV5 {
    u16 hp;                     /* +0x00 (+0x14e) */
    u16 pp;                     /* +0x02 (+0x150) */
    u16 _pad04;                 /* +0x04 (+0x152) */
    s16 pb_gauge;               /* +0x06 (+0x154) */
} PlayerVitalBlockV5;

typedef union PlayerItemRec16V5 {
    u32 words[4];               /* +0x00 */
    u8 bytes[16];               /* +0x00 */
} PlayerItemRec16V5;

typedef struct PlayerWeaponSlotSrcV5 {
    u8 _pad00[384];             /* +0x00 */
    PlayerItemRec16V5 equipped; /* +0x180 */
} PlayerWeaponSlotSrcV5;

typedef struct PlayerInvBagV5 {
    u32 _unk00;                 /* +0x00 */
    PlayerItemRec16V5 *items;   /* +0x04 */
    s16 count;                  /* +0x08 */
} PlayerInvBagV5;

typedef struct PlayerResMgrV5 {
    u8 _pad00[16];              /* +0x00 */
    PlayerInvBagV5 bag;         /* +0x10 */
} PlayerResMgrV5;

typedef struct PlayerAtkEventV5 {
    u32 words0[4];              /* +0x00 */
    u32 flags_a;                /* +0x10 [4] */
    u32 words1[2];              /* +0x14 [5..6] */
    u32 flags_b;                /* +0x1c [7] */
    VecFx32 pos;                /* +0x20 [8..10] */
    u32 words2[3];              /* +0x2c [11..13] */
    u16 _pad38;                 /* +0x38 */
    u16 yaw;                    /* +0x3a */
    u32 words3[2];              /* +0x3c [15..16] */
    u32 hit_count;              /* +0x44 [17] */
    u32 radius;                 /* +0x48 [18] */
    s32 target_id;              /* +0x4c [19] */
    u32 _unk50;                 /* +0x50 [20] */
    u32 atk_type;               /* +0x54 [21] */
    u32 owner_id;               /* +0x58 [22] */
    u32 tail[2];                /* +0x5c [23..24] */
} PlayerAtkEventV5;             /* 100 bytes (25 words) */

typedef struct PlayerBytes5V5 { u8 b[5]; } PlayerBytes5V5;
typedef struct PlayerBytes8V5 { u8 b[8]; } PlayerBytes8V5;
typedef struct PlayerBytes11V5 { u8 b[11]; } PlayerBytes11V5;

typedef struct PlayerNetSyncRecV5 {
    u32 header[3];              /* +0x00 */
    u16 stats[8];               /* +0x0c */
    u8 flag_a;                  /* +0x1c (28) */
    PlayerBytes5V5 block_a;     /* +0x1d (29) */
    PlayerBytes8V5 block_b;     /* +0x22 (34) */
    u8 flag_b;                  /* +0x2a (42) */
    PlayerBytes11V5 block_c;    /* +0x2b (43) */
    u8 tail_flag;               /* +0x36 (54) */
} PlayerNetSyncRecV5;

typedef struct PlayerVitalPktV5 {
    u8 cmd;                     /* +0x00 */
    u8 sub;                     /* +0x01 */
    u8 cat;                     /* +0x02 */
    u8 kind;                    /* +0x03 */
    s8 actor_id;                /* +0x04 */
    u8 reserved;                /* +0x05 */
    u16 hp;                     /* +0x06 */
    u16 max_hp;                 /* +0x08 */
    s16 pb_gauge;               /* +0x0a */
} PlayerVitalPktV5;

typedef struct PlayerActorV5 {
    u8 _pad00[36];              /* +0x00 */
    u8 appearance[56];          /* +0x24 (36) */
    u16 max_hp;                 /* +0x5c (92) */
    u8 _pad5e[14];              /* +0x5e */
    u8 chain_cap;               /* +0x6c (108) */
    u8 _pad6d[31];              /* +0x6d */
    PlayerModel3DV5 *model;     /* +0x8c (140) */
    PlayerAnimTableV5 *anim_tbl;/* +0x90 (144) */
    u16 model_slot;             /* +0x94 (148) */
    u16 tex_slot;               /* +0x96 (150) */
    u8 party_slot;              /* +0x98 (152) */
    u8 _pad99[3];               /* +0x99 */
    VecFx32 pos;                /* +0x9c (156) */
    VecFx32 prev_pos;           /* +0xa8 (168) */
    VecFx32 root_pos;           /* +0xb4 (180) */
    u16 yaw;                    /* +0xc0 (192) */
    u16 target_yaw;             /* +0xc2 (194) */
    u8 _padc4[12];              /* +0xc4 */
    s32 cur_anim_idx;           /* +0xd0 (208) */
    u32 cur_combo_val;          /* +0xd4 (212) */
    u32 base_combo_val;         /* +0xd8 (216) */
    u32 model_scale;            /* +0xdc (220) */
    void *aura_fx;              /* +0xe0 (224) */
    s32 anim_delay;             /* +0xe4 (228) */
    u32 action_state;           /* +0xe8 (232) */
    u8 _padec[12];              /* +0xec */
    u32 flags;                  /* +0xf8 (248) */
    u32 net_actor_id;           /* +0xfc (252) */
    u8 _pad100[40];             /* +0x100 */
    VecFx32 spawn_pos;          /* +0x128 (296) */
    u8 _pad134[8];              /* +0x134 */
    u16 spawn_yaw;              /* +0x13c (316) */
    u16 aim_yaw;                /* +0x13e (318) */
    u8 _pad140[14];             /* +0x140 */
    PlayerVitalBlockV5 vitals;  /* +0x14e (334..341) */
    u8 _pad156[90];             /* +0x156 */
    PlayerEquipSetV5 *equip_set;/* +0x1b0 (432) */
    u8 _pad1b4[52];             /* +0x1b4 */
    s8 guard_timers[4];         /* +0x1e8 (488) */
    u32 chain_val;              /* +0x1ec (492) */
    u32 charge_val;             /* +0x1f0 (496) */
    u8 _pad1f4[8];              /* +0x1f4 */
    u8 lockon_mode;             /* +0x1fc (508) */
    u8 _pad1fd[2];              /* +0x1fd */
    s8 active_slot;             /* +0x1ff (511) */
    u8 _pad200[24];             /* +0x200 */
    PlayerStepCbV5 step_cbs[PLAYER_V5_STEP_CB_COUNT]; /* +0x218 (536) */
    PlayerDoneCbV5 done_cb;     /* +0x238 (568) */
    u32 _unk23c;                /* +0x23c */
    s32 move_mode;              /* +0x240 (576) */
    s8 step_idx;                /* +0x244 (580) */
    u8 _pad245[7];              /* +0x245 */
    u8 pb_notify_ctx[4];        /* +0x24c (588) */
    u8 _pad250[0xd94 - 0x250];  /* +0x250..+0xd93 */
    u16 pb_level_mult[PLAYER_V5_PB_LEVEL_MAX];     /* +0xd94 (3476) */
    u16 pb_hit_thresh[PLAYER_V5_PB_HIT_TIERS];     /* +0xd9c (3484) */
    u16 pb_hit_gain[PLAYER_V5_PB_HIT_TIERS];       /* +0xda8 (3496) */
    u16 pb_combo_thresh[PLAYER_V5_PB_COMBO_TIERS]; /* +0xdb4 (3508) */
    u16 pb_combo_gain[PLAYER_V5_PB_COMBO_TIERS];   /* +0xdc8 (3528) */
    u16 pb_dmg_thresh[PLAYER_V5_PB_HIT_TIERS];     /* +0xddc (3548) */
    u16 pb_dmg_gain[PLAYER_V5_PB_HIT_TIERS];       /* +0xde8 (3560) */
    u8 _paddf4[0xe20 - 0xdf4];  /* +0xdf4..+0xe1f */
    s32 kill_combo_count;       /* +0xe20 (3616) */
} PlayerActorV5;

/* Group 2 Target Function Bridges */
#define PlayerActor_AttachModelV5           FUN_020380d4
#define PlayerActor_PlayAnimV5              FUN_020384e4
#define PlayerActor_PlayVoiceSfxV5          FUN_0203aa58
#define PlayerActor_SmoothYawV5             FUN_0203ab7c
#define PlayerActor_SyncRootMotionV5        FUN_0203ac14
#define PlayerActor_ApplySpawnTransformV5   FUN_0203acc0
#define PlayerActor_TickAnimCallbacksV5     FUN_0203af64
#define PlayerActor_ResetCombatStateV5      FUN_0203b570
#define PlayerActor_ConsumePPDiscountedV5   FUN_0203b638
#define PlayerActor_TriggerActionWaveV5     FUN_0203ba5c
#define PlayerActor_ProcessResetFlagsV5     FUN_0203c004
#define PlayerActor_CreateLocalV5           FUN_0203c1bc
#define PlayerActor_TryUseScapeDollV5       FUN_0203d13c
#define PlayerActor_SelectTargetActionV5    FUN_0203d2d8
#define PlayerActor_GetInputHeadingYawV5    FUN_0203d388
#define PlayerActor_GetDirHeadingYawV5      FUN_0203d448
#define PlayerActor_TrackLockOnYawV5        FUN_0203dfa8
#define PlayerActor_AddPBFromAttackV5       FUN_0203e09c
#define PlayerActor_AddPBFromDamageV5       FUN_0203e18c
#define PlayerNetSync_CopyRecordV5          FUN_0203e31c
#define PlayerActor_SendVitalPacketV5       FUN_0203e43c
#define PlayerActor_IsKillMilestoneV5       FUN_0203e4e4

/* Group 2 Globals & Callees */
#define g_PlayerVoiceIdTableV5              DAT_020ed184
#define g_StageSpawnMgrV5                   DAT_02108c58
#define g_PlayerHudMgrV5                    DAT_02108d08

#define PlayerActor_DetachModelV5           FUN_02038154
#define StageZoneMgr_CreateModelV5          FUN_02033d60
#define StageZoneMgr_BindTexV5              FUN_02033f30
#define StageZoneMgr_BindAnimV5             FUN_02033e0c
#define PlayerActor_ComputeScaleV5          FUN_02038464
#define Model3D_SetScaleV5                  FUN_02042710
#define Model3D_GetAnimCtrlV5               FUN_0204225c
#define Model3D_SetAnimSpeedV5              FUN_020424fc
#define Model3D_IsAnimDoneV5                FUN_02042460
#define Model3D_GetAnimFrameV5              FUN_020424b4
#define Model3D_GetRootMatrixV5             FUN_0204260c
#define Audio3D_GetInstanceV5               FUN_02090c20
#define Audio3D_CalcPanVolV5                FUN_02090f74
#define Audio3D_PlayVoiceV5                 FUN_020c193c
#define StageFloor_CheckWalkableV5          FUN_02034b8c
#define StageSpawnMgr_GetActorSpawnV5       FUN_02031240
#define StageSpawnMgr_GetFallbackSpawnV5    FUN_02031254
#define PlayerActor_SetPosV5                FUN_02037ff0
#define PlayerActor_SetYawV5                FUN_02038084
#define PlayerActor_GetAnimPartV5           FUN_020384a4
#define PlayerActor_ExitSpecialModeV5       FUN_0206ffbc
#define PlayerActor_ClearTargetsV5          FUN_0203bfb4
#define WeaponFxMgr_GetInstanceV5           FUN_0204a580
#define WeaponFxMgr_ClearOwnerV5            FUN_0204a670
#define MagMgr_GetInstanceV5                FUN_0204f3b8
#define MagMgr_DetachEquipV5                FUN_0204f458
#define PlayerActor_SetComboModeV5          FUN_0203a9a4
#define PlayerHudMgr_ClearSlotV5            FUN_0203eee4
#define Arm_DivS32V5                        FUN_0200a3a0
#define PlayerActor_UsesPPResourceV5        FUN_0203b694
#define PartyMgr_IsLocalSlotV5              FUN_02085880
#define AtkEvent_InitV5                     FUN_0203666c
#define AtkEvent_SpawnV5                    FUN_02046d94
#define SaveData_GetCharAppearanceV5        FUN_020b07b0
#define SaveData_GetCharEquipV5             FUN_020b08a0
#define Heap_AllocZeroV5                    FUN_020ba918
#define PlayerActor_CtorFullV5              FUN_0203c3c0
#define PlayerEquip_BuildVisualKeyV5        FUN_02039534
#define PartyMgr_SyncWeaponVisualV5         FUN_020847c8
#define InvBag_CanConsumeV5                 FUN_020b03bc
#define InvBag_ConsumeItemV5                FUN_020b0450
#define PlayerAction_RunDefaultV5           FUN_020945e0
#define PlayerAction_RunTargetedV5          FUN_02094638
#define PlayerActor_GetLockOnPosV5          FUN_0203d364
#define PlayerActor_HasValidLockOnV5        FUN_0203d2a4
#define InputPad_IsHeldV5                   FUN_020bbfa8
#define PlayerActor_CalcYawToPosV5          FUN_02070810
#define PlayerActor_IsAliveV5               FUN_0203beb4
#define PlayerActor_IsInLobbyV5             FUN_0203b41c
#define PartyMgr_GetMemberCountV5           FUN_02085438
#define PlayerHud_NotifyPBFullV5            FUN_0208d7e4

extern const s32 DAT_020ed184[][3];
extern void *DAT_02108c58;
extern void *DAT_02108d08;

extern void FUN_02038154(void *actor);
extern PlayerModel3DV5 *FUN_02033d60(void *zone_mgr, u32 model_slot, int kind, u32 flags);
extern void FUN_02033f30(void *zone_mgr, u32 model_slot, u32 tex_slot);
extern void FUN_02033e0c(void *zone_mgr, void *model, u32 anim_id, u32 flags);
extern u32 FUN_02038464(void *appearance);
extern void FUN_02042710(void *model, u32 sx, u32 sy, u32 sz);
extern PlayerAnimCtrlV5 *FUN_0204225c(void *model, int slot);
extern void FUN_020424fc(void *model, int slot, u32 speed);
extern int FUN_02042460(void *model, int slot);
extern s32 FUN_020424b4(void *model, int slot);
extern int FUN_0204260c(void *model, u32 bone_idx, MtxFx43 *out_m43, MtxFx33 *out_m33);
extern void *FUN_02090c20(void);
extern void FUN_02090f74(s16 *out_pair, void *audio, VecFx32 *pos, int mode);
extern void FUN_020c193c(int bank, int sfx_id, int vol, int pan, int prio);
extern int FUN_02034b8c(VecFx32 *pos, u32 radius);
extern int FUN_02031240(void *spawn_mgr, VecFx32 *out_pos, u16 *out_yaw, u32 actor_id);
extern void FUN_02031254(void *spawn_mgr, VecFx32 *out_pos, u16 *out_yaw);
extern void FUN_02037ff0(void *actor, const VecFx32 *pos);
extern void FUN_02038084(void *actor, u16 yaw);
extern PlayerAnimPartV5 *FUN_020384a4(void *actor, u32 anim_idx);
extern void FUN_0206ffbc(void *actor);
extern void FUN_0203bfb4(void *actor);
extern void *FUN_0204a580(void);
extern void FUN_0204a670(void *fx_mgr, u32 actor_id);
extern void *FUN_0204f3b8(void);
extern void FUN_0204f458(void *mag_mgr, void *equip_set);
extern void FUN_0203a9a4(void *actor, int mode);
extern void FUN_0203eee4(void *hud_mgr, u32 party_slot);
extern s32 FUN_0200a3a0(s32 num, s32 den);
extern int FUN_0203b694(void *actor);
extern int FUN_02085880(u32 actor_id);
extern void FUN_0203666c(void *atk_ev);
extern void *FUN_02046d94(void *atk_ev, int a, int b);
extern PlayerInitDataV5 *FUN_020b07b0(void *res_mgr);
extern PlayerInitDataV5 *FUN_020b08a0(void *res_mgr);
extern PlayerActorV5 *FUN_020ba918(u32 size);
extern PlayerActorV5 *FUN_0203c3c0(void *actor, u32 a, u32 b, void *app_data, void *eq_data);
extern void FUN_02039534(void *dst, void *src);
extern void FUN_020847c8(u32 actor_id, void *visual_key);
extern int FUN_020b03bc(void *bag, int slot, int a, int b);
extern void FUN_020b0450(void *bag, int slot, int count);
extern void FUN_020945e0(void *actor, u32 arg);
extern void FUN_02094638(void *actor, u32 arg, VecFx32 *target_pos);
extern int FUN_0203d364(void *actor, VecFx32 *out_pos);
extern int FUN_0203d2a4(void *actor);
extern int FUN_020bbfa8(u32 mask);
extern u32 FUN_02070810(void *actor, VecFx32 *pos);
extern int FUN_0203beb4(void *actor);
extern int FUN_0203b41c(void *actor);
extern int FUN_02085438(void);
extern void FUN_0208d7e4(void *notify_ctx, u32 actor_id, int a, int b, int notify_id);

/* =========================================================================
 * Group 3: Stage Event Tracks, Model3D, Collider Shapes & AnimTrack/Weapon
 * ========================================================================= */
#define STAGE_V5_ZERO_BYTES(ptr, sz) \
    crt_clear((u8 *)(ptr), (sz))
#define STAGE_V5_CALL_CB(cb, arg) \
    (((StageV5VoidVfn)(cb))(arg))
#define STAGE_V5_ANIM_INIT_BITS(field, bits) \
    ((field) = (((field) & 0xfffff000u) | ((u32)(s16)(bits) & 4095u)) & 4095u)
#define STAGE_V5_ANIM_SET_BITS(field, bits) \
    ((field) = ((field) & 0xfffff000u) | ((bits) & 4095u))
#define STAGE_V5_ANIM_FRAME_FX32(val) \
    ((s32)((u32)(val) << FX32_SHIFT))
#define STAGE_V5_BOOL_TEST(expr) \
    (((expr) ? 1 : 0) != 0)
#define STAGE_V5_ZERO_EQ_BOOL(expr) \
    ((((expr) == 0) ? STAGE_V5_E1 : STAGE_V5_E0) != 0)
#define STAGE_V5_RNG_NEXT_MOD10(out_val) \
    do { \
        u64 _st = g_StageRngStateV5[1] * g_StageRngStateV5[0] + g_StageRngStateV5[2]; \
        g_StageRngStateV5[0] = _st; \
        (out_val) = (u32)(((_st >> 32) * 10ull) >> 32); \
    } while (0)
#define STAGE_V5_TRACK_CHECK_BLEND(track, out_en) \
    do { \
        u32 _aligned; \
        u32 _fl; \
        (out_en) = 0; \
        _aligned = 0; \
        _fl = (track)->flags; \
        do { \
            if (!(_fl & ANIM_TRACK_FLAG_INIT)) break; \
            if ((track)->blend_lo != 0) break; \
            _aligned = 1; \
        } while (0); \
        if (_aligned) { \
            if (_fl & ANIM_TRACK_FLAG_CROSSFADE) (out_en) = 1; \
        } \
    } while (0)
#define STAGE_V5_SET_TRACK_READY(track) \
    do { \
        AnimTrackBitsV5 *_tb = (AnimTrackBitsV5 *)(track); \
        _tb->b1 = 1; \
        _tb->b2 = 1; \
    } while (0)
#define STAGE_V5_ANIM_TRACK_SET_RES(track, res) \
    AnimTrackCtrl_SetResourceV5((AnimTrackCtrlV5 *)(track), (res))
#define STAGE_V5_ANIM_TRACK_CROSSFADE(track, res) \
    AnimTrackCtrl_StartCrossfadeV5((AnimTrackCtrlRawV5 *)(track), (res))

#define EVENT_TBL_COUNT                 2
#define EVENT_KEY_LEN                   8u
#define EVENT_SLOT_COUNT                4
#define CAMERA_ANGLE_SHIFT              4
#define CAMERA_FULL_CIRCLE              65536u
#define AI_SCHED_SLOTS                  8
#define AI_SCHED_BASE_PERIOD            15u
#define AI_SCHED_PERIOD_MUL             37u
#define AI_EVENT_TRIGGER_KIND           20u
#define DMG_CALC_FLAG_FIXED             1u
#define DMG_CALC_FLAG_SCALED            2u
#define DMG_CALC_OPT_BIT0               1u
#define DMG_CALC_OPT_BIT1               2u
#define DMG_OUT_FLAG_CRIT               0x40
#define DMG_OUT_FLAG_GUARD              0x80
#define COL_SHAPE_CIRCLE                0
#define COL_SHAPE_RECT                  1
#define COL_ANGLE_Q1_M1                 16383
#define COL_ANGLE_Q1                    16384
#define COL_ANGLE_Q2_M1                 32767
#define COL_ANGLE_Q2                    32768
#define COL_ANGLE_Q3_M1                 49151
#define COL_ANGLE_Q3                    49152
#define COL_ANGLE_FULL_M1               65535
#define COL_SENSOR_ENEMY_KIND           5
#define COL_SENSOR_FLAG_ACTIVE          1u
#define COL_SENSOR_HIT_PLAYER           1u
#define COL_SENSOR_HIT_NPC              2u
#define COL_SENSOR_HIT_OBJECT           4u
#define COL_BOX_SHAPE_FLAG_A            3u
#define COL_BOX_SHAPE_FLAG_B            4u
#define COL_BOX_CONFIG_SIZE             8
#define COL_BOX_SHAPE_TYPE              32
#define COL_FLAG_ENABLE                 4u
#define COL_FLAG_MASK_A                 0xcu
#define COL_FLAG_MASK_B                 0x24u
#define COL_FLAG_SENSOR                 0x14u
#define G3D_DRAW_FLAG_VISIBLE           1u
#define G3D_MTX_CLEAR_MASK              0xa4u
#define WEAPON_TIER_COUNT               5
#define WEAPON_ENTRY_STRIDE             12
#define WEAPON_GROUP_STRIDE             60
#define WEAPON_TYPE_MAG                 17u
#define WEAPON_TYPE_SLICER_ALT          10u
#define WEAPON_TYPE_ROD                 12u
#define ANIM_TRACK_FLAG_INIT            2u
#define ANIM_TRACK_FLAG_PLAYING         4u
#define ANIM_TRACK_FLAG_ONESHOT         8u
#define ANIM_TRACK_FLAG_FINISHED        16u
#define ANIM_TRACK_FLAG_CROSSFADE       32u
#define ANIM_TRACK_FLAG_BLENDING        64u
#define ANIM_TRACK_ALIGN                16u

typedef struct EventKeyRecordV5 {
    u8 *key;                    /* +0x00 */
    u32 payload[4];             /* +0x04..+0x13 */
} EventKeyRecordV5;             /* 20 bytes */

typedef struct EventTableHeaderV5 {
    u32 _pad00[2];              /* +0x00 */
    EventKeyRecordV5 *records;  /* +0x08 */
    s32 count;                  /* +0x0c */
} EventTableHeaderV5;

typedef struct EventTableSlotV5 {
    EventTableHeaderV5 *hdr;    /* +0x00 */
    u32 _unk04;                 /* +0x04 */
} EventTableSlotV5;

typedef struct EventTableRootV5 {
    u32 _pad00[3];              /* +0x00 */
    EventTableSlotV5 tables[EVENT_TBL_COUNT]; /* +0x0c */
} EventTableRootV5;

typedef struct EventTableHolderV5 {
    u32 _pad00[8];              /* +0x00 */
    EventTableRootV5 *root;     /* +0x20 */
} EventTableHolderV5;

typedef struct EventSubTrackV5 {
    u8 raw[20];                 /* +0x00 */
} EventSubTrackV5;

typedef struct EventCtrlV5 {
    u8 _pad00[12];              /* +0x00 */
    u16 state_flags;            /* +0x0c */
    u16 _pad0e;                 /* +0x0e */
    u32 active_mask;            /* +0x10 */
    EventSubTrackV5 tracks[EVENT_SLOT_COUNT]; /* +0x14 */
    EventSubTrackV5 extra_track;/* +0x64 */
    u32 tail_state;             /* +0x78 */
} EventCtrlV5;

typedef struct OrbitCameraV5 {
    u8 _pad00[24];              /* +0x00 */
    VecFx32 eye_pos;            /* +0x18 (24) */
    VecFx32 target_pos;         /* +0x24 (36) */
    VecFx32 up_vec;             /* +0x30 (48) */
    u8 _pad3c[48];              /* +0x3c */
    VecFx32 anchor_pos;         /* +0x6c (108) */
    u32 _unk78;                 /* +0x78 */
    s32 orbit_dist;             /* +0x7c (124) */
    u16 pitch;                  /* +0x80 (128) */
    u16 yaw;                    /* +0x82 (130) */
    u16 roll;                   /* +0x84 (132) */
} OrbitCameraV5;

typedef struct EnemyAiSchedV5 {
    u32 tick_count;             /* +0x00 */
    s32 slot_ready[AI_SCHED_SLOTS]; /* +0x04 */
} EnemyAiSchedV5;

typedef struct EnemyStatusHostV5 {
    u8 _pad00[100];             /* +0x00 */
    u8 status_comp[4];          /* +0x64 */
} EnemyStatusHostV5;

typedef struct StageEventRandStateV5 {
    u32 _pad00[15];             /* +0x00 */
    u32 mode_val;               /* +0x3c [15] */
    u32 main_a;                 /* +0x40 [16] */
    u32 main_b;                 /* +0x44 [17] */
    u32 main_c;                 /* +0x48 [18] */
    u32 main_d;                 /* +0x4c [19] */
    u32 alt_a_val;              /* +0x50 [20] */
    u32 alt_a_arg;              /* +0x54 [21] */
    u32 _pad58;                 /* +0x58 [22] */
    u32 alt_a_zero;             /* +0x5c [23] */
    u32 alt_b_val;              /* +0x60 [24] */
    u32 alt_b_arg;              /* +0x64 [25] */
    u32 _pad68;                 /* +0x68 [26] */
    u32 alt_b_zero;             /* +0x6c [27] */
    u32 _pad70[7];              /* +0x70 [28..34] */
    u32 trigger_kind;           /* +0x8c [35] */
    u32 src_val;                /* +0x90 [36] */
    u32 src_arg;                /* +0x94 [37] */
} StageEventRandStateV5;

typedef struct CombatDmgScaleV5 {
    s32 _pad00[25];             /* +0x00 */
    s32 hp_scale;               /* +0x64 */
    s32 pp_scale;               /* +0x68 */
} CombatDmgScaleV5;

typedef struct CombatDmgInputV5 {
    u8 _pad00[0xa8];            /* +0x00 */
    s32 fixed_a;                /* +0xa8 */
    s32 fixed_b;                /* +0xac */
    u32 opt_flags;              /* +0xb0 */
    u32 mode_flags;             /* +0xb4 */
    s32 base_a;                 /* +0xb8 */
    s32 base_b;                 /* +0xbc */
    s32 base_c;                 /* +0xc0 */
    s32 mult_a;                 /* +0xc4 */
    s32 mult_b;                 /* +0xc8 */
} CombatDmgInputV5;

typedef struct CombatDmgResultV5 {
    s16 dmg_hp;                 /* +0x00 */
    s16 dmg_pp;                 /* +0x02 */
    u32 _unk04;                 /* +0x04 */
    s16 result_flags;           /* +0x08 */
    u8 _pad0a[11];              /* +0x0a */
    u8 extra_byte;              /* +0x15 */
} CombatDmgResultV5;

typedef struct ModelPartScaleHdrV5 {
    u8 _pad00[24];              /* +0x00 */
    u32 scale_fx;               /* +0x18 */
} ModelPartScaleHdrV5;

typedef struct ModelPartSrcV5 {
    u16 _unk00;                 /* +0x00 */
    s8 bind_kind;               /* +0x02 */
    s8 bone_a;                  /* +0x03 */
    s8 bone_b;                  /* +0x04 */
    u8 _pad05;                  /* +0x05 */
    u16 yaw;                    /* +0x06 */
    fx32 ox;                    /* +0x08 */
    fx32 oy;                    /* +0x0c */
    fx32 oz;                    /* +0x10 */
} ModelPartSrcV5;               /* 20 bytes */

typedef struct ModelPartTableV5 {
    ModelPartScaleHdrV5 *hdr;   /* +0x00 */
    u32 _unk04;                 /* +0x04 */
    ModelPartSrcV5 *entries;    /* +0x08 */
    s32 count;                  /* +0x0c */
} ModelPartTableV5;

typedef struct ModelPartSlotV5 {
    void *model;                /* +0x00 */
    s32 bind_kind;              /* +0x04 */
    s32 bone_a;                 /* +0x08 */
    s32 bone_b;                 /* +0x0c */
    VecFx32 offset;             /* +0x10 */
    u8 _pad1c[38];              /* +0x1c */
    u16 yaw;                    /* +0x42 (66) */
    u8 _pad44[44];              /* +0x44 */
} ModelPartSlotV5;              /* 112 bytes */

typedef struct ModelPartListV5 {
    u8 _pad00[20];              /* +0x00 */
    ModelPartTableV5 *table;    /* +0x14 */
    u8 _pad18[52];              /* +0x18 */
    VecFx32 scale_vec;          /* +0x4c (76) */
    u8 _pad58[64];              /* +0x58 */
    ModelPartSlotV5 *slots;     /* +0x98 (152) */
    s32 part_count;             /* +0x9c (156) */
} ModelPartListV5;

typedef struct ColHitPayloadV5 {
    u8 _pad00[52];              /* +0x00 */
    u32 hit_flags;              /* +0x34 */
    u32 _unk38;                 /* +0x38 */
    s32 owner_kind;             /* +0x3c */
    u32 owner_id;               /* +0x40 */
} ColHitPayloadV5;

typedef struct ColHitNodeV5 {
    u32 _unk00;                 /* +0x00 */
    struct ColHitNodeV5 *next;  /* +0x04 */
    ColHitPayloadV5 payload;    /* +0x08 */
} ColHitNodeV5;

typedef struct ColShapeDefsV5 {
    u32 a;                      /* +0x00 */
    u32 flags;                  /* +0x04 */
    u32 c;                      /* +0x08 */
} ColShapeDefsV5;

typedef struct ColShapeGeomV5 {
    s32 shape_kind;             /* +0x00 */
    s32 dim_a;                  /* +0x04 */
    s32 dim_b;                  /* +0x08 */
} ColShapeGeomV5;

typedef struct ColShapeRecV5 {
    u32 words[13];              /* +0x00 */
} ColShapeRecV5;

typedef struct ColBoxObjV5 {
    u32 handle;                 /* +0x00 */
    ColShapeGeomV5 geom;        /* +0x04 */
    VecFx32 pos;                /* +0x10 */
    u16 yaw;                    /* +0x1c */
    u16 lock_flags;             /* +0x1e */
    u16 hit_mask;               /* +0x20 */
    s8 sensor_flags;            /* +0x22 */
    u8 hit_count;               /* +0x23 */
} ColBoxObjV5;

typedef struct ColVec2V5 {
    u32 x;                      /* +0x00 */
    u32 y;                      /* +0x04 */
} ColVec2V5;

typedef struct AttachedOwnerV5 {
    u8 _pad00[0xfc];            /* +0x00 */
    s32 is_visible;             /* +0xfc */
} AttachedOwnerV5;

typedef struct AttachedModel3DV5 {
    u8 _pad00[0x18];            /* +0x00 */
    u32 render_flags;           /* +0x18 */
    void *render_obj;           /* +0x1c */
    u32 _unk20;                 /* +0x20 */
    u8 g3d_obj[0x48];           /* +0x24 */
    VecFx32 pos;                /* +0x6c */
    VecFx32 scale;              /* +0x78 */
    u8 _pad84[12];              /* +0x84 */
    MtxFx33 basis;              /* +0x90 */
    u32 _unkb4;                 /* +0xb4 */
    void *pre_draw_cb;          /* +0xb8 */
    void *post_draw_cb;         /* +0xbc */
    void *pre_draw_arg;         /* +0xc0 */
    void *post_draw_arg;        /* +0xc4 */
    u8 _padc8[0x68];            /* +0xc8 */
    AttachedOwnerV5 *owner;     /* +0x130 */
    void *parent_model;         /* +0x134 */
    s32 attach_bone_idx;        /* +0x138 */
} AttachedModel3DV5;

typedef struct WeaponKey4V5 {
    u8 bytes[4];                /* +0x00 */
} WeaponKey4V5;

typedef struct AnimTrackFrameHdrV5 {
    u32 _unk00;                 /* +0x00 */
    u16 frame_count;            /* +0x04 */
} AnimTrackFrameHdrV5;

typedef struct AnimTrackObjV5 {
    s32 cur_frame;              /* +0x00 */
    s32 blend_ratio;            /* +0x04 */
    AnimTrackFrameHdrV5 *res_hdr;/* +0x08 */
    u32 _unk0c;                 /* +0x0c */
    struct AnimTrackObjV5 *prev_obj;/* +0x10 */
} AnimTrackObjV5;

typedef struct AnimTrackBitsV5 {
    u32 vtable;                 /* +0x00 */
    u32 b0 : 1;                 /* +0x04 */
    u32 b1 : 1;
    u32 b2 : 1;
    u32 rest : 29;
} AnimTrackBitsV5;

typedef struct AnimTrackCtrlV5 {
    void *vtable;               /* +0x00 */
    u32 flags;                  /* +0x04 */
    void *mdl_res;              /* +0x08 */
    void *tex_res;              /* +0x0c */
    void *render_obj;           /* +0x10 */
    AnimTrackObjV5 *anm_obj;    /* +0x14 */
    void *cur_res;              /* +0x18 */
    void *queued_res;           /* +0x1c */
    void *loop_res;             /* +0x20 */
    s32 step_speed;             /* +0x24 */
    u32 blend_lo : 12;          /* +0x28 */
    u32 blend_hi : 20;
    void *done_cb;              /* +0x2c */
    void *done_arg;             /* +0x30 */
} AnimTrackCtrlV5;

typedef struct AnimTrackCtrlRawV5 {
    void *vtable;               /* +0x00 */
    u32 flags;                  /* +0x04 */
    void *mdl_res;              /* +0x08 */
    void *tex_res;              /* +0x0c */
    void *render_obj;           /* +0x10 */
    AnimTrackObjV5 *anm_obj;    /* +0x14 */
    void *cur_res;              /* +0x18 */
    void *queued_res;           /* +0x1c */
    void *loop_res;             /* +0x20 */
    s32 step_speed;             /* +0x24 */
    u32 blend_word;             /* +0x28 */
    void *done_cb;              /* +0x2c */
    void *done_arg;             /* +0x30 */
} AnimTrackCtrlRawV5;

typedef struct AtkDescShort5V5 {
    u16 vals[5];                /* +0x00 */
} AtkDescShort5V5;

typedef struct AtkDescFullV5 {
    u16 kind_a;                 /* +0x00 */
    u16 kind_b;                 /* +0x02 */
    AtkDescShort5V5 coeffs;     /* +0x04 */
    u32 word0;                  /* +0x10 */
    u32 word1;                  /* +0x14 */
    u32 word2;                  /* +0x18 */
    u32 word3;                  /* +0x1c */
    VecFx32 vec_a;              /* +0x20 */
    VecFx32 vec_b;              /* +0x2c */
    u16 half0;                  /* +0x38 */
    u16 half1;                  /* +0x3a */
    u16 half2;                  /* +0x3c */
    u16 half3;                  /* +0x3e */
    u32 ext0;                   /* +0x40 */
    u32 ext1;                   /* +0x44 */
    u32 ext2;                   /* +0x48 */
    u32 ext3;                   /* +0x4c */
    u32 ext4;                   /* +0x50 */
    u32 ext5;                   /* +0x54 */
    u32 ext6;                   /* +0x58 */
    u32 ext7;                   /* +0x5c */
    u32 tail_id;                /* +0x60 */
} AtkDescFullV5;

/* Group 3 Target Function Bridges */
#define StageEvent_FindKeyedRecordV5        FUN_020401c8
#define StageEventCtrl_ResetAllV5           FUN_02040368
#define OrbitCamera_UpdateBasisV5           FUN_02040614
#define OrbitCamera_SyncAnglesFromTargetV5  FUN_02040744
#define OrbitCamera_StepAndApplyV5          FUN_020407b8
#define StageEventSeq_FinishSlotsV5         FUN_02040b8c
#define EnemyAiSched_TickV5                 FUN_020427a4
#define StageEvent_PickRandomBranchV5       FUN_020428d0
#define CombatDmg_CalcHitChanceV5           FUN_02042964
#define CombatDmg_BuildOutputV5             FUN_02043584
#define CombatActor_NotifyHitV5             FUN_020439ac
#define ModelPartList_RebuildSlotsV5        FUN_02044060
#define ColliderBox_ScanHitsV5              FUN_0204492c
#define ColliderShape_Build2DGeomV5         FUN_02044c84
#define AttachedModel3D_DrawV5              FUN_02044dec
#define WeaponArchive_IsSpecialItemV5       FUN_020465c4
#define WeaponParam_LookupTierEntryV5       FUN_02046724
#define AnimTrackCtrl_CtorV5                FUN_0204683c
#define AnimTrackCtrl_UpdateV5              FUN_02046920
#define AnimTrackCtrl_SetResourceV5         FUN_020469dc
#define AnimTrackCtrl_StartCrossfadeV5      FUN_02046ac8
#define AtkDesc_CopyFullV5                  FUN_02046d00

/* Group 3 Globals & Callees */
#define g_StageRngStateV5                   DAT_0211c844
#define g_ColBoxDefaultsV5                  DAT_020ed578
#define g_G3dCurMtxV5                       DAT_021057d8
#define g_G3dStateWordsV5                   DAT_0210579c
#define g_WeaponSpecialCountsV5             DAT_020f8e50
#define g_WeaponSpecialTable0V5             DAT_020ed5da
#define g_WeaponSpecialTable1V5             DAT_020ed5c6
#define g_WeaponSpecialTable2V5             DAT_020ed5a8
#define g_WeaponParamTableV5                DAT_02109f38
#define g_AnimTrackVtableV5                 DAT_020f8f94

#define EventSubTrack_ClearV5               FUN_020405e8
#define EventCtrl_ClearHeaderV5             FUN_0204059c
#define VecFx32_SubV5                       FUN_02036348
#define FixedMath_AcosV5                    FUN_0205cc08
#define FixedMath_AsinV5                    FUN_0205cb90
#define OrbitCamera_PreStepV5               FUN_020406fc
#define StageEventMgr_TickV5                FUN_0203f9c8
#define EnemyMgr_TickAllV5                  FUN_0205115c
#define EnemyAiSched_ClearFlagsV5           FUN_02042790
#define EnemyMgr_GetSlotActorV5             FUN_02051c38
#define EnemyMgr_IsCombatActiveV5           FUN_020513dc
#define CombatDmg_RollAccuracyV5            FUN_02086d8c
#define ActorId_IsPlayerV5                  FUN_02078188
#define ActorId_IsEnemyV5                   FUN_02078198
#define CombatDmg_InitStructV5              FUN_020360cc
#define Model3D_SetScaleVecV5               FUN_020426d8
#define ColMgr_GetHitListV5                 FUN_020be5ec
#define ActorId_GetPartyKindV5              FUN_020855bc
#define ColliderBox_RecordHitV5             FUN_02044b48
#define ColShape_InitHeaderV5               FUN_020c0488
#define ColShape_SetKindV5                  FUN_020c0484
#define ColMgr_SetModeV5                    FUN_020be4f8
#define ColliderBox_RegisterV5              FUN_02044bd4
#define ColMgr_GetShapeRecV5                FUN_020be584
#define ColMgr_SetShapeRecV5                FUN_020be58c
#define ColMgr_EnableHandleV5               FUN_020be490
#define ColMgr_DisableHandleV5              FUN_020be4b4
#define ColGeom_MakeCircleV5                FUN_020bf680
#define ColGeom_MakeAABB2DV5                FUN_020bf6b0
#define ColGeom_MakeOBB2DV5                 FUN_020bf6e0
#define G3d_GetNodeWorldMtxV5               FUN_0201cb44
#define G3d_SetCurTransV5                   FUN_020197fc
#define G3d_SetCurScaleV5                   FUN_0201982c
#define G3d_FlushMtxV5                      FUN_02019784
#define G3d_DrawRenderObjV5                 FUN_0201a178
#define WeaponItem_GetVariantIdV5           FUN_02046660
#define ItemKey_HasCategoryV5               FUN_0203a820
#define ItemKey_HasSubTypeV5                FUN_0203a1a8
#define ItemKey_GetTierIndexV5              FUN_020844e4
#define WeaponParam_CopyEntryV5             FUN_020467d8
#define AnimTrackCtrl_FinishBlendV5         FUN_02046b20
#define AnimTrackCtrl_SwitchQueuedV5        FUN_02046a78
#define AnimTrackCtrl_DetachObjV5           FUN_02046a4c
#define G3d_AnmObjCalcSizeV5                FUN_02018984
#define G3d_AnmObjInitV5                    FUN_020189e4
#define G3d_RenderObjAddAnmV5               FUN_02018bf8
#define G3d_RenderObjRemoveAnmV5            FUN_02018cec

extern u64 DAT_0211c844[3];
extern const ColShapeDefsV5 DAT_020ed578;
extern u8 DAT_021057d8[];
extern u32 DAT_0210579c[];
extern s32 DAT_020f8e50[];
extern u8 DAT_020ed5da[];
extern u8 DAT_020ed5c6[];
extern u8 DAT_020ed5a8[];
extern char DAT_02109f38[];
extern u8 DAT_020f8f94[];

extern void FUN_020405e8(void *sub);
extern void FUN_0204059c(void *ctrl);
extern void FUN_02036348(VecFx32 *out_diff, VecFx32 *a, VecFx32 *b);
extern u32 FUN_0205cc08(s32 val);
extern u32 FUN_0205cb90(s32 val);
extern void FUN_020406fc(void *cam);
extern void FUN_0203f9c8(void *event_mgr);
extern void FUN_0205115c(void *enemy_mgr);
extern void *FUN_02042790(void *sched);
extern EnemyStatusHostV5 *FUN_02051c38(void *enemy_mgr, s32 slot);
extern int FUN_020513dc(void *enemy_mgr);
extern s32 FUN_02086d8c(s32 val);
extern int FUN_02078188(u32 id);
extern int FUN_02078198(u32 id);
extern void FUN_020360cc(void *dmg);
extern void FUN_020426d8(void *model, VecFx32 *scale_vec);
extern ColHitNodeV5 *FUN_020be5ec(void *col_mgr, u32 handle);
extern int FUN_020855bc(u32 id);
extern void FUN_02044b48(void *box, u32 hit_id);
extern void FUN_020c0488(void *shape);
extern void FUN_020c0484(void *shape, int kind);
extern void FUN_020be4f8(void *col_mgr, u32 handle, int mode);
extern int FUN_02044bd4(void *box, void *shape, void *defs, void *cfg);
extern int FUN_02044c84(void *out_geom, ColShapeGeomV5 *shape, VecFx32 *pos, s32 angle);
extern ColShapeRecV5 *FUN_020be584(void *col_mgr, u32 handle, int idx);
extern void FUN_020be58c(void *col_mgr, u32 handle, int idx, const ColShapeRecV5 *rec);
extern void FUN_020be490(void *col_mgr, u32 handle);
extern void FUN_020be4b4(void *col_mgr, u32 handle);
extern void FUN_020bf680(void *out_geom, ColVec2V5 *center, s32 radius);
extern void FUN_020bf6b0(void *out_geom, ColVec2V5 *center, s32 w, s32 h);
extern void FUN_020bf6e0(void *out_geom, ColVec2V5 *center, s32 w, s32 h, s32 angle);
extern int FUN_0201cb44(void *parent_mdl, MtxFx43 *out_m43, MtxFx33 *out_m33, s32 bone_idx);
extern void FUN_020197fc(VecFx32 *pos);
extern void FUN_0201982c(VecFx32 *scale);
extern void FUN_02019784(void);
extern void FUN_0201a178(void *g3d_obj);
extern s32 FUN_02046660(void *ctx, WeaponKey4V5 *key);
extern int FUN_0203a820(WeaponKey4V5 *key, int cat);
extern int FUN_0203a1a8(WeaponKey4V5 *key, int sub);
extern s32 FUN_020844e4(WeaponKey4V5 *key);
extern void FUN_020467d8(u32 *out, const void *src);
extern void FUN_02046b20(void *track);
extern void FUN_02046a78(void *track, void *queued_res, void *loop_res);
extern int FUN_020469dc(AnimTrackCtrlV5 *track, void *resource);
extern int FUN_02046ac8(AnimTrackCtrlRawV5 *track, void *resource);
extern void FUN_02046a4c(void *track);

#pragma thumb off
extern u32 FUN_02018984(void *anm_res, void *mdl_res);
extern void FUN_020189e4(void *anm_obj, void *anm_res, void *mdl_res, void *tex_res);
extern void FUN_02018bf8(void *render_obj, void *anm_obj);
extern void FUN_02018cec(void *render_obj, void *anm_obj);
#pragma thumb reset

/* =========================================================================
 * Group 4: Aura/Tech Effect Nodes, Weapon FX Holders & Battle Combat FX
 * ========================================================================= */
#define FX_V5_GET_ZONE_MGR_UPPER() \
    (*(FxZoneMgrV5 **)g_FxZoneMgrUpperV5)
#define FX_V5_GET_ZONE_MGR() \
    ((FxZoneMgrV5 *)g_StageZoneMgrV5)
#define FX_V5_AS_SCALE_SUB(fx) \
    ((AuraFxScaleSubV5 *)(fx))
#define FX_V5_AS_WAVE_SUB(fx) \
    ((AuraFxWaveSubV5 *)(fx))
#define FX_V5_AS_TRAIL_HOST(fx) \
    ((AuraFxTrailHostV5 *)(fx))
#define FX_V5_SINCOS_UPPER(idx) \
    (((s16 *)g_FxSinCosLutUpperV5)[(idx)])
#define FX_V5_VOL_PTR(field) \
    (*(void * volatile *)&(field))
#define FX_V5_VOL_X_DIFF(vec_a, vec_b) \
    (*(volatile s32 *)&((vec_a).x) - (vec_b).x)
#define FX_V5_CAM_OFFSET_MUL(val) \
    ((s32)((u32)(s32)(val) * 0xffffc568u) >> FX32_SHIFT)
#define FX_V5_WAVE_ANGLE(cur, dur) \
    ((s32)((u32)((s32)((u32)(cur) << 14) / (dur)) << 16) >> 20)
#define FX_V5_COPY33_TO_43(src_rot, dst_m43) \
    Mtx33_CopyRawV5((src_rot), (dst_m43))
#define FX_V5_ASSIGN_PTR(dst, sym) \
    ((dst) = (void *)(sym))
#define FX_V5_HALF_DECAY(base_val, cur_val) \
    ((u32)(base_val) + (u32)((s32)((u32)(cur_val) - (u32)(base_val)) / 2))
#define FX_V5_DOUBLE_KIND10(val) \
    ((s32)((val) << 13) / FX32_ONE)
#define FX_V5_NEG_U32(val) \
    (0u - (u32)(val))
#define FX_V5_SHIFT_FX32(val) \
    ((u32)(val) << FX32_SHIFT)
#define FX_V5_BIT_SLOT_MASK(idx) \
    (1u << ((idx) + 6))
#define FX_V5_DESTROY_EXTRA(holder, field) \
    do { \
        if ((holder)->field) { \
            if ((holder)->field) { \
                AuraFx_DestroyV5((holder)->field); \
                (holder)->field = 0; \
            } \
        } \
    } while (0)
#define FX_V5_GET_ELEM_VAL(rec, kind, out_val) \
    do { \
        switch (kind) { \
        case 1: (out_val) = ((rec)[1] & 0x01fc0000) >> 18; break; \
        case 2: (out_val) = ((rec)[1] & 0x0003f800) >> 11; break; \
        case 3: (out_val) = ((rec)[1] & 0x000007f0) >> 4; break; \
        case 4: (out_val) = (((rec)[2] & (s32)0xfe000000) >> 25) & 127; break; \
        case 5: (out_val) = ((rec)[2] & 0x01fc0000) >> 18; break; \
        } \
    } while (0)
#define FX_V5_SET_ELEM_VAL(rec, kind, new_val) \
    do { \
        switch (kind) { \
        case 1: (rec)[1] = ((rec)[1] & ~0x01fc0000) | ((new_val) << 18); break; \
        case 2: (rec)[1] = ((rec)[1] & ~0x0003f800) | ((new_val) << 11); break; \
        case 3: (rec)[1] = ((rec)[1] & ~0x000007f0) | ((new_val) << 4); break; \
        case 4: (rec)[2] = ((rec)[2] & 0x01ffffff) | ((new_val) << 25); break; \
        case 5: (rec)[2] = ((rec)[2] & ~0x01fc0000) | ((new_val) << 18); break; \
        } \
    } while (0)
#define FX_V5_EVAL_ELIGIBLE(sender_id, local_id, pkt_src, out_elig) \
    do { \
        if ((sender_id) == (local_id)) \
            (out_elig) = ((local_id) == (pkt_src)) ? STAGE_V5_E1 : STAGE_V5_E0; \
        else \
            (out_elig) = STAGE_V5_E1; \
    } while (0)
#define FX_V5_CALL_DELETE_NODE(node) \
    AuraFx_DestroyV5(node)
#define FX_V5_CALL_REVIVE_3ARG(src, dst, amt) \
    BattleStatus_ApplyReviveV5((src), (dst), (amt))
#define FX_V5_READ_TECH_RADIUS(raw_rec, out_radius) \
    do { \
        TechParamRec14V5 _tr = *(TechParamRec14V5 *)(raw_rec); \
        TechParamData6V5 _td = *(TechParamData6V5 *)(_tr.bytes + 6); \
        (out_radius) = FX_V5_SHIFT_FX32(_td.bytes[2]); \
    } while (0)

#define FX_V5_CAM_Y_OFFSET              10000
#define FX_V5_ANIM_SLOT_FX              3
#define FX_V5_BONE_WEAPON_HAND          8
#define FX_V5_ATK_TYPE_TECH_BURST       45u
#define FX_V5_ATK_TYPE_BUFF_UP          29u
#define FX_V5_ATK_TYPE_BUFF_DOWN        30u
#define FX_V5_ATK_TYPE_REVIVE_FX        95u
#define FX_V5_ATK_TYPE_HEAL_FX          28u
#define FX_V5_ALPHA_MAX                 0x1f
#define FX_V5_ALPHA_LIMIT               32
#define FX_V5_ALPHA_STEP                2
#define FX_V5_BEAM_SUB_SLOTS            3
#define FX_V5_FLAG_HIDDEN               1u
#define FX_V5_FLAG_BIT1                 2u
#define FX_V5_FLAG_BIT2                 4u
#define FX_V5_FLAG_WAVE_DONE            0x10000u
#define FX_V5_FLAG_OWNER_ABSENT         0x40000u
#define FX_V5_FLAG_REVERSE              0x04000000u
#define FX_V5_FLAG_FOLLOW_ACTOR         0x08000000u
#define FX_V5_FLAG_ALT_ROT_ORDER        0x10000000u
#define FX_V5_WAVE_YAW_MULT             80u
#define FX_V5_WAVE_SFX_PERIOD           40
#define FX_V5_NODE_ALLOC_SIZE           0x104u
#define FX_V5_DIST_SHIFT                8
#define FX_V5_ATTACH_SLOTS              5
#define FX_V5_DEFAULT_RES_SLOTS         7
#define FX_V5_DEFAULT_ALPHA_MODE        5
#define FX_V5_DEFAULT_LAYER_ID          9
#define FX_V5_TRAIL_MODEL_FLAG          16u
#define FX_V5_TRAIL_COL_KIND            3
#define FX_V5_TRAIL_PAIR_MAX            2
#define FX_V5_ELEM_MAX_PCT              65
#define FX_V5_ELEM_FLAG_MODIFIED        0x1000
#define FX_V5_AOE_PLAYER_FIRST          0
#define FX_V5_AOE_PLAYER_LAST           3
#define FX_V5_AOE_ENEMY_FIRST           4
#define FX_V5_AOE_ENEMY_LAST            515
#define FX_V5_BUFF_MIN_LEVEL            (-5)
#define FX_V5_BUFF_MAX_LEVEL            5
#define FX_V5_REVIVE_FLAG_A             0x2000000u
#define FX_V5_REVIVE_FLAG_B             0x100000u
#define FX_V5_ITEM_PARTY_FLAG           1024u
#define FX_V5_PARTY_SLOT_LAST           3
#define FX_V5_NET_MSG_CAT               3
#define FX_V5_NET_MSG_KIND              4
#define FX_V5_NET_MSG_SIZE              24
#define FX_V5_TECH_KIND_A               0x10
#define FX_V5_TECH_KIND_B               0x12
#define FX_V5_TECH_KIND_C               0x14

typedef struct FxCamObjV5 {
    u8 _pad00[24];              /* +0x00 */
    VecFx32 eye_pos;            /* +0x18 */
    u8 _pad24[94];              /* +0x24 */
    u16 yaw;                    /* +0x82 (130) */
} FxCamObjV5;

typedef struct FxZoneMgrRawV5 {
    u8 _pad00[64];              /* +0x00 */
    FxCamObjV5 *cams[15];       /* +0x40 */
    s32 active_idx;             /* +0x64 (100 -> cams[9]?! Wait: 64 + 4*9 = 100!) */
} FxZoneMgrRawV5;

/* Exact offset layout for FxZoneMgrV5 (+0x40 cam ptr array, +0x64 active_idx) */
typedef struct FxZoneMgrV5 {
    u8 _pad00[64];              /* +0x00 */
    FxCamObjV5 *cams[9];        /* +0x40..+0x63 */
    s32 active_idx;             /* +0x64 */
} FxZoneMgrV5;

typedef struct FxModelObjV5 {
    u8 _pad00[24];              /* +0x00 */
    u32 render_flags;           /* +0x18 */
    u8 _pad1c[116];             /* +0x1c */
    MtxFx33 rot_mtx;            /* +0x90 (144) */
    u16 yaw;                    /* +0xb4 (180) */
} FxModelObjV5;

typedef struct FxSevenWordsV5 {
    u32 w[7];                   /* +0x00 */
} FxSevenWordsV5;

typedef struct FxDesc3WordsV5 {
    u32 w[3];                   /* +0x00 */
} FxDesc3WordsV5;

typedef struct AuraFxBaseV5 {
    void *vtable;               /* +0x00 */
    s32 _unk04;                 /* +0x04 */
    s32 res_count;              /* +0x08 */
    s32 _unk0c;                 /* +0x0c */
    s32 _unk10;                 /* +0x10 */
    FxSevenWordsV5 res_ptrs;    /* +0x14 (20..47) */
    FxModelObjV5 *model;        /* +0x30 (48) */
    u32 _unk34;                 /* +0x34 (52) */
    u16 anim_slot_id;           /* +0x38 (56) */
    u8 _pad3a[10];              /* +0x3a..+0x43 */
    s32 init_timer;             /* +0x44 (68) */
    u32 lifetime;               /* +0x48 (72) */
    u32 step_speed;             /* +0x4c (76) */
    VecFx32 scale;              /* +0x50 (80) */
    VecFx32 pos;                /* +0x5c (92) */
    u16 rot_x;                  /* +0x68 (104) */
    u16 rot_y;                  /* +0x6a (106) */
    u16 rot_z;                  /* +0x6c (108) */
    u16 _pad6e;                 /* +0x6e */
    MtxFx33 rot_mtx;            /* +0x70 (112..147) */
    s32 elapsed;                /* +0x94 (148) */
    s32 _unk98;                 /* +0x98 (152) */
    u32 sfx_bank;               /* +0x9c (156) */
    s32 sfx_id;                 /* +0xa0 (160) */
    s32 sfx_prio;               /* +0xa4 (164) */
    s32 alpha;                  /* +0xa8 (168) */
    u32 state;                  /* +0xac (172) */
    s32 _unkb0;                 /* +0xb0 (176) */
    s32 _unkb4;                 /* +0xb4 (180) */
    s32 _unkb8;                 /* +0xb8 (184) */
    s32 _unkbc;                 /* +0xbc (188) */
    s32 prev_alpha;             /* +0xc0 (192) */
    VecFx32 prev_scale;         /* +0xc4 (196) */
    u8 item_key[16];            /* +0xd0 (208) */
    s32 _unke0;                 /* +0xe0 (224) */
    u32 flags;                  /* +0xe4 (228) */
    u32 owner_id;               /* +0xe8 (232) */
    s32 _unkec;                 /* +0xec (236) */
    s32 _unkf0;                 /* +0xf0 (240) */
    s32 _unkf4;                 /* +0xf4 (244) */
    s32 _unkf8;                 /* +0xf8 (248) */
    s8 layer_id;                /* +0xfc (252) */
    u8 _padfd[3];               /* +0xfd */
    /* Subclass extension fields (+0x100..+0x17f) */
    u32 sub_flags;              /* +0x100 (256) */
    s32 sub_state;              /* +0x104 (260) */
    s32 sub_val_a;              /* +0x108 (264) */
    struct AuraFxBaseV5 *sub_child;/* +0x10c (268) */
    struct AuraFxBaseV5 *sub_alt;/* +0x110 (272) */
    struct AuraFxBaseV5 *sub_aux;/* +0x114 (276) */
    s32 sub_mode;               /* +0x118 (280) */
    u32 sub_kind;               /* +0x11c (284) */
    u16 sub_yaw;                /* +0x120 (288) */
    u16 _pad122;                /* +0x122 */
    u32 _unk124;                /* +0x124 (292) */
    u32 sub_arg_a;              /* +0x128 (296) */
    u32 _unk12c[2];             /* +0x12c (300..307) */
    u32 sub_arg_b;              /* +0x134 (308) */
    u8 sub_vec_a[52];           /* +0x138 (312) */
    u8 sub_vec_b[12];           /* +0x16c (364) */
    u8 sub_vec_c[12];           /* +0x178 (376) */
} AuraFxBaseV5;

/* Subclass layouts matching exact offsets for 02048710, 0204a1ac, 0204c4fc, 0204c6c4, 0204fe08 */
typedef struct AuraFxScaleSubV5 {
    u8 _base[260];              /* +0x00..+0x103 */
    s32 base_scale;             /* +0x104 (260) */
    s32 cur_scale;              /* +0x108 (264) */
    s32 alpha_cur;              /* +0x10c (268) */
    u32 _unk110;                /* +0x110 (272) */
    u16 cb_enabled;             /* +0x114 (276) */
} AuraFxScaleSubV5;

typedef struct AuraFxWaveSubV5 {
    u8 _base[260];              /* +0x00..+0x103 */
    s32 active_state;           /* +0x104 (260) */
    s32 duration;               /* +0x108 (264) */
    s32 cur_step;               /* +0x10c (268) */
    VecFx32 max_scale;          /* +0x110 (272..283) */
} AuraFxWaveSubV5;

typedef struct AuraFxBeamGroupV5 {
    u32 _unk00;                 /* +0x00 */
    u32 active_mode;            /* +0x04 */
    AuraFxBaseV5 *primary[FX_V5_BEAM_SUB_SLOTS];   /* +0x08 */
    AuraFxBaseV5 *secondary[FX_V5_BEAM_SUB_SLOTS]; /* +0x14 */
} AuraFxBeamGroupV5;

typedef struct AuraFxTrailHostV5 {
    u8 _base[256];              /* +0x00..+0xff */
    u32 anim_flags;             /* +0x100 (256) */
    u32 _unk104;                /* +0x104 (260) */
    WeaponKey4V5 weapon_key;    /* +0x108 (264) */
    u32 _unk10c[3];             /* +0x10c..+0x117 */
    void *trail_obj;            /* +0x118 (280) */
    u32 _unk11c;                /* +0x11c (284) */
    u32 owner_anim_len;         /* +0x120 (288) */
} AuraFxTrailHostV5;

typedef struct AuraFxColTriggerV5 {
    u8 _base[256];              /* +0x00..+0xff */
    s32 delay_frames;           /* +0x100 (256) */
    s32 spawned;                /* +0x104 (260) */
    s32 finished;               /* +0x108 (264) */
    u32 owner_id;               /* +0x10c (268) */
    u32 hit_handle;             /* +0x110 (272) */
    u8 _pad114[44];             /* +0x114..+0x13f */
    u8 col_shape[52];           /* +0x140 (320) */
    s32 col_handle;             /* +0x174 (372) */
} AuraFxColTriggerV5;

typedef struct FxDistCacheV5 {
    u8 _pad00[100];             /* +0x00 */
    s32 scaled_dist;            /* +0x64 (100) */
} FxDistCacheV5;

typedef struct ComboTrailPairV5 {
    u32 a;                      /* +0x00 */
    u32 b;                      /* +0x04 */
} ComboTrailPairV5;

typedef struct ComboTrailObjV5 {
    void *vtable;               /* +0x00 */
    s32 owner_id;               /* +0x04 */
    FxModelObjV5 *model;        /* +0x08 */
    u8 weapon_key[4];           /* +0x0c */
    s32 active_a;               /* +0x10 */
    s32 active_b;               /* +0x14 */
    VecFx32 pos;                /* +0x18 (24) */
    VecFx32 prev_pos;           /* +0x24 (36) */
    s32 bone_a;                 /* +0x30 (48) */
    s32 bone_b;                 /* +0x34 (52) */
    s32 flag_c;                 /* +0x38 (56) */
    u16 yaw;                    /* +0x3c (60) */
    u16 pitch;                  /* +0x3e (62) */
    ComboTrailPairV5 pairs[2];  /* +0x40 (64..79) */
    s32 vals[2];                /* +0x50 (80..87) */
    s32 sub_vals[2];            /* +0x58 (88..95) */
    s32 state_zero;             /* +0x60 (96) */
    s32 col_radius;             /* +0x64 (100) */
    s32 col_geom_kind;          /* +0x68 (104) */
    u8 col_geom_rest[32];       /* +0x6c..+0x8b */
    u8 col_shape_hdr[8];        /* +0x8c (140) */
    s32 col_scale;              /* +0x94 (148) */
    u8 col_shape_body[40];      /* +0x98 (152..191) */
    s32 col_handle;             /* +0xc0 (192) */
    s32 _unkc4;                 /* +0xc4 (196) */
    u32 trail_arg_a;            /* +0xc8 (200) */
    u32 trail_arg_b;            /* +0xcc (204) */
    s32 _unkd0;                 /* +0xd0 (208) */
    s32 _unkd4;                 /* +0xd4 (212) */
} ComboTrailObjV5;

typedef struct ComboTrailDataSrcV5 {
    u8 _pad00[272];             /* +0x00 */
    u8 pair_count;              /* +0x110 (272) */
} ComboTrailDataSrcV5;

typedef struct TechParamRec14V5 {
    u8 bytes[14];               /* +0x00 */
} TechParamRec14V5;

typedef struct TechParamData6V5 {
    u8 bytes[6];                /* +0x00 */
} TechParamData6V5;

typedef struct StatusBuffEntryV5 {
    s8 level;                   /* +0x00 */
    s32 duration;               /* +0x04 */
} StatusBuffEntryV5;

typedef struct StatusBuffBlockV5 {
    s32 _pad00[2];              /* +0x00 */
    StatusBuffEntryV5 entries[2]; /* +0x08 */
} StatusBuffBlockV5;

typedef union BattleReviveMsgV5 {
    u32 words[3];               /* +0x00 */
    u8 bytes[12];               /* +0x00 */
} BattleReviveMsgV5;

typedef struct BattleNetRelayInV5 {
    u8 _unk00;                  /* +0x00 */
    s8 src_slot;                /* +0x01 */
    u8 _pad02[2];               /* +0x02 */
    s8 target_id;               /* +0x04 */
    u8 _pad05;                  /* +0x05 */
    u16 arg_u16;                /* +0x06 */
    u32 arg_a;                  /* +0x08 */
    u32 arg_b;                  /* +0x0c */
    u8 tail_key[4];             /* +0x10 */
} BattleNetRelayInV5;

typedef struct BattleNetRelayMsgV5 {
    u32 hdr;                    /* +0x00 */
    u32 sub_hdr;                /* +0x04 */
    s8 target_id;               /* +0x08 */
    s8 reserved;                /* +0x09 */
    u16 arg_u16;                /* +0x0a */
    u32 arg_a;                  /* +0x0c */
    u32 arg_b;                  /* +0x10 */
    u32 tail_key;               /* +0x14 */
} BattleNetRelayMsgV5;

typedef struct BattleTechPktInV5 {
    u8 _unk00;                  /* +0x00 */
    s8 src_slot;                /* +0x01 */
    u8 _pad02[2];               /* +0x02 */
    s32 actor_id;               /* +0x04 */
    u32 tech_arg;               /* +0x08 */
    s8 tech_tier;               /* +0x0c (12) */
    s8 tech_sub;                /* +0x0d (13) */
    s8 tech_flag;               /* +0x0e (14) */
    s8 tech_elem;               /* +0x0f (15) */
} BattleTechPktInV5;

/* Group 4 Target Function Bridges */
#define AuraFx_SyncBillboardCamV5           FUN_02047538
#define AuraFx_StartDelayedAnimV5           FUN_020476ac
#define AuraFx_SpawnHandTechBurstV5         FUN_020480dc
#define AuraFx_InitRandomizedBurstV5        FUN_02048234
#define AuraFxBeamGroup_ActivateV5          FUN_02048458
#define AuraFx_UpdateScaleAndAlphaV5        FUN_02048710
#define AuraFx_SpawnProjectileChildV5       FUN_02048c80
#define AuraFx_InitWithChildAuraV5          FUN_02049098
#define AuraFx_SetVisibilityTreeV5          FUN_02049138
#define AuraFx_ResetScaleAndChildrenV5      FUN_02049228
#define AuraFx_UpdateWavePulseV5            FUN_0204a1ac
#define AuraFx_CreateDefaultNodeV5          FUN_0204a2f0
#define WeaponFxMgr_UpdateAndPruneV5        FUN_0204a520
#define FxMath_TransformOffsetVecV5         FUN_0204a954
#define FxMgr_UpdateCamPlayerDistV5         FUN_0204ac70
#define FxMgr_CalcCamPointDistSqV5          FUN_0204ad14
#define AuraFxBase_CtorV5                   FUN_0204add0
#define AuraFxBase_CtorAltV5                FUN_0204af10
#define AuraFxBase_PlayAnimSlotsV5          FUN_0204b3c0
#define AuraFxBase_StopAnimSlotsV5          FUN_0204b450
#define AuraFxBase_ReleaseOwnedResV5        FUN_0204b4ec
#define AuraFxBase_RebuildRotMtxV5          FUN_0204bf88
#define AuraFxBase_PlayPositionedSfxV5      FUN_0204c11c
#define AuraFxTrailHost_BindTrailV5         FUN_0204c4fc
#define AuraFxTrailHost_StartAnimV5         FUN_0204c6c4
#define ComboTrail_CtorV5                   FUN_0204ce08
#define ComboTrail_InitFromOwnerV5          FUN_0204ced4
#define ComboTrail_LoadBonePairsV5          FUN_0204d204
#define ComboTrail_RegisterColliderV5       FUN_0204d5cc
#define WeaponItem_BoostElementPctV5        FUN_0204dbf0
#define BattleStatus_DispatchEffectV5       FUN_0204df5c
#define BattleStatus_SendBuffPacketV5       FUN_0204e01c
#define BattleStatus_ApplyAreaBuffV5        FUN_0204e0d8
#define BattleStatus_ApplyActorBuffV5       FUN_0204e1c0
#define BattleStatus_ApplyReviveV5          FUN_0204e438
#define BattleStatus_ApplyHealEffectV5      FUN_0204e608
#define BattleItem_UseRecoveryItemV5        FUN_0204ecbc
#define BattleItem_ApplyPartyItemV5         FUN_0204ed4c
#define BattleNet_ForwardSlotEventV5        FUN_0204f738
#define BattleNet_HandleTechActionV5        FUN_0204f848
#define AuraFxColTrigger_TickV5             FUN_0204fe08
#define BattleStatus_TryInflictAilmentV5    FUN_0204ff78

/* Group 4 Globals (preserving exact twin symbol names!) */
#define g_FxSinCosLutUpperV5                G_020ED83C
#define g_FxZoneMgrUpperV5                  G_02108C84
#define g_FxSinCosLutLowerV5                data_020ed83c
#define g_AuraFxScaleDrawCbV5               DAT_020487b1
#define g_AuraFxBaseVtableV5                DAT_020f9208
#define g_AuraFxDefaultResNameV5            DAT_020f8e5c
#define g_AuraFxDefaultResWordsV5           DAT_020f8e6c
#define g_AuraFxTrailDrawCbV5               DAT_0204cc5d
#define g_ComboTrailVtableV5                DAT_020f91c8
#define g_ComboTrailColDefsV5               DAT_020ed67c
#define g_FxTriggerColDefsAV5               DAT_020ed6bc
#define g_FxTriggerColDefsBV5               DAT_020ed6c8

/* Group 4 Callees */
#define AuraFx_TickBaseV5                   FUN_02047440
#define AuraFx_IsReadyV5                    FUN_0204770c
#define AuraFx_IsActiveV5                   FUN_0204771c
#define AuraFx_InitCommonV5                 FUN_020473e8
#define AuraFx_InitSubNameV5                FUN_0204b050
#define AuraFx_DestroyV5                    FUN_0204adbc
#define AuraFx_SubInitDefaultV5             FUN_0204a318
#define WeaponFxMgr_GetCamDirV5             FUN_0204a9bc
#define Model3D_SetPosXYZV5                 FUN_0203807c
#define Mtx33_RotYRawV5                     FUN_0205abac
#define Mtx33_RotZRawV5                     FUN_0205abc8
#define Mtx33_CopyRawV5                     FUN_0205aaa4
#define Mtx43_IdentityRawV5                 FUN_0205b16c
#define Mtx33_IdentityRawV5                 FUN_0205aa80
#define AnimSlot_SetFrameV5                 FUN_02046b94
#define AnimSlot_StopV5                     FUN_02046bec
#define AnimSlot_StartV5                    FUN_02046be0
#define AnimSlot_SetSpeedV5                 FUN_02046bdc
#define AnimSlot_GetLengthV5                FUN_02046bc8
#define BattleActor_FindByIdV5              FUN_0204daa8
#define BattleActor_IsLocalPlayerV5         FUN_0204dab0
#define WeaponFx_GetHandShiftV5             FUN_020462c8
#define FxMath_TransformBoneOffsetV5        FUN_0204a8fc
#define AtkEvent_ApplyFxPresetV5            FUN_020472cc
#define AtkEvent_ApplyEffectBankV5          FUN_020456bc
#define AtkEvent_SpawnTechBurstV5           FUN_02048190
#define StageRng_NextRangeV5                FUN_02035b60
#define StageMapRecord_GetAreaModeV5        FUN_0206d36c
#define AuraFxBeamGroup_SetScaleV5          FUN_020485e8
#define AuraFxBeam_ResetV5                  FUN_020487d8
#define FxAudio_Play3DV5                    FUN_0204a8c4
#define FxAudio_Play2DV5                    FUN_0204a88c
#define Model3D_SetDrawCbV5                 FUN_0206e728
#define Model3D_SetDrawCbArgV5              FUN_0206e738
#define AuraFx_SpawnProjectileV5            FUN_02048d20
#define AuraFx_SetProjectileParamsV5        FUN_020478ec
#define AuraFx_CreateChildAuraV5            FUN_020475ec
#define MagEquip_IsActiveV5                 FUN_0204fbd0
#define AuraFx_SetEnabledV5                 FUN_020480b8
#define AuraFx_SetColorScaleV5              FUN_020492e8
#define EffectBank_PruneA_V5                FUN_02045630
#define EffectBank_PruneB_V5                FUN_02045490
#define PartyMgr_GetLeaderIdV5              FUN_0208546c
#define ItemKey_ClearV5                     FUN_0203955c
#define EffectRes_ReleaseSlotV5             FUN_02045f84
#define BattleActor_GetTargetPosV5          FUN_0204e8bc
#define ComboTrail_UpdateArgsV5             FUN_0204cf68
#define ComboTrail_CreateV5                 FUN_0204cdb8
#define ColShape_CopyGeomV5                 FUN_02047798
#define PlayerActor_GetComboTrailDataV5     FUN_020ac3b4
#define ComboTrailData_GetLargeV5           FUN_020525b8
#define ComboTrailData_GetSmallV5           FUN_0205256c
#define ColMgr_RegisterShapeV5              FUN_020beccc
#define ColMgr_UnregisterShapeV5            FUN_020bed1c
#define WeaponItem_IsModifiableV5           FUN_0204db60
#define BattleStatus_ApplyHealSingleV5      FUN_0204e2c0
#define BattleStatus_ApplyHealAreaV5        FUN_0204e3a8
#define BattleStatus_ApplyReviveAreaV5      FUN_0204e50c
#define NetPkt_InitHeaderV5                 FUN_02036094
#define NetPkt_SetTypeV5                    FUN_020360a4
#define TechParamDB_GetRecordV5             FUN_02084778
#define BattleStatus_IsInRadiusV5           FUN_0204e738
#define StageActor_AsStatusHostV5           FUN_020352c0
#define StatusComp_ReadBuffsV5              FUN_0207f934
#define StatusComp_WriteBuffsV5             FUN_0207f960
#define BattleReviveMsg_InitV5              FUN_0204e4e0
#define BattleStatus_CalcReviveDelayV5      FUN_0204f24c
#define BattleTimer_ScheduleV5              FUN_02050018
#define BattleStatus_OnHealTimerV5          FUN_0204e6a4
#define PartyMgr_GetActorByIdV5             FUN_0208555c
#define PlayerActor_IsHpFullV5              FUN_0203bf84
#define PlayerActor_IsPpFullV5              FUN_0203bf9c
#define BattleItem_ApplyEffectV5            FUN_0204ee04
#define ItemDB_FindItemV5                   FUN_02084638
#define ItemDB_HasFlagV5                    FUN_0204edc8
#define BattleItem_PreApplyA_V5             FUN_0204eff0
#define BattleItem_PreApplyB_V5             FUN_0204ef9c
#define NetSession_GetLocalSlotV5           FUN_02073198
#define NetSession_GetHostSlotV5            FUN_020731d8
#define PartyMgr_SlotToActorIdV5            FUN_020854f8
#define NetKey_IsValidV5                    FUN_0207f4b4
#define NetKey_SetDefaultV5                 FUN_0207f418
#define NetKey_CopyV5                       FUN_02032838
#define BattleTech_ApplyCostV5              FUN_0207a358
#define FxTrigger_OnHitScanV5               FUN_0204a9cc
#define FxTrigger_CopyColDefsV5             FUN_0204fef0
#define BattleStatus_InflictAilmentV5       FUN_0204e254

extern char G_020ED83C[];
extern char G_02108C84[];
extern s16 data_020ed83c[];
extern u8 DAT_020487b1[];
extern u8 DAT_020f9208[];
extern u8 DAT_020f8e5c[];
extern FxSevenWordsV5 DAT_020f8e6c;
extern u8 DAT_0204cc5d[];
extern u8 DAT_020f91c8[];
extern FxDesc3WordsV5 DAT_020ed67c;
extern FxDesc3WordsV5 DAT_020ed6bc;
extern FxDesc3WordsV5 DAT_020ed6c8;

#ifndef __cplusplus
extern void FUN_02032dfc(void *out_rec, void *area_mgr);
extern void FUN_0204e438();
#endif

extern int FUN_02047440(void *fx);
extern int FUN_0204770c(void *fx);
extern int FUN_0204771c(void *fx);
extern void FUN_020473e8(void *fx, void *desc, int kind);
extern void FUN_0204b050(void *dst, void *name);
extern void FUN_0204adbc(void *fx);
extern void *FUN_0204a318(void *fx);
extern void FUN_0204a9bc(void *fx_mgr, s16 *out_sin, s16 *out_cos);
extern void FUN_0203807c(void *model, u32 x, u32 y, u32 z);
extern void FUN_0205abac(MtxFx33 *dst, s32 sin_val, s32 cos_val);
extern void FUN_0205abc8(MtxFx33 *dst, s32 sin_val, s32 cos_val);
extern void FUN_02046b94(void *anm, u32 frame);
extern void FUN_02046bec(void *anm);
extern void FUN_02046be0(void *anm);
extern void FUN_02046bdc(void *anm, u32 speed);
extern u32 FUN_02046bc8(void *anm);
extern PlayerActorV5 *FUN_0204daa8(u32 actor_id);
extern int FUN_0204dab0(u32 actor_id);
extern void FUN_020462c8(VecFx32 *out_shift);
extern void FUN_0204a8fc(VecFx32 *out_pos, MtxFx43 *m43, MtxFx33 *m33, VecFx32 *shift);
extern void FUN_020472cc(void *atk_ev, int kind);
extern void FUN_020456bc(void *atk_ev, u32 kind);
extern void *FUN_02048190(void *atk_ev, int arg);
extern u32 FUN_02035b60(u32 max_val);
extern int FUN_0206d36c(void *desc, s32 *out_mode);
extern void FUN_020485e8(void *group, VecFx32 *scale);
extern void FUN_020487d8(void *beam);
extern void FUN_0204a8c4(u32 bank, u32 sfx_id, VecFx32 *pos, s32 prio);
extern void FUN_0204a88c(u32 bank, u32 sfx_id, s32 prio, int a, int b);
extern void FUN_0206e728(void *model, void *cb);
extern void FUN_0206e738(void *model, void *arg);
extern void *FUN_02048d20(u32 kind, VecFx32 *pos, u32 yaw, u32 owner_id, u32 a, u32 b, u32 c, int d);
extern void FUN_020478ec(void *proj, void *a, void *b, void *c);
extern AuraFxBaseV5 *FUN_020475ec(void *desc, void *arg);
extern int FUN_0204fbd0(void *equip_set);
extern void FUN_020480b8(void *fx, int enabled);
extern void FUN_020492e8(void *fx, int scale);
extern void FUN_0204b3c0(AuraFxBaseV5 *fx, s32 slot_idx);
extern void FUN_0204bf88(AuraFxBaseV5 *fx);
extern void FUN_02045630(void);
extern void FUN_02045490(void);
extern u32 FUN_0208546c(void);
extern void FUN_0203955c(void *key);
extern void FUN_02045f84(void *sub);
extern int FUN_0204e8bc(VecFx32 *out_pos, u32 actor_id, int mode);
extern void FUN_0204cf68(void *trail, u32 a, u32 b);
extern void *FUN_0204cdb8(u32 owner_id, void *model, WeaponKey4V5 *key, u32 a, u32 b, u32 c);
extern void FUN_02047798(void *dst, void *src);
extern void FUN_0204d204(ComboTrailObjV5 *trail, s32 index);
extern void FUN_0204d5cc(ComboTrailObjV5 *trail);
extern ComboTrailDataSrcV5 *FUN_020ac3b4(void *player, s32 index);
extern int FUN_020525b8(void *src, u8 idx, u32 *out_large);
extern int FUN_0205256c(void *src, u8 idx, u32 *out_small);
extern s32 FUN_020beccc(void *col_mgr, void *shape, int a, void *defs, void *cfg);
extern void FUN_020bed1c(void *col_mgr, s32 handle);
extern int FUN_0204db60(void *rec);
extern void FUN_0204e2c0(s32 src, s32 dst, s32 amt);
extern void FUN_0204e3a8(s32 src, s32 amt);
extern void FUN_0204e50c(s32 src, s32 amt);
extern void FUN_0204e01c(s32 from, u32 id, u32 type, s32 value, s32 duration);
extern void FUN_0204e0d8(s32 src, s32 type, s32 amt, u32 radius);
extern void FUN_02036094(void *pkt);
extern void FUN_020360a4(void *pkt, int cat, int kind, int size);
extern u8 *FUN_02084778(s32 code, s32 amount);
extern int FUN_0204e738(s32 src, s32 dst, u32 radius);
extern void *FUN_020352c0(void *actor);
extern void FUN_0207f934(void *status_comp, StatusBuffBlockV5 *out_blk);
extern void FUN_0207f960(void *status_comp, StatusBuffBlockV5 *in_blk);
extern void FUN_0204e4e0(void *msg);
extern u32 FUN_0204f24c(u32 target_id, s32 from_id);
extern void FUN_02050018(int delay, StageFloorHitCbV5 cb, s32 target_id, u32 arg);
extern void FUN_0204e6a4(void);
extern PlayerActorV5 *FUN_0208555c(s32 id);
extern int FUN_0203bf84(void *actor);
extern int FUN_0203bf9c(void *actor);
extern void FUN_0204ee04(s32 id, void *key);
extern void *FUN_02084638(WeaponKey4V5 *key);
extern int FUN_0204edc8(void *item, u32 flag);
extern void FUN_0204eff0(s32 id, void *key);
extern void FUN_0204ef9c(s32 id, void *key);
extern s32 FUN_02073198(void);
extern s32 FUN_020731d8(void);
extern s32 FUN_020854f8(s32 slot);
extern int FUN_0207f4b4(void *key);
extern void FUN_0207f418(void *key);
extern void FUN_02032838(void *dst, void *src);
extern void FUN_0207a358(s32 actor_id, u32 tech_arg, s32 elem);
extern void FUN_0204a9cc(void *hit_ctx);
extern void FUN_0204fef0(void *dst, void *src);
extern void FUN_0204e254(s32 actor_id, s32 kind, s32 arg_a, s32 arg_b);

#pragma thumb off
extern void FUN_0205aaa4(void *src33, MtxFx43 *dst43);
extern void FUN_0205b16c(MtxFx43 *dst43);
extern void FUN_0205aa80(MtxFx33 *dst33);
#pragma thumb reset

#ifdef __cplusplus
}

/* =========================================================================
 * C++ Virtual & Member-Pointer Layouts (Group 1 //cpp twins)
 * ========================================================================= */
#define STAGE_V5_CPP_DELETE_SLOT(arr, idx) \
    do { \
        if ((arr)[(idx)]) { \
            if ((arr)[(idx)]) { \
                delete (arr)[(idx)]; \
                (arr)[(idx)] = 0; \
            } \
        } \
    } while (0)

struct StageMapTrackCppV5 {
    inline ~StageMapTrackCppV5() { StageMapTrack_DtorV5(this); }
    inline void operator delete(void *ptr) { psz_delete(ptr); }
};

struct StageMapPoolCppV5 {
    inline ~StageMapPoolCppV5() { StageMapPool_DtorV5(this); }
    inline void operator delete(void *ptr) { psz_delete(ptr); }
};

struct StageMapMgrCppV5 {
    StageMapPoolCppV5 *pools[2];    /* +0x00 */
    s32 _pad08[5];                  /* +0x08 */
    u32 table_hdr;                  /* +0x1c */
    void *raw_file;                 /* +0x20 */
    StageMapTrackCppV5 *track_a;    /* +0x24 */
    StageMapTrackCppV5 *track_b;    /* +0x28 */
    s32 sub_obj;                    /* +0x2c */
};

struct StageMapRecordCppV5 {
    u32 words[5];
    u32 GetMode() const { return words[0]; }
};

struct StageVec3CppV5 {
    s32 comps[3];
    StageVec3CppV5() {}
    StageVec3CppV5(s32 x, s32 y, s32 z) { comps[0] = x; comps[1] = y; comps[2] = z; }
    StageVec3CppV5 operator-(const StageVec3CppV5 &rhs) const {
        return StageVec3CppV5(comps[0] - rhs.comps[0], comps[1] - rhs.comps[1], comps[2] - rhs.comps[2]);
    }
};

struct StagePlayerPosCppV5 {
    u8 _pad00[0x9c];                /* +0x00 */
    StageVec3CppV5 pos;             /* +0x9c */
};

struct StageAreaWarpCppV5 {
    u8 _pad00[0x14];                /* +0x00 */
    s8 area_mode;                   /* +0x14 */
    u8 _pad15[0x47];                /* +0x15 */
    StageVec3CppV5 saved_pos;       /* +0x5c */
    s32 has_saved_pos;              /* +0x68 */
};

extern "C" {
extern StagePlayerPosCppV5 *DAT_02108d04;
extern StageMapRecordCppV5 FUN_02032dfc(void *area_mgr);
extern int FUN_0206d45c(const StageMapRecordCppV5 &rec);
}

static inline s32 StageVec3_MagCppV5(const StageVec3CppV5 &vec) {
    return VEC_Mag((const VecFx32 *)&vec);
}

static inline int StageArea_IsModeIdleV5(StageAreaWarpCppV5 *area) {
    return (area->area_mode == 0) ? 1 : 0;
}
static inline int StageArea_IsModeFieldV5(StageAreaWarpCppV5 *area) {
    return (area->area_mode == 1) ? 1 : 0;
}
#pragma always_inline on
static inline int StageArea_GetSavedPosV5(StageAreaWarpCppV5 *area, StageVec3CppV5 *out_pos) {
    if (area->has_saved_pos) {
        *out_pos = area->saved_pos;
        return 1;
    }
    out_pos->comps[2] = 0;
    out_pos->comps[1] = 0;
    out_pos->comps[0] = 0;
    return 0;
}

struct StageCmdReceiverCppV5 {};
typedef void (StageCmdReceiverCppV5::*StageCmdHandlerPmfV5)(void *msg);

struct StageCmdDispatchEntryV5 {
    StageCmdHandlerPmfV5 handler;
    u32 mode_mask;
};

struct StageCmdMsgV5 {
    u32 _unk00;                     /* +0x00 */
    s32 cmd_id;                     /* +0x04 */
};

extern "C" {
extern const StageCmdDispatchEntryV5 DAT_020ec2f8[STAGE_CMD_TABLE_COUNT];
}

struct StageActorTypeACppV5 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual int QueryMetric();
};

struct StageActorTypeBCppV5 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual int QueryMetric();
};

struct StageAreaChildCppV5 {
    virtual void v0();
    virtual ~StageAreaChildCppV5();
};

struct StageAreaCtrlCppV5 {
    void *vtable;                   /* +0x00 */
    u8 _pad04[0x3c];                /* +0x04 */
    StageAreaChildCppV5 *slots[STAGE_AREA_CHILD_SLOTS]; /* +0x40 */
    u8 _pad64[0xb8 - 0x64];         /* +0x64 */
    u8 tail[4];                     /* +0xb8 */
};

struct StageActorCtrlCppV5 {
    virtual ~StageActorCtrlCppV5();
    u8 _opaque[44];
};

struct StageActorDtorCppV5 {
    void *vtable;                   /* +0x00 */
    u8 _pad04[8];                   /* +0x04 */
    u32 actor_id;                   /* +0x0c */
    StageActorCtrlCppV5 *state_ctrl;/* +0x10 */
    u8 _pad14[120];                 /* +0x14 */
    void *fx_node;                  /* +0x8c */
};

struct StageStateNodeCppV5 {
    virtual void OnEnter();
    virtual void OnUpdate();
    virtual void OnExit();
    u32 owner_ctx;                  /* +0x04 */
    void *machine;                  /* +0x08 */
};

struct StageStateMachineCppV5 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void OnPreUpdate();
    u32 owner_ctx;                  /* +0x04 */
    StageStateNodeCppV5 *cur_state; /* +0x08 */
    StageStateNodeCppV5 *next_state;/* +0x0c */
};

extern "C" {
extern void FUN_020378c8(StageStateMachineCppV5 *machine);
}

struct StageActorTickCppV5 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void OnTick();
    u32 _unk04;                     /* +0x04 */
    u32 pause_count;                /* +0x08 */
    u32 actor_id;                   /* +0x0c */
    StageStateMachineCppV5 *state_ctrl; /* +0x10 */
    u8 _pad14[128];                 /* +0x14 */
    u32 flags;                      /* +0x94 */
};

struct StageActorBoneCppV5 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9();
    virtual void GetBoneHeight(u32 slot, void *out_y);
    u8 _pad04[52];                  /* +0x04 */
    VecFx32 pos;                    /* +0x38 */
    u8 _pad44[92];                  /* +0x44 */
    StageActorBoneEntryV5 *bones;   /* +0xa0 */
};

#define STAGE_V5_CPP_DELETE_CTRL(holder, field) \
    do { \
        StageActorCtrlCppV5 *_ctrl = (holder)->field; \
        if (_ctrl) { \
            delete _ctrl; \
            (holder)->field = 0; \
        } \
    } while (0)

/* Group 3 C++ Layouts (//cpp twins) */
struct OrbitCameraCppV5 {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(); virtual void v4(); virtual void SetYaw(u32 yaw);
    u8 _pad04[20];                  /* +0x04 */
    VecFx32 eye_pos;                /* +0x18 */
    VecFx32 target_pos;             /* +0x24 */
    u8 _pad30[0x50];                /* +0x30 */
    u16 pitch;                      /* +0x80 */
};

struct OrbitCameraStepCppV5 {
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void OnPostStep();
};

struct StageEventRecV5 {
    u16 _unk00;                     /* +0x00 */
    s8 handler_idx;                 /* +0x02 */
    u8 _pad03[13];                  /* +0x03 */
};                                  /* 16 bytes */

struct StageEventSeqV5 {
    u32 _pad00[2];                  /* +0x00 */
    StageEventRecV5 *records;       /* +0x08 */
    s32 count;                      /* +0x0c */
};

struct StageEventSlotStateV5 {
    s32 status;                     /* +0x00 */
    u8 _pad04[16];                  /* +0x04 */
};                                  /* 20 bytes */

struct StageEventStateV5 {
    StageEventSeqV5 *seq;           /* +0x00 */
    u8 _pad04[48];                  /* +0x04 */
    StageEventSlotStateV5 slots[1]; /* +0x34 */
};

struct StageEventReceiverCppV5 {
    s32 _dummy;
};
typedef void (StageEventReceiverCppV5::*StageEventHandlerPmfV5)(void *rec, void *slot);

struct StageEventDispatchEntryV5 {
    s32 _pad00[6];                  /* +0x00 */
    StageEventHandlerPmfV5 handler; /* +0x18 */
};

extern "C" {
extern StageEventDispatchEntryV5 DAT_020f8c64[];
}
#define g_StageEventHandlerTableV5  DAT_020f8c64

struct CombatAttackerCppV5 {
    s32 guaranteed_hit;             /* +0x00 */
    s32 atk_type;                   /* +0x04 */
    u8 _pad08[0x1c];                /* +0x08 */
    u32 flags;                      /* +0x24 */
    u8 _pad28[0xa4];                /* +0x28 */
    s32 ata_a;                      /* +0xcc */
    s32 ata_b;                      /* +0xd0 */
    s32 ata_c;                      /* +0xd4 */
    s32 acc_scale;                  /* +0xd8 */
};

struct CombatDefenderCppV5 {
    u8 _pad00[0x40];                /* +0x00 */
    s32 evp_a;                      /* +0x40 */
    s32 evp_b;                      /* +0x44 */
    s32 evp_c;                      /* +0x48 */
};

struct CombatHitTargetCppV5 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void OnReceiveHit(void *dmg, void *ctx);
};

struct CombatHitCtxCppV5 {
    u32 attacker_id;                /* +0x00 */
    u32 target_id;                  /* +0x04 */
    s8 flags[4];                    /* +0x08 */
};

struct CombatHitDmgCppV5 {
    u32 word0;                      /* +0x00 */
    u32 word1;                      /* +0x04 */
    s16 hit_flags;                  /* +0x08 */
    s16 _pad0a;                     /* +0x0a */
    u32 rest[3];                    /* +0x0c */
};

extern "C" {
extern CombatHitTargetCppV5 *FUN_0206e748(void *actor);
}
#define CombatActor_AsHitTargetV5   FUN_0206e748

#define STAGE_V5_INIT_HIT_CTX(ctx, id_val) \
    do { \
        (ctx).attacker_id = ~0u; \
        (ctx).target_id = ~0u; \
        (ctx).flags[0] = -1; \
        (ctx).flags[1] = -1; \
        (ctx).flags[2] = -1; \
        (ctx).flags[3] = -1; \
        (ctx).attacker_id = (id_val); \
        (ctx).target_id = (id_val); \
        (ctx).flags[0] = 0; \
        (ctx).flags[1] = 0; \
        (ctx).flags[2] = 0; \
        (ctx).flags[3] = 0; \
    } while (0)

/* Group 4 C++ Layouts (//cpp twins: 0204a520, 0204b4ec, 0204e01c, 0204ff78) */
struct WeaponFxNodeCppV5 {
    virtual void OnTick();
    u8 _pad04[0x0c];                /* +0x04 */
    WeaponFxNodeCppV5 *next;        /* +0x10 */
    u8 _pad14[0x34];                /* +0x14 */
    s32 life_rem;                   /* +0x48 */
    u8 _pad4c[0x94];                /* +0x4c */
    u32 node_state;                 /* +0xe0 */
    u32 node_flags;                 /* +0xe4 */
};

struct WeaponFxMgrCppV5 {
    u32 _unk00;                     /* +0x00 */
    WeaponFxNodeCppV5 *head;        /* +0x04 */
};

struct AuraFxResOwnerCppV5 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void OnBeforeRelease();
    u8 _pad04[16];                  /* +0x04 */
    void *res_slots[FX_V5_DEFAULT_RES_SLOTS]; /* +0x14 (20..47) */
    u32 _unk30;                     /* +0x30 */
    u8 sub_res[156];                /* +0x34 (52..207) */
    WeaponKey4V5 item_key;          /* +0xd0 (208) */
    u32 key_words[3];               /* +0xd4 (212..223) */
    u32 _unke0[2];                  /* +0xe0..+0xe7 */
    u32 owner_id;                   /* +0xe8 (232) */
};

static inline StageBoolEnumV5 AuraFx_KeyIsAllFFV5(const WeaponKey4V5 &k) {
    u32 packed = ((u32)k.bytes[0] << 24) | ((u32)k.bytes[1] << 16) | ((u32)k.bytes[2] << 8) | k.bytes[3];
    return (packed == ~0u) ? STAGE_V5_E1 : STAGE_V5_E0;
}

static inline StageBoolEnumV5 AuraFx_IsEmptyItemKeyV5(const WeaponKey4V5 &k, u32 sum) {
    if (AuraFx_KeyIsAllFFV5(k) && sum == 0)
        return STAGE_V5_E1;
    return STAGE_V5_E0;
}

static inline bool BattleStatus_IsPlayerKindV5(s32 actor_id) {
    return ActorId_GetPartyKindV5(actor_id) == 1;
}

static inline bool BattleStatus_IsNpcKindV5(s32 actor_id) {
    return ActorId_GetPartyKindV5(actor_id) == 3;
}

struct BattleBuffNetMsgCppV5 {
    u32 hdr;                        /* +0x00 */
    s32 target_id;                  /* +0x04 */
    u8 buff_type;                   /* +0x08 */
    u8 buff_level;                  /* +0x09 */
    u8 reserved_a;                  /* +0x0a */
    u8 reserved_b;                  /* +0x0b */
    u32 duration;                   /* +0x0c */
    BattleBuffNetMsgCppV5() {
        NetPkt_InitHeaderV5(this);
        target_id = -1;
        buff_type = 0;
        buff_level = 0;
        reserved_a = 0;
        reserved_b = 0;
        duration = 0;
    }
};

struct BattleAilmentEntityCppV5 {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void GetResistBlock(s32 *out_stats, u32 idx);
    u8 _pad04[0x30];                /* +0x04 */
    s32 resist_threshold;           /* +0x34 */
};

struct BattleAilmentStateCppV5 {
    s32 _pad00[0x5e];               /* +0x00 */
    s32 ailment_id;                 /* +0x178 */
    s32 ailment_arg_a;              /* +0x17c */
    s32 ailment_arg_b;              /* +0x180 */
    u32 inflict_chance;             /* +0x184 */
    s32 power_score;                /* +0x188 */
};

#define FX_V5_NULL_GUARD_2(ptr) \
    do { \
        if (!(ptr)) return; \
        if (!(ptr)) return; \
    } while (0)

#define FX_V5_AS_AILMENT_ENTITY(obj) \
    ((BattleAilmentEntityCppV5 *)StageActor_AsStatusHostV5(obj))

#define FX_V5_VOL_S32(val) \
    ((s32)(volatile s32)(val))

#define FX_V5_IS_AILMENT_RESISTED(mask_word, bit_id) \
    ((((mask_word) & (1 << (bit_id))) ? 1 : 0) != 0)

#endif /* __cplusplus */

#endif /* PSZ_STAGE_V5_H */
