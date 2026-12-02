/* Clean-room structs, domain constants, helper macros, and symbol bridges for
 * Phantasy Star Zero Batch 11B (ARM9 0x02050018..0x020870c8):
 *   1. Combat CallbackFx, StageModelSlot, EnemyPool & BattleFx (0x02050018..0x02052850)
 *   2. Field Action, Camera, FieldNodePool & ColliderPool (0x02070020..0x020728a0)
 *   3. NetSession, NetFlow, ZoneCard & HandleTable (0x02072910..0x0207501c)
 *   4. QuestTracker, QuestSpriteCache, QuestRng & QuestHud (0x0207793c..0x020792ec)
 *   5. ActorFx, AreaMapData, RoomGen & AreaCam (0x02080824..0x02083654)
 *   6. PartyMgr, PartySlot & SaveMgr (0x02084b94..0x020870c8)
 */
#ifndef PSZ_GAMEPLAY_V3_H
#define PSZ_GAMEPLAY_V3_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* =========================================================================
 * Codegen-Neutral Helper Macros (keeps .c bodies free of E1/E2/E4/W9)
 * ========================================================================= */
#define GP3_HANDLE_INDEX(handle)         ((u16)(handle))
#define GP3_HANDLE_GEN(handle)           ((u16)((handle) >> 16))
#define GP3_PARTY_SLOT_OFFSET(idx)       ((s32)sizeof(PartyMemberSlot) * (idx))
#define GP3_PARTY_SLOT_ID_AT(mgr, off)   (*(s32 *)((u8 *)(mgr) + (off) + 136))
#define GP3_PARTY_EQUIP_AT(mgr, off)     ((void *)((u8 *)(mgr) + 104 + (off)))
#define GP3_PARTY_PALETTE_AT(mgr, off)   ((void *)((u8 *)(mgr) + 120 + (off)))
#define GP3_PARTY_PROFILE_AT(mgr, off)   ((void *)((u8 *)(mgr) + 4 + (off)))
#define GP3_PARTY_VIEW_AT(mgr, idx)      ((PartySlotView *)((u8 *)(mgr) + sizeof(PartyMemberSlot) * (idx)))
#define GP3_FILL_FAST_ZERO(dst, size)    MI_CpuFillFast(0, (u32)(dst), (size))
#define GP3_SAFE_DELETE(ptr, dtor_stmt, clear_stmt) \
    do {                                            \
        if (ptr) {                                  \
            if (ptr) {                              \
                dtor_stmt;                          \
            }                                       \
            clear_stmt;                             \
        }                                           \
    } while (0)
#define GP3_SAFE_DELETE_NESTED(ptr, dtor_stmt, clear_stmt) \
    do {                                                   \
        if (ptr) {                                         \
            if (ptr) {                                     \
                if (ptr) {                                 \
                    dtor_stmt;                             \
                }                                          \
                clear_stmt;                                \
            }                                              \
        }                                                  \
    } while (0)

/* =========================================================================
 * Domain Constants
 * ========================================================================= */
#define CALLBACK_FX_STATE_ARMED          3u
#define STAGE_MODEL_ID_NONE              0xffffu
#define ENEMY_GROUP_FLAG_ACTIVE          8
#define BATTLE_FX_HANDLE_NONE            (~0u)
#define BATTLE_FX_HANDLE_NONE_S32        (-1)

#define PLAYER_ACTION_SPECIAL_CMD        19
#define PLAYER_ACTION_FLAG_ACTIVE        1u
#define PLAYER_ACTION_SPECIAL_STATE      20
#define FOLLOW_CAM_FX_MODE_DEFAULT       1u
#define ACTION_FX_RESET_CHANNEL          16
#define FIELD_RNG_MODULO_MASK            0xfffu
#define FIELD_NODE_POOL_COUNT            20
#define FIELD_NODE_AREA_NONE             (-1)
#define COLLIDER_POOL_SLOT_COUNT         5
#define COLLIDER_SLOT_FLAG_ACTIVE        1
#define COLLIDER_SLOT_FLAG_DIRTY         2
#define COLLIDER_POOL_FLAG_BUSY          4u
#define COLLIDER_HANDLE_NONE             (-1)
#define NET_RECORD_TABLE_CAP             6u
#define NET_RECORD_TABLE_ALIGN           16u
#define NET_RECORD_ID_NONE               (-1)
#define NET_RECORD_PAYLOAD_BYTES         64u

#define NET_FLOW_STATE_NONE              (-1)
#define NET_FLOW_DEFAULT_TARGET          0
#define NET_FLOW_DEFAULT_ARG             1
#define NET_SESSION_CACHE_SLOTS          16
#define NET_SESSION_MODE_PEER            3
#define NET_PEER_MSG40_BYTES             40u
#define NET_PEER_MSG60_BYTES             60u
#define ZONE_CARD_PKT_GROUP              6
#define ZONE_CARD_PKT_SUBTYPE            6
#define ZONE_CARD_PKT_SIZE               12
#define ZONE_CARD_PKT_ID_NONE            (~0u)
#define HANDLE_INVALID                   (-1)

#define QUEST_BANK_SLOT_COUNT            3
#define QUEST_FADE_FLOW_ID               15
#define QUEST_FADE_FLOW_ARG              1
#define QUEST_SPRITE_HANDLE_NONE         (~0u)
#define QUEST_SPAWN_FLAG_VALID           1u
#define QUEST_STORY_SCORE_BONUS          100000
#define QUEST_REG_SLOT_COUNT             4
#define QUEST_HUD_ALT_SELECTOR_MIN       2u

#define STAGE_EVENT_FLAG_TRIGGERED       2u
#define AREA_ROOM_LINK_SLOTS             4
#define AREA_ROOM_SUB_SLOTS              2
#define AREA_ROOM_INDEX_NONE             (-1)
#define AREA_GEN_DEFAULT_KIND            3
#define AREA_GEN_DEFAULT_ROWS            4
#define AREA_GEN_DEFAULT_SEED_FLAG       0
#define ROOM_DIR_COUNT                   4
#define ROOM_DIR_COUNT_U32               4u
#define ROOM_CAND_LIST_CAP               20
#define ROOM_CAND_COPY_MAX               19u
#define AREA_SCENE_STATE_NONE            (-1)

#define PARTY_SLOT_COUNT                 4
#define PARTY_INDEX_NONE                 (-1)
#define PARTY_ROLE_NPC                   2u
#define PARTY_ROLE_GUEST                 3u
#define PARTY_SLOT_STATE_EMPTY           1u
#define PARTY_FLAG_NONE                  (-1)
#define SAVE_DATA_BLOCK_BYTES            3444u

/* =========================================================================
 * Subsystem 1: Combat CallbackFx, StageModelSlot, EnemyPool & BattleFx
 * ========================================================================= */
