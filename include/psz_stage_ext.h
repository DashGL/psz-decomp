/* Clean-room structs, domain constants, helper macros, and symbol bridges for
 * Phantasy Star Zero Batch 9A: Stage Objects & Area Tables, Player Actor Stats
 * & Action State, Event/Cutscene Timeline Tracks, and Effect / Battle-Object /
 * Item Record Helpers (ARM9 0x020304b8..0x0204fef0).
 */
#ifndef PSZ_STAGE_EXT_H
#define PSZ_STAGE_EXT_H

#include <psz_core.h>

#ifdef __cplusplus
struct BattleItemKeyCpp {
    u8 bytes[4];
    ~BattleItemKeyCpp() {}
};
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* =========================================================================
 * Helper Macros & Domain Constants
 * ========================================================================= */
#define STAGE_EXT_BOOL(cond)          ((cond) ? 1 : 0)
#define STAGE_EXT_RANK_IDX(val)       ((s32)((val) - 1u))
#define STAGE_EXT_FX_SQR(v)           ((u32)(((u64)((s64)(v) * (s64)(v)) + FX32_HALF) >> FX32_SHIFT))
#define STAGE_EXT_TO_U32(val)         ((u32)(val))
#define STAGE_EXT_TO_S32(val)         ((s32)(val))

#define STAGE_EXT_SENTINEL_NONE       (~0u)
#define STAGE_EXT_U16_NONE            0xffffu
#define STAGE_OBJ_CHILD_ID_MAX        128u
#define STAGE_OBJ_CHILD_ID_BASE       0x204u
#define STAGE_AREA_FLAG_COL_STRIDE    41u
#define STAGE_SCRIPT_WAIT_LIMIT       10u
#define STAGE_SCRIPT_PHASE_ACTIVE     4u
#define STAGE_COL_MAT_SLOT_COUNT      3u
#define STAGE_TRIGGER_SLOT_LIMIT      4
#define STAGE_FLAG_ENTRY_COUNT        5
#define STAGE_TRACK_MID_COUNT         4

#define PLAYER_ANIM_TABLE_COUNT       22
#define PLAYER_ANIM_STATE_READY       4u
#define PLAYER_ANIM_STATE_WINDOW      1u
#define PLAYER_FLAG_ACTION_LOCK       1u
#define PLAYER_FLAG_ALT_STANCE        128u
#define PLAYER_FLAG_SUB_LOCK          32u
#define PLAYER_FLAG_CAST_BLOCK        0x400u
#define PLAYER_FLAG_MOTION_BUSY       0x100000u
#define PLAYER_FLAG_SUB_HIDDEN        0x00800000u
#define PLAYER_AUX_FLAG_ACTIVE        8u
#define PLAYER_TECH_GROUP_SIZE        18
#define PLAYER_TECH_GROUP_MAX         3
#define PLAYER_TECH_MASK              15u
#define PLAYER_PARTY_SLOT_COUNT       4
#define PLAYER_PARTY_SLOT_MAX         3
#define PLAYER_STATUS_TYPE_COUNT      6
#define PLAYER_STATUS_LEVEL_MAX       5
#define PLAYER_NET_ANIM_SLOT_MAX      10
#define PLAYER_NET_ANIM_VAL_MAX       15u
#define PLAYER_EFFECT_SLOT_COUNT      3
#define PLAYER_ACTION_STATE_SPECIAL   8
#define PLAYER_ACTION_STATE_RESET     28
#define PLAYER_TICK_WRAP_LIMIT        30u
#define PLAYER_COMBO_RESET_VAL        5u
#define PLAYER_MODEL_JOINT_HAND       2
#define PLAYER_CLASS_FLAG_ALT         2

#define STAGE_SUBMGR_HEAP_LARGE       0x7a800
#define STAGE_SUBMGR_HEAP_NORMAL      0x5dc00
#define STAGE_SUBMGR_ALLOC_SIZE       32u
#define STAGE_EVENT_TRACK_FLAG_INIT   1u
#define STAGE_RANK_TABLE_COUNT        5
#define STAGE_RANK_TABLE_LAST         4
#define STAGE_COORD_FLAG_MASK         0xc0

#define FX_ANIM_CLEAR_WORDS           7
#define FX_VIEW_DIRTY_MASK            0xa4u
#define FX_OBJ_A_ALLOC_SIZE           0x108
#define FX_OBJ_B_ALLOC_SIZE           0x19c
#define FX_SPAWN_ALLOC_SIZE           284u
#define FX_SPAWN_DEFAULT_MODE         8u
#define FX_REQ_TRAIL_COUNT            5
#define ITEM_INVENTORY_COUNT          80
#define ITEM_PACK_ATTR_MASK           0x3fc000
#define ITEM_PACK_ATTR_SHIFT          14
#define ITEM_CAT_DEFAULT              9
#define ITEM_CAT_MELEE                2
#define ITEM_CAT_TECH                 0

/* =========================================================================
 * Struct Layouts: Stage Objects, Area Flags & Scene Collision
 * ========================================================================= */
typedef struct StageObjChildData {
    u8 _pad00[0x16];          /* +0x00..+0x15 */
    u8 sub_id;                /* +0x16 */
} StageObjChildData;

