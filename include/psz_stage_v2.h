/* Clean-room structs, domain constants, helper macros, and symbol bridges for
 * Phantasy Star Zero Batch 10A: Stage Objects & Area Flags, Stage Command Queue
 * & Resource Slots, Actor/Scene Geometry & Ground Physics, and Cutscene Tracks,
 * Model Animation, Effect Nodes & Battle Packets (ARM9 0x020302e8..0x0204e6c8).
 */
#ifndef PSZ_STAGE_V2_H
#define PSZ_STAGE_V2_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* =========================================================================
 * Helper Macros & Domain Constants
 * ========================================================================= */
#define STAGE_V2_BOOL(cond)           ((cond) ? 1 : 0)
#define STAGE_V2_FX_MUL_ROUND(a, b)   ((fx32)((StageV2_MulS64((a), (b)) + FX32_HALF) >> FX32_SHIFT))
#define STAGE_V2_SAFE_DELETE(ptr, dtor_fn, field) \
    do { if (ptr) { if (ptr) { (dtor_fn)(ptr); psz_delete(ptr); } (field) = 0; } } while (0)
#define STAGE_V2_SAFE_DELETE_RAW(ptr, field) \
    do { if (ptr) { if (ptr) { (field) = 0; psz_delete(ptr); } (field) = 0; } } while (0)
#define STAGE_V2_SAFE_DELETE_VT1(obj, field) \
    do { if (obj) { if (obj) (obj)->vtable[1](obj); (field) = 0; } } while (0)
#define STAGE_MODEL_RESET_ANIM_SLOT(rec, slot_idx)                                  \
    do {                                                                            \
        StageModelRecord *_step = (StageModelRecord *)((u8 *)(rec) + 8 * (slot_idx)); \
        _step->anim_slots[0].anim_id = STAGE_MODEL_ANIM_NONE;                       \
        _step->anim_slots[0].flags = 0;                                             \
        _step->anim_slots[0].speed = FX32_ONE;                                      \
    } while (0)
#define STAGE_V2_SENTINEL_NONE        (~0u)
#define STAGE_V2_HANDLE_NONE          (-1)

#define STAGE_COND_ID_SLOTS           4
#define STAGE_COND_ID_EMPTY           (-1)
#define AREA_FLAG_ROW_BYTES           41u
#define AREA_FLAG_PRIMARY_ROWS        20
#define AREA_FLAG_SECONDARY_ROWS      4
#define AREA_FLAG_BANK_SIZE           16u
#define AREA_FLAG_MGR_SIZE            8u

#define STAGE_CMD_QUEUE_SIZE          84u
#define STAGE_CMD_QUEUE_CAP           5
#define STAGE_CMD_TYPE_RESET          7

#define STAGE_COL_PAIR_COUNT          2
#define STAGE_GROUND_SUB_SIZE         0x44u
#define STAGE_GROUND_SLOT_COUNT       11
#define ENTITY_TABLE_ALLOC_SIZE       0xa14u
#define ENTITY_FLAG_ACTIVE            4u
#define STAGE_MODEL_ANIM_NONE         0xffffu
#define STAGE_NET_PKT_BYTES           12
#define STAGE_NET_SYNC_TYPE           4
#define STAGE_NET_SYNC_SUBTYPE        3
#define STAGE_ACTOR_METRICS_MODE_DEF  2
#define STAGE_ACTOR_RESUME_DIRTY_BIT  8u
#define STAGE_ACTOR_GROUND_MASK       256
#define STAGE_ACTOR_GROUND_LOCK_BIT   2
#define STAGE_FX_CHILD_PAUSE_BIT      1u

#define STAGE_MAP_SUB_COUNT           2
#define STAGE_SPAWN_SLOT_MASK         3u
#define STAGE_CAM_YAW_FLIP            0x8000u
#define STAGE_CAM_LOCK_MANUAL_BIT     2u
#define STAGE_CAM_YAW_STEP            768u
#define STAGE_INPUT_KEY_L             512u
#define STAGE_INPUT_KEY_R             256u

#define MODEL_ANIM_FLAG_PRIMARY       2u
#define MODEL_ANIM_FLAG_NONLOOP       8u
#define MODEL_ANIM_FLAG_BLEND         0x40u

#define FX_NODE_BASE_SIZE             260u
#define FX_NODE_SUBA_SIZE             0x104u
#define FX_NODE_SUBA_KIND             11u

#define BATTLE_PKT_ACTION_TYPE        3
#define BATTLE_PKT_ACTION_SUBTYPE     7
#define BATTLE_PKT_ACTION_SUBCMD      2
#define BATTLE_PKT_STATUS_TYPE        2
#define BATTLE_PKT_STATUS_SUBTYPE     15
#define BATTLE_PKT_STATUS_DEF_DUR     60u

#define STAGE_CAM_DEF_FOV_SIN         0x5feu
#define STAGE_CAM_DEF_FOV_COS         0xed6u
#define STAGE_CAM_DEF_ASPECT          0x1555u
#define STAGE_CAM_DEF_FAR             0xc8000u
#define STAGE_CAM_DEF_OFFSET          0x1800u

/* =========================================================================
 * Common Virtual-Object & Small Geometry Structs
 * ========================================================================= */
typedef void (*StageV2Vfn)(void *obj);

typedef struct StageV2VtableObj {
    StageV2Vfn *vtable;       /* +0x00 */
} StageV2VtableObj;

typedef struct Vec2Fx32 {
    fx32 x;                   /* +0x00 */
    fx32 y;                   /* +0x04 */
} Vec2Fx32;

typedef struct StagePair16 {
    s16 first;                /* +0x00 */
    s16 second;               /* +0x02 */
} StagePair16;

typedef struct StageCoordKey {
    s8 area;                  /* +0x00 */
    s8 room;                  /* +0x01 */
    s8 sub;                   /* +0x02 */
    u8 flags;                 /* +0x03 */
} StageCoordKey;

typedef struct StageByteQuad {
    s8 data[4];               /* +0x00..+0x03 */
} StageByteQuad;

typedef struct StageTag6 {
    u8 bytes[6];              /* +0x00..+0x05 */
} StageTag6;

