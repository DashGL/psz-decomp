/* Clean-room structs, constants, inline helpers, and symbol bridges for
 * Phantasy Star Zero Batch 11C readable layer: Text Tables & Item Catalog,
 * World FX Slots & Stage Interactive Objects, HUD Panels / Touch Menu / Chat
 * Log & Canvas, Shop Widgets & Boid Motion, Inventory/Equip Bag / Stage Model
 * Resources & Room Generator, and Zone Table / Drop Item Effects & Zone Mgr
 * (ARM9 0x0209c260..0x020b49a8).
 */
#ifndef PSZ_UI_V3_H
#define PSZ_UI_V3_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Domain constants ---- */
#define ITEM_TEXT_CACHE_BYTES           16u
#define ITEM_TEXT_BANK_NONE             (-1)
#define ITEM_TEXT_CAT_WEAPON            0u
#define ITEM_TEXT_CAT_ARMOR             1u
#define ITEM_TEXT_CAT_UNIT              2u
#define ITEM_TEXT_CAT_CONSUMABLE        3u
#define ITEM_TEXT_SUBTYPE_MAG           17u
#define ITEM_TEXT_BANK_MAG              87
#define ITEM_TEXT_BANK_UNIT             80
#define ITEM_TEXT_BANK_CONSUMABLE_BASE  81
#define ITEM_TEXT_BANK_EXTRA_BASE       88
#define ITEM_TEXT_MAX_LEN               21
#define ITEM_DESC_BANK_MAG              88
#define ITEM_DESC_BANK_CONSUMABLE_BASE  82
#define ITEM_DESC_PRIMARY_BANK_CAT      6u
#define ITEM_DESC_CAT6_MIN_IDX          1
#define ITEM_DESC_CAT6_MAX_IDX          45

#define HARD_MODE_TABLE_COUNT           21
#define HARD_MODE_TABLE_INACTIVE        (-1)
#define TEXT_TABLE_MGR_SLOT_CLEAR_BYTES 96
#define TEXT_TABLE_MGR_SLOT_NONE        65535u
#define TEXT_TABLE_MGR_DEFAULT_A        7
#define TEXT_TABLE_MGR_DEFAULT_C        15
#define TEXT_TABLE_ARCHIVE_BYTES        88u
#define TEXT_TABLE_LOAD_FLAGS           16u

#define CHAR_CLASS_RACE_COUNT           3
#define CHAR_CLASS_VARIANT_COUNT        3
#define CHAR_CLASS_GENDER_COUNT         2
#define CHAR_CLASS_RACE_HUMAN           0
#define CHAR_CLASS_RACE_NEWMAN          1
#define CHAR_CLASS_RACE_CAST            2
#define CHAR_CLASS_NEWMAN_OFFSET        6
#define CHAR_CLASS_CAST_OFFSET          10

#define CATALOG_BANK_NONE               (-1)
#define PLAY_RECORD_CLEAR_ID_BASE       61u
#define PLAY_RECORD_CLEAR_ID_COUNT      8u
#define PLAY_RECORD_FRAMES_PER_SEC      30u
#define TEXT_LAYOUT_SCAN_MAX            350u
#define TEXT_LAYOUT_CHAR_NEWLINE        10

#define WORLD_FX_SLOT_MGR_BYTES         56u
#define WORLD_FX_SLOT_COUNT             3
#define WORLD_FX_RANK_TABLE_LEN         72
#define WORLD_FX_RANK_ROW_STRIDE        24
#define WORLD_FX_ARCHIVE_ACTIVE         1
#define STAGE_PORTAL_MODE_HOOK          0
#define STAGE_PORTAL_MODE_ACTIVE        1
#define STAGE_PORTAL_MODE_MISMATCH      2
#define STAGE_WARP_SFX_COOLDOWN         24u
#define STAGE_WARP_SFX_GROUP            1
#define STAGE_WARP_SFX_ID               22
#define STAGE_SENSOR_LATCH_OFF          0
#define STAGE_SENSOR_LATCH_ON           1
#define STAGE_PROP_GROUP_BYTES          68u
#define STAGE_PROP_UNIT_BYTES           116u
#define STAGE_PROP_UNIT_COUNT           8u
#define STAGE_LIFT_OBJ_BYTES            392u
#define STAGE_RELAY_ACTIVE_STATE        2u
#define STAGE_GATE_TARGET_SFX_GROUP     4
#define STAGE_GATE_TARGET_SFX_ID        12
#define STAGE_AMBIENT_OBJ_TYPE          36
#define STAGE_AMBIENT_KIND_A            0
#define STAGE_AMBIENT_KIND_B            1
#define STAGE_AMBIENT_SFX_GROUP_A       9
#define STAGE_AMBIENT_SFX_GROUP_B       15
#define STAGE_AMBIENT_MODE_POS          0
#define STAGE_AMBIENT_MODE_ORIGIN       1
#define STAGE_EVENT_HOOK_BYTES          60u
#define STAGE_EVENT_PRIMARY_SELECTOR    0
#define STAGE_DEBRIS_GROUP_BYTES        100u
#define STAGE_DEBRIS_UNIT_BYTES         88u
#define STAGE_DEBRIS_UNIT_COUNT         8u

#define HUD_BANNER_INVALID_ID           65535u
#define HUD_BANNER_DEFAULT_STATE        9
#define HUD_MAP_MARKER_CMD_ID           66
#define HUD_MAP_MARKER_HANDLE_NONE      (-1)
#define GAME_STATE_FIELD_PLAY           1
#define QUEST_FLOW_MENU_STATE           2
#define HUD_DIALOG_BUF_BYTES            772u
#define CHAT_LOG_ROW_OFFSET             7
#define CHAT_LOG_CONFIRM_SFX_ID         17
#define CHAT_LOG_CONFIRM_MODE           3
#define CHAT_LOG_TRANSITION_BYTES       56u
#define CHAT_LOG_TRANSITION_KIND_IDLE   10
#define CHAT_LOG_TRANSITION_KIND_BUSY   11
#define CHAT_LOG_TRANSITION_STATE       3
#define CHAT_LOG_TRANSITION_MSG_IDX     4
#define DRAW_CANVAS_PIXEL_BYTES         6144u
#define HUD_TEXT_ALIGN_CENTER           2
#define SUB_MAP_TEXT_BOX_HEIGHT         102
#define SUB_MAP_TEXT_LINE_HEIGHT        10
#define SUB_MAP_TEXT_LONG_LINES         6
#define SUB_MAP_TEXT_LONG_SHIFT         5
#define SUB_MAP_TEXT_CENTER_X           100
#define SUB_DISPLAY_SPRITE_LAYER_MASK   16u
#define SUB_DISPLAY_SPRITE_SLOT_NONE    (-1)
#define SUB_DISPLAY_SPRITE_LOAD_MODE    2

#define ACTOR_MAG_SUBTYPE               17
#define ACTOR_MAG_DEFAULT_ATTR          33
#define ACTOR_MAG_RESET_MODE            2
#define SHOP_ANGLE_HALF_TURN            32768u
#define SHOP_ANGLE_FULL_TURN            65536u
#define STAGE_PROP_COL_BYTES            12u
#define SHOP_TEXT_BOX_PRIMARY_W         80
#define SHOP_TEXT_BOX_SECONDARY_W       60
#define SHOP_TEXT_BOX_ROW_H             10
#define SHOP_LIST_VISIBLE_ROWS          4
#define SHOP_LIST_DIR_UP                0
#define SHOP_LIST_DIR_DOWN              1
#define SHOP_PREVIEW_MODEL_B_BYTES      272u
#define BOID_VERTICAL_VEL_SCALE         410
#define BOID_VELOCITY_DAMP_SCALE        4301
#define BOID_SPEED_BIAS                 82
#define BOID_SPEED_DIVISOR              102
#define BOID_DIR_SCALE                  205
#define BOID_DIST_SENTINEL              0x0ffff000
#define BOID_BOUND_HALF_EXTENT          8192
#define BOID_BOUNCE_INVERT_SCALE        (-4096)

#define ITEM_BAG_SLOT_INVALID           (-1)
#define EQUIP_CAT_MAG                   0u
#define EQUIP_CAT_ARMOR                 1u
#define EQUIP_CAT_UNIT                  2u
#define EQUIP_SUBTYPE_MAG               17u
#define EQUIP_FLAG_ARMOR                2u
#define EQUIP_FLAG_MAG                  4u
#define STAGE_MODEL_ASSET_NONE          65535u
#define STAGE_MODEL_TAG_COUNT           8
#define STAGE_MODEL_TAG_EMPTY           (-1)
#define STAGE_MODEL_COLLIDER_NONE       0xffffffffu
#define STAGE_MODEL_FX_FLAG_BIT         0x00010000u
#define ROOM_GEN_MAX_EXITS              2u
#define ROOM_GEN_BRANCH_TYPE            2u
#define ROOM_GEN_CHANCE_DENOM           10000