typedef struct StageObjExt {
    void *vtable;             /* +0x00 */
    StageObjChildData *child_data; /* +0x04 */
    u32 _unk08;               /* +0x08 */
    void *col_pair;           /* +0x0c */
    void *move_child;         /* +0x10 */
} StageObjExt;

typedef struct AreaFlagTableExt {
    void *buffer;             /* +0x00 */
    u32 row_count;            /* +0x04 */
} AreaFlagTableExt;

typedef struct StageScriptState {
    u32 phase;                /* +0x00 */
    u32 active;               /* +0x04 */
    u32 _unk08;               /* +0x08 */
    u32 flag_a;               /* +0x0c */
    u32 flag_b;               /* +0x10 */
    u32 timer;                /* +0x14 */
    u32 _pad18[6];            /* +0x18..+0x2f */
    u32 step_counter;         /* +0x30 */
} StageScriptState;

typedef struct StageTriggerEntry {
    u32 _unk00;               /* +0x00 */
    u16 group_id;             /* +0x04 */
    u16 _pad06;               /* +0x06 */
    u32 _unk08;               /* +0x08 */
    u32 slots[4];             /* +0x0c..+0x1b */
} StageTriggerEntry;

typedef struct StageFlagNode {
    u32 area_coord;           /* +0x00 */
    u32 tag_id;               /* +0x04 */
    u32 state_a;              /* +0x08 */
    u32 state_b;              /* +0x0c */
} StageFlagNode;

typedef struct StageFlagMgr {
    StageFlagNode nodes[5];   /* +0x00..+0x4f */
    u32 active_count;         /* +0x50 */
} StageFlagMgr;

typedef struct StageColMatTable {
    u32 _unk00[2];            /* +0x00..+0x07 */
    u16 mat_ids[3];           /* +0x08..+0x0d */
} StageColMatTable;

typedef struct SceneColHolder {
    void *land_model;         /* +0x00 */
    void *collider_mgr;       /* +0x04 */
} SceneColHolder;

typedef struct StageEntityNode {
    u32 _pad00[4];            /* +0x00..+0x0f */
    void *sub_handler;        /* +0x10 */
} StageEntityNode;

/* =========================================================================
 * Struct Layouts: Player / Character Actor Stats & Action State
 * ========================================================================= */
typedef struct PlayerAnimTable {
    u16 header[2];            /* +0x00..+0x03 */
    u16 entries[22];          /* +0x04..+0x2f */
} PlayerAnimTable;

typedef struct PlayerStatusRecord {
    u8 status_type;           /* +0x00 */
    u8 status_level;          /* +0x01 */
    u8 _pad02[2];             /* +0x02..+0x03 */
    s32 duration;             /* +0x04 */
    u32 reserved[4];          /* +0x08..+0x17 */
} PlayerStatusRecord;

typedef struct PlayerJointMtx {
    u32 words[12];            /* +0x00..+0x2f */
} PlayerJointMtx;

typedef struct PlayerJointAux {
    u32 words[9];             /* +0x00..+0x23 */
} PlayerJointAux;

typedef struct PlayerActorExt {
    u8 _pad00[0x44];          /* +0x00..+0x43 */
    s8 class_mode;            /* +0x44 */
    u8 _pad45[0x17];          /* +0x45..+0x5b */
    u16 max_hp;               /* +0x5c */
    u16 max_pp;               /* +0x5e */
    u8 _pad60[0x1b];          /* +0x60..+0x7a */
    u8 net_anim_slots[11];    /* +0x7b..+0x85 */
    u16 pitch_angle;          /* +0x86 */
    u8 _pad88[0x04];          /* +0x88..+0x8b */
    void *model_ctrl;         /* +0x8c */
    PlayerAnimTable *anim_table; /* +0x90 */
    u8 _pad94[0x3c];          /* +0x94..+0xcf */
    s32 curr_anim_idx;        /* +0xd0 */
    u8 _padd4[0x14];          /* +0xd4..+0xe7 */
    u32 anim_state;           /* +0xe8 */
    u8 _padec[0x0c];          /* +0xec..+0xf7 */
    u32 flags;                /* +0xf8 */
    u32 player_id;            /* +0xfc */
    u8 _pad100[0x4e];         /* +0x100..+0x14d */
    u16 curr_hp;              /* +0x14e */
    u16 curr_pp;              /* +0x150 */
    u8 _pad152[0x06];         /* +0x152..+0x157 */
    u8 status_timers[0x29];   /* +0x158..+0x180 */
    u8 tech_index;            /* +0x181 */
    u8 _pad182[0x02];         /* +0x182..+0x183 */
    u32 tech_group_word;      /* +0x184 */
    u8 _pad188[0x30];         /* +0x188..+0x1b7 */
    void *effect_slots[3];    /* +0x1b8..+0x1c3 */
    u8 _pad1c4[0x0c];         /* +0x1c4..+0x1cf */
    void *ui_widget;          /* +0x1d0 */
    s32 party_slot_ids[4];    /* +0x1d4..+0x1e3 */
    u8 _pad1e4[0x18];         /* +0x1e4..+0x1fb */
    u8 has_target_lock;       /* +0x1fc */
    u8 _pad1fd[0x0b];         /* +0x1fd..+0x207 */
    u32 cast_active;          /* +0x208 */
    u32 cast_step;            /* +0x20c */
    u32 cast_scale;           /* +0x210 */
    u32 cast_timer;           /* +0x214 */
    u8 _pad218[0x28];         /* +0x218..+0x23f */
    u32 action_state;         /* +0x240 */
    u8 _pad244[0x08];         /* +0x244..+0x24b */
    u8 net_sync_ctx[4];       /* +0x24c..+0x24f */
    u32 aux_flags;            /* +0x250 */
    u8 _pad254[0x04];         /* +0x254..+0x257 */
    s8 combo_bytes[4];        /* +0x258..+0x25b */
    u8 _pad25c[0x10];         /* +0x25c..+0x26b */
    volatile u32 tick_count;  /* +0x26c */
    u8 _pad270[0x10];         /* +0x270..+0x27f */
    u32 combo_limits[3];      /* +0x280..+0x28b */
    u8 _pad28c[0x864];        /* +0x28c..+0xaef */
    VecFx32 anchor_pos;       /* +0xaf0..+0xafb */
    u32 anchor_id;            /* +0xafc */
    u32 anchor_flags;         /* +0xb00 */
    u8 _padb04[0x314];        /* +0xb04..+0xe17 */
    u32 event_handle;         /* +0xe18 */
    u8 _pade1c[0x08];         /* +0xe1c..+0xe23 */
    s32 ready_flag;           /* +0xe24 */
} PlayerActorExt;