typedef void (*CallbackFxHandler)(void *ctx, u32 arg);
typedef void (*CombatCleanupFn)(void *ptr);

typedef struct CallbackFxObj {
    void *vtable;                    /* +0x000 (DAT_020f929c) */
    u8 _pad004[0xdc];                /* +0x004..+0x0df */
    u32 state;                       /* +0x0e0 */
    u8 _pad0e4[0x1c];                /* +0x0e4..+0x0ff */
    u32 mode;                        /* +0x100 */
    CallbackFxHandler handler;       /* +0x104 */
    void *ctx;                       /* +0x108 */
    u32 arg;                         /* +0x10c */
    u32 consumed;                    /* +0x110 */
} CallbackFxObj;                     /* 0x114 (276) bytes */

typedef struct StageModelSlot {
    void *vtable;                    /* +0x00 (DAT_020f93cc) */
    void *anim_handle;               /* +0x04 */
    u32 anim_state;                  /* +0x08 */
    u8 ref_count;                    /* +0x0c */
    u8 loaded_flag;                  /* +0x0d */
    u16 model_id;                    /* +0x0e */
} StageModelSlot;                    /* 0x10 (16) bytes */

typedef struct CombatSubObj {
    void *primary;                   /* +0x00 */
    void *aux_b;                     /* +0x04 */
    void *aux_a;                     /* +0x08 */
} CombatSubObj;

typedef struct EnemySpawnQueryArg {
    s16 _unk00;                      /* +0x00 */
    s16 _unk02;                      /* +0x02 */
    s16 spawn_index;                 /* +0x04 */
} EnemySpawnQueryArg;

typedef struct EnemySpawnGroup {
    s16 base_spawn_index;            /* +0x00 */
    u16 _unk02;                      /* +0x02 */
    s8 local_offset;                 /* +0x04 */
    s8 flags;                        /* +0x05 */
    u8 _pad06[2];                    /* +0x06..+0x07 */
} EnemySpawnGroup;                   /* 8 bytes */

typedef struct EnemySpawnEntry {
    s8 group_idx;                    /* +0x00 */
    u8 _pad01[11];                   /* +0x01..+0x0b */
} EnemySpawnEntry;                   /* 12 bytes */

typedef struct EnemyPoolMgr {
    EnemySpawnGroup *groups;         /* +0x00 */
    u32 _unk04;                      /* +0x04 */
    EnemySpawnEntry *spawns;         /* +0x08 */
    s32 *spawn_count_ptr;            /* +0x0c */
    u8 _pad10[0x64];                 /* +0x10..+0x73 */
    u8 record_table[4];              /* +0x74 */
} EnemyPoolMgr;

typedef struct EnemyPoolGlobals {
    void *reserved_slot;             /* +0x00 */
    EnemyPoolMgr *mgr;               /* +0x04 */
} EnemyPoolGlobals;

typedef struct BattleFxObj {
    void *vtable;                    /* +0x000 (DAT_020f93e0) */
    u8 _pad004[0x74];                /* +0x004..+0x077 */
    u32 fx_handle;                   /* +0x078 */
    u8 _pad07c[0x98];                /* +0x07c..+0x113 */
} BattleFxObj;                       /* 0x114 (276) bytes */

/* =========================================================================
 * Subsystem 2: Field Action, Camera, FieldNodePool & ColliderPool
 * ========================================================================= */
typedef struct PlayerActionObj {
    u8 _pad000[0xd8];                /* +0x000..+0x0d7 */
    u32 action_param;                /* +0x0d8 (216) */
    u8 _pad0dc[0x1c];                /* +0x0dc..+0x0f7 */
    u32 action_flags;                /* +0x0f8 (248) */
    u8 _pad0fc[0x144];               /* +0x0fc..+0x23f */
    s32 action_state;                /* +0x240 (576) */
} PlayerActionObj;

typedef struct FollowCamObj {
    u8 _pad000[0xc0];                /* +0x000..+0x0bf */
    u16 curr_yaw;                    /* +0x0c0 */
    u16 target_yaw;                  /* +0x0c2 */
    u8 _pad0c4[0x84];                /* +0x0c4..+0x147 */
    u8 transition_opt;               /* +0x148 */
} FollowCamObj;

typedef struct ActionFxCtrl {
    u32 _unk00;                      /* +0x00 */
    u32 _unk04;                      /* +0x04 */
    u32 state_a;                     /* +0x08 */
    u32 state_b;                     /* +0x0c */
    u32 state_c;                     /* +0x10 */
    u32 active_flag;                 /* +0x14 */
    u32 _pad18[4];                   /* +0x18..+0x27 */
    u32 timer_flag;                  /* +0x28 */
} ActionFxCtrl;

typedef struct FieldNodeSlot {
    u8 data[32];                     /* 32 bytes */
} FieldNodeSlot;

typedef struct FieldNodePool {
    FieldNodeSlot slots[FIELD_NODE_POOL_COUNT]; /* +0x000..+0x27f (640 bytes) */
    s32 area_id;                     /* +0x280 (640) */
    s32 active_count;                /* +0x284 (644) */
} FieldNodePool;                     /* 0x288 (648) bytes */

typedef struct ColliderSlot {
    s32 fx_handle;                   /* +0x00 */
    u32 _unk04;                      /* +0x04 */
    u32 param_a;                     /* +0x08 */
    u32 param_b;                     /* +0x0c */
    u16 _unk10;                      /* +0x10 */
    s8 flags;                        /* +0x12 (18) */
    u8 _pad13[17];                   /* +0x13..+0x23 */
    s32 mode;                        /* +0x24 (36) */
    u32 value_a;                     /* +0x28 (40) */
    u32 value_b;                     /* +0x2c (44) */
    u16 value_c;                     /* +0x30 (48) */
    u16 _pad32;                      /* +0x32..+0x33 */
} ColliderSlot;                      /* 0x34 (52) bytes */

typedef struct ColliderPool {
    u8 _pad00[0x94];                 /* +0x00..+0x93 */
    u32 pool_flags;                  /* +0x94 (148) */
    u8 _pad98[0x10];                 /* +0x98..+0xa7 */
    ColliderSlot *slots;             /* +0xa8 (168) */
    s32 slot_count;                  /* +0xac (172) */
} ColliderPool;

typedef struct NetRecord {
    s32 primary_id;                  /* +0x00 */
    s32 secondary_id;                /* +0x04 */
    u16 meta_a;                      /* +0x08 */
    u16 meta_b;                      /* +0x0a */
    u8 payload[NET_RECORD_PAYLOAD_BYTES]; /* +0x0c..+0x4b */
} NetRecord;                         /* 0x4c (76) bytes */

typedef struct NetRecordTable {
    s32 capacity;                    /* +0x00 */
    NetRecord *records;              /* +0x04 */
} NetRecordTable;