/* =========================================================================
 * Subsystem 1: Stage Objects, Area Flags & Stage Zone Control
 * ========================================================================= */
typedef struct StageObjChildPosRec {
    u32 _unk00;               /* +0x00 */
    VecFx32 pos;              /* +0x04..+0x0f */
} StageObjChildPosRec;

typedef struct StageObjTableEntry {
    u8 data[8];               /* +0x00..+0x07 */
} StageObjTableEntry;

typedef struct StageObjTable {
    StageObjTableEntry *entries; /* +0x00 */
    u8 _pad04[2];             /* +0x04..+0x05 */
    u8 count;                 /* +0x06 */
    u8 _pad07;                /* +0x07 */
} StageObjTable;

typedef struct StageMoveChildFlags {
    u8 _pad00[0x20];          /* +0x00..+0x1f */
    u16 flags;                /* +0x20 */
} StageMoveChildFlags;

typedef struct StageSlotInfo {
    u8 _pad00[2];             /* +0x00..+0x01 */
    u8 kind;                  /* +0x02 */
} StageSlotInfo;

typedef struct StageSlotDesc {
    u32 word;                 /* +0x00 */
    s8 tag_a;                 /* +0x04 */
    u8 tag_b;                 /* +0x05 */
    u8 mode_c;                /* +0x06 */
    u8 mode_d;                /* +0x07 */
} StageSlotDesc;

typedef struct StageColHandle {
    u8 _pad00[0x6c];          /* +0x00..+0x6b */
    VecFx32 pos;              /* +0x6c..+0x77 */
} StageColHandle;

typedef struct StageColPair {
    StageColHandle *handles[STAGE_COL_PAIR_COUNT]; /* +0x00..+0x07 */
} StageColPair;

typedef struct StageObjV2 {
    void *vtable;             /* +0x00 */
    StageObjChildPosRec *child_rec; /* +0x04 */
    u32 _unk08;               /* +0x08 */
    StageColPair *col_pair;   /* +0x0c */
    StageMoveChildFlags *move_child; /* +0x10 */
    u8 _pad14[0x08];          /* +0x14..+0x1b */
    VecFx32 pos;              /* +0x1c..+0x27 */
    void *entry_owner;        /* +0x28 */
    u8 _pad2c[2];             /* +0x2c..+0x2d */
    u8 entry_index;           /* +0x2e */
    u8 _pad2f;                /* +0x2f */
} StageObjV2;

typedef struct StageCondDesc {
    s16 *flag_ids;            /* +0x00 */
    s8 mode;                  /* +0x04 */
    s8 fallback;              /* +0x05 */
} StageCondDesc;

typedef struct AreaFlagBank {
    void *buffer;             /* +0x00 */
    u32 row_count;            /* +0x04 */
    u32 active_area;          /* +0x08 */
    u32 owner_flag;           /* +0x0c */
} AreaFlagBank;               /* 0x10 (16) bytes */

typedef struct AreaFlagMgr {
    AreaFlagBank *primary;    /* +0x00 */
    AreaFlagBank *secondary;  /* +0x04 */
} AreaFlagMgr;                /* 0x08 (8) bytes */

typedef struct AreaFlagSystemState {
    u8 fallback_flag;         /* +0x00 */
    u8 _pad01[3];             /* +0x01..+0x03 */
    AreaFlagMgr *manager;     /* +0x04 */
} AreaFlagSystemState;

typedef struct StageAreaDesc {
    s8 bank_kind;             /* +0x00 */
    s8 area_id;               /* +0x01 */
    u16 _pad02;               /* +0x02..+0x03 */
} StageAreaDesc;

typedef struct StageHandleNode {
    void *vtable;             /* +0x00 */
    u32 handle;               /* +0x04 */
    u32 state;                /* +0x08 */
} StageHandleNode;

typedef struct StageSpawnTrack StageSpawnTrack;

typedef struct StageZoneCtrlV2 {
    u8 _pad00[0x24];          /* +0x00..+0x23 */
    void *slot_ctrl;          /* +0x24 */
    StageSpawnTrack *spawn_track; /* +0x28 */
    u8 _pad2c[0x0c];          /* +0x2c..+0x37 */
    void *extra_buf;          /* +0x38 */
    VecFx32 spawn_pos;        /* +0x3c..+0x47 */
    u16 spawn_yaw;            /* +0x48 */
    u16 _pad4a;               /* +0x4a */
    u32 spawn_valid;          /* +0x4c */
} StageZoneCtrlV2;

typedef struct StageEventSlotV2 {
    u8 _pad00[0x14];          /* +0x00..+0x13 */
    u8 cond_state[0x60];      /* +0x14..+0x73 */
    u32 triggered;            /* +0x74 */
} StageEventSlotV2;

/* =========================================================================
 * Subsystem 2: Stage Command Queue, Resource Slots & Scene Objects
 * ========================================================================= */
typedef struct StageRuntimeCtx {
    u8 _pad00[0x14];          /* +0x00..+0x13 */
    u32 cmd_ctx;              /* +0x14 */
} StageRuntimeCtx;

typedef struct StageCmdPacket {
    u32 header;               /* +0x00 */
    u32 cmd_type;             /* +0x04 */
    u32 param_a;              /* +0x08 */
    u32 param_b;              /* +0x0c */
} StageCmdPacket;             /* 0x10 (16) bytes */

typedef struct StageCmdQueue {
    StageCmdPacket entries[STAGE_CMD_QUEUE_CAP]; /* +0x00..+0x4f */
    s32 count;                /* +0x50 */
} StageCmdQueue;              /* 0x54 (84) bytes */

typedef struct StageRefSlot {
    void *vtable;             /* +0x00 */
    u32 _unk04;               /* +0x04 */
    void *backing;            /* +0x08 */
    u8 _pad0c[0x0a];          /* +0x0c..+0x15 */
    u8 ref_count;             /* +0x16 */
    u8 mode;                  /* +0x17 */
    u16 _pad18;               /* +0x18 */
    u16 resource_id;          /* +0x1a */
} StageRefSlot;

