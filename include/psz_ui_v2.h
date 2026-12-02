/* Clean-room structs, constants, inline helpers, and symbol bridges for
 * Phantasy Star Zero Batch 10C readable layer: Stage Interactive Objects &
 * Switches, Play-Record / Item Catalog / Title Ledger, 2D HUD / Touch Menu /
 * Mag & Chat History, Actor Combat Stats & Shop UI Panels, and Inventory /
 * Equip Bag & Room-Map Generator (ARM9 0x020a002c..0x020b26f0).
 */
#ifndef PSZ_UI_V2_H
#define PSZ_UI_V2_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Domain constants ---- */
#define STAGE_DOOR_OBJ_BYTES            100u
#define STAGE_DOOR_ANGLE_MUTED          3640u
#define STAGE_DOOR_ANGLE_OPEN           0u
#define STAGE_DOOR_HEIGHT_BIAS          4096u
#define STAGE_BARRIER_TRIG_BYTES        108u
#define STAGE_SWITCH_PANEL_BYTES        80u
#define STAGE_PORTAL_SWITCH_BYTES       96u
#define STAGE_PORTAL_ACTIVATED_BIT      0x00000001u
#define STAGE_PORTAL_EVENT_ID           10
#define STAGE_MULTI_SWITCH_BYTES        332u
#define STAGE_RELAY_SWITCH_BYTES        108u
#define STAGE_RELAY_STATE_ARMED         1u
#define STAGE_RELAY_MODE_PRIMARY        0
#define STAGE_RELAY_MODE_ACTIVE         1
#define STAGE_RELAY_MODE_INACTIVE       2
#define STAGE_RELAY_MODE_AUX            3
#define STAGE_RELAY_MODE_ALT            4
#define STAGE_GATE_SWITCH_BYTES         380u
#define STAGE_GATE_ACTIVE_BIT           0x00000040u
#define STAGE_GATE_SFX_GROUP            3
#define STAGE_GATE_SFX_ID               9

#define CATALOG_DLG_ID_NONE             (-1)
#define CATALOG_DLG_MSG_GROUP           1
#define PLAY_RECORD_VISITED_BIT         0x0004u
#define PLAY_RECORD_RANK_SLOT           7
#define PLAY_RECORD_PRIMARY_SLOT        0
#define PLAY_RECORD_COUNTER_LIMIT       1u
#define PLAY_RECORD_COUNTER_MAX         9999
#define PLAY_RECORD_BYTE_INC_MAX_IDX    6
#define PLAY_RECORD_BYTE_MAX_MIN_IDX    7
#define PLAY_RECORD_BYTE_MAX_MAX_IDX    9
#define PLAY_RECORD_BYTE_MIN_MIN_IDX    10
#define PLAY_RECORD_BYTE_MIN_MAX_IDX    14
#define PLAY_RECORD_BYTE_CAP            255u
#define PLAY_RECORD_DIFF_COUNT          3u
#define ITEM_CATALOG_CATEGORY_COUNT     17
#define ITEM_CATALOG_COMPLETE_PCT       100u
#define WEAPON_USAGE_SLOT_COUNT         7
#define TITLE_LEDGER_SLOT_COUNT         12

#define HUD_MGR_BYTES                   172u
#define HUD_SLOT_GROUP_COUNT            4
#define TOUCH_BTN_STATE_BYTES           24u
#define TOUCH_BTN_SELECTED_BIT          0x0004u
#define TOUCH_BTN_INDEX_NONE            (-1)
#define HUD_INPUT_REPEAT_MASK           8u
#define VCHAT_TAB_DEFAULT_PAGE          6
#define VCHAT_TAB_PRESET_PAGE           7
#define VCHAT_TAB_DRAW_PAGE             8
#define CHAT_LOG_PAGE_BTN_COUNT         3
#define CHAT_LOG_PAGE_BTN_BASE          7
#define CHAT_LOG_PAGE_BTN_MASK          16

#define MAG_ITEM_CATEGORY               0u
#define MAG_ITEM_SUBTYPE                17u
#define MAG_TYPE_MAX_COUNT              33
#define MAG_ATTR_BUCKET_COUNT           5
#define MAG_TIER_1_LIMIT                1
#define MAG_TIER_2_LIMIT                5
#define MAG_TIER_3_LIMIT                13
#define MAG_TIER_4_LIMIT                25
#define MAG_TIER_5_LIMIT                33
#define MAG_TIER_1                      1
#define MAG_TIER_2                      2
#define MAG_TIER_3                      3
#define MAG_TIER_4                      4
#define MAG_TIER_5                      5

#define SPAWN_TIMER_MGR_BYTES           56u
#define SPAWN_TIMER_SLOT_TOTAL          6
#define SPAWN_TIMER_SPECIAL_SLOT        2
#define SPAWN_TIMER_UNIT_SCALE          5400
#define PLAYER_COND_DURATION_SCALE      122880u
#define PLAYER_COND_PRIMARY_KIND        0
#define PLAYER_COND_SECONDARY_KIND      1
#define PLAYER_COND_REVIVE_ARG          34
#define PLAYER_COND_FRAMES_PER_SEC      30u

#define CHAT_RING_ENTRY_BYTES           772u
#define CHAT_RING_VISIBLE_ROWS          3

#define ACTOR_HIT_FLAG_ENABLED          0x00000001u
#define ACTOR_EFFECT_SLOT_COUNT         7
#define ACTOR_PANEL_SLOT_COUNT          4

#define SHOP_BANNER_OBJ_BYTES           52u
#define SHOP_BANNER_BASE_TYPE           35
#define SHOP_BANNER_PORTAL_TYPE         2
#define SHOP_TEXT_LAYER_MODE            2
#define SHOP_PREVIEW_MODE_A             0u
#define SHOP_PREVIEW_MODE_B             1u
#define SHOP_SCROLL_ROW_BYTES           772u
#define SHOP_SCROLL_PANEL_BYTES         60u

#define ITEM_BAG_SLOT_NONE              (-1)
#define EQUIP_BAG_UNIT_CATEGORY         2u
#define EQUIP_BAG_PLAYER_COUNT          4u
#define EQUIP_BAG_PLAYER_BIT_SHIFT      3u