/* =========================================================================
 * Subsystem 3: NetSession, NetFlow, ZoneCard & HandleTable
 * ========================================================================= */
typedef struct NetFlowMgr {
    s32 state_a;                     /* +0x00 */
    s32 curr_mode;                   /* +0x04 */
    s32 next_mode;                   /* +0x08 */
    s32 prev_mode;                   /* +0x0c */
    s32 auto_enabled;                /* +0x10 */
    s32 busy_flag;                   /* +0x14 */
    s32 queued_mode;                 /* +0x18 */
    s32 queued_arg;                  /* +0x1c */
    s32 aux_flag;                    /* +0x20 */
} NetFlowMgr;                        /* 0x24 (36) bytes */

typedef struct NetFlowGlobals {
    s32 lock_state;                  /* +0x00 */
    NetFlowMgr *mgr;                 /* +0x04 */
} NetFlowGlobals;

typedef struct NetSessionData {
    u8 flags[4];                     /* +0x00..+0x03 */
    u8 _pad04[8];                    /* +0x04..+0x0b */
    u8 sub_info[16];                 /* +0x0c..+0x1b */
    u32 stat_a;                      /* +0x1c (28) */
    u32 stat_b;                      /* +0x20 (32) */
    u32 stat_c;                      /* +0x24 (36) */
} NetSessionData;

typedef struct NetSessionCache {
    void *buffer;                    /* +0x00 */
    u32 count;                       /* +0x04 */
    u32 entries[NET_SESSION_CACHE_SLOTS]; /* +0x08..+0x47 */
    u8 entry_flags[NET_SESSION_CACHE_SLOTS]; /* +0x48..+0x57 */
} NetSessionCache;

typedef struct NetSessionGlobals {
    NetSessionCache *cache;          /* +0x00 */
    s8 mode;                         /* +0x04 */
    u8 _pad05[11];                   /* +0x05..+0x0f */
    s8 lobby_slot_a;                 /* +0x10 (16) */
    s8 lobby_slot_b;                 /* +0x11 (17) */
    u8 _pad12[10];                   /* +0x12..+0x1b */
    u16 lobby_port;                  /* +0x1c (28) */
    u8 _pad1e[10];                   /* +0x1e..+0x27 */
    void *peer_mgr;                  /* +0x28 (40) */
} NetSessionGlobals;

typedef struct NetPeerMsg40 {
    u32 header;                      /* +0x00 */
    u16 seq_id;                      /* +0x04 */
    u8 _pad06[16];                   /* +0x06..+0x15 */
    u16 tail_flag;                   /* +0x16 (22) */
    u8 footer[16];                   /* +0x18..+0x27 (24..39) */
} NetPeerMsg40;                      /* 0x28 (40) bytes */

typedef struct NetPeerMsg60 {
    u8 prefix[24];                   /* +0x00..+0x17 */
    u16 seq_id;                      /* +0x18 (24) */
    u8 _pad1a[16];                   /* +0x1a..+0x29 */
    u16 tail_flag;                   /* +0x2a (42) */
    u8 footer[16];                   /* +0x2c..+0x3b (44..59) */
} NetPeerMsg60;                      /* 0x3c (60) bytes */

typedef struct NetSessionView {
    u8 _pad00[32];                   /* +0x00..+0x1f */
    s8 event_code;                   /* +0x20 (32) */
    u8 _pad21[3];                    /* +0x21..+0x23 */
    u32 event_arg_a;                 /* +0x24 (36) */
    u32 event_arg_b;                 /* +0x28 (40) */
} NetSessionView;

typedef struct ZoneCardMgr {
    u32 _pad00[14];                  /* +0x00..+0x37 */
    u32 commit_pending;              /* +0x38 (56) */
} ZoneCardMgr;

typedef struct ZoneCardPacket {
    u32 header;                      /* +0x00 */
    u32 target_a;                    /* +0x04 */
    u32 target_b;                    /* +0x08 */
} ZoneCardPacket;

typedef struct HandleEntry {
    void *object;                    /* +0x00 */
    u16 flags;                       /* +0x04 */
    u16 generation;                  /* +0x06 */
} HandleEntry;                       /* 8 bytes */

typedef struct HandleTable {
    u8 _pad00[0xb0];                 /* +0x00..+0xaf */
    HandleEntry *entries;            /* +0xb0 (176) */
    s32 capacity;                    /* +0xb4 (180) */
} HandleTable;

/* =========================================================================
 * Subsystem 4: QuestTracker, QuestSpriteCache, QuestRng & QuestHud
 * ========================================================================= */
typedef struct QuestObjectiveBlock {
    u32 words[33];                   /* 132 bytes */
} QuestObjectiveBlock;

typedef struct QuestObjectiveSnapshot {
    QuestObjectiveBlock block;       /* +0x00..+0x83 */
    u32 extra_word;                  /* +0x84 (132) */
} QuestObjectiveSnapshot;

typedef struct QuestObjectivePair {
    u32 first;                       /* +0x00 */
    u32 second;                      /* +0x04 */
} QuestObjectivePair;

typedef struct QuestObjectiveBank {
    QuestObjectivePair slots[QUEST_BANK_SLOT_COUNT]; /* 24 bytes */
} QuestObjectiveBank;

typedef struct QuestTrackerObj {
    u8 _pad000[0x24];                /* +0x000..+0x023 */
    QuestObjectiveBlock objectives;  /* +0x024..+0x0a7 (36..167) */
    u32 objective_extra;             /* +0x0a8 (168) */
    u8 _pad0ac[0x28];                /* +0x0ac..+0x0d3 */
    u32 active_bank;                 /* +0x0d4 (212) */
    union {
        QuestObjectiveBank banks[2]; /* +0x0d8..+0x107 (216..263) */
        struct {
            u32 head_slot_first;     /* +0x0d8 (216) */
            u32 active_flow_id;      /* +0x0dc (220) */
        } flow;
    } bank_data;
    u32 saved_flow_id;               /* +0x108 (264) */
    u8 _pad10c[0x10];                /* +0x10c..+0x11b */
    u32 fade_param_a;                /* +0x11c (284) */
    u32 fade_param_b;                /* +0x120 (288) */
    u8 _pad124[0x04];                /* +0x124..+0x127 */
    u32 reward_b;                    /* +0x128 (296) */
    u32 reward_a;                    /* +0x12c (300) */
    u32 reward_c;                    /* +0x130 (304) */
    u8 _pad134[0x08];                /* +0x134..+0x13b */
} QuestTrackerObj;                   /* 0x13c (316) bytes */

typedef struct QuestSpriteCache {
    u32 handles[3];                  /* +0x00..+0x0b */
} QuestSpriteCache;