typedef struct PlayerAngleView {
    u8 _pad00[0x82];          /* +0x00..+0x81 */
    u16 yaw_angle;            /* +0x82 */
    u16 _pad84;               /* +0x84 */
    u16 pitch_angle;          /* +0x86 */
} PlayerAngleView;

/* =========================================================================
 * Struct Layouts: Cutscene / Stage Event Timeline & Camera Tracks
 * ========================================================================= */
typedef struct StageTableRow {
    u32 fields[3];            /* +0x00..+0x0b (12 bytes) */
} StageTableRow;

typedef struct StageTableBucket {
    StageTableRow *rows;      /* +0x00 */
    u32 _unk04;               /* +0x04 */
} StageTableBucket;

typedef struct StageTableSlot {
    StageTableBucket *bucket; /* +0x00 */
    u32 _unk04;               /* +0x04 */
} StageTableSlot;

typedef struct StageTableSet {
    u32 _unk00;               /* +0x00 */
    u32 *lookup_list;         /* +0x04 */
    u32 _unk08;               /* +0x08 */
    StageTableSlot contexts[1]; /* +0x0c (stride 8) */
} StageTableSet;

typedef struct StageSubMgrExt {
    u8 _pad00[0x14];          /* +0x00..+0x13 */
    void *heap_ctrl;          /* +0x14 */
    void *array_buf;          /* +0x18 */
    u32 array_count;          /* +0x1c */
    StageTableSet *tables;    /* +0x20 */
    u32 msg_bank_id;          /* +0x24 */
} StageSubMgrExt;

typedef struct StageTrackNode {
    s32 x;                    /* +0x00 */
    s32 y;                    /* +0x04 */
    s32 z;                    /* +0x08 */
    u16 angle;                /* +0x0c */
    u16 _pad0e;               /* +0x0e */
    u32 flags;                /* +0x10 */
} StageTrackNode;             /* 0x14 (20) bytes */

typedef struct StageTrackGroup {
    StageTrackNode primary;   /* +0x00..+0x13 */
    StageTrackNode mid[4];    /* +0x14..+0x63 */
    StageTrackNode tail;      /* +0x64..+0x77 */
    u32 state;                /* +0x78 */
    u8 _pad7c[0x06];          /* +0x7c..+0x81 */
    u16 yaw;                  /* +0x82 */
} StageTrackGroup;

typedef struct StageTrackPosView {
    u8 _pad00[0x6c];          /* +0x00..+0x6b */
    s32 pos_x;                /* +0x6c */
    s32 pos_y;                /* +0x70 */
    s32 pos_z;                /* +0x74 */
} StageTrackPosView;

typedef struct StageTrackState5 {
    u32 slot_a;               /* +0x00 */
    u32 slot_b;               /* +0x04 */
    u32 flags_c;              /* +0x08 */
    u32 slot_d;               /* +0x0c */
    u32 flags_e;              /* +0x10 */
} StageTrackState5;

typedef struct EventKindDesc {
    u32 _unk00;               /* +0x00 */
    s32 stage_count;          /* +0x04 */
    u32 _unk08;               /* +0x08 */
    s32 sub_count;            /* +0x0c */
} EventKindDesc;              /* 0x10 (16) bytes */

typedef struct EventDataSet {
    u8 _pad00[0x28];          /* +0x00..+0x27 */
    EventKindDesc *kinds;     /* +0x28 */
} EventDataSet;

typedef struct EventSubChannel {
    s32 active;               /* +0x00 */
    u32 _unk04[4];            /* +0x04..+0x13 */
} EventSubChannel;            /* 0x14 (20) bytes */

