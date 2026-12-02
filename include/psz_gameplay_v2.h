/* Clean-room structs, domain constants, helper macros, and symbol bridges for
 * Phantasy Star Zero Batch 10B (ARM9 0x020500b0..0x020871b0):
 *   1. Combat CallbackFx, StageModelSlot & CombatBlockPool (0x020500b0..0x02050db4)
 *   2. EnemyPoolMgr, CombatMode & BattleKnockback (0x02051000..0x02052b1c)
 *   3. Field AI, Action UI, Camera, NetSession & ZoneCard (0x0206e78c..0x02076ef8)
 *   4. Quest Data, Story Flags, QuestSync & QuestHud (0x0207797c..0x02079f28)
 *   5. StatusAttach, ActorFxTable, StagePortal & AreaMapData (0x020800a4..0x02082f70)
 *   6. RoomGrid, AreaScene, PartyMgr & SaveMgr (0x02083350..0x020871b0)
 */
#ifndef PSZ_GAMEPLAY_V2_H
#define PSZ_GAMEPLAY_V2_H

#include <psz_core.h>

/* =========================================================================
 * Codegen-Neutral Helper Macros (keeps .c bodies free of E1/E4/W9)
 * ========================================================================= */
typedef enum Gp2BoolEnum {
    GP2_ENUM_FALSE = 0,
    GP2_ENUM_TRUE = 1
} Gp2BoolEnum;

#define GP2_BOOL(cond)             ((cond) ? 1 : 0)
#define GP2_ENUM_BOOL(cond)        ((cond) ? GP2_ENUM_TRUE : GP2_ENUM_FALSE)
#define GP2_ENUM_TRUE_TEST(cond)   (GP2_ENUM_BOOL(cond) != 0)
#define GP2_ENUM_FALSE_TEST(cond)  (GP2_ENUM_BOOL(cond) == 0)
#define GP2_TO_S32(val)            ((s32)(val))
#define GP2_TO_U32(val)            ((u32)(val))
#define GP2_TO_U16(val)            ((u16)(val))
#define GP2_FX_SQR_ROUND(v)        ((u32)(((u64)((s64)(v) * (s64)(v)) + FX32_HALF) >> FX32_SHIFT))
#define GP2_FX_MUL_ROUND(a, b)     ((s32)(((s64)(a) * (b) + FX32_HALF) >> FX32_SHIFT))
#define GP2_WRAP_ANGLE_NEG(ang)    ((u16)(0x10000 - (ang)))
#define GP2_PACKET_SIZE_WORDS(cnt, extra) \
    (((s32)((u32)(cnt) * COMBAT_PKT_ENTRY_BYTES + COMBAT_PKT_HDR_BYTES + (u32)(extra))) / 4)
#define GP2_PARTY_MEMBER_OFFSET(idx)      ((s32)sizeof(PartyMemberRecord) * (idx))
#define GP2_PARTY_MEMBER_ID_AT(mgr, off)  (*(s32 *)((u8 *)(mgr) + (off) + 136))
#define GP2_PARTY_MEMBER_REC_AT(mgr, off) ((PartyMemberRecord *)((u8 *)(mgr) + 4 + (off)))

/* =========================================================================
 * Domain Constants
 * ========================================================================= */
#define STAGE_MODEL_ID_NONE           0xffffu
#define COMBAT_POOL_BLOCK_CAP         64
#define ENEMY_POOL_INVALID_AREA       (~0u)
#define ENEMY_POOL_STATE_NONE         (-1)
#define ENEMY_POOL_WAVE_ID_BASE       4u
#define ENEMY_POOL_SPAWN_FLAG_TAKEN   1
#define ENEMY_POOL_WAVE_FLAG_TAKEN    1
#define COMBAT_PKT_ENTRY_BYTES        52u
#define COMBAT_PKT_HDR_BYTES          12u
#define COMBAT_PKT_TYPE_BATCH         4
#define COMBAT_PKT_SUBTYPE_BATCH      5
#define COMBAT_MODE_SLOT_COUNT        8
#define KNOCKBACK_ENTRY_COUNT         7

#define QUEST_FLOW_STATE_LOCK_A       2
#define QUEST_FLOW_STATE_DOWN         7
#define QUEST_DOWN_TIMER_THRESHOLD    60
#define QUEST_SPRITE_HANDLE_NONE      (-1)
#define QUEST_SPRITE_LOAD_MODE        2
#define QUEST_SPAWN_FLAG_VALID        1u
#define QUEST_MODE_ID_NONE            (-1)
#define QUEST_SYNC_PKT_INIT_TYPE      1
#define QUEST_SYNC_PKT_FINAL_TYPE     6
#define QUEST_SYNC_PKT_SUBTYPE        7
#define QUEST_TOAST_DEFAULT_ARG       (-1)
#define QUEST_TOAST_DEFAULT_MODE      8
#define QUEST_HUD_PARAM_SCALE_FX      0x1700
#define QUEST_PORTAL_FLAG_NET         4u
#define QUEST_PORTAL_KIND_DIRECT      1
#define QUEST_PORTAL_KIND_AREA        2

#define STATUS_ATTACH_COPY_MTX_BIT    8u
#define STATUS_ALIGN_CAM_ANY_MASK     0x30u
#define STATUS_ALIGN_CAM_YAW_BIT      0x20u
#define ACTOR_FX_SLOT_COUNT           4
#define ACTOR_FX_SEQ_TYPE_COUNT       3
#define STAGE_PORTAL_MODE_A           0
#define STAGE_PORTAL_MODE_B           1
#define STAGE_PORTAL_MODE_C           2
#define STAGE_PORTAL_MODE_D           3
#define STAGE_PORTAL_MODE_E           4
#define STAGE_PORTAL_FLAG_A           4
#define STAGE_PORTAL_FLAG_B           8
#define STAGE_PORTAL_SUB_FLAG_C       2u
#define STAGE_PORTAL_SUB_FLAG_DE      8u
#define WORLD_EVENT_STATE_ACTIVE      3
#define AREA_LAYER_SLOT_COUNT         4
#define AREA_GEN_LEVEL_TIER1_MAX      3
#define AREA_GEN_LEVEL_TIER2_MAX      6
#define AREA_GEN_ROLL_MAX             100u
#define AREA_GEN_WEIGHT_COLS          4
#define AREA_GEN_MODE_BOSS_PAIR       5
#define AREA_GEN_ROOM_KIND_START      3
#define AREA_GEN_ROOM_KIND_BOSS       5
#define AREA_GEN_ROOM_SUB_STD         2
#define AREA_MAP_ROOM_NONE            (-1)