typedef struct QuestRngHolder {
    void *rng_state;                 /* +0x00 */
} QuestRngHolder;                    /* 4 bytes */

typedef struct QuestSpawnPoint {
    u32 _unk00;                      /* +0x00 */
    VecFx32 pos;                     /* +0x04..+0x0f */
    u16 yaw;                         /* +0x10 */
    u16 _pad12;                      /* +0x12 */
    u16 flags;                       /* +0x14 */
} QuestSpawnPoint;

typedef struct QuestModeState {
    u16 mode_id;                     /* +0x00 */
    s8 flags_a[6];                   /* +0x02..+0x07 */
    s32 quest_id;                    /* +0x08 */
    s8 flags_b[4];                   /* +0x0c..+0x0f */
} QuestModeState;                    /* 16 bytes */

typedef struct QuestBannerObj {
    u32 _unk00;                      /* +0x00 */
    u32 _unk04;                      /* +0x04 */
    u16 state;                       /* +0x08 */
    u16 _pad0a;                      /* +0x0a */
} QuestBannerObj;                    /* 12 bytes */

/* =========================================================================
 * Subsystem 5: ActorFx, AreaMapData, RoomGen & AreaCam
 * ========================================================================= */
typedef struct ActorFxSlot {
    u8 _pad00[19];                   /* +0x00..+0x12 */
    s8 sound_id;                     /* +0x13 (19) */
    s8 active_flag;                  /* +0x14 (20) */
} ActorFxSlot;

typedef struct StageEventKey {
    u32 _unk00;                      /* +0x00 */
    u32 event_id;                    /* +0x04 */
    s8 mode_kind;                    /* +0x08 */
} StageEventKey;

typedef struct AreaRoomRecord {
    u8 header[20];                   /* +0x00..+0x13 */
    s32 room_flags;                  /* +0x14 (20) */
    s8 neighbor_ids[AREA_ROOM_LINK_SLOTS];   /* +0x18..+0x1b (24..27) */
    s8 neighbor_flags[AREA_ROOM_LINK_SLOTS]; /* +0x1c..+0x1f (28..31) */
    s8 sub_ids[AREA_ROOM_SUB_SLOTS];         /* +0x20..+0x21 (32..33) */
    u8 _pad22[2];                    /* +0x22..+0x23 */
    s32 parent_room;                 /* +0x24 (36) */
    s32 next_room;                   /* +0x28 (40) */
    s8 flag_2c;                      /* +0x2c (44) */
    s8 flag_2d;                      /* +0x2d (45) */
    s8 link_a;                       /* +0x2e (46) */
    s8 link_b;                       /* +0x2f (47) */
    s8 link_c;                       /* +0x30 (48) */
    s8 flag_31;                      /* +0x31 (49) */
    s8 link_d;                       /* +0x32 (50) */
    s8 flag_33;                      /* +0x33 (51) */
} AreaRoomRecord;                    /* 0x34 (52) bytes */

typedef struct AreaRoomSeed {
    u32 words[5];                    /* 20 bytes */
} AreaRoomSeed;

typedef struct AreaMapData {
    AreaRoomRecord fixed_rooms[20];  /* +0x000..+0x40f (1040 bytes) */
    s32 fixed_room_count;            /* +0x410 (1040) */
    u8 _pad414[0xd8];                /* +0x414..+0x4eb */
    AreaRoomRecord *rooms;           /* +0x4ec (1260) */
    s32 room_count;                  /* +0x4f0 (1264) */
} AreaMapData;

typedef struct RoomGridCell {
    s8 kind;                         /* +0x00 */
    s8 room_id;                      /* +0x01 */
    s8 flag_02;                      /* +0x02 */
    s8 link_03;                      /* +0x03 */
    s8 flag_04;                      /* +0x04 */
    s8 flag_05;                      /* +0x05 */
    s8 flag_06;                      /* +0x06 */
    s8 flag_07;                      /* +0x07 */
    s32 parent_id;                   /* +0x08 */
    s8 edge_a;                       /* +0x0c */
    s8 edge_b;                       /* +0x0d */
    s8 edge_c;                       /* +0x0e */
    s8 edge_d;                       /* +0x0f */
    s8 neighbor_ids[AREA_ROOM_LINK_SLOTS];   /* +0x10..+0x13 */
    s8 neighbor_flags[AREA_ROOM_LINK_SLOTS]; /* +0x14..+0x17 */
    s8 sub_a;                        /* +0x18 */
    s8 sub_b;                        /* +0x19 */
} RoomGridCell;

typedef struct RoomDirStack {
    u32 dirs[ROOM_DIR_COUNT];        /* +0x00..+0x0f */
    u32 count;                       /* +0x10 */
} RoomDirStack;

typedef struct RoomDirTable {
    s32 values[ROOM_DIR_COUNT];      /* +0x00..+0x0f */
} RoomDirTable;

typedef struct RoomCandidateList {
    u32 items[ROOM_CAND_LIST_CAP];   /* +0x00..+0x4f */
    u32 count;                       /* +0x50 (80) */
} RoomCandidateList;

typedef struct RoomCandidateMap {
    RoomGridCell *by_room[ROOM_CAND_LIST_CAP]; /* +0x00..+0x4f */
} RoomCandidateMap;

typedef struct AreaSceneObj {
    void *vtable;                    /* +0x000 (DAT_020fa814) */
    u8 _pad004[0xa4];                /* +0x004..+0x0a7 */
    s32 state_id;                    /* +0x0a8 (168) */
    s32 active_flag;                 /* +0x0ac (172) */
    u8 cam_sub_a[136];               /* +0x0b0..+0x137 (176..311) */
    u8 cam_sub_b[64];                /* +0x138..+0x177 (312..375) */
} AreaSceneObj;

/* =========================================================================
 * Subsystem 6: PartyMgr, PartySlot & SaveMgr
 * ========================================================================= */
typedef struct PartyIdHolder {
    void *vtable;                    /* +0x00 (DAT_020fa96c) */
    s32 id_a;                        /* +0x04 */
    s32 id_b;                        /* +0x08 */
    s32 id_c;                        /* +0x0c */
} PartyIdHolder;

typedef struct PartyActorView {
    u8 _pad00[0xfc];                 /* +0x00..+0xfb */
    u32 member_uid;                  /* +0xfc (252) */
} PartyActorView;

typedef struct PartyMgrVtbl {
    void (*dtor)(void *self);        /* +0x00 */
    void (*destroy)(void *self);     /* +0x04 */
} PartyMgrVtbl;

typedef struct PartyStatEntry {
    u8 data[8];                      /* 8 bytes */
} PartyStatEntry;

typedef struct PartyMemberSyncRec {
    u32 field_a;                     /* +0x00 */
    u32 field_b;                     /* +0x04 */
    u16 field_c;                     /* +0x08 */
    s16 field_d;                     /* +0x0a */
} PartyMemberSyncRec;                /* 12 bytes */