#define ZONE_TABLE_ENTRY_COUNT          50
#define ZONE_SCORE_UNSET                0xffffffffu
#define DROP_ITEM_FX_BYTES              32u
#define DROP_ITEM_BEACON_HEIGHT_BIAS    2048
#define DROP_ITEM_BEACON_MODE           1
#define DROP_ITEM_BEACON_TYPE           22
#define DROP_ITEM_BEACON_PARAM          (-1)
#define DROP_ITEM_BEACON_FX_ID          52

/* ---- Inline helpers (cast-free, lint-clean) ---- */
static inline u16 UiV3_SubAngleU16(u16 a, u16 b)
{
    return (u16)(a - b);
}

static inline u16 UiV3_AddAngleStepU16(u16 base, s32 delta)
{
    return (u16)(base + delta);
}

static inline u16 UiV3_SubAngleStepU16(u16 base, s32 delta)
{
    return (u16)(base - delta);
}

static inline u16 UiV3_WrapComplementU16(u16 angle)
{
    return (u16)(SHOP_ANGLE_FULL_TURN - angle);
}

static inline s32 UiV3_MulFx12Round(s32 a, s32 b)
{
    return (s32)(((s64)a * b + FX32_HALF) >> FX32_SHIFT);
}

static inline const char *UiV3_AsCStr(const s8 *text)
{
    return (const char *)text;
}

/* C++ delete / virtual destructor idioms matching MWCCARM null-check emission */
typedef void (*UiV3_VirtualDtorFn)(void *self);
typedef void *(*UiV3_ArrayDtorFn)(void *elem);
typedef s32 (*UiV3_VirtualQueryFn)(void *self);

typedef struct UiV3_VirtualObj {
    UiV3_VirtualDtorFn *vtable;         /* +0x00 */
} UiV3_VirtualObj;

typedef struct UiV3_QueryVtableObj {
    UiV3_VirtualQueryFn *vtable;        /* +0x00 */
} UiV3_QueryVtableObj;

#define UIV3_DELETE_WITH_DTOR(ptr, dtor)                                      \
    do {                                                                      \
        if (ptr) {                                                            \
            dtor(ptr);                                                        \
            psz_delete(ptr);                                                  \
        }                                                                     \
    } while (0)

#define UIV3_DELETE_VIRTUAL(obj)                                              \
    do {                                                                      \
        if (obj)                                                              \
            (obj)->vtable[1](obj);                                            \
    } while (0)

#define UIV3_RELEASE_AURA_NODE(slot)                                          \
    do {                                                                      \
        void *_node = (slot);                                                 \
        if (_node) {                                                          \
            if (_node) {                                                      \
                AuraFx_ReleaseNode(_node);                                    \
                (slot) = 0;                                                   \
            }                                                                 \
            (slot) = 0;                                                       \
        }                                                                     \
    } while (0)

/* ---- Typed structures ---- */
typedef struct UiV3_Vec3U32 {
    u32 x;                              /* +0x00 */
    u32 y;                              /* +0x04 */
    u32 z;                              /* +0x08 */
} UiV3_Vec3U32;                         /* 0x0c */

/* Group A: Text Tables, Item Catalog & Character Class */
typedef struct LootRangeEntry {
    u8 base_min;                        /* +0x00 */
    u8 alt_min;                         /* +0x01 */
    u8 max_val;                         /* +0x02 */
} LootRangeEntry;                       /* 0x03 */

typedef struct LootRangeTable {
    u8 _pad00[0x201];                   /* +0x000..+0x200 (513) */
    LootRangeEntry entries[1];          /* +0x201 */
} LootRangeTable;

typedef struct ItemDescKey {
    u8 category;                        /* +0x00 */
    u8 subtype;                         /* +0x01 */
    u8 item_id;                         /* +0x02 */
    u8 tier_id;                         /* +0x03 */
} ItemDescKey;                          /* 0x04 */

typedef struct TextTable {
    void *load_handle;                  /* +0x00 */
    void *entry_data;                   /* +0x04 */
    void *aux_a;                        /* +0x08 */
    void *aux_b;                        /* +0x0c */
} TextTable;                            /* 0x10 */

typedef struct TextTableMgr {
    TextTable *base_table;              /* +0x00 */
    TextTable *primary_table;           /* +0x04 */
    ZARCArchive *archive;               /* +0x08 */
    u32 active_slot;                    /* +0x0c */
    u8 slot_cache[0x60];                /* +0x10..+0x6f (96) */
    s32 cache_state;                    /* +0x70 */
    u8 group_limits[4];                 /* +0x74..+0x77 */
} TextTableMgr;                         /* 0x78 */

typedef struct CharClassDesc {
    u8 _pad00[0x20];                    /* +0x00..+0x1f */
    s8 race;                            /* +0x20 */
    s8 gender;                          /* +0x21 */
    s8 variant;                         /* +0x22 */
} CharClassDesc;

typedef struct CharAppearanceBlock {
    u32 words[8];                       /* +0x00..+0x1f */
} CharAppearanceBlock;

typedef struct CharAppearanceDesc {
    u8 head_bytes[4];                   /* +0x00..+0x03 */
    u32 style_id;                       /* +0x04 */
    u8 color_bytes[4];                  /* +0x08..+0x0b */
    CharAppearanceBlock extra;          /* +0x0c..+0x2b */
} CharAppearanceDesc;                   /* 0x2c */

typedef struct CatalogDialogBanks {
    void *vtable;                       /* +0x00 */
    s32 primary_bank;                   /* +0x04 */
    s32 secondary_bank;                 /* +0x08 */
    s32 _unk0c;                         /* +0x0c */
    s32 active_cursor;                  /* +0x10 */
    void *index_map;                    /* +0x14 */
} CatalogDialogBanks;

/* Group B: World FX Slots & Stage Interactive Objects */
typedef struct WorldFxSlotKey {
    s16 group_id;                       /* +0x00 */
    s16 slot_index;                     /* +0x02 */
} WorldFxSlotKey;                       /* 0x04 */

typedef struct WorldFxSlotEntry {
    WorldFxSlotKey key;                 /* +0x00 */
    u32 payload;                        /* +0x04 */
} WorldFxSlotEntry;                     /* 0x08 */

typedef struct WorldFxSlotMgr {
    u8 _pad00[0x08];                    /* +0x00..+0x07 */
    s32 archive_mode;                   /* +0x08 */
    u8 _pad0c[0x0c];                    /* +0x0c..+0x17 */
    WorldFxSlotEntry slots[3];          /* +0x18..+0x2f */
    s16 *rank_counts;                   /* +0x30 */
    void *archive_buf;                  /* +0x34 */
} WorldFxSlotMgr;                       /* 0x38 */

typedef struct StagePortalData {
    s8 exit_id;                         /* +0x00 */
} StagePortalData;

typedef struct StagePortalObj {
    u8 _pad00[0x30];                    /* +0x00..+0x2f */
    StagePortalData *portal_data;       /* +0x30 */
    u8 _pad34[0x10];                    /* +0x34..+0x43 */
    s32 current_exit_id;                /* +0x44 */
} StagePortalObj;

typedef struct StageWarpObj {
    u8 _pad00[0x1c];                    /* +0x00..+0x1b */
    UiV3_Vec3U32 position;              /* +0x1c..+0x27 */
    u8 _pad28[0x40];                    /* +0x28..+0x67 */
    u32 sfx_played;                     /* +0x68 */
    u32 cooldown_frames;                /* +0x6c */
} StageWarpObj;

typedef struct StageSensorData {
    s8 auto_release;                    /* +0x00 */
} StageSensorData;

typedef struct StageSensorObj {
    u8 _pad00[0x30];                    /* +0x00..+0x2f */
    StageSensorData *sensor_data;       /* +0x30 */
    u8 _pad34[0x10];                    /* +0x34..+0x43 */
    u8 latch_trigger[8];                /* +0x44..+0x4b */
    u8 hold_trigger[8];                 /* +0x4c..+0x53 */
    u32 _unk54;                         /* +0x54 */
    s32 latched;                        /* +0x58 */
} StageSensorObj;