typedef struct StageNodeListOwner {
    void *vtable;             /* +0x00 */
    void *head;               /* +0x04 */
} StageNodeListOwner;

typedef struct StageFieldBuffers {
    u8 _pad00[0x68];          /* +0x00..+0x67 */
    u32 count_a;              /* +0x68 */
    void *buf_a;              /* +0x6c */
    u32 count_b;              /* +0x70 */
    void *buf_b;              /* +0x74 */
} StageFieldBuffers;

typedef struct StageLightGlobal {
    void *slots[4];           /* +0x00..+0x0f */
    void *active_ctrl;        /* +0x10 */
} StageLightGlobal;

typedef struct StageSceneMgrV2 {
    u8 _pad00[0xb8];          /* +0x00..+0xb7 */
    u32 resource_table;       /* +0xb8 */
} StageSceneMgrV2;

typedef struct StageCamParam {
    void *vtable;             /* +0x00 */
    u32 fov_sin;              /* +0x04 */
    u32 fov_cos;              /* +0x08 */
    u32 aspect;               /* +0x0c */
    u32 near_clip;            /* +0x10 */
    u32 far_clip;             /* +0x14 */
    u32 zero_a[4];            /* +0x18..+0x27 */
    u32 offset_z;             /* +0x28 */
    u32 zero_b[4];            /* +0x2c..+0x3b */
    MtxFx43 view_mtx;         /* +0x3c..+0x6b */
} StageCamParam;

/* =========================================================================
 * Subsystem 3: Ground Physics, Entity Table, Stage Net & Actor State
 * ========================================================================= */
typedef struct StageFieldGlobal {
    u8 _pad00[0x1c];          /* +0x00..+0x1b */
    void *ground_res;         /* +0x1c */
} StageFieldGlobal;

typedef struct StageGroundSlot {
    u8 _pad00[0x20];          /* +0x00..+0x1f */
    u32 bound_x0;             /* +0x20 */
    u32 bound_z0;             /* +0x24 */
    u32 bound_x1;             /* +0x28 */
    u32 bound_z1;             /* +0x2c */
    u8 active;                /* +0x30 */
    u8 sub_flag;              /* +0x31 */
    u8 _pad32[2];             /* +0x32..+0x33 */
} StageGroundSlot;            /* 0x34 (52) bytes */

typedef struct StageGroundCtrl {
    u8 _pad00[0x0c];          /* +0x00..+0x0b */
    void *sub_handle;         /* +0x0c */
    StageGroundSlot slots[STAGE_GROUND_SLOT_COUNT]; /* +0x10..+0x24b */
} StageGroundCtrl;

typedef struct EntityEntryV2 {
    void *vtable;             /* +0x00 */
    u32 flags;                /* +0x04 */
} EntityEntryV2;

typedef struct StageModelAnimSlot {
    u16 anim_id;              /* +0x00 */
    u16 flags;                /* +0x02 */
    u32 speed;                /* +0x04 */
} StageModelAnimSlot;         /* 0x08 (8) bytes */

typedef struct StageModelRecord {
    void *model_ctrl;         /* +0x00 */
    u8 _pad04[0x44];          /* +0x04..+0x47 */
    StageModelAnimSlot anim_slots[5]; /* +0x48..+0x6f */
} StageModelRecord;           /* 0x70 (112) bytes */

typedef struct StageNetPktHeader {
    u8 word_count;            /* +0x00 */
    u8 reserved;              /* +0x01 */
    u8 pkt_type;              /* +0x02 */
    u8 pkt_subtype;           /* +0x03 */
} StageNetPktHeader;          /* 0x04 bytes */

typedef struct StageNetSyncPkt {
    StageNetPktHeader hdr;    /* +0x00..+0x03 */
    u32 target_id;            /* +0x04 */
    s8 slot_a;                /* +0x08 */
    s8 slot_b;                /* +0x09 */
    u8 flags_a;               /* +0x0a */
    u8 flags_b;               /* +0x0b */
} StageNetSyncPkt;            /* 0x0c (12) bytes */

typedef struct StageNetWordPkt {
    u32 word0;                /* +0x00 */
    u32 word1;                /* +0x04 */
    s8 tail[4];               /* +0x08..+0x0b */
} StageNetWordPkt;            /* 0x0c (12) bytes */

typedef struct StageActorMetrics {
    u16 stat_a;               /* +0x00 */
    u16 stat_b;               /* +0x02 */
    u16 stat_c;               /* +0x04 */
    u16 stat_d;               /* +0x06 */
    u16 stat_e;               /* +0x08 */
    s8 idx_a;                 /* +0x0a */
    u8 flag_b;                /* +0x0b */
    s8 idx_c;                 /* +0x0c */
    u8 flag_d;                /* +0x0d */
    u8 flag_e;                /* +0x0e */
    u8 pair_a[2];             /* +0x0f..+0x10 */
    u8 pair_b[2];             /* +0x11..+0x12 */
    u8 flag_f;                /* +0x13 */
    u8 flag_g;                /* +0x14 */
    u8 mode;                  /* +0x15 */
    u8 flag_h;                /* +0x16 */
    u8 flag_i;                /* +0x17 */
} StageActorMetrics;          /* 0x18 (24) bytes */

typedef struct StageActorFxChild {
    u8 _pad00[0xe4];          /* +0x00..+0xe3 */
    u32 flags;                /* +0xe4 */
} StageActorFxChild;

typedef struct StageActorV2 {
    u8 _pad00[0x08];          /* +0x00..+0x07 */
    u32 hide_mask;            /* +0x08 */
    u8 _pad0c[0x2c];          /* +0x0c..+0x37 */
    VecFx32 pos;              /* +0x38..+0x43 */
    u16 yaw;                  /* +0x44 */
    u8 _pad46[0x4e];          /* +0x46..+0x93 */
    u32 state_flags;          /* +0x94 */
    StageModelRecord *models; /* +0x98 */
    s32 model_count;          /* +0x9c */
    u8 _padA0[0x24];          /* +0xa0..+0xc3 */
    StageActorFxChild *fx_child; /* +0xc4 */
    u32 fx_lock_mask;         /* +0xc8 */
} StageActorV2;