#define ROOM_GRID_COLS                7
#define ROOM_GRID_ROWS                10
#define ROOM_STACK4_MAX               4
#define ROOM_CAND_LIST_MAX            20
#define ITEM_PARAM_SUBTABLE_BYTES     72u
#define PARTY_SLOT_COUNT              4
#define PARTY_FLAG_ACTIVE_BIT         1u
#define PARTY_PKT_GROUP               2
#define PARTY_PKT_SUBTYPE             9
#define PARTY_PKT_SIZE                12
#define PARTY_ANGLE_FULL_TURN         65536
#define SAVE_ITEM_BOX_SLOTS           100

/* =========================================================================
 * C++ Class Layouts (used by //cpp twins)
 * ========================================================================= */
#ifdef __cplusplus
struct CombatPoolItem {
    u32 field_a;
    u32 field_b;
    u32 field_c;
    CombatPoolItem() {
        field_a = 0;
        field_b = 0;
        field_c = 0;
    }
};

struct CombatPoolBlock {
    CombatPoolBlock *next;
    CombatPoolItem items[COMBAT_POOL_BLOCK_CAP];
    s32 count;
    CombatPoolBlock() {
        count = 0;
        next = 0;
    }
    static inline void *operator new(unsigned long sz) {
        return psz_new((u32)sz);
    }
};

struct EnemyPoolStateObj {
    u8 _pad00[0x5c];
    u32 state_index;
};

struct EnemyPoolStateEntry {
    void (EnemyPoolStateObj::*handler)();
    u32 _reserved[4];
};

struct NetSubView {
    virtual ~NetSubView();
};

struct NetSessionViews {
    s32 header;
    u8 _pad04[0x1c];
    NetSubView *view_a;
    NetSubView *view_b;
    NetSubView *view_c;
};

#define GP2_DELETE_SUBVIEW(slot) \
    if (slot) { \
        if (slot) { \
            delete (slot); \
            (slot) = 0; \
        } \
    }

#else /* C mode layouts */
typedef struct CombatPoolBlock {
    struct CombatPoolBlock *next;
} CombatPoolBlock;
#endif /* __cplusplus */