typedef struct StagePropUnit {
    void *vtable;                       /* +0x00 */
    u8 _pad04[0x08];                    /* +0x04..+0x0b */
    UiV3_Vec3U32 position;              /* +0x0c..+0x17 */
    u8 _pad18[0x18];                    /* +0x18..+0x2f */
    u16 heading;                        /* +0x30 */
    u8 _pad32[0x36];                    /* +0x32..+0x67 */
    void *collider;                     /* +0x68 */
    u32 area_coord;                     /* +0x6c */
    s32 handle_id;                      /* +0x70 */
} StagePropUnit;                        /* 0x74 (116) */

typedef struct StagePropCollider {
    u32 _unk00;                         /* +0x00 */
    u32 _unk04;                         /* +0x04 */
    s32 enabled;                        /* +0x08 */
} StagePropCollider;                    /* 0x0c (12) */

typedef struct StagePropGroup {
    void *vtable;                       /* +0x00 */
    u8 _pad04[0x30];                    /* +0x04..+0x33 */
    StagePropUnit *units;               /* +0x34 */
} StagePropGroup;

typedef struct StagePropListNode {
    u8 _pad00[0x60];                    /* +0x00..+0x5f */
    struct StagePropListNode *next;     /* +0x60 */
    struct StagePropListNode *prev;     /* +0x64 */
} StagePropListNode;

typedef struct StagePropListOwner {
    u8 _pad00[0x38];                    /* +0x00..+0x37 */
    StagePropListNode *head;            /* +0x38 */
} StagePropListOwner;

typedef struct StageRelayData {
    u8 _pad00[0x20];                    /* +0x00..+0x1f */
    s16 expire_frames;                  /* +0x20 */
} StageRelayData;

typedef struct StageRelaySwitchObj {
    u8 _pad00[0x2e];                    /* +0x00..+0x2d */
    u8 state_mode;                      /* +0x2e */
    u8 _pad2f[0x15];                    /* +0x2f..+0x43 */
    StageRelayData *relay_data;         /* +0x44 */
    u8 _pad48[0x10];                    /* +0x48..+0x57 */
    u8 active_trigger[8];               /* +0x58..+0x5f */
    u8 _pad60[0x08];                    /* +0x60..+0x67 */
    s32 active_frames;                  /* +0x68 */
} StageRelaySwitchObj;

typedef struct StageGateSwitchObj {
    u8 _pad00[0x1c];                    /* +0x00..+0x1b */
    UiV3_Vec3U32 position;              /* +0x1c..+0x27 */
    u8 _pad28[0x08];                    /* +0x28..+0x2f */
    u8 switch_base[0x1c];               /* +0x30..+0x4b */
    u8 zone_shape[0xd8];                /* +0x4c..+0x123 */
    u8 trigger_0[8];                    /* +0x124..+0x12b */
    u8 trigger_1[8];                    /* +0x12c..+0x133 */
    u8 trigger_2[8];                    /* +0x134..+0x13b */
    u8 trigger_3[8];                    /* +0x13c..+0x143 */
    u8 trigger_4[8];                    /* +0x144..+0x14b */
} StageGateSwitchObj;

typedef struct StageGateSfxRequest {
    u8 _pad00[0x08];                    /* +0x00..+0x07 */
    u32 actor_slot_id;                  /* +0x08 */
    s8 muted;                           /* +0x0c */
} StageGateSfxRequest;

typedef struct StageAmbientData {
    s8 sfx_kind;                        /* +0x00 */
    s8 play_mode;                       /* +0x01 */
} StageAmbientData;

typedef struct StageAmbientSfxObj {
    void *vtable;                       /* +0x00 */
    StageAmbientData **spawn_data_ptr;  /* +0x04 */
    u8 _pad08[0x14];                    /* +0x08..+0x1b */
    VecFx32 position;                   /* +0x1c..+0x27 */
    u8 _pad28[0x08];                    /* +0x28..+0x2f */
    StageAmbientData *ambient_data;     /* +0x30 */
    s32 sfx_group;                      /* +0x34 */
    s32 sfx_id;                         /* +0x38 */
} StageAmbientSfxObj;

typedef struct StageBlockDescTable {
    u8 _pad00[0x16];                    /* +0x00..+0x15 */
    s8 current_block_id;                /* +0x16 */
} StageBlockDescTable;

typedef struct StageDebrisUnit {
    void *vtable;                       /* +0x00 */
    void *banner;                       /* +0x04 */
} StageDebrisUnit;

typedef struct StageDebrisGroup {
    void *vtable;                       /* +0x00 */
    u8 _pad04[0x30];                    /* +0x04..+0x33 */
    StageDebrisUnit *units;             /* +0x34 */
} StageDebrisGroup;

/* Group C: HUD Panels, Touch Menu, Chat Log & Canvas */
typedef struct HudStageBanner {
    void *vtable;                       /* +0x00 */
    u8 _pad04[0x84];                    /* +0x04..+0x87 */
    s32 _unk88;                         /* +0x88 */
    s32 _unk8c;                         /* +0x8c */
    s32 _unk90;                         /* +0x90 */
    s32 _unk94;                         /* +0x94 */
    u16 primary_id;                     /* +0x98 */
    u16 secondary_id;                   /* +0x9a */
    s32 _unk9c;                         /* +0x9c */
    VecFx32 offset_vec;                 /* +0xa0..+0xab */
    u16 flags;                          /* +0xac */
    u16 _pad_ae;                        /* +0xae */
    s32 display_state;                  /* +0xb0 */
} HudStageBanner;

typedef struct HudRect4 {
    u32 x;                              /* +0x00 */
    u32 y;                              /* +0x04 */
    u32 width;                          /* +0x08 */
    u32 height;                         /* +0x0c */
} HudRect4;

typedef struct HudMapMarkerPacket {
    VecFx16 header;                     /* +0x00..+0x05 */
    u16 _pad06;                         /* +0x06 */
    fx32 screen_x;                      /* +0x08 */
    fx32 screen_y;                      /* +0x0c */
} HudMapMarkerPacket;                   /* 0x10 */

typedef struct MenuMgrOwnerState {
    u8 _pad00[0x10];                    /* +0x00..+0x0f */
    UiV3_VirtualObj *owner;             /* +0x10 */
} MenuMgrOwnerState;

typedef struct TouchMenuQueueState {
    u32 pending_cmd;                    /* +0x00 */
    u32 _unk04;                         /* +0x04 */
    u32 locked;                         /* +0x08 */
} TouchMenuQueueState;

typedef struct HudDialogReadyFlag {
    u8 initialized;                     /* +0x00 */
} HudDialogReadyFlag;

typedef struct HudDialogBufState {
    u8 active;                          /* +0x00 */
    u8 _pad01[7];                       /* +0x01..+0x07 */
    void *msg_buf;                      /* +0x08 */
} HudDialogBufState;

typedef struct ChatLogTransitionOwner {
    s32 _unk00;                         /* +0x00 */
    s32 _unk04;                         /* +0x04 */
    s32 _unk08;                         /* +0x08 */
    s32 target_id;                      /* +0x0c */
} ChatLogTransitionOwner;

typedef struct ChatLogPanelObj {
    u8 _pad00[0xd4];                    /* +0x00..+0xd3 */
    s32 selected_btn;                   /* +0xd4 (212) */
    u8 _pad_d8[0x1c];                   /* +0xd8..+0xf3 */
    u32 allow_reset;                    /* +0xf4 (244) */
    u32 _unkf8;                         /* +0xf8 */
    ChatLogTransitionOwner *owner;      /* +0xfc (252) */
    u8 _pad100[0x3c];                   /* +0x100..+0x13b */
    s32 panel_state;                    /* +0x13c (316) */
    void *status_text_box;              /* +0x140 (320) */
    s32 status_msg_bank;                /* +0x144 (324) */
} ChatLogPanelObj;

typedef struct ChatPanelGlobalState {
    u8 _pad00;                          /* +0x00 */
    u8 dirty_flag;                      /* +0x01 */
    u8 _pad02[2];                       /* +0x02..+0x03 */
    ChatLogPanelObj *active_panel;      /* +0x04 */
} ChatPanelGlobalState;

typedef struct TouchMenuCursorState {
    u32 _pad00[6];                      /* +0x00..+0x17 */
    u32 scroll_offset;                  /* +0x18 */
    u32 dirty_flag;                     /* +0x1c */
} TouchMenuCursorState;

typedef void (*DrawCanvasPlotFn)(void *canvas, s32 x, s32 y);

typedef struct DrawCanvasObj {
    void *vtable;                       /* +0x00 */
    u8 pixels[DRAW_CANVAS_PIXEL_BYTES]; /* +0x04..+0x1803 */
    u8 default_color;                   /* +0x1804 */
    u8 _pad1805[3];                     /* +0x1805..+0x1807 */
    DrawCanvasPlotFn plot_fn;           /* +0x1808 */
} DrawCanvasObj;