typedef struct PartyMemberSlot {
    u8 profile_data[100];            /* +0x00..+0x63 (+4..+103 from mgr) */
    u8 equip_data[16];               /* +0x64..+0x73 (+104..+119 from mgr) */
    u8 palette_data[16];             /* +0x74..+0x83 (+120..+135 from mgr) */
    s32 slot_id;                     /* +0x84 (+132 from slot / +136 from mgr) */
    void *actor;                     /* +0x88 (+136 from slot / +140 from mgr) */
    u32 member_uid;                  /* +0x8c (+140 from slot / +144 from mgr) */
    u8 role_type;                    /* +0x90 (+144 from slot / +148 from mgr) */
    u8 slot_state;                   /* +0x91 (+145 from slot / +149 from mgr) */
    u8 _pad92[2];                    /* +0x92..+0x93 */
} PartyMemberSlot;                   /* 0x94 (148) bytes */

typedef struct PartySlotView {
    u8 _pad00[140];                  /* +0x00..+0x8b */
    void *actor;                     /* +0x8c (140) */
    u32 member_uid;                  /* +0x90 (144) */
    u8 role_type;                    /* +0x94 (148) */
    u8 slot_state;                   /* +0x95 (149) */
} PartySlotView;

typedef struct PartyMgr {
    PartyMgrVtbl *vtable;            /* +0x000 (DAT_020fa97c) */
    PartyMemberSlot members[PARTY_SLOT_COUNT]; /* +0x004..+0x253 (592 bytes) */
    u32 active_area_id;              /* +0x254 (596) */
    u32 _unk258;                     /* +0x258 (600) */
    s16 active_mode;                 /* +0x25c (604) */
    u16 _pad25e;                     /* +0x25e */
    PartyStatEntry stats[PARTY_SLOT_COUNT]; /* +0x260..+0x27f (608..639) */
    PartyMemberSyncRec sync_recs[PARTY_SLOT_COUNT]; /* +0x280..+0x2af (640..687) */
    u8 _pad2b0[96];                  /* +0x2b0..+0x30f (688..783) */
    s32 sync_dirty[PARTY_SLOT_COUNT]; /* +0x310..+0x31f (784..799) */
} PartyMgr;                          /* 0x320 (800) bytes */

typedef struct PartyVecBlock16 {
    u32 words[4];                    /* 16 bytes */
} PartyVecBlock16;

typedef struct PartySlotSnapshot {
    u32 header;                      /* +0x00 */
    PartyVecBlock16 block_a;         /* +0x04..+0x13 */
    PartyVecBlock16 block_b;         /* +0x14..+0x23 */
} PartySlotSnapshot;

typedef struct PartyJoinPacket {
    u32 header;                      /* +0x00 */
    u8 profile_data[100];            /* +0x04..+0x67 */
    u8 equip_data[16];               /* +0x68..+0x77 (104..119) */
    u8 palette_data[16];             /* +0x78..+0x87 (120..135) */
    u32 sync_payload;                /* +0x88 (136) */
    s16 slot_index;                  /* +0x8c (140) */
    u8 role_type;                    /* +0x8e (142) */
} PartyJoinPacket;

typedef struct SaveMgr {
    u8 _pad00[60];                   /* +0x00..+0x3b */
    u8 save_body[SAVE_DATA_BLOCK_BYTES]; /* +0x3c..+0xdaf (60..3503) */
} SaveMgr;

/* =========================================================================
 * External Globals (exact twin relocation symbol names)
 * ========================================================================= */
#define g_CallbackFxVtbl            DAT_020f929c
#define g_StageModelSlotVtbl        DAT_020f93cc
#define g_BattleFxVtbl              DAT_020f93e0
#define g_CombatCleanupA            DAT_020f6940
#define g_CombatCleanupB            DAT_020f6938
#define g_EnemyPoolGlobals          DAT_0210e248
#define g_FieldRngState             data_0211c844
#define g_FieldNodePool             DAT_0211a1fc
#define g_NetFlowGlobals            DAT_0211a200
#define g_NetFlowPrevState          DAT_020f9aa8
#define g_NetSession                DAT_0211a210
#define g_QuestTracker              DAT_0211a3ac
#define g_QuestRngHolder            DAT_0211a3b4
#define g_QuestRegSlots             DAT_0211a418
#define g_QuestBanner               DAT_0211a428
#define g_ActorFxTable              DAT_0211a4e8
#define g_StageEventRegistry        DAT_02108c54
#define g_RoomDirTable              DAT_020f2ee8
#define g_AreaSceneVtbl             DAT_020fa814
#define g_PartyIdHolderVtbl         DAT_020fa96c
#define g_PartyMgrVtbl              DAT_020fa97c
#define g_PartyGlobalState          DAT_0211a51c
#define g_PartyMgr                  DAT_0211a52c
#define g_SaveMgr                   DAT_0211a530

extern u8 DAT_020f929c[];
extern u8 DAT_020f93cc[];
extern u8 DAT_020f93e0[];
extern CombatCleanupFn DAT_020f6940;
extern CombatCleanupFn DAT_020f6938;
extern EnemyPoolGlobals DAT_0210e248;
extern u64 data_0211c844[3];
extern FieldNodePool *DAT_0211a1fc;
extern NetFlowGlobals DAT_0211a200;
extern s32 DAT_020f9aa8;
extern NetSessionGlobals DAT_0211a210;
extern QuestTrackerObj *DAT_0211a3ac;
extern QuestRngHolder *DAT_0211a3b4;
extern void *DAT_0211a418[];
extern QuestBannerObj *DAT_0211a428;
extern void *DAT_0211a4e8;
extern void *DAT_02108c54;
extern RoomDirTable DAT_020f2ee8;
extern u8 DAT_020fa814[];
extern u8 DAT_020fa96c[];
extern PartyMgrVtbl DAT_020fa97c;
extern u8 DAT_0211a51c[];
extern PartyMgr *DAT_0211a52c;
extern SaveMgr *DAT_0211a530;

/* =========================================================================
 * External Callees (non-batch targets)
 * ========================================================================= */