#define ROOM_TIER_TOTAL                 3
#define ROOM_TIER_MAX_IDX               2
#define ROOM_EXIT_CAP                   2
#define ROOM_QUEUE_MAX_SLOTS            20
#define ROOM_PICK_NONE                  (-1)

/* ---- Inline helpers (keep function bodies cast-free & lint-clean) ---- */
static inline s32 UiV2_BoolToInt(s32 cond)
{
    return cond != 0;
}

static inline void *UiV2_CallbackAddr(void (*callback)(void))
{
    return (void *)callback;
}

static inline u32 UiV2_HalfU16(u16 value)
{
    return ((u32)value) >> 1;
}

/* C++ delete / SAFE_DELETE idioms (matching MWCCARM nested null-check emission) */
#define UI_DELETE_PLAIN(ptr)            do { if (ptr) psz_delete(ptr); } while (0)
#define UI_DELETE_VIRTUAL(obj)          do { if (obj) (obj)->vtable[1](obj); } while (0)
#define UI_DELETE_WITH_DTOR(ptr, dtor)  do { if (ptr) { dtor(ptr); psz_delete(ptr); } } while (0)
#define UI_SAFE_DESTROY_SINGLETON(slot, dtor)                                 \
    do {                                                                      \
        void *_inst = (slot);                                                 \
        if (_inst) {                                                          \
            if (_inst) {                                                      \
                UI_DELETE_WITH_DTOR(_inst, dtor);                             \
                (slot) = 0;                                                   \
            }                                                                 \
        }                                                                     \
    } while (0)
#define UI_SAFE_DESTROY_VIRTUAL_SINGLETON(slot)                               \
    do {                                                                      \
        UiVtableObj *_inst = (slot);                                          \
        if (_inst) {                                                          \
            if (_inst) {                                                      \
                UI_DELETE_VIRTUAL(_inst);                                     \
                (slot) = 0;                                                   \
            }                                                                 \
        }                                                                     \
    } while (0)

/* ---- Struct definitions ---- */

typedef struct UiVtableObj {
    void (**vtable)(void *);            /* +0x00 */
} UiVtableObj;

typedef struct StageChildSlot {
    u32 words[2];                       /* 8 bytes */
} StageChildSlot;

typedef struct StageVec3U32 {
    u32 x;                              /* +0x00 */
    u32 y;                              /* +0x04 */
    u32 z;                              /* +0x08 */
} StageVec3U32;

/* StageDoorObj (100B): FUN_020a002c..FUN_020a0304 */
typedef struct StageDoorObj {
    u8 _pad00[0x1c];                    /* +0x00..+0x1b */
    StageVec3U32 position;              /* +0x1c..+0x27 */
    u8 _pad28[0x08];                    /* +0x28..+0x2f */
    u8 sub_obj[0x30];                   /* +0x30..+0x5f */
    u16 open_angle;                     /* +0x60 (96) */
    u16 _pad62;                         /* +0x62 */
} StageDoorObj;

/* StageBarrierTrigger (108B): FUN_020a0394..FUN_020a0458 */
typedef struct StageBarrierTrigger {
    u8 _pad00[0x38];                    /* +0x00..+0x37 */
    u8 collider_trigger[0x34];          /* +0x38..+0x6b */
} StageBarrierTrigger;

/* StageSwitchPanel (80B): FUN_020a0590..FUN_020a0658 */
typedef struct StageSwitchPanel {
    u8 _pad00[0x34];                    /* +0x00..+0x33 */
    StageChildSlot slot_a;              /* +0x34 (52) */
    StageChildSlot slot_b;              /* +0x3c (60) */
    StageChildSlot slot_c;              /* +0x44 (68) */
} StageSwitchPanel;

/* StagePortalSwitch (96B): FUN_020a1908..FUN_020a1a54 */
typedef struct StagePortalSwitch {
    u8 _pad00[0x30];                    /* +0x00..+0x2f */
    u8 sub_obj[0x18];                   /* +0x30 (48) */
    StageChildSlot trigger_a;           /* +0x48 (72) */
    StageChildSlot trigger_b;           /* +0x50 (80) */
    u32 state_flags;                    /* +0x58 (88) */
    s32 notify_mode;                    /* +0x5c (92) */
} StagePortalSwitch;

/* StageMultiSwitch (332B): FUN_020a336c..FUN_020a3510 */
typedef struct StageMultiSwitch {
    u8 _pad00[0x30];                    /* +0x00..+0x2f */
    u8 res_base[0x1c];                  /* +0x30 (48) */
    u8 zone_shape[0xd8];                /* +0x4c (76) */
    StageChildSlot slots[4];            /* +0x124..+0x143 (292..316) */
} StageMultiSwitch;

/* StageRelaySwitch (108B): FUN_020a3888..FUN_020a3a30 */
typedef struct StageRelaySwitch {
    u8 _pad00[0x2e];                    /* +0x00..+0x2d */
    u8 relay_state;                     /* +0x2e (46) */
    u8 _pad2f;                          /* +0x2f */
    u8 portal_sub[0x18];                /* +0x30 (48) */
    StageChildSlot slot_primary;        /* +0x48 (72) */
    StageChildSlot slot_alt;            /* +0x50 (80) */
    StageChildSlot slot_active;         /* +0x58 (88) */
    StageChildSlot slot_aux;            /* +0x60 (96) */
} StageRelaySwitch;

/* StageGateSwitch (380B): FUN_020a3b50..FUN_020a416c */
typedef struct StageGateSwitch {
    u8 _pad00[0x1c];                    /* +0x00..+0x1b */
    StageVec3U32 position;              /* +0x1c..+0x27 (28) */
    u8 _pad28[0x08];                    /* +0x28..+0x2f */
    u8 res_base[0x1c];                  /* +0x30 (48) */
    u8 zone_shape[0xd8];                /* +0x4c (76) */
    StageChildSlot slots[5];            /* +0x124..+0x14b (292..324) */
} StageGateSwitch;

