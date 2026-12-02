/* Clean-room structs, constants, and symbol bridges for Phantasy Star Zero
 * FieldChat / NpcChatBox, Minimap / WorldRng / LootDropMgr / NpcCooldownGrid,
 * KillTracker, Stage Interactive Objects, TextTable / FieldUI, and
 * FieldEffectMgr / WorldFx / QuestEventObj subsystems (0x020963d8..0x0209ffbc).
 */
#ifndef PSZ_WORLD_FX_H
#define PSZ_WORLD_FX_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ========================================================================= */
/* Helper Macros (keep casts / enum-bool / bit-tests out of .c bodies)       */
/* ========================================================================= */

typedef enum WorldFxBoolEnum {
    WORLDFX_ENUM_FALSE = 0,
    WORLDFX_ENUM_TRUE = 1
} WorldFxBoolEnum;

#define WORLDFX_FLAG_ENUM(flags, mask) \
    (((flags) & (mask)) ? WORLDFX_ENUM_TRUE : WORLDFX_ENUM_FALSE)

#define WORLDFX_FLAG_ENUM_TEST(flags, mask) \
    ((((flags) & (mask)) ? WORLDFX_ENUM_TRUE : WORLDFX_ENUM_FALSE) != 0)

#define WORLDFX_FLAG_ENUM_ZERO(flags, mask) \
    ((((flags) & (mask)) ? WORLDFX_ENUM_TRUE : WORLDFX_ENUM_FALSE) == 0)

#define WORLDFX_BIT_TEST_BOOL(mask, bit) \
    ((((mask) & (1u << (bit))) != 0))

#define WORLDFX_IS_NONZERO(val) \
    ((val) != 0)

#define WORLDFX_HI32(val64) \
    ((u32)((val64) >> 32))

#define WORLDFX_MUL_HI32_U64(val64, bound) \
    (((val64) >> 32) * (u64)(bound))

#define WORLDFX_U8_VAL(val) \
    ((u8)(val))

#define WORLDFX_SUB_IN_RANGE_U32(val, base, max_delta) \
    ((u32)((u8)(val) - (base)) <= (max_delta))

#define KILL_TRACKER_SAFE_DELETE_BITSET(slot_field) \
    do {                                            \
        KillBitSet *cur_set = (slot_field);         \
        if (cur_set) {                              \
            if (cur_set) {                          \
                BitSet_Dtor(cur_set);               \
                psz_delete(cur_set);                \
            }                                       \
            (slot_field) = 0;                       \
        }                                           \
    } while (0)

/* ========================================================================= */
/* Constants & Bitmasks                                                      */
/* ========================================================================= */

/* FieldChat / NpcChatBox */
#define FIELD_CHAT_TRIGGER_COUNT        7
#define FIELD_CHAT_ENTRY_CLEAR_BYTES    6
#define FIELD_CHAT_SLOT_FALLBACK        5
#define FIELD_CHAT_ACTIVE_BIT_SLOTS     5
#define FIELD_CHAT_COLLECT_LIMIT        3
#define NPC_CHAT_DISPLAY_FRAMES         30

/* Minimap / FieldZoneGrid / FieldGauge / WorldEventMgr */
#define FIELD_ZONE_GRID_SLOTS           15
#define FIELD_GAUGE_MIN_PERCENT         0
#define FIELD_GAUGE_MAX_PERCENT         100
#define FIELD_GAUGE_MAX_FX              0x64000
#define FIELD_GAUGE_SCALE_FLOAT         0x45800000
#define QUEST_DIFFICULTY_INDEX          13
#define QUEST_DIFFICULTY_HARD           1
#define QUEST_DIFFICULTY_SUPER_HARD     2
#define QUEST_TIER_LIMIT_NORMAL         3
#define QUEST_TIER_LIMIT_HARD           4
#define QUEST_TIER_LIMIT_SUPER_HARD     5
#define MINIMAP_CELL_INVALID            (-1)
#define MINIMAP_NODE_COORD_COUNT        3
#define MINIMAP_DIST_INF                50001
#define WORLD_EVENT_TABLE_CAPACITY      16
#define WORLD_EVENT_STATE_READY         3
#define WORLD_EVENT_SLOT_COUNT          2

/* LootDropMgr / NpcCooldownGrid / NpcDialogueTimer */
#define LOOT_CAT_WEAPON                 0
#define LOOT_CAT_ARMOR                  1
#define LOOT_CAT_CONSUMABLE             3
#define LOOT_SUBCAT_MAG                 0x11
#define LOOT_SUBCAT_SPECIAL_ITEM        1
#define LOOT_BONUS_SLOT_COUNT           5
#define LOOT_PERCENT_BASE               100
#define LOOT_ARMOR_MAX_SLOTS            4
#define LOOT_ARMOR_SLOT_CLEAR_MASK      0xfe3fffffu
#define LOOT_ARMOR_SLOT_SHIFT           22
#define NPC_COOLDOWN_GLOBAL_COUNT       7
#define NPC_COOLDOWN_PLAYER_COUNT       4
#define NPC_COOLDOWN_PLAYER_STRIDE      28
#define NPC_COOLDOWN_PLAYER_ACTIVE_COLS 27
#define NPC_COOLDOWN_ACTIVE             1
#define NPC_COOLDOWN_TIMER_BIAS         2
#define NPC_DIALOGUE_FILTER_CAT_SPECIAL 5
#define NPC_DIALOGUE_RANDOM_MAX_FRAMES  30ull

/* KillTracker */
#define KILL_TRACKER_SLOT_BIT_COUNT     160u
#define KILL_TRACKER_BLOCK_BIT_COUNT    40u
#define KILL_TRACKER_CATEGORY_COUNT     20
#define KILL_TRACKER_SLOTS_PER_CAT      4
#define KILL_TRACKER_BITS_PER_SLOT      2
#define KILL_TRACKER_CAT_BIT_STRIDE     8

/* Stage Interactive Objects & NetSync */
#define STAGE_NET_FLAG_HOST             1u
#define STAGE_NET_FLAG_LOCKED           2u
#define STAGE_TRAP_SYNC_FLAG_ACTIVE     1u
#define STAGE_TRAP_SYNC_FLAG_SENT       4u
#define STAGE_TRAP_SYNC_FLAG_ALT        8u
#define STAGE_SWITCH_SYNC_FLAG_SENT     1u
#define STAGE_SWITCH_SYNC_FLAG_DONE     2u
#define STAGE_GATE_SYNC_FLAG_OPEN       1u
#define STAGE_GATE_SYNC_FLAG_SENT       2u
#define STAGE_GATE_SYNC_FLAG_ALT        4u
#define STAGE_SYNC_PKT_KIND_INIT        1
#define STAGE_SYNC_PKT_KIND_READY       3
#define STAGE_SYNC_PKT_GROUP            5
#define STAGE_SYNC_PKT_SUB_SWITCH       8
#define STAGE_SYNC_PKT_SUB_GATE         9