typedef struct PlayerMagEntry {
    u8 bytes[16];                       /* +0x00..+0x0f */
} PlayerMagEntry;

typedef struct EquipBagRoot {
    u8 _pad00[0x14];                    /* +0x00..+0x13 */
    PlayerMagEntry *mag_slots;          /* +0x14 */
} EquipBagRoot;

typedef struct SubMapTextPanel {
    u8 _pad00[0x1c];                    /* +0x00..+0x1b */
    u8 text_box[0x3c];                  /* +0x1c */
} SubMapTextPanel;

typedef struct SubDisplaySpriteObj {
    s32 sprite_handle;                  /* +0x00 */
    s32 state;                          /* +0x04 */
} SubDisplaySpriteObj;

/* Group D: Shop Widgets, Preview Models & Boid Motion */
typedef struct ActorMagEquipState {
    u8 _pad00[0xfc];                    /* +0x00..+0xfb */
    s32 actor_id;                       /* +0xfc (252) */
    u8 _pad100[0xa0];                   /* +0x100..+0x19f */
    u8 mag_item[16];                    /* +0x1a0 (416) */
    u8 _pad1b0[0x9c];                   /* +0x1b0..+0x24b */
    u8 net_sync_ctx[4];                 /* +0x24c (588) */
} ActorMagEquipState;

typedef struct ShopCameraObj {
    void *vtable;                       /* +0x00 */
    u8 _pad04[0xa4];                    /* +0x04..+0xa7 */
    s32 _unka8;                         /* +0xa8 (168) */
    s32 _unkac;                         /* +0xac (172) */
    s32 _unkb0;                         /* +0xb0 (176) */
    s16 _unkb4;                         /* +0xb4 (180) */
    u16 _pad_b6;                        /* +0xb6 */
    VecFx32 target_pos;                 /* +0xb8..+0xc3 (184) */
    s16 yaw;                            /* +0xc4 (196) */
} ShopCameraObj;

typedef struct ShopDualTextBox {
    u8 primary_box[0x3c];               /* +0x00..+0x3b */
    u8 secondary_box[0x3c];             /* +0x3c..+0x77 */
    u8 *layout_src_a;                   /* +0x78 (120) */
    u8 *layout_src_b;                   /* +0x7c (124) */
    s32 base_tile_offset;               /* +0x80 (128) */
    s32 used_tile_offset;               /* +0x84 (132) */
} ShopDualTextBox;

typedef struct ShopListCursor {
    s32 _unk00;                         /* +0x00 */
    s32 selected_index;                 /* +0x04 */
    s32 _pad08[19];                     /* +0x08..+0x53 */
    s32 visible_row;                    /* +0x54 (word 21) */
    s32 _unk58;                         /* +0x58 */
    s32 _unk5c;                         /* +0x5c */
    s32 item_count;                     /* +0x60 (word 24) */
} ShopListCursor;

typedef struct ShopPreviewModel {
    u8 _pad00[0x5c];                    /* +0x00..+0x5b */
    VecFx32 anchor_pos;                 /* +0x5c..+0x67 */
    u8 _pad68[0xa4];                    /* +0x68..+0x10b */
    fx32 vertical_offset;               /* +0x10c */
} ShopPreviewModel;

typedef struct BoidActor {
    u8 _pad00[0x08];                    /* +0x00..+0x07 */
    fx32 detect_radius;                 /* +0x08 */
    VecFx32 position;                   /* +0x0c..+0x17 */
    VecFx32 velocity;                   /* +0x18..+0x23 */
    VecFx32 origin;                     /* +0x24..+0x2f */
    u16 heading;                        /* +0x30 (48) */
    u16 _pad32;                         /* +0x32 */
    fx32 speed_metric;                  /* +0x34 (52) */
    s32 neighbor_count;                 /* +0x38 (56) */
    u32 _unk3c;                         /* +0x3c */
    struct BoidActor *nearest_neighbor; /* +0x40 (64) */
    fx32 nearest_dist;                  /* +0x44 (68) */
    VecFx32 prev_position;              /* +0x48..+0x53 (72) */
    u8 _pad54[0x0c];                    /* +0x54..+0x5f */
    struct BoidActor *next;             /* +0x60 (96) */
} BoidActor;

/* Group E: Inventory/Equip Bag, Stage Model Resources & Room Generator */
typedef struct ItemBagSlot {
    u8 category;                        /* +0x00 */
    u8 subtype;                         /* +0x01 */
    u8 data[14];                        /* +0x02..+0x0f */
} ItemBagSlot;                          /* 0x10 (16) */

typedef struct ItemBagObj {
    u32 _unk00;                         /* +0x00 */
    ItemBagSlot *slots;                 /* +0x04 */
    s16 capacity;                       /* +0x08 */
} ItemBagObj;

typedef struct EquipBagObj {
    u32 _unk00;                         /* +0x00 */
    ItemBagSlot *slots;                 /* +0x04 */
    u32 *equip_flags;                   /* +0x08 */
    s16 capacity;                       /* +0x0c */
} EquipBagObj;

typedef struct StageModelActor {
    u8 _pad00[0x20];                    /* +0x00..+0x1f */
    void *model_handle;                 /* +0x20 (word 8) */
    u32 _unk24;                         /* +0x24 */
    u16 model_asset_id;                 /* +0x28 (40) */
    u16 tex_asset_id;                   /* +0x2a (42) */
    s32 fx_owner_id;                    /* +0x2c (44) */
    u32 _unk30;                         /* +0x30 */
    UiV3_Vec3U32 curr_pos;              /* +0x34..+0x3f (words 13..15) */
    UiV3_Vec3U32 prev_pos;              /* +0x40..+0x4b (words 16..18) */
    u8 _pad4c[0x0c];                    /* +0x4c..+0x57 */
    u16 yaw;                            /* +0x58 (88) */
    u8 _pad5a[0x96];                    /* +0x5a..+0xef */
    u32 collider_handle;                /* +0xf0 (240) */
    s32 tag_ids[STAGE_MODEL_TAG_COUNT]; /* +0xf4..+0x113 (244) */
} StageModelActor;

typedef struct TechEffectRequest {
    u16 item_model_id;                  /* +0x00 */
    u16 _pad02;                         /* +0x02 */
    u32 _pad04[6];                      /* +0x04..+0x1b */
    u32 flags;                          /* +0x1c (word 7) */
    VecFx32 position;                   /* +0x20..+0x2b (words 8..10) */
    VecFx32 scale;                      /* +0x2c..+0x37 (words 11..13) */
    u32 _pad38[3];                      /* +0x38..+0x43 */
    s32 param_a;                        /* +0x44 (word 17) */
    s32 param_b;                        /* +0x48 (word 18) */
    s32 param_c;                        /* +0x4c (word 19) */
    u32 _unk50;                         /* +0x50 */
    s32 effect_id;                      /* +0x54 (word 21) */
    s32 owner_id;                       /* +0x58 (word 22) */
    u32 _pad5c[2];                      /* +0x5c..+0x63 */
} TechEffectRequest;                    /* 0x64 (100) */

typedef struct RoomGenRoom {
    u8 _unk00;                          /* +0x00 */
    s8 branch_tag;                      /* +0x01 */
    u8 room_kind;                       /* +0x02 */
    u8 _unk03;                          /* +0x03 */
    u8 _unk04;                          /* +0x04 */
    u8 exit_count;                      /* +0x05 */
    u8 _pad06[2];                       /* +0x06..+0x07 */
    s32 exit_dir;                       /* +0x08 */
    u8 _pad0c[0x0c];                    /* +0x0c..+0x17 */
    s8 assigned_tag;                    /* +0x18 (24) */
} RoomGenRoom;

typedef struct RoomGenConfig {
    u8 _pad00[0x0c];                    /* +0x00..+0x0b */
    u16 tag_chance;                     /* +0x0c */
} RoomGenConfig;

typedef struct RoomGeneratorObj {
    void *room_table;                   /* +0x00 */
    void *room_queue;                   /* +0x04 */
    u8 _pad08[0x08];                    /* +0x08..+0x0f */
    RoomGenConfig *config;              /* +0x10 */
} RoomGeneratorObj;

/* Group F: Zone Table, Drop Item Effects & Zone Manager */
typedef struct DropEffectInstance {
    u8 _pad00[0x5c];                    /* +0x00..+0x5b */
    VecFx32 position;                   /* +0x5c..+0x67 (92) */
} DropEffectInstance;