/* CatalogDialog (24B): FUN_020a0ac8..FUN_020a0cc8 */
typedef struct CatalogDialog {
    void *vtable;                       /* +0x00 */
    s32 msg_table_id;                   /* +0x04 */
    s32 selected_id;                    /* +0x08 */
    u32 state;                          /* +0x0c */
    u32 flags;                          /* +0x10 */
    void *work_buf;                     /* +0x14 */
} CatalogDialog;

/* PlayRecord & SaveExtraBlock: FUN_020a0ce8..FUN_020a15a4 */
typedef struct PlayRecordStats {
    u8 _pad00[0x8e];                    /* +0x00..+0x8d */
    s16 counters[1];                    /* +0x8e (142) */
    u8 _pad90[0x09];                    /* +0x90..+0x98 */
    u8 byte_stats[15];                  /* +0x99..+0xa7 (153..167) */
    u8 _pada8[0x14];                    /* +0xa8..+0xbb */
    u16 diff_high_scores[3];            /* +0xbc..+0xc1 (188) */
} PlayRecordStats;

typedef struct PlayRecordData {
    u32 _unk00;                         /* +0x00 */
    u16 flags;                          /* +0x04 */
    u8 _pad06[0xe6];                    /* +0x06..+0xeb */
    PlayRecordStats stats;              /* +0xec (236) */
} PlayRecordData;

typedef struct SaveExtraBlock {
    u8 _pad00[0x644];                   /* +0x000..+0x643 (1604) */
    PlayRecordData play_record;         /* +0x644 (1604) */
} SaveExtraBlock;

typedef struct ActiveSaveSlot {
    u8 _pad00[0x20];                    /* +0x00..+0x1f */
    s8 difficulty_id;                   /* +0x20 (32) */
} ActiveSaveSlot;

typedef struct TitleSlotEntry {
    u8 raw[60];                         /* 0x3c bytes per slot */
} TitleSlotEntry;

typedef struct TitleLedger {
    TitleSlotEntry slots[12];           /* +0x000..+0x2cf (720 bytes) */
    u32 unlocked_mask;                  /* +0x2d0 (720) */
} TitleLedger;

/* 2D HUD & Touch Menu: FUN_020a43fc..FUN_020a74e8 */
typedef struct HudSlotGroup {
    u8 _pad00[0x0c];                    /* +0x00..+0x0b */
    void *text_layers[4];               /* +0x0c..+0x1b (12) */
    UiVtableObj *widgets[4];            /* +0x1c..+0x2b (28) */
} HudSlotGroup;

typedef struct TouchMenuBase {
    void *vtable;                       /* +0x00 */
} TouchMenuBase;

typedef struct TouchBtnRecord {
    u8 _pad00[0x0d];                    /* +0x00..+0x0c */
    u8 init_flags;                      /* +0x0d (13) */
    u8 _pad0e[0x06];                    /* +0x0e..+0x13 */
} TouchBtnRecord;                       /* 20 bytes */

typedef struct TouchButtonGrid {
    u8 _pad00[0x4c];                    /* +0x00..+0x4b */
    TouchBtnRecord *records;            /* +0x4c (76) */
    s32 record_count;                   /* +0x50 (80) */
    u16 btn_flags[64];                  /* +0x54..+0xd3 (84) */
    s32 active_index;                   /* +0xd4 (212) */
    s32 hover_state;                    /* +0xd8 (216) */
    u8 _paddc[0x08];                    /* +0xdc..+0xe3 */
    s32 selected_index;                 /* +0xe4 (228) */
    s32 prev_index;                     /* +0xe8 (232) */
    s32 press_timer;                    /* +0xec (236) */
} TouchButtonGrid;

typedef struct HudOverlayState {
    u8 _pad00[0x44];                    /* +0x00..+0x43 */
    u32 active_flag;                    /* +0x44 (slot 17) */
    u32 input_enabled;                  /* +0x48 (slot 18) */
} HudOverlayState;

typedef struct ChatLogChildState {
    u32 _pad00[5];                      /* +0x00..+0x13 */
    void *pending_entry;                /* +0x14 (slot 5) */
} ChatLogChildState;

typedef struct ChatLogPanel {
    u8 _pad00[0x44];                    /* +0x00..+0x43 */
    u32 anim_phase;                     /* +0x44 (68) */
    u8 _pad48[0xb4];                    /* +0x48..+0xfb */
    ChatLogChildState *child;           /* +0xfc (252) */
} ChatLogPanel;

/* Mag Item: FUN_020a7800 */
typedef struct MagItemRecord {
    u8 category;                        /* +0x00 */
    u8 subtype;                         /* +0x01 */
    u8 attr_bucket;                     /* +0x02 */
    u8 mag_type;                        /* +0x03 */
} MagItemRecord;

/* Player HUD / Condition & SpawnTimerMgr: FUN_020a8e10..FUN_020a96d0 */
typedef struct PlayerHudOwner {
    u8 _pad00[0xfc];                    /* +0x00..+0xfb */
    s32 active_member_idx;              /* +0xfc (252) */
} PlayerHudOwner;

typedef struct PartyWeaponLink {
    u8 _pad00[0x14];                    /* +0x00..+0x13 */
    void *fx_holder;                    /* +0x14 (20) */
} PartyWeaponLink;

typedef struct PartyMemberSlot {
    u8 _pad00[0x1b4];                   /* +0x000..+0x1b3 */
    PartyWeaponLink *weapon_link;       /* +0x1b4 (436) */
} PartyMemberSlot;

typedef struct SpawnTimerMgr {
    void *vtable;                       /* +0x00 */
    s32 interval_units;                 /* +0x04 */
    s32 elapsed_a;                      /* +0x08 */
    s32 elapsed_b;                      /* +0x0c */
    s32 elapsed_c;                      /* +0x10 */
    s32 state_a;                        /* +0x14 */
    s32 state_b;                        /* +0x18 */
    s32 next_trigger_frames;            /* +0x1c (28) */
    s32 slot_enabled[6];                /* +0x20..+0x37 (32..55) */
} SpawnTimerMgr;