/* TextTable & FieldUI */
#define HUD_DECIMAL_MAX                 99
#define HUD_DECIMAL_TEN                 10
#define HUD_ASCII_ZERO                  '0'
#define TEXT_TABLE_PACKET_KIND          3
#define FIELD_HUD_TIER_COUNT            3
#define FIELD_HUD_PROMPT_SPECIAL_ID     11
#define FIELD_HUD_RESULT_FLAG_SPECIAL   1u
#define FIELD_HUD_RESULT_FLAG_NORMAL    2u

/* FieldEffectMgr / WorldFx / QuestEventObj */
#define WORLDFX_SLOT_TYPE_COUNT         5
#define WORLDFX_SLOT_ARRAY_LEN          3
#define WORLDFX_PATH_BUF_BYTES          0x80
#define FIELD_EFFECT_RES_INVALID        0xffffu
#define FIELD_EFFECT_DEFAULT_LAYER      4
#define FIELD_EFFECT_NAME_MAX_LEN       63u
#define FIELD_EFFECT_FILE_ALIGN         16
#define WORLD_AREA_FLAG_CLEANUP         0x80u
#define WORLDFX_PORTAL_NODE_ACTIVE_BIT  1u
#define WORLDFX_PORTAL_EVENT_GROUP      4
#define WORLDFX_PORTAL_EVENT_ENTER      2
#define WORLDFX_PORTAL_EVENT_EXIT       3
#define QUEST_EVENT_FLAG_TRIGGERED      1u
#define QUEST_EVENT_FLAG_COMPLETED      2u
#define QUEST_EVENT_FLAG_ALL_MASK       3u
#define QUEST_SAVE_FLAG_COUNT           256
#define QUEST_SAVE_BITS_PER_WORD        32

/* ========================================================================= */
/* Subsystem 1: FieldChat & NpcChatBox Structs                               */
/* ========================================================================= */

typedef struct WorldAreaKey {
    s32 fields[5];                      /* +0x00..+0x13 */
} WorldAreaKey;

typedef struct WorldAreaManager {
    u32 _unk00;                         /* +0x00 */
    u16 area_flags;                     /* +0x04: bit 0x80 = portal cleanup active */
    u16 _pad06;                         /* +0x06 */
} WorldAreaManager;

typedef struct FieldChatSlotTable {
    s32 slots[10];                      /* +0x00..+0x27 */
} FieldChatSlotTable;

typedef struct FieldChatEntry {
    u8 raw_bytes[6];                    /* +0x00..+0x05 */
    u8 flag_a;                          /* +0x06 */
    u8 flag_b;                          /* +0x07 */
} FieldChatEntry;

typedef struct NpcCooldownGrid {
    s8 global_slots[8];                 /* +0x00..+0x07 (7 active global slots + pad) */
    s8 player_rows[4][28];              /* +0x08..+0x77 (4 players x 28 slots) */
} NpcCooldownGrid;

typedef struct NpcChatBox {
    u8 _unk00[0x6c];                    /* +0x00..+0x6b */
    u32 msg_id;                         /* +0x6c */
    u8 _unk70[6];                       /* +0x70..+0x75 */
    u16 display_timer;                  /* +0x76 */
    NpcCooldownGrid cooldown_grid;      /* +0x78..+0xef */
} NpcChatBox;

typedef struct FieldChatMgr {
    s32 active_flag;                    /* +0x00 */
    s32 max_rank;                       /* +0x04 */
    u32 _unk08[6];                      /* +0x08..+0x1f */
    NpcChatBox *chat_box;               /* +0x20 */
    u16 seen_mask;                      /* +0x24 */
    u16 pending_mask;                   /* +0x26 */
    FieldChatEntry entry;               /* +0x28..+0x2f */
} FieldChatMgr;

typedef struct FieldChatValKeyPair {
    s32 value;                          /* +0x00 */
    s32 key;                            /* +0x04 */
} FieldChatValKeyPair;

typedef struct FieldChatValKeyMap {
    s32 _unk00;                         /* +0x00 */
    s32 count;                          /* +0x04 */
    FieldChatValKeyPair entries[1];     /* +0x08 */
} FieldChatValKeyMap;

typedef struct FieldChatKeyValPair {
    s32 key;                            /* +0x00 */
    s32 value;                          /* +0x04 */
} FieldChatKeyValPair;

typedef struct FieldChatKeyValMap {
    s32 _unk00;                         /* +0x00 */
    s32 count;                          /* +0x04 */
    FieldChatKeyValPair entries[1];     /* +0x08 */
} FieldChatKeyValMap;

typedef struct FieldChatTag {
    s8 category;                        /* +0x00 */
    s8 sub_id;                          /* +0x01 */
} FieldChatTag;

/* ========================================================================= */
/* Subsystem 2: Minimap, WorldRng, LootDropMgr & NpcCooldownGrid Structs     */
/* ========================================================================= */

typedef struct FieldZoneGrid {
    s32 zone_id;                        /* +0x00 */
    s32 _unk04[19];                     /* +0x04..+0x4f */
    s32 slot_ids[FIELD_ZONE_GRID_SLOTS];/* +0x50..+0x8b */
    s32 _unk8c;                         /* +0x8c */
    s32 slot_counts[FIELD_ZONE_GRID_SLOTS]; /* +0x90..+0xcb */
} FieldZoneGrid;

typedef struct FieldGauge {
    s32 _unk00[4];                      /* +0x00..+0x0f */
    fx32 ratio_fx;                      /* +0x10 */
} FieldGauge;

typedef struct MinimapCell {
    s16 cell_id;                        /* +0x00 (-1 = empty) */
    s8 flags;                           /* +0x02 */
    s8 state;                           /* +0x03 */
} MinimapCell;

typedef struct MinimapNode {
    u8 _unk00[0x14];                    /* +0x00..+0x13 */
    u16 coords[MINIMAP_NODE_COORD_COUNT]; /* +0x14..+0x19 */
    u16 _unk1a;                         /* +0x1a */
    u16 dist_sentinel;                  /* +0x1c (50001 = unset) */
    u8 _unk1e[6];                       /* +0x1e..+0x23 */
} MinimapNode;                          /* 36 (0x24) bytes */

typedef struct MinimapNodeList {
    u16 node_count;                     /* +0x00 */
    u16 _pad02;                         /* +0x02 */
    MinimapNode *nodes;                 /* +0x04 */
} MinimapNodeList;