#define Gp3_MulU64                  FUN_0200a380
#define Gp3_StageEventLookup        FUN_02030a98
#define Gp3_NetPacketInitHeader     FUN_02036094
#define Gp3_NetPacketSetMeta        FUN_020360a4
#define Gp3_PartyCopyProfile        FUN_020381f4
#define Gp3_PlayerActionIsBusy      FUN_020390f4
#define Gp3_PlayerActionStart       FUN_02039108
#define Gp3_PartyCopyEquipBlock     FUN_02039534
#define Gp3_AreaRoomCopy            FUN_02041a08
#define Gp3_HandleObjectRelease     FUN_020472bc
#define Gp3_CallbackFxBaseCtor      FUN_0204add0
#define Gp3_CallbackFxBaseInit      FUN_0204b398
#define Gp3_PartyCopyStatEntry      FUN_0204e5f4
#define Gp3_SoundMgrGetInstance     FUN_0204f3b8
#define Gp3_StageModelSlotReset     FUN_02050be4
#define Gp3_EnemyPoolMgrCleanup     FUN_02051314
#define Gp3_EnemySpawnIsAvailable   FUN_020514ac
#define Gp3_BattleFxObjCtor         FUN_020526fc
#define Gp3_MemSetZero              MI_CpuFill8
#define Gp3_AreaRoomClearEmpty      FUN_0206d178
#define Gp3_AreaRoomSeedInit        FUN_0206d188
#define Gp3_AreaRoomBaseInit        FUN_0206d198
#define Gp3_FieldNodeInit           FUN_0206f558
#define Gp3_FollowCamCalcYaw        FUN_02070810
#define Gp3_FollowCamOnTransition   FUN_0207096c
#define Gp3_AreaSceneBaseCtor       FUN_020715a8
#define Gp3_FieldNodeRefresh        FUN_02071948
#define Gp3_ColliderSlotReset       FUN_02072400
#define Gp3_NetRecordTableRelease   FUN_020728c4
#define Gp3_NetRecordTableGet       FUN_020728d4
#define Gp3_NetRecordTableResetAll  FUN_020728ec
#define Gp3_NetFlowGetInstance      FUN_02072af0
#define Gp3_NetFlowRequest          FUN_02072c20
#define Gp3_NetSessionSubReset      FUN_02072f5c
#define Gp3_NetSessionReleaseViews  FUN_020730a8
#define Gp3_NetSessionHasLobby      FUN_02073954
#define Gp3_NetPeerQueryPair        FUN_0207472c
#define Gp3_NetPeerQueryA           FUN_0207490c
#define Gp3_NetPeerQueryB           FUN_02074930
#define Gp3_QuestTrackerCtor        FUN_02077800
#define Gp3_QuestTrackerSetFlow     FUN_02077cd8
#define Gp3_QuestCacheGetInstance   FUN_02077f3c
#define Gp3_QuestCacheGetSpriteA    FUN_02077fec
#define Gp3_QuestCacheGetSpriteB    FUN_02078038
#define Gp3_QuestCacheGetAreaId     FUN_020780b0
#define Gp3_QuestRngGetInstance     FUN_020780f4
#define Gp3_QuestRngNextMod         FUN_0207816c
#define Gp3_QuestModeStateReset     FUN_020783b0
#define Gp3_QuestSyncSlotPayload    FUN_02078a24
#define Gp3_ActorFxTableResetAll    FUN_0208084c
#define Gp3_ActorFxTableGetSlot     FUN_02080898
#define Gp3_ActorFxSlotSetup        FUN_020808c4
#define Gp3_AreaGenInitRoomList     FUN_02082be4
#define Gp3_RoomCandidateGet        FUN_02083534
#define Gp3_AreaSceneSubACtor       FUN_02083810
#define Gp3_AreaSceneSubBCtor       FUN_02083da8
#define Gp3_PartyStateIsOnline      FUN_02084bf8
#define Gp3_PartyApplyJoinData      FUN_02084dac
#define Gp3_PartyGetActorBySlot     FUN_0208558c
#define Gp3_PartyMgrCtor            FUN_02085914
#define Gp3_PartyMgrShutdown        FUN_02085e34
#define Gp3_SaveMgrGetInstance      FUN_02086e3c
#define Gp3_SaveBodyReset           FUN_02086edc
#define Gp3_SaveMgrIsBusy           FUN_020872c4
#define Gp3_SaveMgrDtor             FUN_0208747c
#define Gp3_SoundStopById           FUN_020b5ad8
#define Gp3_AllocRaw                FUN_020ba8a0
#define Gp3_FreeRaw                 FUN_020ba8b4
#define Gp3_AllocAligned            FUN_020ba8bc
#define Gp3_ZoneCardFinishCommit    FUN_020bd648
#define Gp3_FxMgrGetInstance        FUN_020be450
#define Gp3_FxMgrReleaseHandle      FUN_020bed1c
#define Gp3_ZoneCardFlushState      FUN_020c07a4
#define Gp3_RngAllocState           FUN_020c149c
#define Gp3_RngDestroyState         FUN_020c14dc
#define Gp3_ActionFxResetParam      FUN_020c1988
#define Gp3_ActionFxResetChannel    FUN_020c1ec4
#define Gp3_SpriteMgrGetInstance    FUN_020c1fc8
#define Gp3_SpriteMgrReleaseHandle  FUN_020c2624
#define Gp3_NetOverlayIsBusy        FUN_020c2e38
#define Gp3_NetPeerFooterInit       FUN_020c4434
#define Gp3_SaveSystemShutdown      FUN_020c4830
#define Gp3_NetSystemIsOnline       FUN_020c4848
#define Gp3_ZoneCardIsReady         FUN_020e2628