typedef struct FieldAreaKeyBuf {
    u32 words[5];                       /* 20 bytes */
} FieldAreaKeyBuf;

/* ChatHistoryRing: FUN_020a9788..FUN_020a9868 */
typedef struct ChatHistoryEntry {
    u8 raw[772];                        /* 772 bytes per log row */
} ChatHistoryEntry;

typedef struct ChatHistoryRing {
    void *vtable;                       /* +0x00 */
    s32 capacity;                       /* +0x04 */
    u32 _unk08;                         /* +0x08 */
    ChatHistoryEntry *entries;          /* +0x0c (slot 3) */
    s32 entry_count;                    /* +0x10 (slot 4) */
    s32 head_index;                     /* +0x14 (slot 5) */
    s32 scroll_offset;                  /* +0x18 (slot 6) */
    u32 dirty_flag;                     /* +0x1c (slot 7) */
} ChatHistoryRing;

/* Actor Combat Stats & Motion: FUN_020aa4e4..FUN_020acc8c */
typedef struct ActorCombatStats {
    u8 _pad00[0x5c];                    /* +0x00..+0x5b */
    u16 base_power;                     /* +0x5c (92) */
    u16 base_accuracy;                  /* +0x5e (94) */
    u8 _pad60[0x60];                    /* +0x60..+0xbf */
    u16 current_yaw;                    /* +0xc0 (192) */
    u16 target_yaw;                     /* +0xc2 (194) */
    u8 _padc4[0x78];                    /* +0xc4..+0x13b */
    u16 cached_target_yaw;              /* +0x13c (316) */
    u16 prev_yaw;                       /* +0x13e (318) */
    u8 _pad140[0x0e];                   /* +0x140..+0x14d */
    u16 sub_power;                      /* +0x14e (334) */
    u16 sub_accuracy;                   /* +0x150 (336) */
    u8 _pad152[0x146];                  /* +0x152..+0x297 */
    u32 panel_slots[4];                 /* +0x298..+0x2a7 (664) */
    u8 _pad2a8[0x550];                  /* +0x2a8..+0x7f7 */
    void *effect_slots[7];              /* +0x7f8..+0x813 (2040) */
    u8 _pad814[0x57c];                  /* +0x814..+0xd8f */
    s32 motion_threshold;               /* +0xd90 (3472) */
} ActorCombatStats;

typedef struct ActorHitPacket {
    s32 active;                         /* +0x00 */
    u8 _pad04[0xa4];                    /* +0x04..+0xa7 */
    u32 power;                          /* +0xa8 (168) */
    u32 accuracy;                       /* +0xac (172) */
    u32 hit_flags;                      /* +0xb0 (176) */
    u32 status_flags;                   /* +0xb4 (180) */
} ActorHitPacket;

/* Shop UI Panels & Scroll Log: FUN_020ae9d8..FUN_020affc8 */
typedef struct ShopBannerObj {
    void *vtable;                       /* +0x00 */
    u32 *owner_tag_ptr;                 /* +0x04 */
    u8 _pad08[0x28];                    /* +0x08..+0x2f */
    u32 cached_owner_tag;               /* +0x30 (slot 12) */
} ShopBannerObj;

typedef struct ShopTextLayerSlot {
    u8 raw[60];                         /* 60 bytes per text layer */
} ShopTextLayerSlot;

typedef struct ShopDualSprite {
    ShopTextLayerSlot primary;          /* +0x00 (0) */
    ShopTextLayerSlot secondary;        /* +0x3c (60) */
} ShopDualSprite;

typedef struct ShopDualSpriteDesc {
    u8 _pad00[0x10];                    /* +0x00..+0x0f */
    u8 primary_text[20];                /* +0x10 (16) */
    u8 secondary_text[20];              /* +0x24 (36) */
} ShopDualSpriteDesc;

typedef struct ShopRangeCursor {
    void *vtable;                       /* +0x00 */
    u32 current_index;                  /* +0x04 */
    u32 min_value;                      /* +0x08 */
    u32 max_value;                      /* +0x0c */
} ShopRangeCursor;

typedef struct ShopPreviewModel {
    void *vtable;                       /* +0x00 */
    u8 _pad04[0x2c];                    /* +0x04..+0x2f */
    void *model_ctrl;                   /* +0x30 (48) */
    u8 _pad34[0xd0];                    /* +0x34..+0x103 */
    u32 state;                          /* +0x104 (slot 65) */
    s32 icon_index;                     /* +0x108 (slot 66, 264) */
    u32 variant_mode;                   /* +0x10c (slot 67) */
} ShopPreviewModel;

typedef struct ShopScrollLog {
    void *vtable;                       /* +0x00 */
    u32 capacity;                       /* +0x04 */
    u32 scroll_pos;                     /* +0x08 (slot 2) */
    void *row_buf;                      /* +0x0c (slot 3) */
    u32 dirty_flag;                     /* +0x10 (slot 4) */
} ShopScrollLog;

/* Inventory & Equip Bag: FUN_020b0084..FUN_020b0960 */
typedef struct ItemBagSlot {
    u8 category;                        /* +0x00 */
    u8 _pad01[15];                      /* +0x01..+0x0f */
} ItemBagSlot;                          /* 16 bytes */

typedef struct ItemBag {
    void *vtable;                       /* +0x00 */
    ItemBagSlot *slots;                 /* +0x04 */
    s16 active_count;                   /* +0x08 (short[4]) */
    s16 max_capacity;                   /* +0x0a (short[5]) */
} ItemBag;

typedef struct EquipBag {
    void *vtable;                       /* +0x00 */
    ItemBagSlot *slots;                 /* +0x04 */
    u32 *equip_flags;                   /* +0x08 */
    s16 active_count;                   /* +0x0c (12) */
    s16 max_capacity;                   /* +0x0e (14) */
} EquipBag;

/* SubMapScreen & Room-Map Generator: FUN_020b11d4..FUN_020b26f0 */
typedef struct SubMapScreen {
    void *vtable;                       /* +0x00 */
} SubMapScreen;