typedef struct WorldEventEntry {
    u8 _unk00;                          /* +0x00 */
    u8 _unk01;                          /* +0x01 */
    u8 event_id;                        /* +0x02 */
    u8 triggered;                       /* +0x03 */
    u32 out_val;                        /* +0x04 */
} WorldEventEntry;                      /* 8 bytes */

typedef struct WorldEventTable {
    u8 _unk00[0x1c];                    /* +0x00..+0x1b */
    WorldEventEntry entries[WORLD_EVENT_TABLE_CAPACITY]; /* +0x1c..+0x9b */
    s32 entry_count;                    /* +0x9c */
    u8 _unkA0[0x0c];                    /* +0xa0..+0xab */
    void *ctx;                          /* +0xac */
} WorldEventTable;

typedef struct WorldEventMgr {
    s32 state;                          /* +0x00 (3 = ready) */
    u32 _unk04[3];                      /* +0x04..+0x0f */
    u32 slot_counts[WORLD_EVENT_SLOT_COUNT]; /* +0x10..+0x17 */
} WorldEventMgr;

typedef struct WorldLcgState {
    u64 state;                          /* +0x00 */
    u64 mult;                           /* +0x08 */
    u64 inc;                            /* +0x10 */
} WorldLcgState;

typedef struct LootItemDesc {
    u8 category;                        /* +0x00 */
    u8 sub_category;                    /* +0x01 */
    u16 _unk02;                         /* +0x02 */
    u32 attr_word;                      /* +0x04: bits 22..24 = armor slot count */
} LootItemDesc;

typedef struct LootArmorRecord {
    u16 _unk00;                         /* +0x00 */
    u16 _pad_bits : 10;
    u16 slot_cap : 3;                   /* +0x02 bits 10..12 */
} LootArmorRecord;

typedef struct LootDropMgr {
    u8 _unk00[0x17a];                   /* +0x000..+0x179 */
    u8 bonus_rates[1][LOOT_BONUS_SLOT_COUNT]; /* +0x17a */
} LootDropMgr;

typedef struct NpcDialogueEntryInfo {
    s16 _unk00;                         /* +0x00 */
    s16 flags;                          /* +0x02 */
} NpcDialogueEntryInfo;

typedef struct NpcDialogueCondBody {
    s8 category;                        /* +0x00 */
    s8 sub_flag;                        /* +0x01 */
} NpcDialogueCondBody;

typedef struct NpcDialogueCond {
    s32 _unk00;                         /* +0x00 */
    NpcDialogueCondBody body;           /* +0x04..+0x05 */
} NpcDialogueCond;

typedef struct NpcDialogueTimerOwner {
    u32 _unk00[2];                      /* +0x00..+0x07 */
    void *listener;                     /* +0x08 */
} NpcDialogueTimerOwner;

typedef struct NpcDialogueTimer {
    u32 _unk00[2];                      /* +0x00..+0x07 */
    s32 delay_frames;                   /* +0x08 */
    NpcDialogueTimerOwner *owner;       /* +0x0c */
} NpcDialogueTimer;

/* ========================================================================= */
/* Subsystem 3: KillTracker Structs                                          */
/* ========================================================================= */

typedef struct KillBitSet {
    u32 _unk00[3];                      /* +0x00..+0x0b */
    u32 bit_count;                      /* +0x0c */
} KillBitSet;                           /* 16 (0x10) bytes */

typedef struct KillTracker {
    KillBitSet *slot_bits;              /* +0x00: 20 categories x 4 slots x 2 bits = 160 bits */
    KillBitSet *block_bits;             /* +0x04: 20 blocks x 2 bits = 40 bits */
} KillTracker;

/* ========================================================================= */
/* Subsystem 4: Stage Interactive Objects & NetSync Structs                  */
/* ========================================================================= */

typedef struct StageObjTrigger {
    u32 _opaque[2];                     /* 8 bytes */
} StageObjTrigger;

typedef struct StageNetOwnerFlags {
    u8 flags;                           /* +0x00: bit 0 = host/owner, bit 1 = locked */
} StageNetOwnerFlags;

typedef struct StageTrapDesc {
    u8 _unk00[0x12];                    /* +0x00..+0x11 */
    s8 trap_param;                      /* +0x12 */
} StageTrapDesc;

typedef struct StageObjNetId {
    s8 id_bytes[3];                     /* +0x00..+0x02 */
    u8 id_hi;                           /* +0x03 */
} StageObjNetId;

typedef struct StageTrapSyncPacket {
    u32 header[2];                      /* +0x00..+0x07 */
    fx32 pos_x;                         /* +0x08 */
    fx32 pos_y;                         /* +0x0c */
    fx32 pos_z;                         /* +0x10 */
    u32 _unk14;                         /* +0x14 */
    u8 _unk18;                          /* +0x18 */
    s8 trap_param;                      /* +0x19 */
    u16 _pad1a;                         /* +0x1a */
} StageTrapSyncPacket;                  /* 28 (0x1c) bytes */

typedef struct StageNetSyncPacket {
    s8 kind;                            /* +0x00 */
    s8 reserved_1;                      /* +0x01 */
    s8 group_id;                        /* +0x02 */
    s8 sub_opcode;                      /* +0x03 */
    s8 net_id[3];                       /* +0x04..+0x06 */
    u8 net_id_hi;                       /* +0x07 */
    s8 action_arg;                      /* +0x08 */
    s8 pad_bytes[3];                    /* +0x09..+0x0b */
} StageNetSyncPacket;                   /* 12 (0x0c) bytes */

typedef struct StageTrapObj {
    u32 _unk00;                         /* +0x00 */
    StageTrapDesc *desc;                /* +0x04 */
    u8 _unk08[0x14];                    /* +0x08..+0x1b */
    VecFx32 pos;                        /* +0x1c..+0x27 */
    u32 _unk28;                         /* +0x28 */
    u16 state_id;                       /* +0x2c */
    u16 _pad2e;                         /* +0x2e */
    u8 _unk30[0x1c];                    /* +0x30..+0x4b */
    StageNetOwnerFlags *net_owner;      /* +0x4c */
    u8 _unk50[0xd8];                    /* +0x50..+0x127 */
    StageObjTrigger trigger_a;          /* +0x128..+0x12f */
    StageObjTrigger trigger_b;          /* +0x130..+0x137 */
    u8 _unk138[8];                      /* +0x138..+0x13f */
    s32 sync_flags;                     /* +0x140 */
    u8 _unk144[0x14];                   /* +0x144..+0x157 */
    u32 sync_param;                     /* +0x158 */
} StageTrapObj;