/* =========================================================================
 * Subsystem 4: Cutscene Tracks, Model Anim, Effect Nodes & Battle Packets
 * ========================================================================= */
typedef struct StageMapSubPair {
    void *buf;                /* +0x00 */
    u32 _unk04;               /* +0x04 */
} StageMapSubPair;            /* 0x08 bytes */

typedef struct StageMapData {
    u32 _unk00;               /* +0x00 */
    void *header_buf;         /* +0x04 */
    StageMapSubPair sub[STAGE_MAP_SUB_COUNT]; /* +0x08..+0x17 */
} StageMapData;

typedef struct StageMapHolder {
    u8 _pad00[0x20];          /* +0x00..+0x1f */
    StageMapData *map_data;   /* +0x20 */
} StageMapHolder;

typedef struct StageSubRow112 {
    u8 raw[112];              /* +0x00..+0x6f */
} StageSubRow112;

typedef struct StageSubTable112 {
    StageSubRow112 *rows;     /* +0x00 */
    s32 count;                /* +0x04 */
} StageSubTable112;

typedef struct StageSubMgrV2 {
    u8 _pad00[0x14];          /* +0x00..+0x13 */
    StageV2VtableObj *child;  /* +0x14 */
    u32 _unk18;               /* +0x18 */
    StageSubTable112 *table;  /* +0x1c */
} StageSubMgrV2;

typedef struct StageSpawnNode {
    VecFx32 pos;              /* +0x00..+0x0b */
    u16 yaw;                  /* +0x0c */
    u16 _pad0e;               /* +0x0e */
    u32 active;               /* +0x10 */
} StageSpawnNode;             /* 0x14 (20) bytes */

typedef struct StageSpawnTrack {
    StageSpawnNode primary;   /* +0x00..+0x13 */
    StageSpawnNode slots[4];  /* +0x14..+0x63 */
    StageSpawnNode fallback;  /* +0x64..+0x77 */
    u32 owner_flag;           /* +0x78 */
} StageSpawnTrack;

typedef struct StageCamTrack {
    u8 _pad00[0x6c];          /* +0x00..+0x6b */
    u32 focus_x;              /* +0x6c */
    u32 focus_y;              /* +0x70 */
    u32 focus_z;              /* +0x74 */
    u32 flags;                /* +0x78 */
    u8 _pad7c[6];             /* +0x7c..+0x81 */
    u16 yaw;                  /* +0x82 */
} StageCamTrack;

typedef struct StageEventTrackV2 {
    u32 _unk00;               /* +0x00 */
    u32 track_id;             /* +0x04 */
    u8 _pad08[0xfc];          /* +0x08..+0x103 */
    u32 mode;                 /* +0x104 */
    u32 _unk108;              /* +0x108 */
    u32 user_arg;             /* +0x10c */
    u8 _pad110[8];            /* +0x110..+0x117 */
} StageEventTrackV2;          /* 0x118 (280) bytes */

typedef struct StageEventCtrlV2 {
    u8 _pad00[0xb8];          /* +0x00..+0xb7 */
    StageEventTrackV2 *tracks;/* +0xb8 */
    s32 track_count;          /* +0xbc */
} StageEventCtrlV2;

typedef struct ModelAnimSlot {
    s32 frame;                /* +0x00 */
    fx32 speed;               /* +0x04 */
    u8 _pad08[8];             /* +0x08..+0x0f */
    void *blend_obj;          /* +0x10 */
} ModelAnimSlot;

typedef struct ModelAnimCtrl {
    void *vtable;             /* +0x00 */
    u32 flags;                /* +0x04 */
    u8 _pad08[8];             /* +0x08..+0x0f */
    void *render_obj;         /* +0x10 */
    ModelAnimSlot *slot;      /* +0x14 */
    u32 timer_a;              /* +0x18 */
    u32 _unk1c;               /* +0x1c */
    u32 timer_b;              /* +0x20 */
} ModelAnimCtrl;

typedef struct FxNodeBaseV2 {
    void *vtable;             /* +0x00 */
    u8 _pad04[0xf8];          /* +0x04..+0xfb */
    u8 kind;                  /* +0xfc */
    u8 _padfd[3];             /* +0xfd..+0xff */
    u32 extra_state;          /* +0x100 */
    u8 _pad104[0x64];         /* +0x104..+0x167 */
    s32 sound_handle;         /* +0x168 */
} FxNodeBaseV2;

typedef struct BattleActionPkt {
    StageNetPktHeader hdr;    /* +0x00..+0x03 */
    s8 actor_id;              /* +0x04 */
    s8 sub_cmd;               /* +0x05 */
    s8 arg_val;               /* +0x06 */
    s8 reserved;              /* +0x07 */
    u16 param_a;              /* +0x08 */
    u16 param_b;              /* +0x0a */
} BattleActionPkt;            /* 0x0c (12) bytes */

typedef struct BattleStatusTimerPkt {
    StageNetPktHeader hdr;    /* +0x00..+0x03 */
    u32 target_id;            /* +0x04 */
    u32 duration;             /* +0x08 */
} BattleStatusTimerPkt;       /* 0x0c (12) bytes */

/* =========================================================================
 * Global Data Symbol Bridges (exact ROM relocation symbols)
 * ========================================================================= */
#define g_EmptyStageObjEntry      DAT_020ec19c
#define g_StageHandleNodeVtable   DAT_020f6c1c
#define g_StageRefSlotVtable      DAT_020f6d28
#define g_StageCamParamVtable     DAT_020f6d54
#define g_ModelAnimCtrlVtable     DAT_020f8f94
#define g_FxSoundNodeVtable       DAT_020f8fd4
#define g_FxNodeSubAVtable        DAT_020f9054
#define g_FxNodeBaseVtable        DAT_020f90f4
#define g_DefaultSpawnPos         DAT_020fc958