typedef struct RoomCoordEntry {
    s16 grid_x;                         /* +0x00 */
    s16 grid_y;                         /* +0x02 */
    u32 room_tag;                       /* +0x04 */
} RoomCoordEntry;

typedef struct RoomNodeEntry {
    u8 _pad00[5];                       /* +0x00..+0x04 */
    u8 exit_count;                      /* +0x05 */
} RoomNodeEntry;

typedef struct RoomBucket {
    s32 room_ids[7];                    /* +0x00..+0x1b */
    s32 count;                          /* +0x1c (slot 7) */
} RoomBucket;                           /* 32 bytes */

typedef struct RoomTierSet {
    RoomBucket tiers[3];                /* +0x00..+0x5f */
} RoomTierSet;

typedef struct RoomQueue {
    s32 entries[20];                    /* +0x00..+0x4f */
    s32 count;                          /* +0x50 (slot 20) */
} RoomQueue;

typedef struct RoomGenerator {
    void *table_buf;                    /* +0x00 */
    void *queue_buf;                    /* +0x04 */
} RoomGenerator;

/* ---- Global symbol bridges (exact ROM relocation names) ---- */
#define g_CatalogDialogVtable           DAT_020fbb94
#define g_TouchMenuBaseVtable           DAT_020fbfe4
#define g_ChatHistoryRingVtable         DAT_020fc3f8
#define g_ShopBannerObjVtable           DAT_020fc490
#define g_ShopRangeCursorVtable         DAT_020faab0
#define g_ShopPreviewModelAVtable       DAT_020fc578
#define g_ShopPreviewModelBVtable       DAT_020fc558
#define g_ShopScrollLogVtable           DAT_020fc5d8
#define g_ItemBagVtable                 DAT_020fc608
#define g_EquipBagVtable                DAT_020fc618
#define g_SubMapScreenVtable            DAT_020fc654

#define g_AreaMgrPtr                    DAT_02108c64
#define g_StageEventMgrPtr              DAT_02108c68
#define g_PlayerHudOwnerPtr             DAT_02108d04
#define g_HudMgrSingleton               DAT_0211a660
#define g_SpawnTimerMgrSingleton        DAT_0211a99c
#define g_SpawnTimerGlobalState         data_0211a99c
#define g_ItemBagDummySlot              DAT_0211aa34
#define g_ItemCatalogCategoryTotals     data_020f4c90

extern u8 DAT_020fbb94[];
extern u8 DAT_020fbfe4[];
extern u8 DAT_020fc3f8[];
extern u8 DAT_020fc490[];
extern u8 DAT_020faab0[];
extern u8 DAT_020fc578[];
extern u8 DAT_020fc558[];
extern u8 DAT_020fc5d8[];
extern u8 DAT_020fc608[];
extern u8 DAT_020fc618[];
extern u8 DAT_020fc654[];

extern void *DAT_02108c64;
extern void *DAT_02108c68;
extern PlayerHudOwner *DAT_02108d04;
extern void *DAT_0211a660;
extern UiVtableObj *DAT_0211a99c;
extern s32 data_0211a99c[];
extern ItemBagSlot DAT_0211aa34[];
extern u8 data_020f4c90[];

/* ---- External callee symbol bridges ---- */
#define StageObjBase_Ctor               FUN_0203020c
#define StageObjBase_Dtor               FUN_020303bc
#define StageObjChild_Dtor              FUN_020306fc
#define StageChildTrigger_IsActive      FUN_02030700
#define StageChildTrigger_Arm           FUN_02030808
#define AreaMgr_GetAreaKey              FUN_02032dfc
#define StageEventMgr_NotifyFlag        FUN_02033418
#define StageSfx_PlayAtPos              FUN_02033658
#define StageSfx_IsMuted                FUN_02033704
#define StageRng_RandRange              FUN_02035b60
#define BattleItemEntry_Clear           FUN_0203955c
#define PlayerEquipItem_IsEmpty         FUN_0203a1fc
#define ActorMotion_ApplyThreshold      FUN_0203ba5c
#define ActorFacing_ComputeTargetYaw    FUN_0203d388
#define ColliderTrigger_Dtor            FUN_02044920
#define ActorEffect_Release             FUN_02046d88
#define TechEffectBase_Ctor             FUN_0204734c
#define TechModel_ApplyIconId           FUN_020487c8
#define WeaponActor_UpdateFxHolder      FUN_0204c6b0
#define BattleParty_ApplyTimedStatus    FUN_0204e01c
#define BattleParty_ApplyHealEffect     FUN_0204e438
#define BattleParty_ApplyReviveEffect   FUN_0204e608
#define BattleParty_ExtendStatusTimer   FUN_0204e6c8
#define AreaKey_GetCityVariant          FUN_0206d36c
#define StageSubObj_Dtor                FUN_020765f8
#define StagePortalSub_Dtor             FUN_02076f90
#define QuestSession_CanTriggerPortal   FUN_02078b6c
#define AreaGen_RandBounded             FUN_020832b4
#define SaveItem_GetStackCount          FUN_020849d4
#define SaveItem_FindTableIndex         FUN_02084b14
#define PartyMgr_GetMemberActor         FUN_0208555c
#define SaveMgr_GetInstance             FUN_02086e3c
#define SaveMgr_GetActiveSave           FUN_020870c4
#define SaveMgr_GetExtraBlock           FUN_0208724c
#define MsgMgr_GetEntry                 FUN_0208efa8
#define MsgMgr_GetInstance              FUN_0208f068
#define FieldZoneShape_Dtor             FUN_02099f10
#define StageSwitchBase_Dtor            FUN_0209a458
#define StageDoorObj_Ctor               FUN_020a0044
#define StageBarrierTrigger_Ctor        FUN_020a03ac
#define StageSwitchPanel_Ctor           FUN_020a05b4
#define ItemCatalog_CountCategory       FUN_020a1320
#define PlayRecord_SetClearBit          FUN_020a1544
#define TitleSlot_TryUnlock             FUN_020a15d0
#define StagePortalSwitch_Ctor          FUN_020a1920
#define StageMultiSwitch_Ctor           FUN_020a3384
#define StageRelaySwitch_Ctor           FUN_020a38a0
#define StageGateSwitch_Ctor            FUN_020a3b68
#define HudMgr_Ctor                     FUN_020a4478
#define HudMgr_Dtor                     FUN_020a44dc
#define TouchMenuBase_ReleaseChildren   FUN_020a49a4
#define TouchMenu_SetBtnMask            FUN_020a4cbc
#define TouchMenu_ClearBtnMask          FUN_020a4cd0
#define TouchMenuMgr_Cancel             FUN_020a521c
#define TouchMenuMgr_GetState           FUN_020a5240
#define VisualChatMenu_SetPage          FUN_020a5330
#define ChatLogPanel_OnConfirmReady     FUN_020a7360
#define ChatLogPanel_ScheduleCallback   FUN_020a7490
#define ItemDrop_RollElementAttr        FUN_020a7844
#define SpawnTimerMgr_Ctor              FUN_020a904c
#define PlayerCond_ResolveEffectId      FUN_020a9278
#define ShopUi_LookupIconId             FUN_020af5bc
#define ShopScrollList_GetWrappedRow    FUN_020aff4c
#define ShopScrollList_CanScrollBy      FUN_020affa8
#define ShopScrollPanel_Ctor            FUN_020affe0
#define ItemBag_FindItemSlot            FUN_020b02d8
#define EquipBag_UnequipUnitSlot        FUN_020b0714
#define UiWidget_SyncVisual             FUN_020b1f48
#define RoomBucket_Push                 FUN_020b238c
#define RoomTable_Get                   FUN_020b23d4
#define RoomBucket_Remove               FUN_020b2404
#define Task_Dtor                       FUN_020b9e28
#define psz_delete_buf                  FUN_020ba8b4
#define HeapMgr_ReleaseSecondary        FUN_020ba940
#define Pad_IsRepeatPressed             FUN_020bbf6c
#define TouchMenu_CleanupBase           FUN_020c2ad0
#define ScreenFade_IsAnyActive          FUN_020c2e38
#define TextLayer_CleanupBase           FUN_020c3578
#define TextLayer_ReleaseBuffer         FUN_020c3588
#define TextLayer_DrawWideStr           FUN_020c3864
#define TextLayer_DispatchStr           FUN_020c38a0
#define TextLayer_SetVisible            FUN_020c38f0
#define TouchMenu_IsSystemReady         FUN_020c4848