typedef struct EventTrackSlot {
    EventKindDesc *kind_desc; /* +0x00 */
    s32 kind_id;              /* +0x04 */
    s32 actor_slot;           /* +0x08 */
    s32 stage_idx;            /* +0x0c */
    s32 duration;             /* +0x10 */
    u32 _unk14;               /* +0x14 */
    u32 _unk18;               /* +0x18 */
    s32 frame_step;           /* +0x1c */
    s32 paused;               /* +0x20 */
    u8 _pad24[0x10];          /* +0x24..+0x33 */
    EventSubChannel channels[10]; /* +0x34..+0xfb */
    u32 _padfc[2];            /* +0xfc..+0x103 */
    s32 speed_val;            /* +0x104 */
    u32 extra_arg;            /* +0x108 */
    u32 _unk10c;              /* +0x10c */
    u32 event_bits;           /* +0x110 */
    u32 ctrl_flags;           /* +0x114 */
} EventTrackSlot;             /* 0x118 (280) bytes */

typedef struct EventModelSlot {
    void *model3d;            /* +0x00 */
    u8 _pad04[0x6c];          /* +0x04..+0x6f */
} EventModelSlot;             /* 0x70 (112) bytes */

typedef struct StageEventCtrl {
    u8 _pad00[0x14];          /* +0x00..+0x13 */
    EventDataSet *event_data; /* +0x14 */
    u8 _pad18[0x80];          /* +0x18..+0x97 */
    EventModelSlot *models;   /* +0x98 */
    u8 _pad9c[0x1c];          /* +0x9c..+0xb7 */
    EventTrackSlot *tracks;   /* +0xb8 */
    s32 track_count;          /* +0xbc */
} StageEventCtrl;

typedef struct StageCoordClip {
    s16 coord_x;              /* +0x00 */
    s16 coord_y;              /* +0x02 */
    s16 _unk04[2];            /* +0x04..+0x07 */
    s16 flags;                /* +0x08 */
} StageCoordClip;

/* =========================================================================
 * Struct Layouts: Effect, Battle-Object, Weapon & Item Record Helpers
 * ========================================================================= */
typedef struct FxAnimSlotCtrl {
    u32 fields[9];            /* +0x00..+0x23 */
    s32 speed;                /* +0x24 */
} FxAnimSlotCtrl;

typedef struct TechColliderPayload {
    u32 words[8];             /* 32 bytes */
} TechColliderPayload;

typedef struct TechColliderDesc {
    u32 header;               /* +0x00 */
    TechColliderPayload body; /* +0x04..+0x23 */
} TechColliderDesc;

typedef struct TechModelHandle {
    u8 _pad00[0x1c];          /* +0x00..+0x1b */
    s32 render_handle;        /* +0x1c */
} TechModelHandle;

typedef struct TechSpawnSource {
    u8 _pad00[0x54];          /* +0x00..+0x53 */
    s32 tech_id;              /* +0x54 */
} TechSpawnSource;

typedef union TechSpawnReq {
    u32 words[25];
    u16 halfs[50];
} TechSpawnReq;

typedef struct FxHeadingCtx {
    u8 _pad00[0x08];          /* +0x00..+0x07 */
    s16 angle_x;              /* +0x08 */
    s16 angle_y;              /* +0x0a */
    s16 target_x;             /* +0x0c */
    s16 target_y;             /* +0x0e */
    u8 _pad10[0x34];          /* +0x10..+0x43 */
    s32 offset_x;             /* +0x44 */
    s32 offset_y;             /* +0x48 */
    s32 offset_z;             /* +0x4c */
} FxHeadingCtx;

typedef struct FxReqTrail {
    u16 values[5];            /* 10 bytes */
} FxReqTrail;

typedef struct FxReqPrefix {
    u16 kind;                 /* +0x00 */
    u16 flags;                /* +0x02 */
    FxReqTrail trail;         /* +0x04..+0x0d */
} FxReqPrefix;

typedef struct VecFx2D {
    fx32 x;                   /* +0x00 */
    fx32 y;                   /* +0x04 */
} VecFx2D;

typedef void (*VirtualDtorFn)(void *);

typedef struct VirtualDestroyable {
    VirtualDtorFn *vtable;    /* +0x00 */
} VirtualDestroyable;

typedef struct ItemKey4 {
    u8 bytes[4];              /* +0x00..+0x03 */
} ItemKey4;

typedef struct ItemRecord16 {
    ItemKey4 key;             /* +0x00..+0x03 */
    s32 attr_word;            /* +0x04 */
    s32 extra_a;              /* +0x08 */
    s32 extra_b;              /* +0x0c */
} ItemRecord16;

typedef struct ItemGrantPacket {
    u32 word0;                /* +0x00 */
    u32 word1;                /* +0x04 */
    u32 word2;                /* +0x08 */
    u32 word3;                /* +0x0c */
} ItemGrantPacket;

typedef struct SaveMgrBagView {
    u8 _pad00[0x10];          /* +0x00..+0x0f */
    u8 inventory_bag[4];      /* +0x10 */
} SaveMgrBagView;

typedef struct StageZoneTriggerReq {
    u8 _pad00[0x08];          /* +0x00..+0x07 */
    s8 kind;                  /* +0x08 */
    u8 _pad09;                /* +0x09 */
    u16 trig_arg;             /* +0x0a */
    u32 pos_x;                /* +0x0c */
    u32 pos_z;                /* +0x10 */
    u8 area_coord[4];         /* +0x14 */
} StageZoneTriggerReq;