extern u64 FUN_0200a380(u64 a, u64 b);
extern u8 *FUN_02030a98(void *registry, u32 *event_id_ptr);
extern void FUN_02036094(void *pkt);
extern void FUN_020360a4(void *pkt, s32 group, s32 subtype, s32 size);
extern void FUN_020381f4(void *dst, void *src);
extern s32 FUN_020390f4(void *action_obj);
extern s32 FUN_02039108(void *action_obj, s32 cmd, u32 param, s32 flag);
extern void FUN_02039534(void *dst, void *src);
extern void FUN_02041a08(AreaRoomRecord *dst, const AreaRoomRecord *src);
extern void FUN_020472bc(void *obj);
extern void FUN_0204add0(void *fx);
extern void FUN_0204b398(void *fx);
extern void FUN_0204e5f4(PartyStatEntry *dst, PartyStatEntry *src);
extern void *FUN_0204f3b8(void);
extern void FUN_02050be4(StageModelSlot *slot);
extern void FUN_02051314(EnemyPoolMgr *mgr);
extern s32 FUN_020514ac(EnemySpawnEntry *entry);
extern BattleFxObj *FUN_020526fc(BattleFxObj *fx, void *arg_a, void *arg_b, void *arg_c, void *arg_d, u8 opt_e, u8 opt_f);
extern void FUN_0206d178(AreaRoomRecord *dst);
extern void FUN_0206d188(AreaRoomSeed *seed, u32 area_id, s32 kind, s32 rows, s32 flag, u32 param);
extern void FUN_0206d198(AreaRoomRecord *rec);
extern void FUN_0206f558(FieldNodeSlot *slot);
extern u32 FUN_02070810(FollowCamObj *cam, void *target_vec);
extern void FUN_0207096c(void *ctx, u32 option);
extern void FUN_020715a8(AreaSceneObj *scene);
extern void FUN_02071948(FieldNodeSlot *slot);
extern void FUN_02072400(ColliderSlot *slot);
extern void FUN_020728c4(void *table);
extern NetRecord *FUN_020728d4(NetRecordTable *table, s32 index);
extern void FUN_020728ec(NetRecordTable *table);
extern NetFlowMgr *FUN_02072af0(void);
extern s32 FUN_02072c20(NetFlowMgr *mgr, s32 mode, s32 arg);
extern void FUN_02072f5c(void *sub_info);
extern void FUN_020730a8(void);
extern s32 FUN_02073954(void);
extern s32 FUN_0207472c(void *peer_mgr, s32 param_a, s32 param_b);
extern s32 FUN_0207490c(void *peer_mgr, s32 peer_idx);
extern s32 FUN_02074930(void *peer_mgr, s32 peer_idx);
extern QuestTrackerObj *FUN_02077800(QuestTrackerObj *tracker);
extern void FUN_02077cd8(QuestTrackerObj *tracker, u32 flow_id, s32 arg_a, s32 arg_b);
extern void *FUN_02077f3c(void);
extern u32 FUN_02077fec(void *cache);
extern u32 FUN_02078038(void *cache);
extern s32 FUN_020780b0(void *cache);
extern void *FUN_020780f4(void);
extern u32 FUN_0207816c(void *rng, u32 limit);
extern void FUN_020783b0(QuestModeState *state);
extern void FUN_02078a24(s32 slot_idx, void *payload);
extern void FUN_0208084c(void *table);
extern void *FUN_02080898(s32 slot_idx);
extern void FUN_020808c4(void *record, s32 slot_idx, u32 value, u32 option);
extern void FUN_02082be4(AreaMapData *map_data, AreaRoomSeed *seed, s32 parent_idx);
extern RoomGridCell *FUN_02083534(RoomCandidateList *list, u32 index);
extern void FUN_02083810(void *sub_a);
extern void FUN_02083da8(void *sub_b);
extern s32 FUN_02084bf8(void *party_state);
extern void FUN_02084dac(void *profile, void *equip, void *palette, s32 slot_idx, u32 role_type);
extern PartyActorView *FUN_0208558c(s32 slot_idx);
extern PartyMgr *FUN_02085914(PartyMgr *mgr);
extern void FUN_02085e34(PartyMgr *mgr);
extern SaveMgr *FUN_02086e3c(void);
extern void FUN_02086edc(void *save_body);
extern s32 FUN_020872c4(SaveMgr *save_mgr);
extern void FUN_0208747c(SaveMgr *save_mgr);
extern void FUN_020b5ad8(void *sound_mgr, s32 sound_id);
extern void *FUN_020ba8a0(u32 size);
extern void FUN_020ba8b4(void *ptr);
extern void *FUN_020ba8bc(u32 size, u32 align);
extern void FUN_020bd648(void);
extern void *FUN_020be450(void);
extern void FUN_020bed1c(void *fx_mgr, u32 handle);
extern void FUN_020c07a4(void);
extern void *FUN_020c149c(u32 seed_lo, u32 seed_hi);
extern void FUN_020c14dc(void *rng_state);
extern void FUN_020c1988(s32 param);
extern void FUN_020c1ec4(s32 channel, u32 value);
extern void *FUN_020c1fc8(void);
extern void FUN_020c2624(void *sprite_mgr, u32 *handle_ptr);
extern s32 FUN_020c2e38(void);
extern void FUN_020c4434(void *footer);
extern void FUN_020c4830(void);
extern s32 FUN_020c4848(void);
extern s32 FUN_020e2628(void);

/* =========================================================================
 * Batch 11B Function Bridges (120 functions, 0x02050018..0x020870c8)
 * ========================================================================= */

/* Subsystem 1: Combat CallbackFx, StageModelSlot, EnemyPool & BattleFx (15) */
#define CallbackFx_Create                 FUN_02050018
#define CallbackFx_Ctor                   FUN_02050050
#define CallbackFx_Init                   FUN_020500e8
#define StageModelSlot_Acquire            FUN_02050b9c
#define StageModelSlot_Release            FUN_02050bc4
#define StageModelSlot_Ctor               FUN_02050c24
#define StageModelSlot_Delete             FUN_02050c54
#define StageModelSlot_BindResource       FUN_02050c70
#define CombatSubObj_InvokeCleanup        FUN_02050de0
#define EnemyPoolMgr_DestroyGlobal        FUN_02050e30
#define EnemyPoolMgr_NotifySpawnGlobal    FUN_02051450
#define EnemyPoolMgr_MarkWaveMember       FUN_02051468
#define BattleFxObj_Create                FUN_020526c8
#define BattleFxObj_Dtor                  FUN_02052830
#define BattleFxObj_Delete                FUN_02052850

/* Subsystem 2: Field Action, Camera, FieldNodePool & ColliderPool (15) */
#define PlayerAction_TriggerSpecial       FUN_02070020
#define FollowCam_SnapTargetYaw           FUN_02070870
#define FollowCam_ScheduleTransition      FUN_020708cc
#define ActionFxCtrl_Reset                FUN_02070e50
#define FieldRng_Next12Bit                FUN_02071188
#define FieldNodePool_Ctor                FUN_020718ac
#define FieldNodePool_EnsureAndRefresh    FUN_020718f8
#define FieldNodePool_RefreshArea         FUN_02071924
#define ColliderPool_AllocSlots           FUN_020723bc
#define ColliderPool_FreeSlots            FUN_02072430
#define ColliderPool_SetSlotParams        FUN_02072760
#define ColliderPool_SetSlotModeZero      FUN_020727b4
#define ColliderPool_SetSlotModeOne       FUN_020727e0
#define ColliderPool_ReleaseFlagged       FUN_02072858
#define NetRecordTable_Ctor               FUN_020728a0

/* Subsystem 3: NetSession, NetFlow, ZoneCard & HandleTable (22) */
#define NetRecord_Reset                   FUN_02072910
#define NetRecordTable_FindByPair         FUN_02072a14
#define NetRecordTable_FindNthByKey       FUN_02072a40
#define NetFlowMgr_EnsureGlobal           FUN_02072a98
#define NetFlowMgr_Ctor                   FUN_02072b08
#define NetFlowMgr_Update                 FUN_02072d60
#define NetSessionData_Reset              FUN_02072f3c
#define NetSessionCache_Reset             FUN_02072f94
#define NetSession_DestroyGlobal          FUN_02072fc0
#define NetSession_IsReadyForInput        FUN_0207340c
#define NetSession_GetLobbyParams         FUN_02073974
#define NetSession_QueryPeerA             FUN_02073aa8
#define NetSession_QueryPeerB             FUN_02073acc
#define NetSession_QueryPeerPair          FUN_02073b94
#define NetPeerMsg40_Init                 FUN_02073da4
#define NetPeerMsg60_Init                 FUN_02073dc4
#define NetSessionView_ConsumeEvent       FUN_02074024
#define ZoneCard_FlushPendingCommit       FUN_0207458c
#define ZoneCardPacket_Init               FUN_02074984
#define HandleTable_Alloc                 FUN_02074dbc
#define HandleTable_FreeAll               FUN_02074df4
#define HandleTable_Lookup                FUN_0207501c