extern void FUN_0203020c(void *obj, void *init_arg, s32 base_type);
extern void FUN_020303bc(void *obj);
extern void FUN_020306fc(void *slot);
extern s32 FUN_02030700(void *slot);
extern void FUN_02030808(void *slot, s32 mode, s32 arg);
extern void FUN_02032dfc(void *out_key, void *area_mgr);
extern void FUN_02033418(void *event_mgr, s32 event_id, s32 mode);
extern void FUN_02033658(s32 group_id, s32 sfx_id, void *pos);
extern s32 FUN_02033704(void);
extern s32 FUN_02035b60(s32 limit);
extern void FUN_0203955c(void *item);
extern s32 FUN_0203a1fc(void *item);
extern void FUN_0203ba5c(void *actor, s32 threshold, s32 param_a, s32 param_b);
extern u32 FUN_0203d388(void *actor, s32 mode);
extern void FUN_02044920(void *trigger);
extern void FUN_02046d88(void *effect);
extern void FUN_0204734c(void *obj);
extern void FUN_020487c8(void *model_ctrl, u32 icon_id);
extern void FUN_0204c6b0(void *fx_holder);
extern void FUN_0204e01c(s32 src_id, s32 dst_id, s32 kind, s32 effect_id, u32 ticks);
extern void FUN_0204e438(u32 src_id, u32 dst_id, u32 effect_id);
extern void FUN_0204e608(s32 src_id, s32 dst_id, s32 effect_id, s32 param);
extern void FUN_0204e6c8(u32 member_id, u32 frames);
extern s32 FUN_0206d36c(void *area_key, s32 mode);
extern void FUN_020765f8(void *sub_obj);
extern void FUN_02076f90(void *portal_sub);
extern s32 FUN_02078b6c(s32 portal_type);
extern s32 FUN_020832b4(s32 upper);
extern s32 FUN_020849d4(void *item);
extern s32 FUN_02084b14(s32 weapon_kind);
extern PartyMemberSlot *FUN_0208555c(s32 member_idx);
extern void *FUN_02086e3c(void);
extern ActiveSaveSlot *FUN_020870c4(void *save_mgr);
extern SaveExtraBlock *FUN_0208724c(void *save_mgr);
extern void *FUN_0208efa8(void *msg_mgr, s32 table_id, s32 group_id, s32 entry_idx);
extern void *FUN_0208f068(void);
extern void FUN_02099f10(void *zone_shape);
extern void FUN_0209a458(void *res_base);
extern void *FUN_020a0044(void *obj, void *init_arg);
extern void *FUN_020a03ac(void *obj, void *init_arg);
extern void *FUN_020a05b4(void *obj, void *init_arg);
extern u32 FUN_020a1320(void *catalog, s32 category_id);
extern void FUN_020a1544(void *play_record, s32 selector);
extern s32 FUN_020a15d0(void *title_slot, s32 value, u32 title_id);
extern void *FUN_020a1920(void *obj, void *init_arg);
extern void *FUN_020a3384(void *obj, void *init_arg);
extern void *FUN_020a38a0(void *obj, void *init_arg);
extern void *FUN_020a3b68(void *obj, void *init_arg);
extern void *FUN_020a4478(void *hud_mgr);
extern void FUN_020a44dc(void *hud_mgr);
extern void FUN_020a49a4(void *menu);
extern void FUN_020a4cbc(void *menu, s32 btn_idx, s32 mask);
extern void FUN_020a4cd0(void *menu, s32 btn_idx, s32 mask);
extern void FUN_020a521c(void);
extern ChatHistoryRing *FUN_020a5240(void);
extern void FUN_020a5330(void *menu, s32 page_id);
extern void FUN_020a7360(void);
extern void FUN_020a7490(void *panel, void *callback);
extern void FUN_020a7844(void *mag_item);
extern UiVtableObj *FUN_020a904c(void *timer_mgr);
extern s32 FUN_020a9278(s32 cond_kind);
extern u32 FUN_020af5bc(s32 icon_index);
extern void *FUN_020aff4c(void *scroll_log, s32 row_index);
extern s32 FUN_020affa8(void *scroll_log, s32 delta);
extern void *FUN_020affe0(void *panel, void *init_arg);
extern s32 FUN_020b02d8(void *bag, void *item_key, s32 equipped_only);
extern void FUN_020b0714(void *bag, u32 player_slot);
extern void FUN_020b1f48(void *screen);
extern void FUN_020b238c(void *bucket, u32 room_id);
extern RoomNodeEntry *FUN_020b23d4(void *table, s32 room_id);
extern s32 FUN_020b2404(void *bucket, u32 room_id);
extern void FUN_020b9e28(void *task);
extern void FUN_020ba8b4(void *buf);
extern void FUN_020ba940(void *obj);
extern s32 FUN_020bbf6c(u32 key_mask);
extern void FUN_020c2ad0(void *menu);
extern s32 FUN_020c2e38(void);
extern void FUN_020c3578(void *layer);
extern void FUN_020c3588(void *layer);
extern void FUN_020c3864(void *layer, void *text_data, s32 x, s32 y, s32 mode);
extern void FUN_020c38a0(void *layer, void *text_data, s32 x, s32 y, s32 mode);
extern void FUN_020c38f0(void *layer, s32 visible);
extern s32 FUN_020c4848(void);