#define g_AreaFlagSystem          DAT_02108c50
#define g_AreaFlagFallback        DAT_alias_02108c50
#define g_AreaFlagMgrPtr          DAT_02108c54
#define g_StageRuntimeCtx         DAT_02108c64
#define g_StageCmdQueue           DAT_02108c68
#define g_StageLockState          DAT_02108c6c
#define g_StageLightGlobal        DAT_02108c74
#define g_StageSceneMgr           DAT_02108c84
#define g_StageGroundActive       DAT_02108cf0
#define g_EntityTable             DAT_02108cf4
#define g_StageEventMgr           DAT_02108d5c
#define g_StageFieldGlobal        DAT_02108d64
#define g_FxManager               DAT_0210e234
#define g_StageManager            DAT_0210e240

extern StageObjTableEntry DAT_020ec19c[];
extern u8 DAT_020f6c1c[];
extern u8 DAT_020f6d28[];
extern u8 DAT_020f6d54[];
extern u8 DAT_020f8f94[];
extern u8 DAT_020f8fd4[];
extern u8 DAT_020f9054[];
extern u8 DAT_020f90f4[];
extern const VecFx32 DAT_020fc958;

extern AreaFlagSystemState DAT_02108c50;
extern u8 DAT_alias_02108c50[];
extern AreaFlagMgr *DAT_02108c54;
extern StageRuntimeCtx *DAT_02108c64;
extern StageCmdQueue *DAT_02108c68;
extern u32 DAT_02108c6c;
extern StageLightGlobal DAT_02108c74;
extern void *DAT_02108c84;
extern void *DAT_02108cf0;
extern void *DAT_02108cf4;
extern void *DAT_02108d5c;
extern StageFieldGlobal *DAT_02108d64;
extern void *DAT_0210e234;
extern void *DAT_0210e240;

/* =========================================================================
 * External Callee Bridges & Prototypes
 * ========================================================================= */
#define StageV2_MulS64            FUN_0200a380
#define ModelRender_UnbindAnim    FUN_02018cec
#define StageGfx_FlushA           FUN_02020ba8
#define StageGfx_FlushB           FUN_02020f10
#define StageObj_GetManagerKey    FUN_020304f8
#define StageObj_ApplySlotKind    FUN_0203058c
#define StageCond_SelectMode      FUN_020308b0
#define AreaFlagBank_AllocRows    FUN_020308d4
#define AreaFlagBank_FindRecord   FUN_02030938
#define AreaFlagMgr_Dtor          FUN_02030a20
#define AreaFlagKey_Build         FUN_02030da8
#define StageZoneCtrl_Teardown    FUN_02030fa0
#define StageFlagSvc_GetInstance  FUN_02031a74
#define StageFlagSvc_ReadFlag     FUN_02031f48
#define StageFlagSvc_Reset        FUN_020322f8
#define StageCmd_AttachCtx        FUN_02032838
#define StageRuntime_Flush        FUN_02032a58
#define StageCmdQueue_Ctor        FUN_020332a8
#define StageCmd_CopyEntry        FUN_02033378
#define StageCmdQueue_Contains    FUN_02033488
#define StageMgr_ResolvePairId    FUN_02033758
#define StageRefSlot_ReleaseData  FUN_020338a8
#define StageRefSlot_BindData     FUN_02033984
#define StageRefSlot_ClearList    FUN_02033b58
#define StageScene_UnregCol       FUN_02033db0
#define StageLight_UpdateCtrl     FUN_02034410
#define StageColPair_ApplyEntry   FUN_0203496c
#define StageObj_FindActiveSlot   FUN_02034a00
#define StageObj_BindSlot         FUN_02034a40
#define StageObj_GetEntryTable    FUN_02034a70
#define StageGround_GetContext    FUN_02034b78
#define StageGround_QueryCtx      FUN_0203515c
#define EntityTable_GetSlot       FUN_020352a4
#define StageNetPkt_ZeroHeader    FUN_02036094
#define Entity_HandleNetPkt       FUN_02036148
#define StageActor_IsGroundedMode FUN_020363b8
#define StageEventCtrl_Refresh    FUN_02036b30
#define StageEventMgr_Reset       FUN_02040228
#define StageSubMgr_FreeArray     FUN_0204030c
#define StageSpawnTrack_Release   FUN_02040368
#define StageSpawnNode_ZeroPos    FUN_0204059c
#define StageEventTrack_Teardown  FUN_02040b8c
#define StageEventCtrl_FindTrack  FUN_02040ca8
#define ModelCtrl_ResetAnimSlot   FUN_02042358
#define ModelCtrl_SetSlotData     FUN_0204248c
#define ModelCtrl_SetVisible      FUN_02042540
#define ModelCtrl_SetHidden       FUN_02042560
#define StageActor_ResumeMove     FUN_02043fd4
#define StageActor_SuspendMove    FUN_02044024
#define StageActor_ResumeCol      FUN_020446a8
#define StageActor_SuspendCol     FUN_020446b8
#define StageMoveChild_Release    FUN_0204492c
#define StageBattle_ResetB        FUN_02045854
#define StageBattle_ResetA        FUN_02045a38
#define ModelAnimSlot_GetLimit    FUN_020469d4
#define FxNodeBase_CtorAlt        FUN_02047368
#define FxNodeSubA_Register       FUN_02047384
#define FxNodeBase_InitParams     FUN_020473e8
#define FxChild_DestroyVirtual    FUN_0204adbc
#define FxNode_InitBase           FUN_0204add0
#define FxNode_DtorBase           FUN_0204b130
#define FxNodeSubA_BindSource     FUN_0204b29c
#define StageTriggerSvc_Flush     FUN_0204f34c
#define StageTriggerSvc_Get       FUN_0204f3b8
#define StageMgr_Pause            FUN_02050624
#define StageMgr_Resume           FUN_020506bc
#define StageMgr_Reset            FUN_020507e0
#define StageMgr_QueryState       FUN_020508ac
#define StageMgr_LookupByPair     FUN_02050994
#define FxMath_Atan2Yaw           FUN_0205c9e4
#define StageNodeList_PushBack    FUN_0206e658
#define StageActor_ResumeStatus   FUN_02072848
#define StageActor_SuspendStatus  FUN_02072858
#define StageWorldMgr_Get         FUN_02072af0
#define StageWorldMgr_Flush       FUN_02072d28
#define EntitySlot_QueryStateA    FUN_02076618
#define EntitySlot_QueryStateB    FUN_02076fb0
#define EntityId_IsValid          FUN_020781b0
#define StageCmd_InitHeader       FUN_0207f3fc
#define StageCond_CheckSlot       FUN_0207f47c
#define StageTarget_GetPos        FUN_020866b4
#define AudioTable_GetInstance    FUN_02090c20
#define AudioTable_ResolvePair    FUN_02090f74
#define StageSlotCtrl_Dispatch    FUN_0209c52c
#define psz_free_raw              FUN_020ba8b4
#define InputPad_IsHeld           FUN_020bbfa8
#define VecFx32_RotateYaw         FUN_020bbfbc
#define GroundSubHandle_Ctor      FUN_020bc7e0
#define GroundSubHandle_Dtor      FUN_020bc864
#define NetTransport_SendPacket   FUN_020bce3c
#define SoundMgr_GetInstance      FUN_020be450
#define SoundMgr_StopHandle       FUN_020bed1c
#define AudioPlayer_PlayPair      FUN_020c193c
#define ResourceTable_BindSlot    FUN_020c6a50