typedef struct DropItemFxObj {
    void *vtable;                       /* +0x00 */
    u8 item_desc[16];                   /* +0x04..+0x13 */
    DropEffectInstance *effect;         /* +0x14 (20) */
    u8 category;                        /* +0x18 (24) */
    u8 _pad19[3];                       /* +0x19..+0x1b */
    u32 state_word;                     /* +0x1c (28) */
} DropItemFxObj;                        /* 0x20 (32) */

typedef struct ZoneTableEntry {
    DropItemFxObj *drop_fx;             /* +0x00 */
    u8 item_desc[16];                   /* +0x04..+0x13 */
    VecFx32 saved_pos;                  /* +0x14..+0x1f */
    u8 area_coord[5];                   /* +0x20..+0x24 */
    u8 tag;                             /* +0x25 (37) */
    u8 _pad26[2];                       /* +0x26..+0x27 */
} ZoneTableEntry;                       /* 0x28 (40) */

typedef struct ZoneMgrObj {
    void *vtable;                       /* +0x00 */
    void *main_effect;                  /* +0x04 */
} ZoneMgrObj;

typedef struct ZoneMgrState {
    u8 active;                          /* +0x00 */
    u8 _pad01[7];                       /* +0x01..+0x07 */
    void *main_effect;                  /* +0x08 */
    u32 _unk0c;                         /* +0x0c */
    s32 entry_count;                    /* +0x10 */
    void *aura_node;                    /* +0x14 */
} ZoneMgrState;

typedef struct ZoneScoreTracker {
    u32 _pad00[2];                      /* +0x00..+0x07 */
    u32 best_score;                     /* +0x08 */
    u8 best_tag;                        /* +0x0c */
} ZoneScoreTracker;

typedef struct ZoneCoordRec {
    u32 flags;                          /* +0x00 */
    VecFx32 position;                   /* +0x04..+0x0f */
    s32 handle_id;                      /* +0x10 */
    u16 state;                          /* +0x14 */
    u8 area_coord[6];                   /* +0x16 */
} ZoneCoordRec;

/* ---- Global symbol bridges (exact ROM relocation symbol names) ---- */
#define g_ItemTextCache                 DAT_0211a620
#define g_ItemTextResPath               DAT_020fb4c0
#define g_ItemTextWeaponBankBase        UNK_020fb4bc
#define g_ItemTextArmorBankBase         UNK_020fb4b8
#define g_GameLinkConfig                DAT_0211a51c
#define g_HardModeIdTable               data_020f495c
#define g_TextMgrBasePath               DAT_020fb5c4
#define g_TextMgrPrimaryPath            DAT_020fb5d8
#define g_TextMgrArchivePath            DAT_020fb5ec
#define g_ItemDescWeaponBankBase        UNK_020fb5c0
#define g_ItemDescArmorBankBase         UNK_020fb5bc
#define g_TextTableMgr                  DAT_0211a624
#define g_PlayRecordClearStatMap        D_020f4c88

#define g_ActiveWorldFxSlotMgr          DAT_0211a628
#define g_StagePortalDescTable          DAT_02108c64
#define g_StagePropGroupVtable          DAT_020fbd48
#define g_PartyActorMgr                 DAT_02108cf4
#define g_StageAmbientSfxVtable         DAT_020fc5e8
#define g_TechStageSlotMgr              DAT_0210e24c
#define g_StageDebrisGroupVtable        DAT_020fc720
#define g_StageDebrisUnitVtable         DAT_020fc740

#define g_HudStageBannerVtable          UNK_020fbae8
#define g_MenuMgrState                  DAT_0211a664
#define g_TouchMenuQueue                D_0211a664
#define g_HudDialogReady                DAT_020fc048
#define g_HudDialogBuf                  DAT_0211a984
#define g_ChatTransitionParam           UNK_02101dd4
#define g_ChatPanelState                DAT_0211a994
#define g_DrawCanvasVtable              DAT_020fc3d8
#define g_DrawCanvasDefaultColor        DAT_020f2e58
#define g_QuestLocalPlayer              DAT_02108d04
#define g_Overlay12Instance             UNK_0211a9a4
#define g_SubDisplaySpriteId            DAT_020fc6f8

#define g_ShopCameraVtable              DAT_020fc40c
#define g_ZeroVecFx32                   DAT_020fc958
#define g_StagePropUnitVtable           DAT_020fc4b0

#define g_EmptyEquipItem                DAT_0211aa44
#define g_ResMgr                        DAT_02108c84

#define g_ZoneTableData                 data_0211aaa4
#define g_ZoneTableUnk                  UNK_0211aaa4
#define g_ZoneMgrStateUnk               UNK_0211aa74
#define g_ZoneTableEntries              DAT_0211aaa4
#define g_ZoneMgrState                  DAT_0211aa74
#define g_ZoneMgrVtable                 DAT_020fc760
#define g_DropItemFxVtable              DAT_020fc750

extern TextTable *DAT_0211a620;
extern char DAT_020fb4c0[];
extern u8 UNK_020fb4bc[];
extern u8 UNK_020fb4b8[];
extern u8 DAT_0211a51c[];
extern u32 data_020f495c[];
extern char DAT_020fb5c4[];
extern char DAT_020fb5d8[];
extern char DAT_020fb5ec[];
extern u8 UNK_020fb5c0[];
extern u8 UNK_020fb5bc[];
extern TextTableMgr *DAT_0211a624;
extern s8 D_020f4c88[];

extern WorldFxSlotMgr *DAT_0211a628;
extern StageBlockDescTable *DAT_02108c64;
extern void *DAT_020fbd48[];
extern void *DAT_02108cf4;
extern void *DAT_020fc5e8[];
extern void *DAT_0210e24c;
extern void *DAT_020fc720[];
extern void *DAT_020fc740[];

extern void *UNK_020fbae8[];
extern MenuMgrOwnerState DAT_0211a664;
extern TouchMenuQueueState D_0211a664;
extern HudDialogReadyFlag DAT_020fc048;
extern HudDialogBufState DAT_0211a984;
extern s32 UNK_02101dd4;
extern ChatPanelGlobalState DAT_0211a994;
extern void *DAT_020fc3d8[];
extern u8 DAT_020f2e58;
extern void *DAT_02108d04;
extern void *UNK_0211a9a4;
extern u32 DAT_020fc6f8;

extern void *DAT_020fc40c[];
extern VecFx32 DAT_020fc958;
extern void *DAT_020fc4b0[];

extern ItemBagSlot DAT_0211aa44[];
extern void *DAT_02108c84;

extern ZoneTableEntry data_0211aaa4[];
extern ZoneTableEntry UNK_0211aaa4[];
extern ZoneMgrState UNK_0211aa74;
extern ZoneTableEntry DAT_0211aaa4[];
extern ZoneMgrState DAT_0211aa74;
extern void *DAT_020fc760[];
extern void *DAT_020fc750[];