typedef struct StageSwitchObj {
    u8 _unk00[0x1c];                    /* +0x00..+0x1b */
    VecFx32 pos;                        /* +0x1c..+0x27 */
    u32 _unk28;                         /* +0x28 */
    u16 state_id;                       /* +0x2c */
    u16 _pad2e;                         /* +0x2e */
    u8 _unk30[0x1c];                    /* +0x30..+0x4b */
    StageNetOwnerFlags *net_owner;      /* +0x4c */
    u8 _unk50[0xd8];                    /* +0x50..+0x127 */
    StageObjTrigger trigger_a;          /* +0x128..+0x12f */
    StageObjTrigger trigger_b;          /* +0x130..+0x137 */
    StageObjTrigger trigger_c;          /* +0x138..+0x13f */
    u8 _unk140[8];                      /* +0x140..+0x147 */
    s32 sync_flags;                     /* +0x148 */
} StageSwitchObj;

typedef struct StageGateObj {
    u8 _unk00[0x1c];                    /* +0x00..+0x1b */
    VecFx32 pos;                        /* +0x1c..+0x27 */
    u32 _unk28;                         /* +0x28 */
    u16 state_id;                       /* +0x2c */
    u16 _pad2e;                         /* +0x2e */
    u8 _unk30[0x1c];                    /* +0x30..+0x4b */
    StageNetOwnerFlags *net_owner;      /* +0x4c */
    u8 _unk50[0xdc];                    /* +0x50..+0x12b */
    StageObjTrigger trigger_a;          /* +0x12c..+0x133 */
    StageObjTrigger trigger_b;          /* +0x134..+0x13b */
    u32 sync_flags;                     /* +0x13c */
} StageGateObj;

/* ========================================================================= */
/* Subsystem 5: TextTable & FieldUI Structs                                  */
/* ========================================================================= */

typedef struct TextTable {
    u32 _unk00;                         /* +0x00 */
    u16 *group_offsets;                 /* +0x04 */
    u16 *entry_offsets;                 /* +0x08 */
    char *string_pool;                  /* +0x0c */
} TextTable;

typedef struct TextTableMgr {
    TextTable *table;                   /* +0x00 */
} TextTableMgr;

typedef struct TextTablePacket {
    u8 kind;                            /* +0x00 (3 = text lookup) */
    u8 group_id;                        /* +0x01 */
    u8 entry_idx;                       /* +0x02 */
} TextTablePacket;

typedef struct FieldHudContext {
    u8 _unk00[0x20];                    /* +0x00..+0x1f */
    s8 row_idx;                         /* +0x20 */
    s8 layer_idx;                       /* +0x21 */
    s8 col_idx;                         /* +0x22 */
} FieldHudContext;

typedef struct FieldHudPromptOwner {
    u32 _unk00;                         /* +0x00 */
    NpcChatBox *chat_box;               /* +0x04 */
    s32 *player_slot_ptr;               /* +0x08 */
    u32 _unk0c[9];                      /* +0x0c..+0x2f */
    s32 active_flag;                    /* +0x30 */
    u32 _unk34[7];                      /* +0x34..+0x4f */
    u32 result_flags;                   /* +0x50 */
} FieldHudPromptOwner;

typedef struct FieldHudPrompt {
    u32 _unk00;                         /* +0x00 */
    s32 prompt_id;                      /* +0x04 */
    u32 _unk08;                         /* +0x08 */
    FieldHudPromptOwner *owner;         /* +0x0c */
} FieldHudPrompt;

/* ========================================================================= */
/* Subsystem 6: FieldEffectMgr, WorldFx & QuestEventObj Structs              */
/* ========================================================================= */

typedef struct WorldFxSlot {
    s16 type_id;                        /* +0x00 */
    s16 sub_id;                         /* +0x02 */
} WorldFxSlot;                          /* 4 bytes */

typedef struct WorldFxActiveSlot {
    WorldFxSlot desc;                   /* +0x00..+0x03 */
    s32 value;                          /* +0x04 */
} WorldFxActiveSlot;                    /* 8 bytes */

typedef struct WorldFxSlotMgr {
    u32 _unk00[3];                      /* +0x00..+0x0b */
    WorldFxSlot pending[WORLDFX_SLOT_ARRAY_LEN]; /* +0x0c..+0x17 */
    WorldFxActiveSlot active[WORLDFX_SLOT_ARRAY_LEN]; /* +0x18..+0x2f */
} WorldFxSlotMgr;

typedef struct WorldFxSlotArray {
    u8 _unk00[0x0e];                    /* +0x00..+0x0d */
    WorldFxSlot slots[WORLDFX_SLOT_ARRAY_LEN]; /* +0x0e..+0x19 */
} WorldFxSlotArray;

typedef struct WorldFxLoader {
    u8 _unk00[0x34];                    /* +0x00..+0x33 */
    s32 load_ctx;                       /* +0x34 */
} WorldFxLoader;

typedef struct FieldEffectResource {
    u8 _unk00[0xa8];                    /* +0x00..+0xa7 */
    u32 fx_param;                       /* +0xa8 */
} FieldEffectResource;

typedef struct FieldEffectObj {
    u8 _unk00[0x44];                    /* +0x00..+0x43 */
    u16 res_group;                      /* +0x44 */
    u16 res_id;                         /* +0x46 */
    u32 _unk48[2];                      /* +0x48..+0x4f */
    FieldEffectResource *res_handle;    /* +0x50 */
} FieldEffectObj;

typedef struct FieldEffectMgr {
    u32 _opaque;                        /* +0x00 */
} FieldEffectMgr;

typedef struct WorldFxEntity {
    u8 _unk00[0x1c];                    /* +0x00..+0x1b */
    VecFx32 pos;                        /* +0x1c..+0x27 */
    u32 _unk28;                         /* +0x28 */
    u16 state_id;                       /* +0x2c */
    u16 _pad2e;                         /* +0x2e */
    u8 _unk30[0x3c];                    /* +0x30..+0x6b */
    s32 timer;                          /* +0x6c */
} WorldFxEntity;

typedef struct WorldFxPortalNode {
    u8 _unk00[0x20];                    /* +0x00..+0x1f */
    u16 node_flags;                     /* +0x20: bit 0 = portal active */
} WorldFxPortalNode;