typedef struct TechBankSyncReq {
    u8 _pad00;                /* +0x00 */
    s8 sender_slot;           /* +0x01 */
    u8 _pad02[2];             /* +0x02..+0x03 */
    u32 target_slot;          /* +0x04 */
    u8 bank_src[0x14];        /* +0x08..+0x1b */
    u8 bank_meta[4];          /* +0x1c */
} TechBankSyncReq;

/* =========================================================================
 * Exact Global Symbol Bridges
 * ========================================================================= */
#define g_StageScriptMgr       DAT_02108c58
#define g_StageAreaMgr         DAT_02108c64
#define g_StageFlagMgr         DAT_02108c68
#define g_StageResMgr          DAT_02108c84
#define g_SceneColMgr          DAT_02108cf0
#define g_PartyActorMgrExt     DAT_02108cf4
#define g_PlayerSlotMapBuf     DAT_02108d00
#define g_LocalPlayerActor     DAT_02108d04
#define g_EmptyMsgFallback     DAT_020ed438
#define g_StageRankScaleTable  data_020ed46c
#define g_StageRankLimitTable  G_020ED494
#define g_FxViewMtxBuf         DAT_021057d8
#define g_FxRenderStateWords   data_0210579c

extern StageScriptState *DAT_02108c58;
extern void *DAT_02108c64;
extern void *DAT_02108c68;
extern void *DAT_02108c84;
extern SceneColHolder *DAT_02108cf0;
extern void *DAT_02108cf4;
extern s8 DAT_02108d00[];
extern PlayerActorExt *DAT_02108d04;
extern s32 DAT_020ed438;
extern u32 data_020ed46c[];
extern u32 G_020ED494[];
extern u8 DAT_021057d8[];
extern u32 data_0210579c[];

/* =========================================================================
 * External Callee Bridges & Prototypes
 * ========================================================================= */
#define StageExt_NewArray             FUN_0200c2dc
#define StageExt_SetGroundZone        FUN_0201d37c
#define StageExt_AreaFlagReset        FUN_02030918
#define StageExt_ScriptAdvance        FUN_02031498
#define StageExt_ScriptCommit         FUN_020314c4
#define StageExt_AreaGetCurrentKey    FUN_02032dfc
#define StageExt_ResAttachAnimA       FUN_02033e50
#define StageExt_VecFx32Assign        FUN_02034680
#define StageExt_AreaCamBaseRelease   FUN_020346f4
#define StageExt_ColPairApplyXform    FUN_02034948
#define StageExt_ColliderMgrDtor      FUN_020350b0
#define StageExt_CoordClipReset       FUN_020360cc
#define StageExt_SubHandlerInvoke     FUN_020378a4
#define StageExt_LandModelRelease     FUN_02037a84
#define StageExt_PlayerSetMotionMode  FUN_02038320
#define StageExt_PlayerIsDead         FUN_0203ae60
#define StageExt_PlayerUpdateMotion   FUN_0203ae74
#define StageExt_PlayerIsActiveState  FUN_0203aecc
#define StageExt_PlayerIsCasting      FUN_0203b3e4
#define StageExt_PlayerPlaySoundAtPos FUN_0203b8a0
#define StageExt_SubMgrCleanup        FUN_020402a4
#define StageExt_TrackNodeZero        FUN_020405c8
#define StageExt_EventSlotClear       FUN_02040ac4
#define StageExt_EventSlotUnbind      FUN_02040b8c
#define StageExt_ModelGetAnimLength   FUN_020424b4
#define StageExt_ModelGetJointMtx     FUN_0204260c
#define StageExt_ColShapeSetDesc      FUN_02044c08
#define StageExt_ColShapeDisable      FUN_02044d70
#define StageExt_TechReqSetupRes      FUN_020456bc
#define StageExt_ItemKeyEquals        FUN_020458f8
#define StageExt_TechReqInitFromSrc   FUN_02046d00
#define StageExt_PlayerReleaseFx      FUN_020472bc
#define StageExt_TechReqSetupParams   FUN_020472cc
#define StageExt_TechAuraUpdate       FUN_020476ac
#define StageExt_FxObjACtor           FUN_02048e58
#define StageExt_FxObjAInit           FUN_02048ed4
#define StageExt_TechSpawnObjCtor     FUN_02048fb4
#define StageExt_TechSpawnObjInit     FUN_02049098
#define StageExt_FxObjBCtor           FUN_0204960c
#define StageExt_FxObjBInit           FUN_0204972c
#define StageExt_AuraFxBaseDtor       FUN_0204b130
#define StageExt_FxEmitterCreate      FUN_0204c274
#define StageExt_ItemMatchesSubtype   FUN_0204ca4c
#define StageExt_ItemDescBuildGrant   FUN_0204e994
#define StageExt_AreaKeyIsField       FUN_0206d428
#define StageExt_AreaKeyIsReturn      FUN_0206d45c
#define StageExt_PartyActorGrantItem  FUN_020703e8
#define StageExt_NetGetLocalSlot      FUN_02073198
#define StageExt_PartySlotIsValid     FUN_020781c8
#define StageExt_TechSlotCopyBank     FUN_0207a378
#define StageExt_AreaCoordCtor        FUN_0207f3fc
#define StageExt_AreaCoordIsValid     FUN_0207f4b4
#define StageExt_StatusClearAilment   FUN_0207f51c
#define StageExt_StatusGetAilment     FUN_0207f770
#define StageExt_StatusExportState    FUN_0207f934
#define StageExt_StatusImportState    FUN_0207f960
#define StageExt_ItemGetGeneralParam  FUN_02084638
#define StageExt_PartyValidateSlot    FUN_020854f8
#define StageExt_PartyGetMemberActor  FUN_0208555c
#define StageExt_PartyGetSlotById     FUN_02085880
#define StageExt_SaveMgrGetInstance   FUN_02086e3c
#define StageExt_NetSendAction27      FUN_0208da98
#define StageExt_MsgMgrGetEntry       FUN_0208efa8
#define StageExt_MsgMgrGetInstance    FUN_0208f068
#define StageExt_PlayerStopAndIdle    FUN_020946a0
#define StageExt_PlayerEndEvent       FUN_020949e4
#define StageExt_FieldTimerMarkDirty  FUN_020a8fac
#define StageExt_InventoryGetSlot     FUN_020b00ac
#define StageExt_UiWidgetRelease      FUN_020b0a44
#define StageExt_ZoneMgrMarkPending   FUN_020b3e78
#define StageExt_ZoneMgrCommit        FUN_020b46f8
#define StageExt_ZoneMgrDispatchTrig  FUN_020b47c8
#define StageExt_HeapCtrlCtor         FUN_020c133c
#define StageExt_ScreenFadeSnapWhite  FUN_020c3064