extern s64 FUN_0200a380(s64 a, s64 b);
extern void FUN_02018cec(void *render_obj, void *anim_obj);
extern void FUN_02020ba8(void);
extern void FUN_02020f10(void);
extern u32 FUN_020304f8(void *stage_obj);
extern void FUN_0203058c(void *stage_obj, u32 kind);
extern void FUN_020308b0(StageCondDesc *cond, s32 selector);
extern void FUN_020308d4(AreaFlagBank *bank, s32 row_count);
extern void *FUN_02030938(AreaFlagBank *bank, const StageAreaDesc *desc);
extern void FUN_02030a20(AreaFlagMgr *mgr);
extern void *FUN_02030da8(StageAreaDesc *out_desc, void *source);
extern void FUN_02030fa0(StageZoneCtrlV2 *zone);
extern void *FUN_02031a74(void);
extern s32 FUN_02031f48(void *flag_svc, s32 *out_val, s32 flag_id);
extern void FUN_020322f8(void *flag_svc);
extern void FUN_02032838(StageCmdPacket *pkt, u32 *cmd_ctx);
extern void FUN_02032a58(StageRuntimeCtx *ctx);
extern StageCmdQueue *FUN_020332a8(StageCmdQueue *queue);
extern void FUN_02033378(StageCmdPacket *dst, const StageCmdPacket *src);
extern s32 FUN_02033488(StageCmdQueue *queue, s32 cmd_type);
extern void FUN_02033758(StagePair16 *out_pair, u32 stage_id);
extern void FUN_020338a8(StageRefSlot *slot);
extern s32 FUN_02033984(StageRefSlot *slot, void *resource, u32 mode);
extern void FUN_02033b58(StageRefSlot *slot);
extern void FUN_02033db0(void *scene_mgr, StageColHandle *col);
extern void FUN_02034410(void *light_ctrl);
extern s32 FUN_0203496c(StageColPair *col_pair, StageObjTableEntry *entry);
extern StageSlotInfo *FUN_02034a00(void *stage_obj);
extern void FUN_02034a40(void *stage_obj, StageSlotInfo *slot);
extern StageObjTable *FUN_02034a70(void *entry_owner);
extern void *FUN_02034b78(void);
extern void *FUN_0203515c(void *ground_ctx, const VecFx32 *pos, u32 mask);
extern EntityEntryV2 *FUN_020352a4(void *entity_table, s32 entity_id);
extern void FUN_02036094(void *pkt);
extern void FUN_02036148(EntityEntryV2 *entity, StageNetSyncPkt *pkt);
extern s32 FUN_020363b8(StageActorV2 *actor);
extern void FUN_02036b30(StageEventCtrlV2 *ctrl);
extern void FUN_02040228(void *event_mgr);
extern void FUN_0204030c(StageSubMgrV2 *mgr);
extern void FUN_02040368(void *spawn_track);
extern void FUN_0204059c(VecFx32 *pos);
extern void FUN_02040b8c(StageEventCtrlV2 *ctrl, StageEventTrackV2 *track);
extern StageEventTrackV2 *FUN_02040ca8(StageEventCtrlV2 *ctrl, u32 actor_key);
extern s32 FUN_02042358(void *model_ctrl, s32 anim_slot);
extern void FUN_0204248c(void *model_ctrl, s32 slot, void *data);
extern void FUN_02042540(void *model_ctrl, s32 flag);
extern void FUN_02042560(void *model_ctrl, s32 flag);
extern void FUN_02043fd4(StageActorV2 *actor);
extern void FUN_02044024(StageActorV2 *actor);
extern void FUN_020446a8(StageActorV2 *actor);
extern void FUN_020446b8(StageActorV2 *actor);
extern void FUN_0204492c(StageMoveChildFlags *move_child);
extern void FUN_02045854(void);
extern void FUN_02045a38(void);
extern s32 FUN_020469d4(ModelAnimSlot *slot);
extern FxNodeBaseV2 *FUN_02047368(FxNodeBaseV2 *node);
extern void FUN_02047384(FxNodeBaseV2 *node);
extern void FUN_020473e8(FxNodeBaseV2 *node, void *param_a, void *param_b);
extern void FUN_0204adbc(StageActorFxChild *fx_child);
extern void FUN_0204add0(FxNodeBaseV2 *node);
extern void FUN_0204b130(FxNodeBaseV2 *node);
extern void FUN_0204b29c(FxNodeBaseV2 *node, void *source, s32 mode);
extern void FUN_0204f34c(void);
extern void *FUN_0204f3b8(void);
extern void FUN_02050624(void *stage_mgr);
extern void FUN_020506bc(void *stage_mgr);
extern void FUN_020507e0(void *stage_mgr);
extern u32 FUN_020508ac(void *stage_mgr, u32 key);
extern void *FUN_02050994(void *stage_mgr, s32 first, s32 second);
extern void FUN_0205b16c(MtxFx43 *mtx);
extern u32 FUN_0205c9e4(fx32 x, fx32 z);
extern void FUN_0206e658(void *head, void *node);
extern void FUN_02072848(StageActorV2 *actor);
extern void FUN_02072858(StageActorV2 *actor);
extern void *FUN_02072af0(void);
extern void FUN_02072d28(void *world_mgr);
extern s32 FUN_02076618(EntityEntryV2 *entity);
extern s32 FUN_02076fb0(EntityEntryV2 *entity);
extern s32 FUN_020781b0(s32 entity_id);
extern void FUN_0207f3fc(StageCmdPacket *pkt);
extern s32 FUN_0207f47c(u8 *cond_state, void *desc);
extern s32 FUN_020866b4(void *target, VecFx32 *out_pos);
extern void *FUN_02090c20(void);
extern void FUN_02090f74(StagePair16 *out_pair, void *audio_tbl, u32 sound_id, s32 bank_mode);
extern void FUN_0209c52c(void *slot_ctrl, s32 index, void *arg_a, void *arg_b);
extern void FUN_020ba8b4(void *ptr);
extern s32 FUN_020bbfa8(u32 key_mask);
extern void FUN_020bbfbc(VecFx32 *vec, u32 yaw);
extern void *FUN_020bc7e0(void *mem, void *ground_res);
extern void FUN_020bc864(void *sub_handle);
extern void FUN_020bce3c(void *pkt);
extern void *FUN_020be450(void);
extern void FUN_020bed1c(void *sound_mgr, s32 handle);
extern void FUN_020c193c(void *emitter, void *param, s32 bank, s32 entry, s32 channel);
extern void FUN_020c6a50(u32 *res_table, s32 index, void *data, s32 value);