/* Subsystem 4: QuestTracker, QuestSpriteCache, QuestRng & QuestHud (24) */
#define QuestTracker_DestroyGlobal        FUN_0207793c
#define QuestTracker_CreateGlobal         FUN_02077958
#define QuestTracker_CopyObjectives       FUN_02077b40
#define QuestTracker_SuspendFlow          FUN_02077bcc
#define QuestTracker_ResumeFlow           FUN_02077bec
#define QuestTracker_SetBankSlotFirst     FUN_02077c78
#define QuestTracker_GetBankSlotFirst     FUN_02077c98
#define QuestTracker_GetBankSlotSecond    FUN_02077cb0
#define QuestTracker_SetFadeParams        FUN_02077db0
#define QuestTracker_SetRewardParams      FUN_02077e34
#define QuestSpriteCache_ReleaseSlot0     FUN_02077fcc
#define QuestSpriteCache_ReleaseSlot1     FUN_02078018
#define QuestSpriteCache_ReleaseSlot2     FUN_0207808c
#define QuestRng_CreateGlobal             FUN_020780b4
#define QuestRng_DestroyGlobal            FUN_020780d0
#define QuestRng_Ctor                     FUN_02078100
#define QuestRng_Dtor                     FUN_0207811c
#define QuestSpawnPoint_SetTransform      FUN_020781e0
#define QuestStory_GetOnlineBonusScore    FUN_0207832c
#define QuestModeState_Copy               FUN_020783c0
#define QuestModeState_InitAndReset       FUN_020787f0
#define QuestReg_BindSlot                 FUN_02078d74
#define QuestBanner_CreateGlobal          FUN_02079120
#define QuestHud_GetSpriteBySelector      FUN_020792ec

/* Subsystem 5: ActorFx, AreaMapData, RoomGen & AreaCam (18) */
#define ActorFxTable_DestroyGlobal        FUN_02080824
#define ActorFxTable_SetupBySlot          FUN_0208087c
#define ActorFxSlot_ClearSound            FUN_02080af4
#define StageEvent_MarkTriggered          FUN_02081cd4
#define AreaRoomRecord_Reset              FUN_0208286c
#define AreaMapData_InitDefaultRooms      FUN_02082bbc
#define AreaMapData_CopyRoom              FUN_02082ed0
#define AreaMapData_CopyFixedRoom         FUN_02082efc
#define AreaMapData_GetNeighborId         FUN_02082f88
#define AreaMapData_GetRoomPtr            FUN_02082fac
#define RoomGridCell_Reset                FUN_020832c4
#define RoomDirStack_InitShuffled         FUN_02083430
#define RoomDir_GetOpposite               FUN_020834c0
#define RoomCandidateList_Pop             FUN_02083518
#define RoomCandidateList_PickRandom      FUN_02083544
#define RoomCandidateList_Shuffle         FUN_02083590
#define RoomCandidateMap_BuildFromList    FUN_020835c0
#define AreaScene_Ctor                    FUN_02083654

/* Subsystem 6: PartyMgr, PartySlot & SaveMgr (26) */
#define PartyIdHolder_Dtor                FUN_02084b94
#define PartyIdHolder_Delete              FUN_02084ba8
#define PartyIdHolder_Reset               FUN_02084bc4
#define PartyMgr_GetFirstActiveUid        FUN_02084cc8
#define PartyMgr_ClassifySlotMatch        FUN_02084d1c
#define PartyMgr_GetOrCreateGlobal        FUN_02084d48
#define PartyMgr_DestroyGlobal            FUN_02084d78
#define PartyMgr_SetSlotEquip             FUN_020850f8
#define PartyMgr_SetSlotPalette           FUN_02085128
#define PartyMgr_SetSlotProfile           FUN_02085158
#define PartyMgr_GetActiveMode            FUN_02085438
#define PartyMgr_GetActiveAreaId          FUN_0208546c
#define PartyMgr_GetSlotActor             FUN_0208555c
#define PartyMgr_GetNpcSlotActor          FUN_02085684
#define PartyMgr_GetGuestSlotActor        FUN_020856bc
#define PartyMgr_Dtor                     FUN_02085978
#define PartyMgr_Delete                   FUN_0208598c
#define PartySlotSnapshot_Copy            FUN_02085e0c
#define PartyJoinPacket_Apply             FUN_02085f8c
#define PartyMgr_SetSlotStats             FUN_02086500
#define PartyMgr_GetSlotStats             FUN_0208652c
#define PartyMgr_SetSlotSyncRec           FUN_0208657c
#define PartyMemberSyncRec_Copy           FUN_020865bc
#define PartyMgr_GetSlotSyncRec           FUN_020865d0
#define SaveMgr_DestroyGlobal             FUN_02086e14
#define SaveMgr_ClearSaveBody             FUN_020870c8

/* Prototypes for batch-internal cross-calls */
extern CallbackFxObj *FUN_02050018(u32 mode, CallbackFxHandler handler, void *ctx, u32 arg);
extern CallbackFxObj *FUN_02050050(CallbackFxObj *fx);
extern void FUN_020500e8(CallbackFxObj *fx, u32 mode, CallbackFxHandler handler, void *ctx, u32 arg);
extern void FUN_02050c70(StageModelSlot *slot, void *resource);
extern void FUN_02051468(EnemyPoolMgr *pool, EnemySpawnQueryArg *query);
extern FieldNodePool *FUN_020718ac(FieldNodePool *pool);
extern void FUN_02071924(FieldNodePool *pool);
extern NetFlowMgr *FUN_02072b08(NetFlowMgr *mgr);
extern void FUN_02072f94(NetSessionCache *cache);
extern QuestRngHolder *FUN_02078100(QuestRngHolder *holder);
extern QuestRngHolder *FUN_0207811c(QuestRngHolder *holder);
extern AreaRoomRecord *FUN_02082fac(AreaMapData *map_data, s32 room_idx);
extern void FUN_02084bc4(PartyIdHolder *holder);
extern PartyMemberSyncRec *FUN_020865bc(PartyMemberSyncRec *dst, PartyMemberSyncRec *src);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_GAMEPLAY_V3_H */