extern void *FUN_0200c2dc(u32 size, s32 align, s32 a2, s32 a3, s32 a4);
extern void FUN_0201d37c(s32 handle, u32 value);
extern void FUN_02030918(AreaFlagTableExt *table);
extern void FUN_02031498(StageScriptState *script);
extern void FUN_020314c4(StageScriptState *script);
extern void FUN_02032dfc(u32 *out_key, void *area_mgr);
extern void FUN_02033e50(void *res_mgr, void *model_ctrl, u32 anim_id);
extern void FUN_02034680(VecFx32 *dst, const VecFx32 *src);
extern void FUN_020346f4(void *cam_base);
extern void FUN_02034948(void *col_pair, void *arg);
extern void FUN_020350b0(void *collider_mgr);
extern void FUN_020360cc(StageCoordClip *clip);
extern void FUN_02037a84(void *land_model);
extern void FUN_02038320(PlayerActorExt *actor, s32 mode);
extern s32 FUN_0203ae60(PlayerActorExt *actor);
extern void FUN_0203ae74(PlayerActorExt *actor);
extern s32 FUN_0203aecc(PlayerActorExt *actor);
extern s32 FUN_0203b3e4(PlayerActorExt *actor);
extern s32 FUN_0203b8a0(PlayerActorExt *actor, void *sound_id, VecFx32 *pos, void *arg);
extern void FUN_020402a4(StageSubMgrExt *sub_mgr);
extern void FUN_020405c8(StageTrackNode *node);
extern void FUN_02040ac4(EventTrackSlot *slot);
extern void FUN_02040b8c(StageEventCtrl *ctrl, EventTrackSlot *slot);
extern s32 FUN_020424b4(void *model3d, s32 slot_idx);
extern s32 FUN_0204260c(void *model_ctrl, s32 joint_idx, PlayerJointMtx *out_mtx, PlayerJointAux *out_aux);
extern void FUN_02044c08(void *child, void *desc, s32 force_flag);
extern void FUN_020456bc(TechSpawnReq *req, s32 tech_id);
extern s32 FUN_020458f8(ItemKey4 *lhs, ItemKey4 *rhs);
extern void FUN_02046d00(TechSpawnReq *req, TechSpawnSource *src);
extern void FUN_020472bc(void *fx_handle);
extern void FUN_020472cc(TechSpawnReq *req, s32 tech_id);
extern s32 FUN_020476ac(void *aura_obj);
extern u32 *FUN_02048e58(u32 *fx_obj);
extern s32 FUN_02048ed4(u32 *fx_obj, s32 param_a, s32 param_b);
extern void *FUN_02048fb4(void *spawn_obj);
extern void FUN_02049098(void *spawn_obj, TechSpawnReq *req, s32 mode);
extern u32 *FUN_0204960c(u32 *fx_obj);
extern s32 FUN_0204972c(u32 *fx_obj, s32 param_a, s32 param_b);
extern void FUN_0204b130(void *aura_base);
extern void *FUN_0204c274(void *desc, void *owner, void *param);
extern void FUN_0204e994(ItemGrantPacket *out_pkt, u32 item_val, s32 count);
extern s32 FUN_0206d428(u32 *area_key);
extern s32 FUN_0206d45c(u32 *area_key);
extern s32 FUN_020703e8(void *actor, ItemGrantPacket *pkt, s32 mode);
extern s32 FUN_02073198(void);
extern s32 FUN_020781c8(s32 slot_idx);
extern void FUN_0207a378(u32 target_slot, u8 *bank_src, u8 *bank_meta);
extern void FUN_0207f3fc(StageFlagNode *node);
extern s32 FUN_0207f4b4(u8 *area_coord);
extern void FUN_0207f51c(u8 *status_timers);
extern s32 FUN_0207f770(u8 *status_timers);
extern void FUN_0207f934(u8 *status_timers, PlayerStatusRecord *out_rec);
extern void FUN_0207f960(u8 *status_timers, PlayerStatusRecord *in_rec);
extern void FUN_02084638(ItemKey4 *key);
extern s32 FUN_020854f8(s32 local_slot);
extern void *FUN_0208555c(s32 member_id);
extern s32 FUN_02085880(u32 player_id);
extern SaveMgrBagView *FUN_02086e3c(void);
extern void FUN_0208da98(u8 *net_sync_ctx, u32 player_id);
extern void *FUN_0208efa8(void *msg_mgr, u32 bank_id, s32 flags, void *entry_id);
extern void *FUN_0208f068(void);
extern void FUN_020946a0(PlayerActorExt *actor);
extern void FUN_020949e4(PlayerActorExt *actor, u32 event_handle);
extern void FUN_020a8fac(void);
extern ItemRecord16 *FUN_020b00ac(u8 *bag, s32 slot_idx);
extern void FUN_020b0a44(void *ui_widget);
extern void FUN_020b3e78(void);
extern void FUN_020b46f8(void);
extern void FUN_020b47c8(s32 kind, u32 param, u32 *pos_vec, u8 *area_coord);
extern void *FUN_020c133c(void *heap_ctrl, s32 heap_size);
extern void FUN_020c3064(s32 mode);