/* =========================================================================
 * Batch 10A Domain Function Bridges (120 functions across 4 subsystems)
 * ========================================================================= */

/* Subsystem 1: Stage Objects, Area Flags & Zone Control (30 functions) */
#define StageObj_GetChildPos          FUN_020302e8
#define StageObj_ReleaseMoveAndReset  FUN_0203041c
#define StageObj_QueryManagerState    FUN_02030540
#define StageObjTable_GetEntry        FUN_02030574
#define StageObj_SetPosition          FUN_02030658
#define StageObj_ApplyChildEntry      FUN_020306a4
#define StageCond_Init                FUN_020306e4
#define StageCond_EvalAllSet          FUN_02030758
#define StageCond_EvalAnySet          FUN_020307b0
#define AreaFlagBank_Init             FUN_020308bc
#define AreaFlagBank_Clear            FUN_02030918
#define AreaFlagSystem_Create         FUN_02030994
#define AreaFlagSystem_Destroy        FUN_020309bc
#define AreaFlagMgr_Ctor              FUN_020309e0
#define AreaFlagMgr_SelectPrimaryArea FUN_02030a80
#define AreaFlagMgr_LookupRecord      FUN_02030a98
#define StageCoordKey_Copy            FUN_02030d5c
#define StageHandleNode_Init          FUN_02030d74
#define AreaFlagSystem_FindByKey      FUN_02030dd0
#define StageZoneCtrl_Cleanup         FUN_02030f7c
#define StageSpawnMarker_Set          FUN_02031144
#define StageZoneCtrl_SetPrimarySpawn FUN_02031220
#define StageZoneCtrl_SetFallbackSpawn FUN_02031230
#define StageZoneCtrl_GetFallbackSpawn FUN_02031254
#define StageZoneCtrl_DispatchSlot    FUN_02031270
#define StageSession_ResetAll         FUN_020315c8
#define StageByteQuad_Copy            FUN_020316e8
#define StageRuntime_ShutdownStep     FUN_0203194c
#define StageEventSlot_CheckCondition FUN_02033144
#define StageCmd_Init1Arg             FUN_020331d4

/* Subsystem 2: Stage Command Queue, Resource Slots & Scene Objects (30 functions) */
#define StageCmd_Init2Args            FUN_020331fc
#define StageCmd_Init3Args            FUN_02033224
#define StageCmdQueue_Create          FUN_0203324c
#define StageCmdQueue_Destroy         FUN_02033270
#define StageCmdQueue_Push            FUN_02033338
#define StageCmdQueue_Pop             FUN_0203339c
#define StageCmdQueue_Push1Arg        FUN_02033400
#define StageCmdQueue_Push2Args       FUN_02033418
#define StageCmdQueue_Push3Args       FUN_02033430
#define StageMgr_PauseGlobal          FUN_020334c8
#define StageMgr_ResumeGlobal         FUN_020334dc
#define StageMgr_ResetGlobal          FUN_0203352c
#define EntityTable_QueryStateA       FUN_020335fc
#define EntityTable_QueryStateB       FUN_02033620
#define StageAudio_PlayById           FUN_02033658
#define StageMgr_FindByPairId         FUN_02033724
#define StagePair16_Copy              FUN_020337c0
#define StageRefSlot_Acquire          FUN_02033860
#define StageRefSlot_Release          FUN_0203388c
#define StageRefSlot_Dtor             FUN_02033948
#define StageRefSlot_Delete           FUN_02033964
#define StageNodeList_Append          FUN_02033a4c
#define StageField_ReleaseBuffers     FUN_02034138
#define StageLight_UpdateGlobal       FUN_02034464
#define StageScene_BindSlotData       FUN_02034528
#define StageCamParam_Ctor            FUN_02034690
#define StageColPair_ReleaseBoth      FUN_02034790
#define StageColPair_SetPosition      FUN_020348e4
#define StageObj_UpdateActiveSlot     FUN_020349e0
#define StageSlotDesc_Init            FUN_02034abc