typedef struct WorldFxPortalObj {
    void *vtable;                       /* +0x00 (DAT_020fb870) */
    u32 _unk04[3];                      /* +0x04..+0x0f */
    WorldFxPortalNode *owner_node;      /* +0x10 */
    u32 _unk14[2];                      /* +0x14..+0x1b */
    VecFx32 pos;                        /* +0x1c..+0x27 */
    u8 _unk28[6];                       /* +0x28..+0x2d */
    u8 phase;                           /* +0x2e */
    u8 _unk2f[5];                       /* +0x2f..+0x33 */
    StageObjTrigger trigger_0;          /* +0x34..+0x3b */
    StageObjTrigger trigger_1;          /* +0x3c..+0x43 */
    StageObjTrigger trigger_2;          /* +0x44..+0x4b */
    StageObjTrigger trigger_3;          /* +0x4c..+0x53 */
} WorldFxPortalObj;

typedef struct QuestEventDesc {
    u32 _unk00[6];                      /* +0x00..+0x17 */
    s32 save_flag_idx;                  /* +0x18 */
} QuestEventDesc;

typedef struct QuestSaveData {
    u8 _unk00[3404];                    /* +0x000..+0xd4b */
    u32 quest_event_bits[8];            /* +0xd4c..+0xd6b (256 flags) */
} QuestSaveData;

typedef struct QuestEventObj {
    u8 _unk00[0x44];                    /* +0x00..+0x43 */
    QuestEventDesc *desc;               /* +0x44 */
    u8 _unk48[0x10];                    /* +0x48..+0x57 */
    StageObjTrigger trigger;            /* +0x58..+0x5f */
    u32 flags;                          /* +0x60: bit 0 = triggered, bit 1 = completed */
    u32 _unk64;                         /* +0x64 */
    u32 event_id;                       /* +0x68 */
} QuestEventObj;

/* ========================================================================= */
/* Global Data Symbol Bridges (exact ROM relocation symbol names)            */
/* ========================================================================= */

#define g_ArmorSlotProbTable            DAT_020f474c
#define g_FieldHudIconTable             DAT_020f4a74
#define g_FieldHudPaletteTable          DAT_020f4abc
#define g_FieldHudTierBaseTable         D_020f4b04
#define g_WorldFxPathTemplates          D_020f4b28
#define g_FieldChatTriggerTable         D_020fb1b8
#define g_WorldFxPortalVtable           DAT_020fb870
#define g_WorldAreaMgr                  DAT_02108c64
#define g_ResMgr                        DAT_02108c84
#define g_QuestModeStateAlias           D_0211a3c4
#define g_LootDropMgr                   DAT_0211a50c
#define g_GameConfig                    DAT_0211a51c
#define g_FieldChatSlotTable            DAT_0211a5d8
#define g_WorldEventMgr                 DAT_0211a61c
#define g_TextTableMgr                  DAT_0211a624
#define g_FieldEffectMgrSlot            DAT_0211a62c
#define g_ActiveQuestEvent              data_0211a630
#define g_WorldRngState                 DAT_0211c844

extern u8 DAT_020f474c[][4];
extern const u32 DAT_020f4a74[][3][2];
extern const u32 DAT_020f4abc[][3][2];
extern u32 D_020f4b04[];
extern const char *D_020f4b28[];
extern u32 D_020fb1b8[];
extern char DAT_020fb870[];
extern WorldAreaManager *DAT_02108c64;
extern void *DAT_02108c84;
extern s8 D_0211a3c4[];
extern LootDropMgr *DAT_0211a50c;
extern char DAT_0211a51c[];
extern s32 DAT_0211a5d8[];
extern WorldEventMgr *DAT_0211a61c;
extern TextTableMgr *DAT_0211a624;
extern FieldEffectMgr *DAT_0211a62c[];
extern QuestEventObj *data_0211a630[];
extern u64 DAT_0211c844[3];

/* ========================================================================= */
/* Batch 6C Readable Function Bridges (100 functions)                        */
/* ========================================================================= */

/* Subsystem 1: FieldChat & NpcChatBox (12) */
#define FieldChat_HasAnyPendingSlot     FUN_020963d8
#define FieldChat_GetTriggerCode        FUN_02096424
#define FieldChatEntry_Init             FUN_0209657c
#define FieldChatMgr_Init               FUN_020965b0
#define FieldChatMgr_UpdateField        FUN_02096754
#define FieldChatMgr_IsTriggerPending   FUN_020967cc
#define FieldChatMap_FindValueByKey     FUN_0209685c
#define FieldChatMap_FindSlotByKey      FUN_02096880
#define FieldChatMgr_SetTriggerBit      FUN_02096920
#define FieldChatMgr_CollectActiveBits  FUN_02096958
#define FieldChatMgr_TriggerEvent       FUN_020969a8
#define FieldChatTag_Copy               FUN_02096c84

/* Subsystem 2: Minimap, FieldGrid, WorldRng, LootDropMgr & NpcCooldownGrid (24) */
#define NpcChatBox_PostMessage          FUN_02098030
#define FieldZoneShape_Dtor             FUN_02099f10
#define FieldZoneGrid_Reset             FUN_02099f1c
#define FieldGauge_SetPercent           FUN_0209a478
#define FieldDifficulty_GetTierLimit    FUN_0209a4d4
#define MinimapCell_Reset               FUN_0209a80c
#define MinimapGrid_Cleanup             FUN_0209a8d4
#define MinimapNodeList_Reset           FUN_0209a9d8
#define WorldRng_NextBounded            FUN_0209ad1c
#define WorldEventTable_Evaluate        FUN_0209ad54
#define WorldEventMgr_IsReady           FUN_0209aeec
#define WorldEventMgr_GetSlotCount      FUN_0209af3c
#define LootRng_NextBounded             FUN_0209bed0
#define LootDropMgr_RollItemAttrs       FUN_0209bf08
#define LootDropMgr_RollBonusMask       FUN_0209c21c
#define LootDropMgr_RollArmorSlots      FUN_0209c28c
#define LootDropMgr_RollWeightedSlot    FUN_0209c2c8
#define NpcCooldownGrid_Tick            FUN_0209c6b8
#define NpcCooldownGrid_MarkActive      FUN_0209c714
#define NpcCooldownGrid_SetTimer        FUN_0209c734
#define NpcCooldownGrid_ClearSlot       FUN_0209c754
#define NpcCooldownGrid_IsActive        FUN_0209c774
#define NpcDialogueFilter_AllowEntry    FUN_0209c864
#define NpcDialogueTimer_Start          FUN_0209c954

/* Subsystem 3: KillTracker (8) */
#define KillTracker_Ctor                FUN_0209cf20
#define KillTracker_Dtor                FUN_0209cf54
#define KillTracker_Reset               FUN_0209cf8c
#define KillTracker_MarkCategorySlot    FUN_0209cfa8
#define KillTracker_MarkBlockBit        FUN_0209cfd8
#define KillTracker_GetTotal            FUN_0209cffc
#define KillTracker_GetBlockCount       FUN_0209d018
#define KillTracker_GetCategorySlotCount FUN_0209d054