/* Unprototyped C-only callees preserving caller r1 register */
#ifndef __cplusplus
extern int FUN_02044d70();
extern int FUN_020378a4();
#else
extern int FUN_0204ca4c(BattleItemKeyCpp item, int subtype);
#endif

/* =========================================================================
 * Batch 9A Function Bridges (120 ARM9 Thumb Functions: 0x020304b8..0x0204fef0)
 * ========================================================================= */

/* Subsystem 1: Stage Objects, Area Flags & Scene Collision (17 functions) */
#define StageObj_ForwardChildDesc     FUN_020304b8
#define StageObj_DisableMoveChild     FUN_020304d8
#define StageObj_GetMappedSubId       FUN_0203068c
#define StageObj_ApplyColPairXform    FUN_020306cc
#define AreaFlagTable_Allocate        FUN_020308d4
#define StageScript_ActivatePhase     FUN_020313e0
#define StageTrigger_ClearSlot        FUN_02033158
#define StageFlagNode_Init            FUN_02033290
#define StageFlagMgr_InitAll          FUN_020332a8
#define StageScript_IsBelowWaitLimit  FUN_02033704
#define StageColMat_GetId             FUN_020348d0
#define SceneColMgr_GetColliderMgr    FUN_02034b78
#define SceneColHolder_ReleaseAll     FUN_02034cdc
#define PartyActorMgr_DestroyGlobal   FUN_02035250
#define PartyActorMgr_SetSlot         FUN_0203526c
#define StageEntity_InvokeSubHandler  FUN_020357f4
#define StageObj_DefaultZeroQuery     FUN_0203773c

/* Subsystem 2: Player Actor Stats, Action Flags & Tech State (32 functions) */
#define PlayerActor_PlayTableAnim     FUN_0203865c
#define PlayerActor_IsSubHidden       FUN_020390d4
#define PlayerActor_GetAilmentType    FUN_0203a580
#define PlayerActor_CanStartAction    FUN_0203ae28
#define PlayerActor_GetStanceCode     FUN_0203aee0
#define PlayerActor_GetTechSlotId     FUN_0203b7e0
#define PlayerActor_BuildSlotMap      FUN_0203b844
#define PlayerActor_PlayHandSound     FUN_0203b8ec
#define PlayerActor_ApplyStatusEffect FUN_0203b958
#define PlayerActor_HasTargetLock     FUN_0203bea0
#define PlayerActor_SetNetAnimSlot    FUN_0203bf20
#define PlayerActor_IsActiveMember    FUN_0203bf48
#define PlayerActor_IsHpFull          FUN_0203bf84
#define PlayerActor_IsPpFull          FUN_0203bf9c
#define PlayerActor_CancelEffects     FUN_0203bfb4
#define PlayerActor_GetCastActive     FUN_0203c154
#define PlayerActor_SetCastActive     FUN_0203c170
#define PlayerActor_ResetCastState    FUN_0203c17c
#define PlayerActor_SetPitchAngle     FUN_0203cfc4
#define PlayerActor_SetYawAngle       FUN_0203cfcc
#define LocalPlayer_IsBusyOrAltClass  FUN_0203d02c
#define PlayerActor_SendNetAction     FUN_0203d1ec
#define PlayerActor_HasAnchor         FUN_0203d34c
#define PlayerActor_GetAnchorPos      FUN_0203d364
#define PlayerActor_GetYawAngle       FUN_0203d440
#define PlayerActor_ClearAnchor       FUN_0203d7a4
#define PlayerActor_ResetComboState   FUN_0203df7c
#define PlayerActor_FinishSpecialEvt  FUN_0203e418
#define PlayerActor_StepTickCounter   FUN_0203e4c4
#define PlayerActor_MarkReady         FUN_0203e530
#define PlayerActor_ClearSubAuxFlags  FUN_0203e53c
#define PlayerActor_AbortCastEffects  FUN_0203e55c