/* Subsystem 3: Ground Physics, Entity Table, Stage Net & Actor State (30 functions) */
#define StageObj_HasChildFlag         FUN_02034afc
#define StageGround_QueryAtPos        FUN_02034b8c
#define Vec2Fx32_Scale                FUN_02034e98
#define StageGroundEntry_Reset        FUN_02035010
#define StageGroundCtrl_Init          FUN_0203506c
#define StageGroundCtrl_Destroy       FUN_020350b0
#define StageGroundCtrl_ClearSlot     FUN_02035144
#define EntityTable_Create            FUN_0203522c
#define EntityTable_FilterActive      FUN_020352c0
#define StageActor_SetModelSlot       FUN_020358e8
#define StageActor_ResetModelAnim     FUN_02035900
#define StageTag6_Copy                FUN_02035b9c
#define StageNetPkt_InitSync          FUN_0203606c
#define StageNetPkt_SetHeader         FUN_020360a4
#define StageActorMetrics_Reset       FUN_020360cc
#define StageNetPkt_Copy12            FUN_02036100
#define StageNetPkt_DispatchToEntity  FUN_02036124
#define Vec3Fx32_Sub                  FUN_02036348
#define Vec3Fx32_AddAssign            FUN_02036848
#define StageActor_SetHideBit         FUN_02036a4c
#define StageActor_ClearHideBit       FUN_02036a88
#define StageActor_Suspend            FUN_02036ac8
#define StageActor_Resume             FUN_02036af0
#define StageActor_ReleaseFxChild     FUN_02036eb8
#define StageActor_UnlockFxBit        FUN_02036ed0
#define StageActor_LockFxBit          FUN_02036f08
#define StageActor_SyncGroundFxLock   FUN_02036f40
#define StageActor_GetForwardVec      FUN_02036f7c
#define StageActor_SetYawFromVec      FUN_02036fa8
#define StageActor_GetDeltaToTarget   FUN_020370b8

/* Subsystem 4: Cutscene Tracks, Model Anim, Effect Nodes & Battle Packets (30 functions) */
#define StageMapData_Release          FUN_02040198
#define StageSubMgr_ReleaseChild      FUN_02040284
#define StageSubMgr_GetRow112         FUN_02040320
#define StageSpawnTrack_SetPrimary    FUN_020403d0
#define StageSpawnTrack_GetSlot       FUN_02040544
#define StageSpawnTrack_GetFallback   FUN_02040570
#define StageSpawnTrack_SetFallback   FUN_020405a8
#define StageSpawnNode_Ctor           FUN_020405c8
#define StageSpawnNode_Reset          FUN_020405e8
#define StageCamTrack_SetFocus        FUN_02040600
#define StageCamTrack_StepManualYaw   FUN_020406fc
#define StageEventCtrl_ReleaseTracks  FUN_02040b48
#define StageEventCtrl_SetTrackMode   FUN_02040c78
#define StageEventCtrl_SetTrackParam  FUN_02040c94
#define StageEventCtrl_GetTrackId     FUN_02040cd4
#define ModelAnimCtrl_Dtor            FUN_020468cc
#define ModelAnimCtrl_StopPrimary     FUN_02046a4c
#define ModelAnimCtrl_DetachBlend     FUN_02046b20
#define ModelAnimCtrl_IsFinished      FUN_02046b54
#define ModelAnimCtrl_SetFrame        FUN_02046b94
#define FxNodeBase_Create             FUN_02047314
#define FxNodeBase_Ctor               FUN_0204734c
#define FxNodeSubA_Create             FUN_020474cc
#define FxNodeSubA_Ctor               FUN_020474fc
#define FxSoundNode_Dtor              FUN_020477b4
#define FxSoundNode_Delete            FUN_020477d0
#define FxSoundNode_StopHandle        FUN_02047930
#define BattlePkt_InitAction          FUN_0204e4e0
#define BattlePkt_SendAction          FUN_0204e6a4
#define BattlePkt_SendStatusTimer     FUN_0204e6c8

/* Cross-references among Batch 10A functions */
extern StageObjTableEntry *FUN_02030574(StageObjTable *table, u32 index);
extern AreaFlagBank *FUN_020308bc(AreaFlagBank *bank, s32 row_count, u32 owner_flag);
extern void FUN_02030918(AreaFlagBank *bank);
extern AreaFlagMgr *FUN_020309e0(AreaFlagMgr *mgr);
extern void *FUN_02030a98(AreaFlagMgr *mgr, const StageAreaDesc *desc);
extern StageCmdPacket *FUN_020331d4(StageCmdPacket *pkt, u32 cmd_type);
extern StageCmdPacket *FUN_020331fc(StageCmdPacket *pkt, u32 cmd_type, u32 param_a);
extern StageCmdPacket *FUN_02033224(StageCmdPacket *pkt, u32 cmd_type, u32 param_a, u32 param_b);
extern s32 FUN_02033338(StageCmdQueue *queue, const StageCmdPacket *pkt);
extern void FUN_020348e4(StageColPair *col_pair, const VecFx32 *pos);
extern void FUN_020349e0(StageObjV2 *stage_obj);
extern void *FUN_02034b8c(const VecFx32 *pos, u32 mask);
extern EntityEntryV2 *FUN_020352c0(EntityEntryV2 *entry);
extern StageNetPktHeader *FUN_020360a4(StageNetPktHeader *hdr, s32 pkt_type, s32 pkt_subtype, s32 byte_size);
extern void FUN_02036348(VecFx32 *out_vec, const VecFx32 *lhs, const VecFx32 *rhs);
extern void FUN_02036a4c(StageActorV2 *actor, u32 bit_shift);
extern void FUN_02036a88(StageActorV2 *actor, u32 bit_shift);
extern void FUN_02036ed0(StageActorV2 *actor, u32 bit_shift);
extern void FUN_02036f08(StageActorV2 *actor, u32 bit_shift);
extern void FUN_020403d0(StageSpawnTrack *track, const VecFx32 *pos, u32 yaw, u32 owner_flag);
extern void FUN_02040570(StageSpawnTrack *track, VecFx32 *out_pos, u16 *out_yaw);
extern void FUN_020405a8(StageSpawnTrack *track, const VecFx32 *pos, u32 yaw);
extern void FUN_02046b20(ModelAnimCtrl *ctrl);
extern FxNodeBaseV2 *FUN_0204734c(FxNodeBaseV2 *node);
extern FxNodeBaseV2 *FUN_020474fc(FxNodeBaseV2 *node);
extern void FUN_02047930(FxNodeBaseV2 *node);
extern BattleActionPkt *FUN_0204e4e0(BattleActionPkt *pkt);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_STAGE_V2_H */