/* ---- External callee bridges ---- */
#define rt_sdiv_rem                     FUN_0200a5ac
#define crt_delete_array                FUN_0200c530
#define GameState_IsStateActive         FUN_0200d42c
#define StageObjBase_Ctor               FUN_0203020c
#define StageAreaCoord_Reset            FUN_020302dc
#define StageObjBase_Dtor               FUN_020303bc
#define StageObjBase_Update             FUN_0203041c
#define StageObjChild_Dtor              FUN_020306fc
#define StageTrigger_IsActive           FUN_02030700
#define StageChildTrigger_Arm           FUN_02030808
#define AreaManager_QueryBlockExit      FUN_02032ee4
#define StageSfx_PlayAtPos              FUN_02033658
#define StageAudio_PlayPositionedSfx    FUN_02033690
#define ResMgr_DestroyModel             FUN_02033db0
#define ResMgr_ReleaseModelSlot         FUN_02033fcc
#define StageBannerSlot_Reset           FUN_02034700
#define StageBanner_DtorWrapper         FUN_02034714
#define StageColPair_SetPosition        FUN_020348e4
#define StageColPair_SetHeading         FUN_02034904
#define PartyActorMgr_GetSlot           FUN_020352a4
#define VecFx32_Sub                     FUN_02036348
#define VecFx32_Normalize               FUN_02036368
#define TechRequest_Reset               FUN_0203666c
#define VecFx32_AddAssign               FUN_02036848
#define ResMgr_UnregisterModel          FUN_02037b88
#define ResMgr_UnregisterTex            FUN_02037c5c
#define PlayerBase_SetPos               FUN_0203807c
#define PlayerModel_SetYaw              FUN_020380a8
#define BattleItemEntry_Clear           FUN_0203955c
#define ActionActor_QueryWithMode       FUN_0203a850
#define BattlePartyActor_IsDead         FUN_0203ae60
#define HudBannerBase_Ctor              FUN_020407cc
#define Model3D_IsAnimFinished          FUN_02042418
#define ActorEffect_Release             FUN_02046d88
#define TechEffect_Dispatch             FUN_02046d94
#define ActorFx_ReleaseSlot             FUN_020472bc
#define AuraFx_InitFromRequest          FUN_020473e8
#define AuraFxOwner_IsChildVisible      FUN_020485b0
#define AuraFx_ReleaseNode              FUN_0204adbc
#define ActorEquip_ClearDisplaySlot     FUN_0204f0c4
#define EnemyPool_IsBlockCleared        FUN_0205136c
#define FX_Atan2Idx                     FUN_0205c9e4
#define BoidRng_NextSigned              FUN_02071188
#define ShopCameraBase_Ctor             FUN_020715a8
#define QuestSceneFlow_GetInstance      FUN_02072af0
#define QuestSceneFlow_RequestState     FUN_02072c20
#define QuestSpriteCache_GetInstance    FUN_02077f3c
#define QuestSpriteCache_GetMapHandle   FUN_020780b0
#define AreaCoord_Ctor                  FUN_0207f3fc
#define AreaCoord_Reset                 FUN_0207f418
#define AreaCoord_Matches               FUN_0207f45c
#define AreaGen_RandBounded             FUN_020832b4
#define RoomGridCell_GetExit            FUN_02083308
#define VecFx32_Scale                   FUN_02083a70
#define SaveItem_GetStackCount          FUN_020849d4
#define SaveItem_SetStackCount          FUN_02084a1c
#define LocalPlayer_IsHardMode          FUN_02084bf8
#define EquipBag_GetInstance            FUN_02086e3c
#define SaveMgr_GetActiveSave           FUN_020870c4
#define NetSync_SendEquipItem           FUN_0208d748
#define ListCursor_Move                 FUN_0208e6c4
#define MsgMgr_GetEntry                 FUN_0208efa8
#define MsgMgr_UnloadBank               FUN_0208efd4
#define MsgMgr_GetInstance              FUN_0208f068
#define SubDisplay_EnableBgLayers       FUN_02090848
#define HudStampEntry_Init              FUN_020963b0
#define FieldChatMgr_GetInstance        FUN_02096488
#define FieldChatMgr_CountPending       FUN_020967a4
#define FieldChatMgr_GetTriggerRank     FUN_020967f0
#define ItemKey_ResolveId               FUN_02098d84
#define NpcDataMgr_ReleaseEntry         FUN_02099480
#define FieldZoneShape_Dtor             FUN_02099f10
#define StageSwitchBase_Dtor            FUN_0209a458
#define LootDrop_RollPercent            FUN_0209beac
#define TextTableMgr_ReleasePrimary     FUN_0209e01c
#define TextTableMgr_ReleaseSecondary   FUN_0209e03c
#define TextTableMgr_LookupArchive      FUN_0209e0f0
#define TextTable_Dtor                  FUN_0209e1f8
#define TextTable_OnLoaded              FUN_0209e218
#define TextTable_ReadEntry             FUN_0209e238
#define TextTable_LookupEntry           FUN_0209e294
#define WorldFxSlotKey_IsValid          FUN_0209ed38
#define WorldFxSlotMgr_Ctor             FUN_0209f074
#define StagePropGroup_Ctor             FUN_020a16c0
#define PlayRecord_UpdateMinByteStat    FUN_020a147c
#define StageLiftObj_Ctor               FUN_020a29b0
#define StageGateSwitch_CastActiveBase  FUN_020a3eb8
#define TouchMenu_SubmitRequest         FUN_020a5148
#define TouchMenuMgr_GetState           FUN_020a5240
#define HudPaletteCache_Store           FUN_020a5298
#define HudDialogMgr_FreeBuffer         FUN_020a59ac
#define DrawCanvas_SafePlotPixel        FUN_020a76b4
#define PlayerMagHud_ApplyValue         FUN_020a8e8c
#define ChatHistoryRing_GetCount        FUN_020a9830
#define ChatHistoryRing_GetVisibleEntry FUN_020a9834
#define EquipBag_GetActiveMagSlot       FUN_020ac930
#define TextLayout_Format               FUN_020ae50c
#define ShopDualTextBox_ConfigBox       FUN_020aec44
#define ShopPreviewModelB_Ctor          FUN_020af7bc
#define StagePropUnitBase_Ctor          FUN_020af8e0
#define StagePropUnitBase_Dtor          FUN_020af9d4
#define BoidNeighborList_Push           FUN_020afb70
#define BoidNeighborList_Reset          FUN_020afb88
#define ItemBag_FindMatchingSlot        FUN_020b0410
#define EquipBag_UnequipArmor           FUN_020b05f0
#define EquipBag_UnequipMag             FUN_020b0684
#define EquipFlags_IsPlayerEquipped     FUN_020b0760
#define RoomTable_Get                   FUN_020b23d4
#define RoomTierBuckets_PickRandom      FUN_020b247c
#define RoomTierSet_RemoveRoom          FUN_020b24c8
#define RoomQueue_CompactActive         FUN_020b2648
#define RoomGen_StepBuild               FUN_020b2740
#define RoomGen_ShiftChainCoords        FUN_020b2a14
#define StageEventHook_Ctor             FUN_020b2d4c
#define StageDebrisGroup_Ctor           FUN_020b314c
#define ZoneMgr_GetInstance             FUN_020b3d04
#define ZoneTable_AddEntry              FUN_020b3f50
#define DropItemFx_Init                 FUN_020b44a0
#define ZoneMgr_ResetState              FUN_020b48d8
#define StageHookTable_Invoke           FUN_020b80f0
#define WorldPos_ProjectToScreen        FUN_020b8118
#define AsyncRes_RequestLoad            FUN_020ba174
#define ZarcBase_Close                  FUN_020ba494
#define psz_delete_buf                  FUN_020ba8b4
#define psz_alloc_zero                  FUN_020ba918
#define ColliderMgr_GetInstance         FUN_020be450
#define ColliderMgr_ReleaseHandle       FUN_020bed1c
#define StageAudio_PlayCue              FUN_020c193c
#define SpriteMgr_GetInstance           FUN_020c1fc8
#define SpriteMgr_LoadHandle            FUN_020c2438
#define MapSprite_SubmitPacket          FUN_020c324c
#define HudTextBox_Ctor                 FUN_020c3564
#define TextLayer_DrawControlStr        FUN_020c3788
#define HudTextBox_Clear                FUN_020c38f0
#define TextStr_BoundedLen              FUN_020c3f6c
#define TouchMenu_IsSystemReady         FUN_020c4848
#define ChatTransition_Init             FUN_020c5018
#define Overlay12_DispatchPacket        FUN_overlay_12__0212a3a8