/* Subsystem 3: Cutscene / Event Timeline & Stage Tracks (24 functions) */
#define StageTable_GetContextRow      FUN_02040204
#define StageTable_GetLookupEntry     FUN_02040218
#define StageSubMgr_InitAreaHeap      FUN_0204022c
#define StageSubMgr_FreeArrayBuf      FUN_0204030c
#define StageSubMgr_LookupMsgEntry    FUN_02040340
#define StageTrackGroup_InitNodes     FUN_020403a0
#define StageTrackNode_ZeroPos        FUN_0204059c
#define StageTrack_SetPos             FUN_020405f8
#define StageTrackGroup_SetYaw        FUN_020407b0
#define AreaCamNodeA_Dtor             FUN_02040a14
#define AreaCamNodeA_Delete           FUN_02040a20
#define AreaCamNodeB_Dtor             FUN_02040a34
#define StageTrackState_Reset         FUN_02040b30
#define StageEvent_StartTrack         FUN_02040c0c
#define StageEvent_FindTrackByActor   FUN_02040ca8
#define StageEvent_TestTrackBit       FUN_02040ce8
#define StageEvent_ClearTrackBit      FUN_02040d0c
#define StageEvent_IsTrackEmpty       FUN_02040d2c
#define StageEvent_IsTrackEnding      FUN_02040d44
#define StageEvent_IsFrameInStep      FUN_02040da8
#define StageEvent_IsTrackComplete    FUN_02041474
#define StageRank_GetScaleValue       FUN_02043a24
#define StageRank_GetLimitValue       FUN_02043a40
#define StageCoordClip_ClampAndReset  FUN_02043a5c

/* Subsystem 4: Effect, Battle-Object, Weapon & Item Record Helpers (47 functions) */
#define FxVec3_CopyWords              FUN_020467d8
#define FxAnim_IdentityValue          FUN_02046828
#define FxAnim_ClearStateWords        FUN_0204682c
#define FxAnimSlot_SetSpeed           FUN_02046bdc
#define TechFxNodeA_Dtor              FUN_02047414
#define TechFxNodeA_Delete            FUN_02047420
#define TechFxNodeB_Dtor              FUN_02047434
#define TechFxNodeC_Dtor              FUN_02047518
#define TechFxNodeC_Delete            FUN_02047524
#define TechAuraNodeA_Dtor            FUN_02047664
#define TechAuraNodeA_Delete          FUN_02047670
#define TechAuraNodeB_Dtor            FUN_02047684
#define TechCollider_CopyDesc         FUN_02047798
#define FxRender_SetViewMatrix        FUN_02047fec
#define AuraFxNodeA_Dtor              FUN_02048694
#define AuraFxNodeA_Delete            FUN_020486a0
#define TechModel_ApplyGroundZone     FUN_020487c8
#define AuraFxNodeB_Dtor              FUN_02048930
#define AuraFxNodeB_Delete            FUN_0204893c
#define FxObjA_Create                 FUN_02048e2c
#define TechSpawnObj_CreateFromSrc    FUN_02048f5c
#define TechAura_ForwardUpdate        FUN_02049130
#define FxObjB_Create                 FUN_020495e0
#define AuraFxNodeC_Dtor              FUN_0204a064
#define AuraFxNodeC_Delete            FUN_0204a070
#define AuraFxNodeD_Dtor              FUN_0204a32c
#define AuraFxNodeD_Delete            FUN_0204a338
#define AuraFxNodeE_Dtor              FUN_0204a418
#define AuraFxNodeE_Delete            FUN_0204a424
#define FxEmitter_ForwardCreate       FUN_0204a618
#define FxHeading_GetAngles           FUN_0204a9ac
#define FxHeading_GetTargets          FUN_0204a9bc
#define FxHeading_SetOffset           FUN_0204ac1c
#define FxReq_CopyPrefixStruct        FUN_0204b050
#define FxReq_CopyPrefixLoop          FUN_0204b268
#define BattleItem_GetCategory        FUN_0204c7e4
#define FxVec2D_Length                FUN_0204d480
#define VirtualObj_DestroySlot1       FUN_0204d6b4
#define Inventory_FindLastMatching    FUN_0204ea00
#define PartyActor_GrantItemByVal     FUN_0204ec80
#define PartyActor_LookupGeneralItem  FUN_0204ede0
#define StageZone_FlushAllPending     FUN_0204f288
#define StageZone_CommitPending       FUN_0204f3a4
#define ZoneEventNode_Delete          FUN_0204f3c8
#define StageZone_DispatchTrigger     FUN_0204f7dc
#define TechBank_SyncIfEligible       FUN_0204f814
#define StageVec3_CopyWords           FUN_0204fef0

/* Cross-references among Batch 9A functions */
extern StageFlagNode *FUN_02033290(StageFlagNode *node);
extern s32 FUN_0203d34c(PlayerActorExt *actor);
extern EventTrackSlot *FUN_02040ca8(const StageEventCtrl *ctrl, u32 actor_slot);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_STAGE_EXT_H */