/* ---- Batch 10C function symbol bridges (120 functions) ---- */

/* Group A: Stage Interactive Objects & Switches (27) */
#define StageDoorObj_Create             FUN_020a002c
#define StageDoorObj_Dtor               FUN_020a00b4
#define StageDoorObj_Delete             FUN_020a00c8
#define StageDoorObj_ResetAngle         FUN_020a0194
#define StageDoorObj_GetRaisedY         FUN_020a0304
#define StageBarrierTrigger_Create      FUN_020a0394
#define StageBarrierTrigger_Dtor        FUN_020a0444
#define StageBarrierTrigger_Delete      FUN_020a0458
#define StageSwitchPanel_Create         FUN_020a0590
#define StageSwitchPanel_Dtor           FUN_020a0634
#define StageSwitchPanel_Delete         FUN_020a0658
#define StagePortalSwitch_Create        FUN_020a1908
#define StagePortalSwitch_Dtor          FUN_020a19c0
#define StagePortalSwitch_Delete        FUN_020a19e4
#define StagePortalSwitch_Activate      FUN_020a1a54
#define StageMultiSwitch_Create         FUN_020a336c
#define StageMultiSwitch_Dtor           FUN_020a34c8
#define StageMultiSwitch_Delete         FUN_020a3510
#define StageRelaySwitch_Create         FUN_020a3888
#define StageRelaySwitch_Dtor           FUN_020a3924
#define StageRelaySwitch_Delete         FUN_020a3958
#define StageRelaySwitch_QuerySlot      FUN_020a3994
#define StageRelaySwitch_TriggerSlot    FUN_020a3a30
#define StageGateSwitch_Create          FUN_020a3b50
#define StageGateSwitch_Dtor            FUN_020a3e10
#define StageGateSwitch_CastActiveBase  FUN_020a3eb8
#define StageGateSwitch_PlaySfx         FUN_020a416c

/* Group B: Play-Record, Item Catalog & Title Ledger (17) */
#define CatalogDialog_Ctor              FUN_020a0ac8
#define CatalogDialog_GetEntryText      FUN_020a0c00
#define CatalogDialog_Delete            FUN_020a0ca4
#define CatalogDialog_Dtor              FUN_020a0cc8
#define PlayRecord_GetActive            FUN_020a0ce8
#define PlayRecord_RecordMaxRank        FUN_020a1100
#define PlayRecord_IncPrimaryCount      FUN_020a113c
#define PlayRecord_SetVisitedFlag       FUN_020a11fc
#define PlayRecord_DispatchAction       FUN_020a1218
#define ItemCatalog_CalcCompletionPct   FUN_020a1368
#define PlayRecord_IncCounter           FUN_020a1428
#define PlayRecord_IncByteStat          FUN_020a1444
#define PlayRecord_UpdateMaxByteStat    FUN_020a145c
#define PlayRecord_UpdateMinByteStat    FUN_020a147c
#define PlayRecord_UpdateDiffHighScore  FUN_020a14a0
#define WeaponUsageLedger_IncByKind     FUN_020a151c
#define TitleLedger_TryUnlockSlot       FUN_020a15a4

/* Group C: 2D HUD, Touch Menu, Mag & Chat History (34) */
#define HudMgr_CreateSingleton          FUN_020a43fc
#define HudMgr_DestroySingleton         FUN_020a4420
#define HudSlotGroup_ClearSlot          FUN_020a47bc
#define TouchMenuBase_Dtor              FUN_020a494c
#define TouchMenuBase_Delete            FUN_020a4968
#define TouchMenuBase_DtorSub           FUN_020a4988
#define TouchButtonGrid_BindRecords     FUN_020a4c3c
#define TouchButtonGrid_ClearSelection  FUN_020a4ef4
#define HudOverlay_CanCloseInput        FUN_020a52e0
#define HudOverlay_IsReadyForInput      FUN_020a5310
#define VisualChatMenu_SwitchTab        FUN_020a5fb4
#define ChatLogPanel_HandleConfirm      FUN_020a737c
#define ChatLogPanel_SyncPageButtons    FUN_020a74e8
#define MagItem_InitDefault             FUN_020a7800
#define MagTier_GetFromLevel            FUN_020a7c64
#define PlayerHud_TriggerActiveActor    FUN_020a8e10
#define PlayerHud_TriggerActorByIndex   FUN_020a8e2c
#define SpawnTimerMgr_CreateSingleton   FUN_020a8fb8
#define SpawnTimerMgr_DestroySingleton  FUN_020a8fdc
#define SpawnTimerMgr_ResetAll          FUN_020a9004
#define FieldStatus_IsLocalAreaIdle     FUN_020a9488
#define PlayerCond_ApplyPrimaryEffect   FUN_020a95a4
#define PlayerCond_ApplySecondaryEffect FUN_020a95d4
#define PlayerCond_TriggerInstantBuff   FUN_020a9684
#define PlayerCond_TriggerSpecialBuff   FUN_020a96a8
#define PlayerCond_ExtendDuration       FUN_020a96d0
#define ChatHistoryRing_Dtor            FUN_020a9788
#define ChatHistoryRing_Delete          FUN_020a97a4
#define ChatHistoryRing_GetSlot         FUN_020a97c4
#define ChatHistoryRing_PushEntry       FUN_020a97f8
#define ChatHistoryRing_GetCount        FUN_020a9830
#define ChatHistoryRing_GetVisibleEntry FUN_020a9834
#define ChatHistoryRing_Scroll          FUN_020a984c
#define ChatHistoryRing_CanScroll       FUN_020a9868