extern u32 FUN_0200a5ac(u32 numer, u32 denom);
extern void FUN_0200c530(void *arr, u32 elem_size, u32 count, UiV3_ArrayDtorFn dtor);
extern s32 FUN_0200d42c(GameStateManager *mgr, s32 state_id);
extern void FUN_0203020c(void *obj, void *spawn_desc, s32 type_id);
extern void FUN_020302dc(void *coord);
extern void FUN_020303bc(void *obj);
extern void FUN_0203041c(void *obj);
extern void FUN_020306fc(void *child);
extern s32 FUN_02030700(void *trigger);
extern void FUN_02030808(void *trigger, s32 armed, s32 flags);
extern s32 FUN_02032ee4(void *table, s32 exit_id);
extern void FUN_02033658(s32 group_id, s32 sfx_id, UiV3_Vec3U32 *pos);
extern void FUN_02033690(s32 group_id, s32 sfx_id, VecFx32 *pos);
extern void FUN_02033db0(void *res_mgr, void *model);
extern void FUN_02033fcc(void *res_mgr, u32 asset_id);
extern StagePropCollider *FUN_02034700(void *col);
extern void FUN_02034714(void *obj);
extern void FUN_020348e4(void *col, UiV3_Vec3U32 *pos);
extern void FUN_02034904(void *col, u32 heading);
extern void *FUN_020352a4(void *mgr, u32 slot_id);
extern void FUN_02036348(VecFx32 *out, const VecFx32 *a, const VecFx32 *b);
extern void FUN_02036368(VecFx32 *vec);
extern void FUN_0203666c(TechEffectRequest *req);
extern void FUN_02036848(VecFx32 *dst, const VecFx32 *delta);
extern void FUN_02037b88(void *res_mgr, u32 asset_id);
extern void FUN_02037c5c(void *res_mgr, u32 asset_id);
extern void FUN_0203807c(void *model, u32 x, u32 y, u32 z);
extern void FUN_020380a8(void *model, u32 yaw);
extern void FUN_0203955c(void *item);
extern void FUN_0203a850(void *actor, void *item, s32 mode);
extern s32 FUN_0203ae60(void *actor);
extern void FUN_020407cc(void *banner);
extern s32 FUN_02042418(void *model, s32 slot);
extern void FUN_02046d88(void *effect);
extern void *FUN_02046d94(TechEffectRequest *req, s32 param_a, s32 param_b);
extern void FUN_020472bc(void *effect);
extern void FUN_020473e8(void *model, void *src, u32 flags);
extern u32 FUN_020485b0(void *effect);
extern void FUN_0204adbc(void *node);
extern void FUN_0204f0c4(s32 actor_id, void *item, s32 mode);
extern u32 FUN_0205136c(void *pool, s32 block_id, s32 arg);
extern u32 FUN_0205c9e4(u32 dy, u32 dx);
extern s32 FUN_02071188(void);
extern void FUN_020715a8(void *cam);
extern void *FUN_02072af0(void);
extern void FUN_02072c20(void *flow, s32 state, s32 arg);
extern void *FUN_02077f3c(void);
extern s32 FUN_020780b0(void *cache);
extern void FUN_0207f3fc(void *coord);
extern void FUN_0207f418(void *coord);
extern s32 FUN_0207f45c(void *coord_a, void *coord_b);
extern u32 FUN_020832b4(s32 bound);
extern s32 FUN_02083308(RoomGenRoom *room, s32 dir);
extern void FUN_02083a70(VecFx32 *vec, fx32 scale);
extern s32 FUN_020849d4(ItemBagSlot *slot);
extern void FUN_02084a1c(ItemBagSlot *slot, s32 count);
extern s32 FUN_02084bf8(void *cfg);
extern EquipBagRoot *FUN_02086e3c(void);
extern void *FUN_020870c4(void *bag);
extern void FUN_0208d748(void *sync_ctx, s32 actor_id, void *item);
extern s32 FUN_0208e6c4(void *cursor, s32 dir, s32 step, s32 flags);
extern void *FUN_0208efa8(void *msg_mgr, s32 bank_id, s32 group, s32 entry_idx);
extern void FUN_0208efd4(void *msg_mgr, s32 bank_id);
extern void *FUN_0208f068(void);
extern void FUN_02090848(u32 mask);
extern void *FUN_020963b0(void *buf);
extern void *FUN_02096488(void);
extern s32 FUN_020967a4(void *chat_mgr);
extern s32 FUN_020967f0(void *chat_mgr, u32 group_id);
extern u32 FUN_02098d84(const void *key);
extern void FUN_02099480(void *entry);
extern void FUN_02099f10(void *zone_shape);
extern void FUN_0209a458(void *switch_base);
extern u32 FUN_0209beac(u32 limit);
extern void FUN_0209e01c(TextTableMgr *mgr);
extern void FUN_0209e03c(TextTableMgr *mgr);
extern void *FUN_0209e0f0(TextTableMgr *mgr, s32 bank_id, s32 entry_idx);
extern void FUN_0209e1f8(TextTable *table);
extern void FUN_0209e218(void *table);
extern s32 FUN_0209e238(TextTable *table, void *out_buf, s32 max_len, s32 bank_id, s32 entry_idx);
extern void *FUN_0209e294(TextTable *table, u32 bank_id, u32 entry_idx);
extern s32 FUN_0209ed38(WorldFxSlotEntry *slot);
extern WorldFxSlotMgr *FUN_0209f074(void *mem);
extern void FUN_020a147c(void *stats, s32 stat_idx, u32 value);
extern void *FUN_020a16c0(void *mem, void *spawn_desc);
extern void *FUN_020a29b0(void *mem, void *spawn_desc);
extern StageGateSwitchObj *FUN_020a3eb8(void *slot_obj);
extern void FUN_020a5148(void *panel, s32 mode);
extern TouchMenuCursorState *FUN_020a5240(void);
extern void FUN_020a5298(void *panel, void *entry);
extern void FUN_020a59ac(void);
extern void FUN_020a76b4(void *canvas, s32 x, s32 y);
extern void FUN_020a8e8c(PlayerMagEntry *slot, s32 value);
extern s32 FUN_020a9830(void *ring);
extern void *FUN_020a9834(void *ring, s32 row_idx);
extern s32 FUN_020ac930(void *player);
extern s32 FUN_020ae50c(void *layout, u32 width, s32 flags, u16 extra);
extern void FUN_020aec44(ShopDualTextBox *dual, void *box, void *src_a, void *src_b, s32 width, s32 height);
extern void *FUN_020af7bc(void *mem);
extern void FUN_020af8e0(void *unit);
extern void FUN_020af9d4(void *unit);
extern void FUN_020afb70(BoidActor *boid, BoidActor *neighbor);
extern void FUN_020afb88(BoidActor *boid);
extern s32 FUN_020b0410(ItemBagObj *bag, s32 item_id, s32 amount);
extern s32 FUN_020b05f0(void *bag);
extern s32 FUN_020b0684(void *bag);
extern s32 FUN_020b0760(u32 *flags_ptr, u32 player_idx);
extern RoomGenRoom *FUN_020b23d4(void *room_table, s32 room_idx);
extern s32 FUN_020b247c(void *tier_buckets);
extern void FUN_020b24c8(void *tier_buckets, s32 room_idx);
extern s32 FUN_020b2648(void *room_queue);
extern s32 FUN_020b2740(RoomGeneratorObj *gen);
extern void FUN_020b2a14(RoomGeneratorObj *gen, RoomGenRoom *room, s32 dir_a, s32 dir_b);
extern void *FUN_020b2d4c(void *mem, void *spawn_desc);
extern void *FUN_020b314c(void *mem, void *spawn_desc);
extern void *FUN_020b3d04(void);
extern void FUN_020b3f50(void *zone_mgr, s32 param_a, s32 param_b, void *coord, s32 tag, s32 slot);
extern void FUN_020b44a0(DropItemFxObj *fx, void *item, VecFx32 *pos, u32 category);
extern void FUN_020b48d8(void *zone_mgr);
extern s32 FUN_020b80f0(s32 exit_id);
extern s32 FUN_020b8118(void *world_pos, s32 *out_x, s32 *out_y);
extern void *FUN_020ba174(const char *path, void (*on_loaded)(void *), void *user_data, u32 flags);
extern void FUN_020ba494(void *mgr);
extern void FUN_020ba8b4(void *ptr);
extern void *FUN_020ba918(u32 size);
extern void *FUN_020be450(void);
extern void FUN_020bed1c(void *mgr, u32 handle);
extern void FUN_020c193c(s32 bank, s32 cue_id, s32 vol, s32 pan, s32 group);
extern void *FUN_020c1fc8(void);
extern s32 FUN_020c2438(void *sprite_mgr, u32 id_a, u32 id_b, s32 mode);
extern void FUN_020c324c(HudMapMarkerPacket *packet, s32 handle);
extern void FUN_020c3564(void *text_box);
extern void FUN_020c3788(void *text_box, const void *text, s32 x, s32 y, s32 align);
extern void FUN_020c38f0(void *text_box, u32 clear_val);
extern u32 FUN_020c3f6c(const char *text, u32 max_len);
extern s32 FUN_020c4848(void);
extern void FUN_020c5018(void *req, s32 kind, s32 target_id, s32 arg, s32 param, s32 flags);
extern void FUN_overlay_12__0212a3a8(void *inst, void *packet);

/* ---- Batch 11C function symbol bridges (120 functions) ---- */

/* Group A: Text Tables, Item Catalog & Character Class (22) */
#define LootDrop_RollRange              FUN_0209c260
#define ItemTextCache_EnsureInit        FUN_0209c9b0
#define ItemText_ResolveBankId          FUN_0209c9fc
#define ItemText_ReadDesc               FUN_0209ca50
#define ItemText_ReadCategoryEntry      FUN_0209cbb8
#define ItemText_ReadPrimaryEntry       FUN_0209cbe4
#define HardModeTable_FindIndex         FUN_0209ce58
#define TextTableMgr_Ctor               FUN_0209dee0
#define TextTableMgr_Dtor               FUN_0209df5c
#define TextTableMgr_EnsurePrimary      FUN_0209dfb8
#define TextTableMgr_EnsureArchive      FUN_0209dfdc
#define ItemDesc_ResolveBankId          FUN_0209e05c
#define ItemDesc_LookupEntry            FUN_0209e0b0
#define TextTableMgr_LookupCategory6    FUN_0209e1a8
#define TextTable_Ctor                  FUN_0209e1d4
#define CharClassDesc_IsInvalid         FUN_0209e31c
#define CharClassDesc_FlattenIndex      FUN_0209e350
#define CharAppearanceDesc_Copy         FUN_0209e6c4
#define CatalogDialog_UnloadBanks       FUN_020a0bbc
#define PlayRecord_RecordClearSeconds   FUN_020a13a0
#define TextLayout_FormatDefault        FUN_020ae500
#define TextLayout_CountLines           FUN_020ae5a8