/* Subsystem 4: Stage Interactive Objects & NetSync (19) */
#define StageTrapObj_CheckCondition     FUN_0209b2cc
#define StageTrapObj_GetPosition        FUN_0209b830
#define StageTrapObj_GetStateId         FUN_0209b840
#define StageTrapObj_TriggerAction      FUN_0209b844
#define StageTrapObj_BroadcastActivate  FUN_0209b84c
#define StageTrapObj_GetSyncParam       FUN_0209b8bc
#define StageSwitchObj_CheckCondition   FUN_0209d294
#define StageSwitchObj_BuildSyncPacket  FUN_0209d5f8
#define StageObjRng_NextBounded         FUN_0209d630
#define StageSwitchObj_BroadcastActivate FUN_0209d668
#define StageSwitchObj_NoopHook         FUN_0209d6cc
#define StageSwitchObj_GetPosition      FUN_0209d6d0
#define StageSwitchObj_GetStateId       FUN_0209d6e0
#define StageGateObj_CheckCondition     FUN_0209d96c
#define StageGateObj_BroadcastActivate  FUN_0209db30
#define StageGateObj_BuildSyncPacket    FUN_0209db7c
#define StageGateObj_NoopHook           FUN_0209dbb4
#define StageGateObj_GetPosition        FUN_0209dbb8
#define StageGateObj_GetStateId         FUN_0209dbc8

/* Subsystem 5: TextTable & FieldUI (8) */
#define HudNumber_FormatTwoDigit        FUN_0209cb80
#define TextTableMgr_ResolvePacket      FUN_0209e180
#define TextTable_LookupEntry           FUN_0209e294
#define FieldHud_GetIconId              FUN_0209e2b4
#define FieldHud_GetPaletteId           FUN_0209e2e8
#define FieldHud_SubtractTierBase       FUN_0209e390
#define FieldHud_GetAdjustedTierHalf    FUN_0209e3ac
#define FieldHud_TryCompletePrompt      FUN_0209e3cc

/* Subsystem 6: FieldEffectMgr, WorldFx & QuestEventObj (29) */
#define WorldFxObj_NoopHookA            FUN_0209ead8
#define WorldFxObj_NoopHookB            FUN_0209eadc
#define WorldFxObj_GetPosition          FUN_0209eae0
#define WorldFxObj_GetStateId           FUN_0209eaf0
#define WorldFxSlotMgr_RemoveType       FUN_0209ed6c
#define WorldFxSlot_Clear               FUN_0209ede8
#define WorldFxSlotMgr_FindFreeSlot     FUN_0209ef64
#define WorldFxLoader_RequestAsync      FUN_0209f014
#define FieldEffectMgr_GetInstance      FUN_0209f170
#define FieldEffectObj_EnsureResource   FUN_0209f290
#define FieldEffectObj_ReleaseResource  FUN_0209f2bc
#define FieldEffectMgr_CopyName         FUN_0209f2d0
#define FieldEffectMgr_LoadTexture      FUN_0209f3a4
#define FieldEffectObj_SetParam         FUN_0209f404
#define WorldFxEntity_Dtor              FUN_0209f4e8
#define WorldFxEntity_DeletingDtor      FUN_0209f4f4
#define WorldFxEntity_NoopHook          FUN_0209f59c
#define WorldFxEntity_UpdateTimer       FUN_0209f79c
#define WorldFxProp_Dtor                FUN_0209f9c4
#define WorldFxProp_DeletingDtor        FUN_0209f9d0
#define WorldFxPortal_Dtor              FUN_0209fb2c
#define WorldFxPortal_DeletingDtor      FUN_0209fb84
#define WorldFxPortal_Update            FUN_0209fbe0
#define WorldFxPortal_CheckTrigger      FUN_0209fc20
#define WorldFxPortal_HandleEvent       FUN_0209fc78
#define QuestEventObj_Activate          FUN_0209ff00
#define QuestEventObj_Dispatch          FUN_0209ff70
#define QuestEventObj_RegisterActive    FUN_0209ffa0
#define QuestEventObj_OnComplete        FUN_0209ffbc

/* ========================================================================= */
/* External Callee Bridges                                                   */
/* ========================================================================= */

#define FieldGauge_ApplyRatio           FUN_02009814
#define FieldGauge_ConvertRatio         FUN_02009c84
#define StageObjBase_Dtor               FUN_020303bc
#define StageObjBase_Update             FUN_0203041c
#define StageObjChild_Dtor              FUN_020306fc
#define StageObjChild_IsReady           FUN_02030700
#define StageObjChild_Arm               FUN_02030808
#define StageObj_ReadNetId              FUN_02030da8
#define AreaManager_GetCurrentKey       FUN_02032dfc
#define WorldFxPortal_EmitEvent         FUN_02033658
#define WorldEvent_IsBlocked            FUN_02033704
#define ResMgr_RegisterTex              FUN_02037bd0
#define ColliderShape_Release           FUN_02044bbc
#define FieldEffect_AcquireResource     FUN_02046c70
#define FieldEffect_ReleaseResource     FUN_02046c94
#define AreaKey_IsValid                 FUN_0206d1fc
#define AreaKey_GetCityVariant          FUN_0206d36c
#define QuestTracker_GetInstance        FUN_02077930
#define QuestTracker_StartEvent         FUN_02077db0
#define BitSet_Init                     FUN_0207f048
#define BitSet_Dtor                     FUN_0207f060
#define BitSet_GetBit                   FUN_0207f078
#define BitSet_SetBit                   FUN_0207f0b4
#define BitSet_ClearAll                 FUN_0207f178
#define ItemParamDB_GetArmorRecord      FUN_020845a8
#define GameConfig_IsSingleplayer       FUN_02084be8
#define SaveMgr_GetInstance             FUN_02086e3c
#define SaveMgr_GetActiveSave           FUN_020870c4
#define FieldChatEntry_InitSub          FUN_02096598
#define FieldChatMgr_GetTriggerRank     FUN_020967f0
#define NpcChatBox_Update               FUN_02097de8
#define NpcDialogue_NotifyListener      FUN_0209882c
#define MinimapGrid_Destroy             FUN_0209a888
#define WorldEventTable_CheckEntry      FUN_0209ad88
#define StageTrapObj_BuildSyncPacket    FUN_0209b680
#define StageTrapObj_ExecuteAction      FUN_0209baf0
#define LootDrop_RollPercent            FUN_0209beac
#define LootDropMgr_RollMagAttrs        FUN_0209bf5c
#define LootDropMgr_RollWeaponAttrs     FUN_0209c034
#define LootDropMgr_RollSpecialItem     FUN_0209c314
#define LootDropMgr_GetStageDiffIndex   FUN_0209c3b8
#define FieldHud_IsDisabled             FUN_0209e31c
#define WorldFxSlot_Copy                FUN_0209ecf0
#define WorldFxSlot_IsValid             FUN_0209ed38
#define WorldFxLoader_OnLoaded          FUN_0209f060
#define WorldFxPortal_Activate          FUN_0209fce8
#define WorldFxPortal_Deactivate        FUN_0209fd04
#define WorldFxLoader_QueueAsync        FUN_020ba0c8
#define File_LoadAligned                FUN_020ba374
#define NetSession_SendPacket           FUN_020bce3c
#define ColliderMgr_GetInstance         FUN_020be450
#define ColliderMgr_RegisterZone        FUN_020be490
#define ColliderMgr_HasZone             FUN_020be4d8