#ifdef __cplusplus
extern "C" {
#endif

/* =========================================================================
 * Subsystem 1: Combat CallbackFx, StageModelSlot & CombatBlockPool
 * ========================================================================= */
typedef void (*CallbackFxFn)(u32 arg_a, u32 arg_b);

typedef struct CallbackFxObj {
    void *vtable;                 /* +0x00 */
    u8 _pad04[0x100];             /* +0x04..+0x103 */
    CallbackFxFn callback_fn;     /* +0x104 */
    u32 cb_arg_a;                 /* +0x108 */
    u32 cb_arg_b;                 /* +0x10c */
    u32 consumed;                 /* +0x110 */
} CallbackFxObj;

typedef struct MagMgrObj {
    u8 _pad00[0x50];              /* +0x00..+0x4f */
    u16 mag_id;                   /* +0x50 */
    u8 _pad52[2];                 /* +0x52..+0x53 */
    s32 msg_bank_id;              /* +0x54 */
} MagMgrObj;

typedef struct StageModelSlot {
    void *vtable;                 /* +0x00 */
    void *anim_handle;            /* +0x04 */
    s32 anim_state;               /* +0x08 */
    u8 _unk0c;                    /* +0x0c */
    u8 loaded_flag;               /* +0x0d */
    u16 model_id;                 /* +0x0e */
} StageModelSlot;

/* =========================================================================
 * Subsystem 2: EnemyPoolMgr, CombatMode & BattleKnockback
 * ========================================================================= */
typedef struct CombatAreaState {
    u8 _pad00[0x14];              /* +0x00..+0x13 */
    s8 trigger_flag;              /* +0x14 */
    u8 _pad15;                    /* +0x15 */
    s8 area_code;                 /* +0x16 */
} CombatAreaState;

typedef struct EnemyWaveEntry {
    u8 _pad00[2];                 /* +0x00..+0x01 */
    s8 flags;                     /* +0x02 */
} EnemyWaveEntry;

typedef struct EnemySpawnGroup {
    s16 base_spawn_idx;           /* +0x00 */
    u8 _pad02[2];                 /* +0x02..+0x03 */
    s8 cur_offset;                /* +0x04 */
    s8 state_flags;               /* +0x05 */
    u8 _pad06[2];                 /* +0x06..+0x07 */
} EnemySpawnGroup;                /* 8 bytes */

typedef struct EnemySpawnEntry {
    s8 group_idx;                 /* +0x00 */
    u8 _pad01[4];                 /* +0x01..+0x04 */
    s8 flags;                     /* +0x05 */
    u8 _pad06[3];                 /* +0x06..+0x08 */
    s8 spawn_kind;                /* +0x09 */
    u8 _pad0a[2];                 /* +0x0a..+0x0b */
} EnemySpawnEntry;                /* 12 bytes */

typedef struct EnemyWaveGroupRec {
    u8 bytes[8];                  /* +0x00..+0x07 */
} EnemyWaveGroupRec;              /* 8 bytes */

typedef struct EnemyPoolMgr {
    EnemySpawnGroup *groups;      /* +0x00 */
    u32 _unk04;                   /* +0x04 */
    EnemySpawnEntry *spawns;      /* +0x08 */
    s32 *spawn_count_ptr;         /* +0x0c */
    EnemyWaveGroupRec *wave_tbl;  /* +0x10 */
    s32 *wave_count_ptr;          /* +0x14 */
    u8 _pad18[0x34];              /* +0x18..+0x4b */
    s32 area_code;                /* +0x4c */
    s32 pending_group;            /* +0x50 */
    u32 transition_flag;          /* +0x54 */
    u32 active_flag;              /* +0x58 */
    u32 state_index;              /* +0x5c */
    u32 _unk60;                   /* +0x60 */
    u32 spawn_active;             /* +0x64 */
} EnemyPoolMgr;

typedef struct CombatBatchPacket {
    s8 size_words;                /* +0x00 */
    s8 _unk01;                    /* +0x01 */
    s8 pkt_type;                  /* +0x02 */
    s8 pkt_subtype;               /* +0x03 */
    s8 target_a;                  /* +0x04 */
    s8 target_b;                  /* +0x05 */
    s8 entry_count;               /* +0x06 */
    s8 flags;                     /* +0x07 */
    u32 payload_tag;              /* +0x08 */
} CombatBatchPacket;

typedef struct CombatModeSlotTable {
    u32 header;                   /* +0x00 */
    u32 values[COMBAT_MODE_SLOT_COUNT]; /* +0x04..+0x23 */
} CombatModeSlotTable;

typedef struct CombatModeMgr {
    u8 _pad00[0x64];              /* +0x00..+0x63 */
    CombatModeSlotTable *slots;   /* +0x64 */
} CombatModeMgr;

typedef struct CopyBlock8 {
    u32 w0;                       /* +0x00 */
    u32 w1;                       /* +0x04 */
} CopyBlock8;                     /* 8 bytes */

typedef struct KnockbackVec3 {
    CopyBlock8 head;              /* +0x00..+0x07 */
    u32 z;                        /* +0x08 */
} KnockbackVec3;                  /* 12 bytes */

typedef struct BattleKnockbackMgr {
    u8 _pad00[0x98];              /* +0x00..+0x97 */
    void *targets[KNOCKBACK_ENTRY_COUNT]; /* +0x98..+0xb3 */
    KnockbackVec3 entries[KNOCKBACK_ENTRY_COUNT]; /* +0xb4..+0x107 */
    u8 entry_ids[KNOCKBACK_ENTRY_COUNT]; /* +0x108..+0x10e */
    u8 _pad10f;                   /* +0x10f */
    u8 entry_count;               /* +0x110 */
} BattleKnockbackMgr;

typedef struct Vec2Fx32 {
    fx32 x;                       /* +0x00 */
    fx32 y;                       /* +0x04 */
} Vec2Fx32;

/* =========================================================================
 * Subsystem 3: Field AI, Action UI, Camera, NetSession & ZoneCard
 * ========================================================================= */
typedef struct CopyU16x9 {
    u16 elems[9];                 /* +0x00..+0x11 */
} CopyU16x9;                      /* 18 bytes */

typedef struct ZoneCardRecord20 {
    CopyU16x9 head;               /* +0x00..+0x11 */
    u16 tail;                     /* +0x12 */
} ZoneCardRecord20;               /* 20 bytes */

/* =========================================================================
 * Subsystem 4: Quest Data, Story Flags, QuestSync & QuestHud
 * ========================================================================= */
typedef struct CopyU16x7 {
    u16 elems[7];                 /* +0x00..+0x0d */
} CopyU16x7;                      /* 14 bytes */

typedef struct QuestObjRecord {
    u8 byte_a;                    /* +0x00 */
    u8 byte_b;                    /* +0x01 */
    u8 _pad02[2];                 /* +0x02..+0x03 */
    u32 word_a;                   /* +0x04 */
    u32 word_b;                   /* +0x08 */
    u32 word_c;                   /* +0x0c */
    u32 word_d;                   /* +0x10 */
    u32 word_e;                   /* +0x14 */
    u32 word_f;                   /* +0x18 */
    CopyBlock8 tail;              /* +0x1c..+0x23 */
} QuestObjRecord;                 /* 36 bytes */

typedef struct QuestRewardSlot {
    u8 kind;                      /* +0x00 */
    u8 sub_kind;                  /* +0x01 */
    CopyU16x7 payload;            /* +0x02..+0x0f */
    u8 _rest[0x1c];               /* +0x10..+0x2b */
} QuestRewardSlot;                /* 44 bytes */

typedef struct QuestRewardDest {
    u8 _pad00[0x40];              /* +0x00..+0x3f */
    QuestRewardSlot slots[4];     /* +0x40.. */
} QuestRewardDest;

typedef struct QuestRewardSource {
    u8 _pad00[0x1c];              /* +0x00..+0x1b */
    QuestRewardSlot slots[2];     /* +0x1c..+0x73 */
    u8 _pad74[0x10];              /* +0x74..+0x83 */
    s32 slot_count;               /* +0x84 (132) */
} QuestRewardSource;

typedef struct QuestFlowState {
    s32 _unk00;                   /* +0x00 */
    s32 prev_state;               /* +0x04 */
    s32 curr_state;               /* +0x08 */
} QuestFlowState;

typedef struct QuestLocalPlayer {
    u8 _pad00[0x14b];             /* +0x000..+0x14a */
    u8 down_timer;                /* +0x14b (331) */
} QuestLocalPlayer;

typedef struct QuestDownTracker {
    u8 _pad00[0x134];             /* +0x000..+0x133 */
    s32 down_pending;             /* +0x134 (308) */
    s32 down_enabled;             /* +0x138 (312) */
} QuestDownTracker;

typedef struct QuestSpriteHandles {
    s32 menu_handle;              /* +0x00 */
    s32 battle_handle;            /* +0x04 */
} QuestSpriteHandles;

typedef struct QuestRngHolder {
    void *rng_state;              /* +0x00 */
} QuestRngHolder;

typedef struct QuestSpawnPoint {
    u32 _unk00;                   /* +0x00 */
    VecFx32 pos;                  /* +0x04..+0x0f */
    u32 _unk10;                   /* +0x10 */
    u16 flags;                    /* +0x14 */
} QuestSpawnPoint;

typedef struct QuestModeRecord {
    u16 flags;                    /* +0x00 */
    u8 _pad02[6];                 /* +0x02..+0x07 */
    s32 quest_id;                 /* +0x08 */
    s8 stage_slot;                /* +0x0c */
    s8 area_slot;                 /* +0x0d */
} QuestModeRecord;

typedef struct QuestSyncPacket {
    u8 pkt_type;                  /* +0x00 */
    u8 _pad01;                    /* +0x01 */
    u8 pkt_subtype;               /* +0x02 */
    u8 pkt_flags;                 /* +0x03 */
    u8 desc_body[0x10];           /* +0x04..+0x13 */
    u8 status_a;                  /* +0x14 */
    s8 slot_id;                   /* +0x15 */
    u8 status_b;                  /* +0x16 */
    u8 status_c;                  /* +0x17 */
} QuestSyncPacket;

typedef struct QuestSaveView {
    u8 _pad00[0xd28];             /* +0x000..+0xd27 */
    QuestModeRecord quest_mode;   /* +0xd28 */
} QuestSaveView;

typedef struct QuestTriggerCoord {
    u8 area_coord[0x14];          /* +0x00..+0x13 */
    u16 flags;                    /* +0x14 */
} QuestTriggerCoord;

typedef struct QuestVec16 {
    u16 x;                        /* +0x00 */
    u16 y;                        /* +0x02 */
    u16 z;                        /* +0x04 */
} QuestVec16;

typedef struct QuestHudParamObj {
    u8 _pad00[0xac];              /* +0x00..+0xab */
    fx32 scaled_value;            /* +0xac (172) */
    u8 _padb0[0x14];              /* +0xb0..+0xc3 */
    fx32 raw_value;               /* +0xc4 (196) */
} QuestHudParamObj;

typedef struct QuestMarkerObj {
    u8 _pad00[0x5c];              /* +0x00..+0x5b */
    VecFx32 pos;                  /* +0x5c..+0x67 */
    u32 active;                   /* +0x68 */
} QuestMarkerObj;

typedef struct QuestPortalNetDesc {
    u8 _pad00[0x12];              /* +0x00..+0x11 */
    s8 portal_kind;               /* +0x12 */
} QuestPortalNetDesc;

typedef struct QuestPortalNetObj {
    u32 _unk00;                   /* +0x00 */
    QuestPortalNetDesc *desc;     /* +0x04 */
    u8 _pad08[0x30];              /* +0x08..+0x37 */
    u32 net_flags;                /* +0x38 */
} QuestPortalNetObj;

/* =========================================================================
 * Subsystem 5: StatusAttach, ActorFxTable, StagePortal & AreaMapData
 * ========================================================================= */
typedef struct CopyMtx3x3 {
    s32 m[9];                     /* +0x00..+0x23 (36 bytes) */
} CopyMtx3x3;

typedef struct ActorModelNode {
    u8 _pad00[0x6c];              /* +0x00..+0x6b */
    VecFx32 pos;                  /* +0x6c (108) */
    u8 _pad78[0x18];              /* +0x78..+0x8f */
    CopyMtx3x3 rot_mtx;           /* +0x90 (144) */
} ActorModelNode;

typedef struct ActorModelHolder {
    u8 _pad00[0x30];              /* +0x00..+0x2f */
    ActorModelNode *node;         /* +0x30 (48) */
} ActorModelHolder;

typedef struct ActorModelRef {
    u8 _pad00[0x14];              /* +0x00..+0x13 */
    ActorModelHolder *holder;     /* +0x14 (20) */
} ActorModelRef;

typedef struct PartyActorView {
    u8 _pad00[0x1b0];             /* +0x000..+0x1af */
    ActorModelRef *model_ref;     /* +0x1b0 (432) */
} PartyActorView;

typedef struct StatusAttachObj {
    u8 _pad00[0x5c];              /* +0x00..+0x5b */
    VecFx32 pos;                  /* +0x5c (92) */
    u16 rot_x;                    /* +0x68 (104) */
    u16 rot_y;                    /* +0x6a (106) */
    u32 _pad6c;                   /* +0x6c */
    CopyMtx3x3 rot_mtx;           /* +0x70 (112) */
    u8 _pad94[0x54];              /* +0x94..+0xe7 */
    s32 party_slot_idx;           /* +0xe8 (232) */
    u8 _padec[0x11];              /* +0xec..+0xfc */
    u8 attach_flags;              /* +0xfd (253) */
} StatusAttachObj;

typedef struct ResCamView {
    u8 _pad00[0x80];              /* +0x00..+0x7f */
    u16 rot_x;                    /* +0x80 (128) */
    u16 rot_y;                    /* +0x82 (130) */
} ResCamView;

typedef struct ResMgrCamTable {
    u8 _pad00[0x40];              /* +0x00..+0x3f */
    ResCamView *cameras[9];       /* +0x40 (64)..+0x63 */
    s32 active_cam_idx;           /* +0x64 (100) */
} ResMgrCamTable;

typedef struct ActorFxAnimStep {
    u8 param_a;                   /* +0x00 */
    u8 param_b;                   /* +0x01 */
    u8 value : 7;                 /* +0x02 bits 0..6 */
    u8 flag : 1;                  /* +0x02 bit 7 */
} ActorFxAnimStep;                /* 3 bytes */

typedef struct ActorFxSeqDesc {
    s8 start_idx;                 /* +0x00 */
    s8 step_count;                /* +0x01 */
} ActorFxSeqDesc;                 /* 2 bytes */

typedef struct ActorFxSeqTable {
    ActorFxSeqDesc descs[ACTOR_FX_SEQ_TYPE_COUNT]; /* +0x00..+0x05 */
    u8 _pad06[6];                 /* +0x06..+0x0b */
    ActorFxAnimStep *steps;       /* +0x0c */
} ActorFxSeqTable;

typedef struct ActorFxSlot {
    void *raw_buf;                /* +0x00 */
    ActorFxSeqTable *seq_table;   /* +0x04 */
    s32 frame_timer;              /* +0x08 */
    u8 step_values[6];            /* +0x0c..+0x11 */
    s8 seq_type;                  /* +0x12 (18) */
    s8 sound_id;                  /* +0x13 (19) */
    u8 active;                    /* +0x14 (20) */
    u8 registered;                /* +0x15 (21) */
    u8 _pad16[6];                 /* +0x16..+0x1b */
} ActorFxSlot;                    /* 28 bytes (0x1c) */

typedef struct StagePortalSubState {
    u8 flags;                     /* +0x00 */
} StagePortalSubState;

typedef struct StagePortalObj {
    u8 _pad00[0x1c];              /* +0x00..+0x1b */
    VecFx32 pos;                  /* +0x1c (28) */
    u8 _pad28[0x20];              /* +0x28..+0x47 */
    StagePortalSubState *sub;     /* +0x48 (72) */
    u32 _unk4c;                   /* +0x4c */
    s32 portal_flags;             /* +0x50 (80) */
} StagePortalObj;

typedef struct AreaLayerFlags {
    u8 _pad00[0x14];              /* +0x00..+0x13 */
    u8 read_masks[AREA_LAYER_SLOT_COUNT]; /* +0x14..+0x17 */
    u8 _pad18[4];                 /* +0x18..+0x1b */
    u8 write_masks[AREA_LAYER_SLOT_COUNT]; /* +0x1c..+0x1f */
} AreaLayerFlags;

typedef struct AreaTierProbTable {
    u32 weights[12];              /* 3 tiers x 4 weights */
} AreaTierProbTable;

typedef struct AreaGenRoomEntry {
    s32 key_words[5];             /* +0x00..+0x13 */
    s32 seed_val;                 /* +0x14 (20) */
    u8 _pad18[0x0c];              /* +0x18..+0x23 */
    s32 flags;                    /* +0x24 (36) */
    u8 _pad28[6];                 /* +0x28..+0x2d */
    s8 room_kind;                 /* +0x2e (46) */
    s8 room_sub;                  /* +0x2f (47) */
    s8 room_mode;                 /* +0x30 (48) */
    u8 _pad31[3];                 /* +0x31..+0x33 */
} AreaGenRoomEntry;               /* 52 bytes (0x34) */

typedef struct AreaGenMapState {
    AreaGenRoomEntry rooms[20];   /* +0x000..+0x40f (1040 bytes) */
    s32 generated_count;          /* +0x410 (1040) */
    s32 active_index;             /* +0x414 (1044) */
    u8 _pad418[0xd4];             /* +0x418..+0x4eb */
    AreaGenRoomEntry *room_array; /* +0x4ec */
    s32 room_count;               /* +0x4f0 */
    s32 current_room_id;          /* +0x4f4 */
} AreaGenMapState;

/* =========================================================================
 * Subsystem 6: RoomGrid, AreaScene, PartyMgr & SaveMgr
 * ========================================================================= */
typedef struct RoomGridCellV2 {
    u8 data[0x1c];                /* 28 bytes */
} RoomGridCellV2;

typedef struct RoomGridV2 {
    RoomGridCellV2 rows[ROOM_GRID_ROWS][ROOM_GRID_COLS]; /* +0x000..+0x7a7 (1960 bytes) */
    RoomGridCellV2 sentinel;                             /* +0x7a8 (1960) */
} RoomGridV2;

typedef struct RoomGenBudget {
    u32 remaining;                /* +0x00 */
    u32 reserve_steps;            /* +0x04 */
    u32 consumed;                 /* +0x08 */
} RoomGenBudget;

typedef struct RoomStack4 {
    s32 entries[ROOM_STACK4_MAX]; /* +0x00..+0x0f */
    s32 count;                    /* +0x10 */
} RoomStack4;

typedef struct RoomCandidateStack {
    u32 entries[ROOM_CAND_LIST_MAX]; /* +0x00..+0x4f */
    u32 count;                       /* +0x50 */
} RoomCandidateStack;

typedef struct AreaSceneDescHolder {
    u8 _pad00[0x0c];              /* +0x00..+0x0b */
    s8 *record;                   /* +0x0c */
} AreaSceneDescHolder;

typedef struct AreaScenePayload {
    u8 _pad00[0x10];              /* +0x00..+0x0f */
    u8 sub_obj[4];                /* +0x10 */
} AreaScenePayload;

typedef struct AreaSceneVtbl {
    void *_slots[11];             /* +0x00..+0x2b */
    u32 (*dispatch_a)(void *self, s32 code);              /* +0x2c (slot 11) */
    u32 (*dispatch_b)(void *self, s32 code, void *extra); /* +0x30 (slot 12) */
    u32 (*dispatch_c)(void *self, s32 code, void *extra); /* +0x34 (slot 13) */
    u32 (*dispatch_d)(void *self, s32 code, void *extra); /* +0x38 (slot 14) */
} AreaSceneVtbl;

typedef struct AreaSceneObj {
    AreaSceneVtbl *vtable;        /* +0x00 */
} AreaSceneObj;

typedef struct ShopCamSubObj {
    u8 _base[0xb0];               /* +0x00..+0xaf */
    u8 child_obj[4];              /* +0xb0 */
} ShopCamSubObj;

typedef struct ItemParamGlobals {
    void *slot_a;                 /* +0x00 */
    void *slot_b;                 /* +0x04 */
    void *slot_c;                 /* +0x08 */
    void *sub_table;              /* +0x0c */
} ItemParamGlobals;

typedef struct PartyMemberRecord {
    u8 info_data[0x84];           /* +0x00..+0x83 */
    s32 member_id;                /* +0x84 (global +0x88 + 148*i) */
    void *actor;                  /* +0x88 (global +0x8c + 148*i) */
    u8 _pad8c[4];                 /* +0x8c..+0x8f */
    s8 active_flag;               /* +0x90 (global +0x94 + 148*i) */
    u8 _pad91[3];                 /* +0x91..+0x93 */
} PartyMemberRecord;              /* 148 bytes (0x94) */

typedef struct PartySlotData {
    u16 value;                    /* +0x00 */
    u16 _pad02[3];                /* +0x02..+0x07 */
} PartySlotData;                  /* 8 bytes */

typedef struct PartyMgrGlobal {
    void *vtable;                 /* +0x00 */
    PartyMemberRecord members[PARTY_SLOT_COUNT]; /* +0x04..+0x253 (592 bytes) */
    s32 cur_member_id;            /* +0x254 */
    u32 flags;                    /* +0x258 */
    s16 pending_area;             /* +0x25c */
    s16 active_area;              /* +0x25e */
    PartySlotData slot_data[PARTY_SLOT_COUNT]; /* +0x260..+0x27f */
} PartyMgrGlobal;

typedef struct PartySyncPacket {
    s16 hdr_a;                    /* +0x00 */
    s16 hdr_b;                    /* +0x02 */
    s16 field_a;                  /* +0x04 */
    s16 field_b;                  /* +0x06 */
    s16 field_c;                  /* +0x08 */
    s16 field_d;                  /* +0x0a */
} PartySyncPacket;

typedef struct SaveSlotCursor {
    u8 _pad00[0x0c];              /* +0x00..+0x0b */
    s16 cur_index;                /* +0x0c */
    s16 max_index;                /* +0x0e */
} SaveSlotCursor;

typedef struct SaveItemBoxEntry {
    u8 bytes[16];                 /* 16 bytes */
} SaveItemBoxEntry;

typedef struct SaveItemBox {
    SaveItemBoxEntry entries[SAVE_ITEM_BOX_SLOTS]; /* +0x000..+0x63f (1600 bytes) */
    u32 item_count;               /* +0x640 (1600) */
    u8 _pad644[0x530];            /* +0x644..+0xb73 */
    u32 extra_count;              /* +0xb74 (2932) */
} SaveItemBox;

/* =========================================================================
 * External Globals (exact twin relocation symbol names)
 * ========================================================================= */
#define g_CallbackFxVtbl          DAT_020f929c
#define g_StageModelSlotVtbl      DAT_020f93cc
#define g_CombatBlockPoolHead     DAT_0210e244
#define g_CombatAreaState         DAT_02108c64
#define g_EnemyPoolStateTable     DAT_020f9798
#define g_NetSessionViews         DAT_0211a210
#define g_NetSessionInner         DAT_0211a214
#define g_QuestLocalPlayer        DAT_02108d04
#define g_QuestSpriteArchiveName  G_020FA23C
#define g_QuestSpriteEntryName    G_020FA250
#define g_QuestBannerGlobal       DAT_0211a428
#define g_ResMgrCamTable          DAT_02108c84
#define g_ActorFxTable            DAT_0211a4e8
#define g_ActorFxArray            D_0211a4e8
#define g_WorldEventStatePtr      DAT_0211a61c
#define g_AreaTierProbTable       DAT_020f2e70
#define g_ItemParamGlobals        G_0211A500
#define g_PartyMgr                DAT_0211a52c
#define g_ZeroFx32                UNK_020fc988
#define g_ZeroVecFx32             UNK_020fc958

extern u8 DAT_020f929c[];
extern u8 DAT_020f93cc[];
extern CombatPoolBlock *DAT_0210e244;
extern CombatAreaState *DAT_02108c64;
#ifdef __cplusplus
extern const EnemyPoolStateEntry DAT_020f9798[];
extern NetSessionViews DAT_0211a210;
#endif
extern s32 DAT_0211a214;
extern QuestLocalPlayer *DAT_02108d04;
extern char G_020FA23C[];
extern char G_020FA250[];
extern void *DAT_0211a428;
extern ResMgrCamTable *DAT_02108c84;
extern ActorFxSlot *DAT_0211a4e8;
extern ActorFxSlot *D_0211a4e8;
extern s32 *DAT_0211a61c;
extern AreaTierProbTable DAT_020f2e70;
extern ItemParamGlobals G_0211A500[];
extern PartyMgrGlobal *DAT_0211a52c;
extern fx32 UNK_020fc988;
extern fx32 UNK_020fc958[];

/* =========================================================================
 * External Callees (non-batch targets)
 * ========================================================================= */
#define Gp2_StageAnimRelease      FUN_0201ce50
#define Gp2_StageObjBaseDtor      FUN_020303bc
#define Gp2_NetPacketInitHeader   FUN_02036094
#define Gp2_NetPacketSetMeta      FUN_020360a4
#define Gp2_VecFx32Sub            FUN_02036348
#define Gp2_VecFx32Normalize      FUN_02036368
#define Gp2_PartyActorDespawn     FUN_02039058
#define Gp2_ItemEntryClear        FUN_0203955c
#define Gp2_PlayerIsDead          FUN_0203ae60
#define Gp2_LocalPlayerDespawn    FUN_0203c2a8
#define Gp2_AreaCamBaseDtor       FUN_02040a34
#define Gp2_AuraFxBaseDtor        FUN_0204b130
#define Gp2_EffectUpdateRotMtx    FUN_0204bf88
#define Gp2_CombatBlockDtor       FUN_02050cd8
#define Gp2_StageModelRelease     FUN_02050d64
#define Gp2_EnemyPoolRefresh      FUN_02051050
#define Gp2_EnemyPoolUnlockParty  FUN_02051128
#define Gp2_EnemyPoolExitState    FUN_02051314
#define Gp2_AreaKeyBuildPreset    FUN_0206d4bc
#define Gp2_ShopCamBaseDtor       FUN_02071870
#define Gp2_QuestFlowGetInstance  FUN_02072af0
#define Gp2_QuestFlowRequestState FUN_02072c20
#define Gp2_UiPanelResetInner     FUN_02072f3c
#define Gp2_QuestSyncInitDesc     FUN_020787f0
#define Gp2_QuestHudSpawnRaw      FUN_02079160
#define Gp2_AreaCoordCtor         FUN_0207f3fc
#define Gp2_StatusAttachApply     FUN_02080130
#define Gp2_StatusAttachSyncAlt   FUN_02080394
#define Gp2_ActorFxTableDestroy   FUN_02080824
#define Gp2_ActorFxSlotUpdate     FUN_020809ac
#define Gp2_ActorFxSlotStop       FUN_02080af4
#define Gp2_AreaGenResetRoom      FUN_0208286c
#define Gp2_AreaGenRandBounded    FUN_020832b4
#define Gp2_ItemParamSubTableCtor FUN_02084394
#define Gp2_PartyGetMemberActor   FUN_0208555c
#define Gp2_PartyMgrResetInner    FUN_02085e34
#define Gp2_SaveMgrGetInstance    FUN_02086e3c
#define Gp2_SaveMgrGetActiveSave  FUN_020870c4
#define Gp2_MsgMgrGetEntry        FUN_0208efa8
#define Gp2_MsgMgrGetInstance     FUN_0208f068
#define Gp2_ShopCamChildDtor      FUN_02091e7c
#define Gp2_RelResolveTable       FUN_020ba440
#define Gp2_RelUnregisterSlot     FUN_020ba494
#define Gp2_Prng64Init            FUN_020c1478
#define Gp2_SpriteMgrGetInstance  FUN_020c1fc8
#define Gp2_SpriteMgrLoadHandle   FUN_020c2438
#define Gp2_ScreenFadeIsActive    FUN_020c2e38
#define Gp2_TaskSlotClearRecord   FUN_020c4560
#define Gp2_PortalNetGetSession   FUN_0212bde0
#define Gp2_PortalNetNotifyEnter  FUN_0212be58
#define Gp2_PortalNetNotifyExit   FUN_0212bea4
#define Gp2_PortalNetSetMode      FUN_0212c124

/* ARM-mode callees (blx veneers) */
#define Gp2_StageAnimIsLoaded     FUN_0201cc18
#define Gp2_StageAnimGetState     FUN_0201d774
#define Gp2_FxAcosIdx             FUN_0205cc08

#pragma thumb off
extern s32 FUN_0201cc18(void *handle);
extern s32 FUN_0201d774(void *handle);
extern u16 FUN_0205cc08(fx32 cos_val);
#pragma thumb on

extern void FUN_0201ce50(void *handle);
extern void FUN_020303bc(void *obj);
extern void FUN_02036094(void *pkt);
extern void FUN_020360a4(void *pkt, s32 group, s32 subtype, s32 size);
extern void FUN_02036348(VecFx32 *out, const VecFx32 *a, const VecFx32 *b);
extern void FUN_02036368(VecFx32 *vec);
extern void FUN_02039058(void *actor);
extern void FUN_0203955c(void *entry);
extern s32 FUN_0203ae60(void *actor);
extern void FUN_0203c2a8(void);
extern void FUN_02040a34(void *cam);
extern void FUN_0204b130(void *node);
extern void FUN_0204bf88(void *effect);
extern void FUN_02050cd8(void *block);
extern void FUN_02050d64(void *handle);
extern void FUN_02051050(void *mgr);
extern void FUN_02051128(void *mgr);
extern void FUN_02051314(void *mgr);
extern void FUN_0206d4bc(void *out_key, s32 preset_idx, s32 stage_id, s32 block_id);
extern void FUN_02071870(void *cam);
extern QuestFlowState *FUN_02072af0(void);
extern s32 FUN_02072c20(QuestFlowState *flow, s32 next_state, s32 force);
extern void FUN_02072f3c(s32 *panel_inner);
extern void FUN_020787f0(void *desc);
extern void FUN_02079160(s32 arg_a, s32 *coords, s32 arg_c, u16 arg_d, s32 arg_e, s32 arg_f, s32 arg_g, s32 arg_h, s32 arg_i);
extern void FUN_0207f3fc(void *coord);
extern void FUN_02080130(void *obj);
extern void FUN_02080394(void *obj);
extern void FUN_02080824(void *table);
extern void FUN_020809ac(void *slot);
extern void FUN_02080af4(void *slot, s32 notify);
extern void FUN_0208286c(void *room);
extern u32 FUN_020832b4(u32 bound);
extern void *FUN_02084394(void *obj);
extern PartyActorView *FUN_0208555c(s32 slot_idx);
extern void FUN_02085e34(void *mgr);
extern void *FUN_02086e3c(void);
extern QuestSaveView *FUN_020870c4(void *save_mgr);
extern void *FUN_0208efa8(void *msg_mgr, s32 bank_id, s32 entry_id, void *out_buf);
extern void *FUN_0208f068(void);
extern void FUN_02091e7c(void *child);
extern ActorFxSeqTable *FUN_020ba440(void *raw_buf);
extern void FUN_020ba494(void *slot);
extern void FUN_020c1478(void *rng_state, u32 seed_lo, u32 seed_hi);
extern void *FUN_020c1fc8(void);
extern s32 FUN_020c2438(void *sprite_mgr, void *arc_name, void *entry_name, s32 mode);
extern s32 FUN_020c2e38(void);
extern void FUN_020c4560(void *slot);
extern void *FUN_0212bde0(void);
extern void FUN_0212be58(void *net_ctx, s32 portal_id);
extern void FUN_0212bea4(void *net_ctx, s32 portal_id);
extern void FUN_0212c124(void *net_ctx, s32 mode);

/* =========================================================================
 * Batch 10B Function Bridges (120 functions, 0x020500b0..0x020871b0)
 * ========================================================================= */

/* Subsystem 1: Combat CallbackFx, StageModelSlot & CombatBlockPool (10) */
#define CallbackFx_Delete               FUN_020500b0
#define MagMgr_QueryMsgEntry            FUN_02050994
#define MagMgr_MatchesId                FUN_02050b8c
#define StageModelSlot_Reset            FUN_02050be4
#define StageModelSlot_ReleaseAnim      FUN_02050c08
#define StageModelSlot_Dtor             FUN_02050c40
#define StageModelSlot_PollAnimLoaded   FUN_02050c7c
#define CombatBlockPool_ClearAll        FUN_02050cac
#define CombatBlockPool_AcquireBlock    FUN_02050cfc
#define CombatBlockPool_ReleaseAll      FUN_02050db4

/* Subsystem 2: EnemyPoolMgr, CombatMode & BattleKnockback (19) */
#define EnemyPoolMgr_EnterArea          FUN_02051000
#define EnemyPoolMgr_Shutdown           FUN_02051038
#define EnemyWaveEntry_IsAvailable      FUN_020510dc
#define EnemyPoolMgr_OnNoOpA            FUN_02051124
#define EnemyPoolMgr_OnNoOpB            FUN_02051158
#define EnemyPoolMgr_GetWaveGroup       FUN_020511f4
#define EnemyPoolMgr_BeginTransition    FUN_020512a8
#define EnemyPoolMgr_SetState           FUN_020512d8
#define EnemyPoolMgr_GetActiveSpawnKind FUN_020513ec
#define EnemySpawnEntry_IsAvailable     FUN_020514ac
#define CombatMode_ReturnZero           FUN_02051780
#define CombatPacket_InitBatchHeader    FUN_02051948
#define CombatMode_GetSlotValue         FUN_02051c38
#define CombatMode_OnNoOpA              FUN_02051c5c
#define CombatMode_OnNoOpB              FUN_02051f90
#define BattleKnockback_CopyEntryById   FUN_0205256c
#define BattleKnockback_CopyVec3        FUN_020525a8
#define BattleKnockback_FindTargetById  FUN_02052630
#define CombatFx_Vec2SqLenFx            FUN_02052b1c

/* Subsystem 3: Field AI, Action UI, Camera, NetSession & ZoneCard (21) */
#define EnemyWave_OnNoOpA               FUN_0206e78c
#define EnemyWave_OnNoOpB               FUN_0206e79c
#define FieldTask_OnNoOp                FUN_0206f554
#define PlayerAction_OnNoOp             FUN_0206fb80
#define ActionHud_IsDisabledA           FUN_0207036c
#define ActionHud_IsDisabledB           FUN_02070370
#define FollowCam_IsDisabled            FUN_020708c8
#define ActionPool_OnNoOpA              FUN_02070a28
#define ActionPool_OnNoOpB              FUN_02070a2c
#define ActionPool_ReturnZeroA          FUN_02070a30
#define ActionPool_OnNoOpC              FUN_02070a34
#define ActionPool_ReturnZeroB          FUN_02070a38
#define ActionPool_OnNoOpD              FUN_02070a3c
#define ActionPool_ReturnZeroC          FUN_02070a40
#define ColliderPool_OnNoOp             FUN_020720e0
#define NetSession_ReleaseSubViews      FUN_020730a8
#define ZoneCard_CopyRecord20           FUN_02074504
#define ZoneCard_LogStub                FUN_02074c44
#define HandleReg_OnNoOp                FUN_02075bc0
#define StageSubObj_Dtor                FUN_02076eec
#define StageSubObj_Delete              FUN_02076ef8

/* Subsystem 4: Quest Data, Story Flags, QuestSync & QuestHud (22) */
#define QuestObjective_Copy             FUN_0207797c
#define QuestObjective_CopyRaw          FUN_02077984
#define QuestTracker_CopyRewardItems    FUN_02077a30
#define QuestObjective_CopyTo           FUN_02077b30
#define QuestTracker_UpdateDownFlow     FUN_02077e9c
#define QuestSpriteCache_EnsureBattle   FUN_02077ff0
#define QuestRng_Seed                   FUN_02078148
#define QuestRng_OnNoOpA                FUN_02078180
#define QuestRng_OnNoOpB                FUN_02078184
#define QuestSpawnPoint_GetPos          FUN_020781fc
#define QuestModeState_Reset            FUN_020783b0
#define QuestSyncPacket_Init            FUN_020787c0
#define QuestSave_GetModeState          FUN_02078cb8
#define QuestTriggerCoord_Init          FUN_02078d44
#define QuestBanner_DestroyGlobal       FUN_02079144
#define QuestHud_SpawnToast             FUN_0207920c
#define QuestCamNode_Dtor               FUN_0207942c
#define QuestCamNode_Delete             FUN_02079438
#define QuestVec16_Copy                 FUN_020794c4
#define QuestHud_SetScaledParam         FUN_02079504
#define QuestMarkerObj_SetPos           FUN_020799c4
#define QuestPortal_NotifyNetState      FUN_02079f28

/* Subsystem 5: StatusAttach, ActorFxTable, StagePortal & AreaMapData (26) */
#define StatusAttach_SyncAndApply       FUN_020800a4
#define StatusAttach_CopyFromParty      FUN_020800b8
#define StatusAttach_SyncAltAndApply    FUN_0208011c
#define StatusAttach_AlignToCamera      FUN_02080330
#define ActorFxTable_ResetAll           FUN_0208084c
#define ActorFxTable_ForwardDestroy     FUN_02080874
#define ActorFxTable_GetSlot            FUN_02080898
#define ActorFxTable_StartBySlot        FUN_0208092c
#define ActorFxSlot_Start               FUN_0208093c
#define ActorFxTable_UpdateAll          FUN_02080988
#define ActorFxTable_StopBySlot         FUN_02080ae0
#define ActorFxSlot_BindRelTable        FUN_02080b10
#define ActorFxSlot_Release             FUN_02080b24
#define StatusFxNode_Dtor               FUN_02080b4c
#define StatusFxNode_Delete             FUN_02080b58
#define StagePortal_GetPos              FUN_02081070
#define StagePortal_CheckCondition      FUN_02081080
#define StageTriggerVec_Zero            FUN_02081e34
#define StageTrigger_OnNoOp             FUN_02081ea4
#define AreaLayerFlags_TestBit          FUN_020825f8
#define AreaLayerFlags_SetBit           FUN_02082614
#define AreaGen_RollTierIndex           FUN_02082814
#define AreaMapData_ClearRoomPtr        FUN_02082a30
#define AreaMapData_Reset               FUN_02082a3c
#define AreaGen_InitRoomList            FUN_02082be4
#define AreaMapData_IsActiveRoom        FUN_02082f70

/* Subsystem 6: RoomGrid, AreaScene, PartyMgr & SaveMgr (22) */
#define RoomGrid_GetCell                FUN_02083350
#define RoomGenBudget_Consume           FUN_0208340c
#define RoomStack4_Pop                  FUN_0208346c
#define RoomCandidateStack_Push         FUN_02083504
#define AreaScene_DispatchSlot11        FUN_02083608
#define AreaScene_DispatchSlot12        FUN_02083618
#define AreaScene_DispatchSlot13        FUN_0208362c
#define AreaScene_DispatchSlot14        FUN_02083640
#define ShopCamSubObj_Dtor              FUN_0208368c
#define ShopCamSubObj_Delete            FUN_020836a0
#define AreaCam_ScaleVecFx32            FUN_02083a70
#define ItemParam_EnsureSubTable        FUN_02084370
#define PartyMgr_ResetGlobal            FUN_02084d98
#define PartyMgr_ClearAllActors         FUN_02085090
#define PartyMgr_SetSlotParam           FUN_02085188
#define PartyPacket_InitSync            FUN_02085380
#define PartyMgr_GetActiveArea          FUN_02085450
#define PartyMgr_GetMemberInfo          FUN_02086150
#define PartyMgr_GetSlotData            FUN_02086558
#define PartyCam_CalcRelativeYaw        FUN_020869a0
#define SaveSlotCursor_SetIndex         FUN_02086ecc
#define SaveItemBox_Reset               FUN_020871b0

/* Prototypes for batch-internal cross-calls */
extern void FUN_02050be4(StageModelSlot *slot);
extern void FUN_020512a8(EnemyPoolMgr *mgr);
#ifdef __cplusplus
extern void FUN_020512d8(EnemyPoolStateObj *mgr, u32 state_idx);
#else
extern void FUN_020512d8(EnemyPoolMgr *mgr, u32 state_idx);
#endif
extern KnockbackVec3 *FUN_020525a8(KnockbackVec3 *dst, const KnockbackVec3 *src);
extern void FUN_02077984(QuestObjRecord *dst, const QuestObjRecord *src);
extern void FUN_020800b8(StatusAttachObj *obj);
extern ActorFxSlot *FUN_02080898(s32 slot_idx);
extern void FUN_0208093c(ActorFxSlot *slot);
extern void FUN_02080b24(ActorFxSlot *slot);
extern PartySlotData *FUN_02086558(s32 slot_idx);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_GAMEPLAY_V2_H */