/* Group B: World FX Slots & Stage Interactive Objects (28) */
#define WorldFxSlotMgr_CreateSingleton  FUN_0209ec60
#define WorldFxKey_Copy                 FUN_0209ecf0
#define WorldFxSlotMgr_InsertSlot       FUN_0209ed00
#define WorldFxSlotMgr_IsRankPositive   FUN_0209ef80
#define WorldFxSlotMgr_CalcRankOffset   FUN_0209efa8
#define WorldFxSlotMgr_ReleaseBuffers   FUN_0209f0ec
#define StagePortalObj_QueryState       FUN_0209f5a0
#define StageWarpObj_PlayActivateSfx    FUN_0209f8d8
#define StageSensorObj_LatchTrigger     FUN_0209fce8
#define StageSensorObj_ReleaseIfIdle    FUN_0209fd04
#define StagePropGroup_Create           FUN_020a16a8
#define StagePropGroup_Dtor             FUN_020a1770
#define StagePropGroup_Delete           FUN_020a17a0
#define StagePropList_AppendNode        FUN_020a18e8
#define StageLiftObj_Create             FUN_020a2960
#define StageRelaySwitch_UpdateTimer    FUN_020a39f4
#define StageGateSwitch_Delete          FUN_020a3e60
#define StageGateSwitch_PlayTargetSfx   FUN_020a41a0
#define StageAmbientSfx_Ctor            FUN_020affe0
#define StageAmbientSfx_Update          FUN_020b003c
#define StageEventHook_Create           FUN_020b2d34
#define StageEventHook_QueryPrimary     FUN_020b2e44
#define StageEventHook_IsBlockCleared   FUN_020b2ed4
#define StageDebrisGroup_Create         FUN_020b3134
#define StageDebrisGroup_Dtor           FUN_020b31f4
#define StageDebrisGroup_Delete         FUN_020b3224
#define StageDebrisUnit_Dtor            FUN_020b354c
#define StageDebrisUnit_Delete          FUN_020b3574

/* Group C: HUD Panels, Touch Menu, Chat Log & Canvas (15) */
#define HudStageBanner_Ctor             FUN_020a06c4
#define HudRect4_Set                    FUN_020a1e20
#define HudMapMarker_SubmitScreenPos    FUN_020a4304
#define MenuMgr_ReleaseInactiveOwner    FUN_020a4ba8
#define TouchMenu_QueueTransition       FUN_020a5000
#define HudDialogMgr_EnsureBuffer       FUN_020a5978
#define ChatLogPanel_ApplyEntry         FUN_020a6e68
#define ChatLogPanel_SetStatusText      FUN_020a73a0
#define ChatLogPanel_StartTransition    FUN_020a7490
#define ChatPanel_ResetIfReady          FUN_020a751c
#define DrawCanvas_Ctor                 FUN_020a7580
#define PlayerMagHud_UpdateActiveSlot   FUN_020a8e54
#define Overlay12_ForwardPacket         FUN_020a988c
#define SubMapText_DrawCentered         FUN_020b2330
#define SubDisplaySprite_Ctor           FUN_020b3044

/* Group D: Shop Widgets, Preview Models & Boid Motion (19) */
#define ActorEquip_ResetMagSlot         FUN_020ac854
#define ShopCameraObj_Ctor              FUN_020ae76c
#define ShopAngle_LerpWrapped           FUN_020ae960
#define StagePropUnit_Ctor              FUN_020aea90
#define StagePropUnit_Dtor              FUN_020aead0
#define StagePropUnit_Delete            FUN_020aeb00
#define StagePropUnit_SyncCollider      FUN_020aeb34
#define ShopDualTextBox_Ctor            FUN_020aebe0
#define ShopListCursor_Step             FUN_020af194
#define ShopPreviewModel_InitWithOffset FUN_020af64c
#define ShopPreviewModelB_Create        FUN_020af794
#define BoidActor_StepPosition          FUN_020af9d8
#define BoidActor_StepRandomVelocity    FUN_020af9f8
#define BoidActor_CalcNormalizedDir     FUN_020afbac
#define BoidActor_CalcNearestDir        FUN_020afc40
#define BoidActor_FindNearestNeighbor   FUN_020afc64
#define BoidActor_BounceInBounds        FUN_020afd38
#define BoidActor_MeasureDistance       FUN_020afd94
#define BoidActor_UpdateHeading         FUN_020afdc8

/* Group E: Inventory/Equip Bag, Stage Model Resources & Room Generator (19) */
#define ItemBag_ConsumeMatching         FUN_020b0450
#define ItemBag_FindByKey               FUN_020b04f4
#define EquipBag_EquipArmor             FUN_020b05bc
#define EquipBag_EquipMag               FUN_020b0648
#define EquipBag_FindEquippedUnit       FUN_020b08e4
#define EquipBag_GetEquippedUnitOrEmpty FUN_020b091c
#define StageModelActor_SetPosition     FUN_020b0a64
#define StageModelActor_SetYaw          FUN_020b0a88
#define StageModelActor_DestroyModel    FUN_020b0b7c
#define StageModelActor_UnregisterAssets FUN_020b0b9c
#define StageModelActor_AddTagId        FUN_020b0c84
#define StageModelActor_ReleaseCollider FUN_020b0e10
#define StageModelActor_IsAnimDoneOrEmpty FUN_020b0eb4
#define StageModelActor_SpawnScaledFx   FUN_020b0ee0
#define StageModelActor_SpawnFlaggedFx  FUN_020b0f2c
#define RoomGen_ProcessAndCompact       FUN_020b2718
#define RoomGen_ExpandRandomRooms       FUN_020b2920
#define RoomGen_PropagateBranchTag      FUN_020b2ba4
#define Vec3U32_SubAssign               FUN_020b3b30

/* Group F: Zone Table, Drop Item Effects & Zone Manager (17) */
#define ZoneMgr_SavePositionsAndRelease FUN_020b3e10
#define ZoneTable_InsertUnique          FUN_020b403c
#define ZoneTable_ResetAll              FUN_020b42c0
#define ZoneScore_UpdateMin             FUN_020b430c
#define ZoneMgr_Dtor                    FUN_020b43d0
#define ZoneMgr_Delete                  FUN_020b43f0
#define DropItemFx_Create               FUN_020b4414
#define VirtualObj_InvokeDtor           FUN_020b4440
#define DropItemFx_Ctor                 FUN_020b4450
#define DropItemFx_Dtor                 FUN_020b4464
#define DropItemFx_Delete               FUN_020b4480
#define DropItemFx_SpawnBeacon          FUN_020b4580
#define ZoneMgr_ReleaseMainEffect       FUN_020b45e0
#define ZoneMgr_ReleaseAllEffects       FUN_020b46c0
#define ZoneMgr_ResetStateThunk         FUN_020b46f8
#define ZoneMgr_IsMainEffectVisible     FUN_020b491c
#define ZoneCoordRec_Ctor               FUN_020b49a8

/* Cross-callable prototypes within Batch 11C */
extern s32 FUN_0209c9fc(const ItemDescKey *desc);
extern s32 FUN_0209e05c(const ItemDescKey *desc);
extern TextTable *FUN_0209e1d4(TextTable *table, const char *path);
extern void FUN_0209ecf0(WorldFxSlotKey *dst, const WorldFxSlotKey *src);
extern s32 FUN_0209efa8(WorldFxSlotMgr *mgr, const WorldFxSlotKey *key);
extern void FUN_020a73a0(ChatLogPanelObj *panel, s32 msg_idx);
extern u32 FUN_020ae5a8(const s8 *text);
extern void *FUN_020aead0(void *unit);
extern fx32 FUN_020afd94(BoidActor *boid, BoidActor *other);
extern void *FUN_020b354c(void *unit);
extern void FUN_020b4440(void *obj);
extern DropItemFxObj *FUN_020b4450(void *mem);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_UI_V3_H */