/* ========================================================================= */
/* Prototypes                                                                */
/* ========================================================================= */

/* Batch 6C readable targets */
extern s32 FUN_020963d8(void);
extern u32 FUN_02096424(s32 trigger_idx);
extern FieldChatEntry *FUN_0209657c(FieldChatEntry *entry);
extern FieldChatMgr *FUN_020965b0(FieldChatMgr *mgr);
extern void FUN_02096754(FieldChatMgr *mgr);
extern s32 FUN_020967cc(FieldChatMgr *mgr, s32 trigger_id);
extern s32 FUN_0209685c(FieldChatValKeyMap *map_tbl, s32 target_key);
extern s32 FUN_02096880(FieldChatKeyValMap *map_tbl, s32 target_key);
extern void FUN_02096920(FieldChatMgr *mgr, u32 trigger_idx);
extern s32 FUN_02096958(FieldChatMgr *mgr, s32 *out_ids);
extern s32 FUN_020969a8(FieldChatMgr *mgr, s32 trigger_idx);
extern void FUN_02096c84(FieldChatTag *dst_tag, const FieldChatTag *src_tag);

extern void FUN_02098030(NpcChatBox *chat_box, u32 msg_id);
extern void *FUN_02099f10(void *zone_shape);
extern void FUN_02099f1c(FieldZoneGrid *zone_grid);
extern void FUN_0209a478(FieldGauge *gauge, s32 percent);
extern s32 FUN_0209a4d4(void);
extern void FUN_0209a80c(MinimapCell *cell);
extern void FUN_0209a8d4(void *grid);
extern void FUN_0209a9d8(void *unused_ctx, MinimapNodeList *node_list);
extern u32 FUN_0209ad1c(u32 upper_bound);
extern void FUN_0209ad54(WorldEventTable *table);
extern s32 FUN_0209aeec(void);
extern u32 FUN_0209af3c(s32 slot_idx);
extern u32 FUN_0209bed0(WorldLcgState *rng, u32 upper_bound);
extern void FUN_0209bf08(LootItemDesc *item_desc, s32 roll_ctx);
extern s32 FUN_0209c21c(LootDropMgr *drop_mgr, u32 *out_mask);
extern void FUN_0209c28c(LootDropMgr *drop_mgr, LootItemDesc *item_desc, s32 roll_ctx);
extern s32 FUN_0209c2c8(u8 (*prob_table)[4], s32 max_slots);
extern void FUN_0209c6b8(NpcCooldownGrid *grid);
extern void FUN_0209c714(NpcCooldownGrid *grid, s32 player_idx, s32 slot_idx);
extern void FUN_0209c734(NpcCooldownGrid *grid, s32 player_idx, s32 slot_idx, u32 timer_val);
extern void FUN_0209c754(NpcCooldownGrid *grid, s32 player_idx, s32 slot_idx);
extern s32 FUN_0209c774(NpcCooldownGrid *grid, s32 player_idx, s32 slot_idx);
extern s32 FUN_0209c864(void *unused_ctx, NpcDialogueEntryInfo *entry_info, NpcDialogueCond *cond);
extern void FUN_0209c954(NpcDialogueTimer *timer, s32 unused_mode, s32 delay_frames);

extern KillTracker *FUN_0209cf20(KillTracker *tracker);
extern KillTracker *FUN_0209cf54(KillTracker *tracker);
extern void FUN_0209cf8c(KillTracker *tracker);
extern void FUN_0209cfa8(KillTracker *tracker, s32 cat_idx, s32 slot_idx, s32 bit_idx);
extern void FUN_0209cfd8(KillTracker *tracker, s32 block_idx, s32 bit_idx);
extern u32 FUN_0209cffc(KillTracker *tracker);
extern s32 FUN_0209d018(KillTracker *tracker, s32 block_idx);
extern s32 FUN_0209d054(KillTracker *tracker, s32 cat_idx, s32 slot_idx);

extern s32 FUN_0209b2cc(StageTrapObj *trap_obj, s32 check_mode);
extern void FUN_0209b830(VecFx32 *out_pos, StageTrapObj *trap_obj);
extern s32 FUN_0209b840(StageTrapObj *trap_obj);
extern void FUN_0209b844(StageTrapObj *trap_obj);
extern void FUN_0209b84c(StageTrapObj *trap_obj);
extern u32 FUN_0209b8bc(StageTrapObj *trap_obj);
extern s32 FUN_0209d294(StageSwitchObj *switch_obj, s32 check_mode);
extern void FUN_0209d5f8(StageNetSyncPacket *out_pkt, const StageObjNetId *net_id, s32 action_arg);
extern u32 FUN_0209d630(WorldLcgState *rng, u32 upper_bound);
extern void FUN_0209d668(StageSwitchObj *switch_obj);
extern void FUN_0209d6cc(void);
extern void FUN_0209d6d0(VecFx32 *out_pos, StageSwitchObj *switch_obj);
extern s32 FUN_0209d6e0(StageSwitchObj *switch_obj);
extern s32 FUN_0209d96c(StageGateObj *gate_obj, s32 check_mode);
extern void FUN_0209db30(StageGateObj *gate_obj);
extern void FUN_0209db7c(StageNetSyncPacket *out_pkt, const StageObjNetId *net_id, s32 action_arg);
extern void FUN_0209dbb4(void);
extern void FUN_0209dbb8(VecFx32 *out_pos, StageGateObj *gate_obj);
extern s32 FUN_0209dbc8(StageGateObj *gate_obj);