/* Group D: Actor Combat Stats & Shop UI Panels (22) */
#define ActorHitInfo_FillBaseStats      FUN_020aa4e4
#define ActorHitInfo_FillHalfPower      FUN_020aa520
#define ActorHitInfo_FillSubStats       FUN_020aa558
#define ActorEffectSlots_ReleaseAll     FUN_020ab750
#define ActorMotion_TryRaiseThreshold   FUN_020abe5c
#define ActorPanel_GetSlotValue         FUN_020ac3b4
#define ActorFacing_UpdateTargetYaw     FUN_020acc8c
#define ShopBannerObj_Create            FUN_020ae9d8
#define ShopBannerObj_Ctor              FUN_020ae9f0
#define ShopBannerObj_CanInteract       FUN_020aea78
#define ShopDualSprite_Dtor             FUN_020aecb8
#define ShopDualSprite_BindDesc         FUN_020aef3c
#define ShopRangeCursor_Ctor            FUN_020af01c
#define ShopPreviewModelA_Ctor          FUN_020af604
#define ShopPreviewModelA_RefreshAnim   FUN_020af774
#define ShopPreviewModelB_Ctor          FUN_020af7bc
#define ShopPreviewModelB_RefreshAnim   FUN_020af8c0
#define ShopScrollLog_Dtor              FUN_020aff10
#define ShopScrollLog_Delete            FUN_020aff2c
#define ShopScrollLog_CopyEntry         FUN_020aff74
#define ShopScrollLog_Scroll            FUN_020aff8c
#define ShopScrollPanel_Create          FUN_020affc8

/* Group E: Inventory/Equip Bag & Room-Map Generator (20) */
#define ItemBag_ClearAllSlots           FUN_020b0084
#define ItemBag_GetSlotOrDummy          FUN_020b00ac
#define ItemBag_HasItem                 FUN_020b025c
#define ItemBag_HasEquippedItem         FUN_020b0274
#define ItemBag_FindMatchingSlot        FUN_020b0410
#define ItemBag_AdjustCapacity          FUN_020b04d0
#define ItemBag_Ctor                    FUN_020b0528
#define EquipBag_AssignPlayerSlot       FUN_020b06d0
#define EquipFlags_IsPlayerEquipped     FUN_020b0760
#define EquipBag_Ctor                   FUN_020b0960
#define SubMapScreen_Dtor               FUN_020b11d4
#define SubMapScreen_Delete             FUN_020b11f0
#define RoomCoordEntry_Copy             FUN_020b2234
#define RoomBucket_CountFreeExits       FUN_020b23a0
#define RoomBucket_PickRandomRoom       FUN_020b23e8
#define RoomTierSet_AddToTier           FUN_020b2444
#define RoomTierSet_CountAllFreeExits   FUN_020b245c
#define RoomTierSet_RemoveRoom          FUN_020b24c8
#define RoomQueue_CompactActive         FUN_020b2648
#define RoomGenerator_FreeBuffers       FUN_020b26f0

/* Cross-callable prototypes within Batch 10C */
extern void FUN_020a1428(PlayRecordStats *stats, u32 slot_idx);
extern void FUN_020a145c(PlayRecordStats *stats, s32 stat_idx, u32 value);
extern s32 FUN_020a5310(HudOverlayState *overlay);
extern s32 FUN_020a8e2c(s32 member_idx);
extern ChatHistoryEntry *FUN_020a97c4(ChatHistoryRing *ring, s32 row_idx);
extern s32 FUN_020a9830(ChatHistoryRing *ring);
extern s32 FUN_020a9868(ChatHistoryRing *ring, s32 delta);
extern ShopBannerObj *FUN_020ae9f0(ShopBannerObj *banner, void *init_arg);
extern s32 FUN_020b23a0(RoomBucket *bucket, void *room_table);

#ifdef __cplusplus
}

/* C++ multiple-inheritance types for StageGateSwitch_CastActiveBase (FUN_020a3eb8) */
typedef enum StageGateFlagBool {
    STAGE_GATE_BOOL_FALSE = 0,
    STAGE_GATE_BOOL_TRUE  = 1
} StageGateFlagBool;

struct StageGatePrimaryBase {
    u8 _pad00[0x30];
};

struct StageGateSecondaryBase {
    s32 state_id;
    u32 flags;
};

struct StageGateSwitchCpp : StageGatePrimaryBase, StageGateSecondaryBase {};

static inline StageGateFlagBool StageGate_TestActiveFlag(u32 flags)
{
    return (flags & STAGE_GATE_ACTIVE_BIT) ? STAGE_GATE_BOOL_TRUE : STAGE_GATE_BOOL_FALSE;
}

static inline StageGateSwitchCpp *StageGate_FromSecondary(StageGateSecondaryBase *secondary)
{
    return (StageGateSwitchCpp *)secondary;
}
#endif

#endif /* PSZ_UI_V2_H */