extern void FUN_0209cb80(char *out_buf, s32 num_val);
extern void *FUN_0209e180(TextTablePacket *pkt);
extern void *FUN_0209e294(TextTable *table, u32 group_idx, u32 entry_idx);
extern u32 FUN_0209e2b4(FieldHudContext *hud_ctx);
extern u32 FUN_0209e2e8(FieldHudContext *hud_ctx);
extern s32 FUN_0209e390(u32 raw_val, s32 tier_idx);
extern s32 FUN_0209e3ac(u32 raw_val, s32 tier_idx);
extern void FUN_0209e3cc(FieldHudPrompt *prompt);

extern void FUN_0209ead8(void);
extern void FUN_0209eadc(void);
extern void FUN_0209eae0(VecFx32 *out_pos, WorldFxEntity *fx_obj);
extern s32 FUN_0209eaf0(WorldFxEntity *fx_obj);
extern void FUN_0209ed6c(WorldFxSlotMgr *slot_mgr, s16 target_type);
extern void FUN_0209ede8(WorldFxSlot *slot);
extern u32 FUN_0209ef64(WorldFxSlotArray *slot_arr);
extern s32 FUN_0209f014(WorldFxLoader *loader, WorldFxSlot *slot_desc);
extern FieldEffectMgr *FUN_0209f170(void);
extern void FUN_0209f290(FieldEffectObj *fx_obj);
extern void FUN_0209f2bc(FieldEffectObj *fx_obj);
extern void FUN_0209f2d0(char *dst_name, const char *src_name);
extern void FUN_0209f3a4(const char *file_path, void **out_buf, u16 *out_tex_handle);
extern void FUN_0209f404(FieldEffectObj *fx_obj, u32 param_val);
extern void *FUN_0209f4e8(void *entity);
extern void *FUN_0209f4f4(void *entity);
extern void FUN_0209f59c(void);
extern void FUN_0209f79c(WorldFxEntity *entity);
extern void *FUN_0209f9c4(void *prop);
extern void *FUN_0209f9d0(void *prop);
extern WorldFxPortalObj *FUN_0209fb2c(WorldFxPortalObj *portal);
extern WorldFxPortalObj *FUN_0209fb84(WorldFxPortalObj *portal);
extern void FUN_0209fbe0(WorldFxPortalObj *portal);
extern s32 FUN_0209fc20(WorldFxPortalObj *portal, u32 trigger_idx);
extern void FUN_0209fc78(WorldFxPortalObj *portal, s32 event_mode);
extern void FUN_0209ff00(QuestEventObj *event_obj);
extern void FUN_0209ff70(QuestEventObj *event_obj, s32 action_mode);
extern void FUN_0209ffa0(QuestEventObj *event_obj);
extern void FUN_0209ffbc(void);

/* External callees */
extern void FUN_02009814(s32 scaled_val, s32 scale_const);
extern s32 FUN_02009c84(fx32 ratio_fx);
extern void FUN_020303bc(void *obj);
extern void FUN_0203041c(void *obj);
extern void FUN_020306fc(StageObjTrigger *trigger);
extern s32 FUN_02030700(StageObjTrigger *trigger);
extern void FUN_02030808(StageObjTrigger *trigger, s32 active_flag, s32 mode);
extern void FUN_02030da8(StageObjNetId *out_id, void *stage_obj);
extern void FUN_02032dfc(WorldAreaKey *out_key, WorldAreaManager *area_mgr);
extern void FUN_02033658(s32 event_group, s32 event_id, VecFx32 *pos);
extern s32 FUN_02033704(void);
extern u32 FUN_02037bd0(void *res_mgr, void *tex_buf);
extern void FUN_02044bbc(void *shape);
extern FieldEffectResource *FUN_02046c70(u32 res_group, u32 res_id, s32 layer_id);
extern void FUN_02046c94(FieldEffectResource *res_handle);
extern s32 FUN_0206d1fc(WorldAreaKey *key);
extern s32 FUN_0206d36c(WorldAreaKey *key, s32 mode);
extern void *FUN_02077930(void);
extern void FUN_02077db0(void *quest_tracker, u32 event_id, void (*on_complete)(void));
extern KillBitSet *FUN_0207f048(void *raw_mem, u32 bit_count);
extern void FUN_0207f060(KillBitSet *bit_set);
extern s32 FUN_0207f078(KillBitSet *bit_set, s32 *out_val, s32 bit_idx);
extern void FUN_0207f0b4(KillBitSet *bit_set, u32 bit_idx);
extern void FUN_0207f178(KillBitSet *bit_set);
extern LootArmorRecord *FUN_020845a8(LootItemDesc *item_desc);
extern s32 FUN_02084be8(char *game_config);
extern void *FUN_02086e3c(void);
extern QuestSaveData *FUN_020870c4(void *save_mgr);
extern void FUN_02096598(FieldChatEntry *entry);
extern s32 FUN_020967f0(FieldChatMgr *mgr, s32 trigger_id);
extern void FUN_02097de8(NpcChatBox *chat_box);
extern void FUN_0209882c(void *listener);
extern void FUN_0209a888(void *grid);
extern s32 FUN_0209ad88(void *ctx, s32 event_id, u32 *out_val);
extern void FUN_0209b680(StageTrapSyncPacket *out_pkt, StageObjNetId *net_id, s32 kind);
extern void FUN_0209baf0(StageTrapObj *trap_obj);
extern u32 FUN_0209beac(u32 bound);
extern void FUN_0209bf5c(LootDropMgr *drop_mgr, LootItemDesc *item_desc, s32 roll_ctx);
extern void FUN_0209c034(LootDropMgr *drop_mgr, LootItemDesc *item_desc, s32 roll_ctx);
extern void FUN_0209c314(LootItemDesc *item_desc);
extern s32 FUN_0209c3b8();
extern s32 FUN_0209e31c(FieldHudContext *hud_ctx);
extern void FUN_0209ecf0(WorldFxSlot *dst_slot, WorldFxSlot *src_slot);
extern s32 FUN_0209ed38(WorldFxSlot *slot_desc);
extern void FUN_0209f060(void);
extern void FUN_0209fce8(WorldFxPortalObj *portal);
extern void FUN_0209fd04(WorldFxPortalObj *portal);
extern s32 FUN_020ba0c8(char *path_buf, s32 load_ctx, void (*on_loaded)(void), WorldFxLoader *loader);
extern void *FUN_020ba374(const char *file_path, u32 *out_size, s32 align);
extern void FUN_020bce3c(void *packet);
extern void *FUN_020be450(void);
extern void FUN_020be490(void *collider_mgr, s32 zone_id);
extern s32 FUN_020be4d8(void *collider_mgr, s32 zone_id);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_WORLD_FX_H */
