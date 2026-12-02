/* Clean-room structs, constants, helpers, and symbol bridges for Phantasy Star Zero
 * stage interactive objects, play-record/catalog ledgers, 2D HUD & touch menu system,
 * visual-chat drawing canvas, mag feeding/RTC clock, and player condition helpers
 * (0x020a00e4..0x020a9c9c).
 */
#ifndef PSZ_HUD_SYS_H
#define PSZ_HUD_SYS_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Main-screen 2D BG1 hardware MMIO register ---- */
#define REG_BG1CNT_PTR              ((vu16 *)0x0400000A)
#define MAIN_BG1CNT_PRESERVE_MASK   0x0043u
#define MAIN_BG1CNT_SIZE_SHIFT      14
#define MAIN_BG1CNT_WRAP_SHIFT      13
#define MAIN_BG1CNT_SCREEN_SHIFT    8
#define MAIN_BG1CNT_COLOR_SHIFT     7
#define MAIN_BG1CNT_CHAR_SHIFT      2

/* ---- Domain constants ---- */
#define STAGE_AREA_FLAG_ACTIVE      0x01u
#define STAGE_AREA_FLAG_BIT2        0x04u
#define STAGE_AREA_FLAG_BIT3        0x08u
#define STAGE_TOGGLE_STATE_BIT      0x00000001u
#define STAGE_ACTION_TAG_DEFAULT    1u
#define STAGE_BARRIER_SFX_GROUP     13
#define STAGE_BARRIER_ACTIVE_BIT    0x00000001u
#define STAGE_PORTAL_RADIUS_ACTIVE  8192u
#define STAGE_PORTAL_RADIUS_IDLE    1434u
#define STAGE_DOOR_SFX_GROUP        4
#define STAGE_DOOR_SFX_OPEN         2
#define STAGE_DOOR_SFX_CLOSE        3
#define STAGE_SWITCH_PKT_KIND_INIT  1
#define STAGE_SWITCH_PKT_KIND_READY 3
#define STAGE_SWITCH_PKT_GROUP      5
#define STAGE_SWITCH_PKT_SUB_SWITCH 12
#define STAGE_SWITCH_DONE_BIT       0x00000002u
#define STAGE_WARP_SLOT_COUNT       4
#define STAGE_WARP_SLOT_LAST        3

#define PLAY_RECORD_STRUCT_SIZE     0x530u
#define PLAY_RECORD_MAX_STAT_SLOTS  2u
#define PLAY_RECORD_STAT_CAP        32767u
#define ITEM_CATALOG_GRID_COUNT     16
#define ITEM_CATALOG_SPECIAL_CAT    16
#define ITEM_CATALOG_GRID_ROWS      4
#define ITEM_CATALOG_GRID_COLS      3
#define ITEM_CATALOG_SPECIAL_BYTES  8
#define ENEMY_KILL_SLOT_COUNT       69u
#define ENEMY_KILL_COUNT_MASK       0x7fff
#define ENEMY_KILL_FLAG_BIT         0x8000u
#define AREA_CLEAR_DIFF_COUNT       3
#define AREA_CLEAR_DIFF_MAX         2
#define AREA_CLEAR_TABLE_LEN        29
#define AREA_CLEAR_ID_OFFSET        120000
#define AREA_CLEAR_COUNT_CAP        9999
#define TITLE_FLAG_MAX_COUNT        100u

#define HUD_TEXT_METRIC_W           90
#define HUD_TEXT_METRIC_H           22
#define HUD_PARTY_SLOT_COUNT        4
#define HUD_PARTY_ANGLE_DIST        18432
#define HUD_PARTY_CYCLE_FRAMES      90
#define HUD_PANEL_VRAM_BASE         0x10018u
#define HUD_MENU_STATE_IDLE         0
#define HUD_MENU_STATE_CLOSING      4
#define HUD_MENU_TRANS_OPEN         1
#define HUD_MENU_TRANS_CLOSE        3
#define HUD_BTN_FLAG_PRESSED        0x0004u
#define HUD_BTN_CLEAR_PRESSED_MASK  0xfffb
#define HUD_BTN_FLAG_LOCKED         0x0010u
#define HUD_BTN_DEFER_RELEASE_BIT   0x40u
#define HUD_PALETTE_CACHE_BYTES     768
#define HUD_PALETTE_TAIL_BYTES      4
#define HUD_STAMP_ARRAY_COUNT       20
#define HUD_STAMP_PRESET_A_COUNT    0x13
#define HUD_STAMP_PRESET_B_COUNT    7
#define HUD_STAMP_PATH_BUF_LEN      0x40

#define DRAW_CANVAS_WIDTH           128
#define DRAW_CANVAS_HEIGHT          48
#define DRAW_CANVAS_BUFFER_BYTES    6144u
#define DRAW_CANVAS_MIN_X           8
#define DRAW_CANVAS_MAX_X           120
#define DRAW_CANVAS_MIN_Y           0
#define DRAW_CANVAS_MAX_Y           48
#define DRAW_CANVAS_ROW_SHIFT       7

#define ITEM_ROLL_SPECIAL_KIND      17
#define ITEM_ROLL_ATTR_COUNT        4
#define ITEM_ROLL_ATTR_STEP         3
#define ITEM_ROLL_ATTR_MASK         0x00000f00
#define ITEM_ROLL_ATTR_SHIFT        8
#define ITEM_ROLL_SUB_CLEAR_MASK    0x000000e0

#define MAG_FEED_COUNT_MASK         0x00000380
#define MAG_FEED_COUNT_SHIFT        7
#define MAG_FEED_MAX_BEFORE_WAIT    5
#define MAG_FEED_COOLDOWN_SECS      180
#define MAG_FEED_SECS_PER_MIN       60
#define MAG_FEED_SECS_PER_HOUR      3600
#define MAG_FEED_SECS_PER_DAY       86400
#define MAG_FEED_MONTH_ROLL_MIN_DAY 28
#define MAG_METER_MAX_VALUE         100
#define MAG_METER_CLEAR_MASK        0x01ffffffu
#define MAG_METER_VALUE_SHIFT       25

#define PLAYER_METER_THRESHOLD      10000
#define PLAYER_GRANT_PRIMARY_ON     0
#define PLAYER_GRANT_PRIMARY_OFF    1
#define PLAYER_GRANT_SECONDARY_ON   3
#define PLAYER_GRANT_SECONDARY_OFF  4
#define PLAYER_EFFECT_SLOT_COUNT    3
#define SPAWN_TIMER_SLOT_COUNT      6
#define SPAWN_TIMER_UNIT_FRAMES     1800

/* ---- Struct definitions ---- */

typedef struct StageAreaObj {
    u8 _pad00[0x4c];
    u8 *area_flags;                 /* +0x4c */
} StageAreaObj;

typedef struct StageToggleTarget {
    u8 _pad00[0x20];
    u16 status_flags;               /* +0x20 */
} StageToggleTarget;

typedef struct StageToggleObj {
    u8 _pad00[0x10];
    StageToggleTarget *target;      /* +0x10 */
    u8 _pad14[0x20];
    u32 state_flags;                /* +0x34 */
} StageToggleObj;

typedef struct StageActionTag {
    u32 tag_kind;                   /* +0x00 */
    u32 param_a;                    /* +0x04 */
    u32 param_b;                    /* +0x08 */
} StageActionTag;

typedef struct StageChildTrigger {
    u32 words[2];                   /* 8 bytes */
} StageChildTrigger;

typedef struct StageDualTriggerObj {
    u8 _pad00[0x34];
    StageChildTrigger trigger_a;    /* +0x34 */
    StageChildTrigger trigger_b;    /* +0x3c */
} StageDualTriggerObj;

typedef struct StageSingleTriggerObj {
    u8 _pad00[0x44];
    StageChildTrigger trigger_slot; /* +0x44 (68) */
} StageSingleTriggerObj;

typedef struct StageAnchorObj {
    u8 _pad00[0xa0];
    VecFx32 anchor_pos;             /* +0xa0 (160) */
    u16 anchor_yaw;                 /* +0xac (172) */
} StageAnchorObj;

typedef struct StageBarrierNode {
    u8 raw[116];                    /* 0x74 bytes per node */
} StageBarrierNode;

typedef struct StageBarrierObj {
    u8 _pad00[0x1c];
    VecFx32 position;               /* +0x1c (28) */
    u8 _pad28[0x0c];
    StageBarrierNode *nodes;        /* +0x34 (52) */
    s32 has_nodes;                  /* +0x38 (56) */
    s32 state_flags;                /* +0x3c (60) */
    u16 _pad40;
    s16 node_count;                 /* +0x42 (66) */
} StageBarrierObj;

typedef struct StagePortalObj {
    u8 _pad00[0x48];
    StageChildTrigger trigger;      /* +0x48 (72) */
    u8 _pad50[0x08];
    u32 state_bits;                 /* +0x58 (88) */
    s32 active_flag;                /* +0x5c (92) */
} StagePortalObj;

typedef struct StageSwitchNetKey {
    s8 key_bytes[3];                /* +0x00..+0x02 */
    u8 key_hi;                      /* +0x03 */
} StageSwitchNetKey;

typedef struct StageSwitchSyncPkt {
    s8 pkt_kind;                    /* +0x00 */
    s8 reserved_01;                 /* +0x01 */
    s8 group_id;                    /* +0x02 */
    s8 sub_opcode;                  /* +0x03 */
    s8 key_bytes[3];                /* +0x04..+0x06 */
    u8 key_hi;                      /* +0x07 */
    s8 switch_arg;                  /* +0x08 */
    s8 action_code;                 /* +0x09 */
    s8 pad_0a;                      /* +0x0a */
    s8 pad_0b;                      /* +0x0b */
} StageSwitchSyncPkt;               /* 12 bytes */

typedef struct StageLcgRng {
    u64 state;                      /* +0x00 */
    u64 mult;                       /* +0x08 */
    u64 addend;                     /* +0x10 */
} StageLcgRng;

typedef struct StageMultiSwitchObj {
    u8 _pad00[0x4c];
    u8 *area_flag_ptr;              /* +0x4c (76) */
    u8 _pad50[0xe8];
    s32 state_bits;                 /* +0x138 (312) */
    u8 _pad13c[0x44];
    s8 hit_limit;                   /* +0x180 (384) */
    s8 hit_count;                   /* +0x181 (385) */
} StageMultiSwitchObj;

typedef struct StageSpatialObj {
    u8 _pad00[0x1c];
    VecFx32 position;               /* +0x1c (28) */
    u8 _pad28[0x04];
    u16 yaw;                        /* +0x2c (44) */
} StageSpatialObj;

typedef struct StageDoorObj {
    u8 _pad00[0x1c];
    VecFx32 position;               /* +0x1c (28) */
    u8 _pad28[0x30];
    StageChildTrigger trigger;      /* +0x58 (88) */
    u8 _pad60[0x08];
    s32 open_state;                 /* +0x68 (104) */
} StageDoorObj;

typedef struct StageWarpPadObj {
    u8 _pad00[0x13c];
    s32 slot_active[STAGE_WARP_SLOT_COUNT]; /* +0x13c (316) */
    u8 _pad14c[0x04];
    VecFx32 dest_pos[STAGE_WARP_SLOT_COUNT]; /* +0x150 (336) */
} StageWarpPadObj;

/* ---- Play record & encyclopedia structs ---- */

typedef struct PlayRecordStats {
    u8 _pad00[0x90];
    s32 max_stats[PLAY_RECORD_MAX_STAT_SLOTS]; /* +0x90 (144) */
} PlayRecordStats;

typedef struct PlayRecordBlock {
    u8 _pad00[0xec];
    PlayRecordStats stats;          /* +0xec */
} PlayRecordBlock;

typedef struct SavePlayRecordHost {
    u8 _pad00[0x644];
    PlayRecordBlock play_rec;       /* +0x644 */
} SavePlayRecordHost;

typedef struct ItemCatalogId {
    u8 item_type;                   /* +0x00 */
    u8 category_code;               /* +0x01 */
    u8 sub_id;                      /* +0x02 */
    u8 row_or_bit;                  /* +0x03 */
} ItemCatalogId;

typedef struct ItemCatalogGrid {
    u8 rows[ITEM_CATALOG_GRID_ROWS][ITEM_CATALOG_GRID_COLS]; /* 12 bytes */
} ItemCatalogGrid;

typedef struct ItemCatalogLedger {
    ItemCatalogGrid grids[ITEM_CATALOG_GRID_COUNT]; /* +0x00..+0xbf (192 bytes) */
    u8 special_bits[ITEM_CATALOG_SPECIAL_BYTES];    /* +0xc0..+0xc7 (8 bytes) */
} ItemCatalogLedger;

typedef struct EnemyKillLedger {
    u32 total_kills;                                /* +0x00 */
    u16 kill_slots[ENEMY_KILL_SLOT_COUNT];          /* +0x04..+0x8d */
} EnemyKillLedger;

typedef struct AreaIdTable {
    s16 ids[AREA_CLEAR_TABLE_LEN];
} AreaIdTable;

typedef struct AreaClearLedger {
    u8 _pad00[0x0e];
    s16 counts[AREA_CLEAR_DIFF_COUNT][AREA_CLEAR_TABLE_LEN]; /* +0x0e (14) */
} AreaClearLedger;

typedef struct PlayRecordClearFlags {
    u16 _pad00;
    u16 _pad02;
    u16 low_bits : 3;
    u16 clear_bits : 3;
    u16 high_bits : 10;
} PlayRecordClearFlags;

/* ---- 2D HUD, Party Panel & Touch Menu structs ---- */

typedef struct HudGameStateInfo {
    u32 _pad00[2];
    u32 current_state;              /* +0x08 */
} HudGameStateInfo;

typedef struct HudTextLayout {
    s32 words[8];                   /* 32 bytes */
} HudTextLayout;

typedef struct HudTextBox {
    u8 _pad00[0x3c];
    s32 pixel_area;                 /* +0x3c (60) */
} HudTextBox;

typedef struct HudBg1VramDesc {
    u8 _pad00[0x50];
    s32 char_size;                  /* +0x50 */
    s32 screen_size;                /* +0x54 */
} HudBg1VramDesc;

typedef struct PartyMemberInfo {
    u8 _pad00[0x24];
    u8 name_buf[16];                /* +0x24 (36) */
} PartyMemberInfo;

typedef struct PartyHudLine20 {
    u8 raw[20];
} PartyHudLine20;

typedef struct PartyHudLine12 {
    u8 raw[12];
} PartyHudLine12;

typedef struct PartyHudPanel {
    u32 _unk00;                     /* +0x00 */
    s32 cycle_phase;                /* +0x04 */
    s32 cycle_timer;                /* +0x08 */
    void *text_boxes[HUD_PARTY_SLOT_COUNT];        /* +0x0c (12) */
    PartyMemberInfo *members[HUD_PARTY_SLOT_COUNT]; /* +0x1c (28) */
    PartyHudLine20 status_lines[HUD_PARTY_SLOT_COUNT]; /* +0x2c (44) */
    PartyHudLine12 hp_lines[HUD_PARTY_SLOT_COUNT];     /* +0x7c (124) */
} PartyHudPanel;

typedef struct HudPanelBase {
    u32 _pad00[4];
    s32 panel_state;                /* +0x10 */
} HudPanelBase;

typedef void (*TouchBtnCallback)(void);

typedef struct TouchBtnDesc {
    u8 _pad00[0x0d];
    u8 btn_attrs;                   /* +0x0d (13) */
    u8 _pad0e[2];
    TouchBtnCallback callback;      /* +0x10 (16) */
} TouchBtnDesc;

typedef struct TouchMenuController {
    u8 _pad00[0x3c];
    s32 menu_state;                 /* +0x3c (60) */
    u32 _unk40;                     /* +0x40 (64) */
    u32 result_flag;                /* +0x44 (68) */
    u32 sub_result;                 /* +0x48 (72) */
    u8 _pad4c[0x08];
    u16 btn_flags[16];              /* +0x54 (84): index 7 = +98, index 8 = +100 */
    u8 _pad74[0x5c];
    s32 input_cooldown;             /* +0xd0 (208) */
} TouchMenuController;

typedef struct TouchMenuMgrState {
    u32 active_request;             /* +0x00 */
    u32 pending_request;            /* +0x04 */
    s32 request_pending;            /* +0x08 */
    u32 _unk0c;                     /* +0x0c */
    s32 menu_state;                 /* +0x10 */
    TouchMenuController *controller;/* +0x14 */
    s32 transition_state;           /* +0x18 */
} TouchMenuMgrState;

typedef struct HudPaletteCache {
    u8 bytes[HUD_PALETTE_CACHE_BYTES];
} HudPaletteCache;

typedef struct HudPaletteTail {
    u8 bytes[HUD_PALETTE_TAIL_BYTES];
} HudPaletteTail;

typedef struct HudPaletteInput {
    HudPaletteCache body;           /* +0x000..+0x2ff (768 bytes) */
    u8 tail[HUD_PALETTE_TAIL_BYTES];/* +0x300..+0x303 (4 bytes) */
} HudPaletteInput;

typedef struct HudDialogEntry {
    u8 field_a;                     /* +0x00 */
    u8 field_b;                     /* +0x01 */
    u8 field_c;                     /* +0x02 */
    u8 field_d;                     /* +0x03 */
    s32 word_a;                     /* +0x04 */
    s32 word_b;                     /* +0x08 */
    s8 signed_a;                    /* +0x0c */
    u8 unsigned_b;                  /* +0x0d */
    s8 signed_c;                    /* +0x0e */
    s8 signed_d;                    /* +0x0f */
    s32 word_c;                     /* +0x10 */
} HudDialogEntry;

typedef struct HudVirtualVtable {
    void (*slot0)(void *obj);       /* +0x00 */
    void (*deleting_dtor)(void *obj); /* +0x04 */
    void (*on_close)(void *obj);    /* +0x08 */
} HudVirtualVtable;

typedef struct HudVirtualObj {
    HudVirtualVtable *vtable;       /* +0x00 */
} HudVirtualObj;

typedef struct HudDialogMgrState {
    void *_unk00;                   /* +0x00 */
    HudVirtualObj *dialog_obj;      /* +0x04 */
    void *dialog_buf;               /* +0x08 */
    s32 dialog_state;               /* +0x0c */
} HudDialogMgrState;

typedef struct HudChatPanelState {
    u8 flag_a;                      /* +0x00 */
    u8 flag_b;                      /* +0x01 */
    u8 flag_c;                      /* +0x02 */
    u8 _pad03;                      /* +0x03 */
    HudVirtualObj *panel_obj;       /* +0x04 */
} HudChatPanelState;

typedef struct HudStampEntry {
    u8 payload[0x304];              /* 772 bytes */
} HudStampEntry;

typedef struct HudStampMgr {
    u8 _pad00[0xfc];
    s32 stamp_bank;                 /* +0xfc */
} HudStampMgr;

/* ---- Visual-chat drawing canvas ---- */

typedef struct DrawCanvas {
    u32 _header;                                /* +0x00 */
    u8 pixels[DRAW_CANVAS_BUFFER_BYTES];        /* +0x04..+0x1803 (48 * 128) */
    u8 ink_color;                               /* +0x1804 */
} DrawCanvas;

/* ---- Item drop, Mag feeding & RTC structs ---- */

typedef struct ItemDropKey {
    u8 bytes[4];
} ItemDropKey;

typedef struct ItemDropRecord {
    ItemDropKey key;                /* +0x00 */
    u32 _unk04;                     /* +0x04 */
    s32 attr_word;                  /* +0x08 */
} ItemDropRecord;

typedef struct MagFeedData {
    u32 _unk00;                     /* +0x00 */
    vu32 meter_word;                /* +0x04: bits 25..31 = meter (0..100) */
    u32 _unk08;                     /* +0x08 */
    s32 feed_word;                  /* +0x0c: bits 7..9 = count, bits 10..31 = timestamp */
} MagFeedData;

typedef struct RtcTimeBuf {
    u32 hour;                       /* +0x00 */
    u32 minute;                     /* +0x04 */
    u32 second;                     /* +0x08 */
} RtcTimeBuf;

typedef struct RtcDateBuf {
    u32 year;                       /* +0x00 */
    u32 month;                      /* +0x04 */
    u32 day;                        /* +0x08 */
    u32 weekday;                    /* +0x0c */
} RtcDateBuf;

/* ---- Field timers & active player structs ---- */

typedef struct FieldTimerMgrState {
    s32 active_flag;                /* +0x00 */
    s32 dirty_flag;                 /* +0x04 */
} FieldTimerMgrState;

typedef struct ActorQuadBlock {
    s32 words[4];                   /* 16 bytes */
} ActorQuadBlock;

typedef struct ActorEquipSnapshot {
    s32 header_id;                  /* +0x00 */
    ActorQuadBlock slot_a;          /* +0x04 */
    ActorQuadBlock slot_b;          /* +0x14 */
} ActorEquipSnapshot;               /* 36 bytes */

typedef struct ActorItemDesc {
    u32 words[4];                   /* 16 bytes */
} ActorItemDesc;

typedef struct ActorStatusRecord {
    u32 words[4];                   /* 16 bytes */
} ActorStatusRecord;

typedef struct ActivePlayerActor {
    u8 _pad00[0xfc];
    void *item_owner;               /* +0xfc (252) */
    u8 _pad100[0x54];
    s16 stat_meter;                 /* +0x154 (340) */
    u16 _pad156;
    ActorEquipSnapshot equip_snap;  /* +0x158 (344, 36 bytes) */
    u8 _pad17c[0x24];
    ActorStatusRecord status_rec;   /* +0x1a0 (416, 16 bytes) */
    u8 _pad1b0[0x08];
    void *effects[PLAYER_EFFECT_SLOT_COUNT]; /* +0x1b8 (440) */
    u8 _pad1c4[0x88];
    u8 notify_buf[4];               /* +0x24c (588) */
} ActivePlayerActor;

typedef struct AreaMgrState {
    u32 _unk00;                     /* +0x00 */
    u16 area_flags;                 /* +0x04 */
} AreaMgrState;

typedef struct AreaKeyDesc {
    u32 words[5];                   /* 20 bytes */
} AreaKeyDesc;

typedef struct SpawnIntervalDesc {
    s8 _pad00[3];
    s8 min_units;                   /* +0x03 */
    s8 max_units;                   /* +0x04 */
} SpawnIntervalDesc;

typedef struct SpawnTimerState {
    void *vtable;                   /* +0x00 */
    s32 rate_scale;                 /* +0x04 */
    s32 intervals[SPAWN_TIMER_SLOT_COUNT]; /* +0x08 */
    s32 elapsed[SPAWN_TIMER_SLOT_COUNT];   /* +0x20 */
} SpawnTimerState;

/* ---- Exact global symbol bridges (preserving twin relocation symbol names) ---- */
#define g_SessionFrameCount     D_0211a658
#define g_LocalPlayerInfo       DAT_0211a51c
#define g_AreaIdTable           DAT_020f4c4c
#define g_AreaFlagTable         DAT_02108c54
#define g_PartyActorMgr         DAT_02108cf4
#define g_HudTextDefaultLayout  UNK_020f4d44
#define g_HudGlobalFlag         DAT_0211a660
#define g_PartySlotOffsetX      D_020f4d34
#define g_MenuMgrState          DAT_0211a664
#define g_MenuMgrWords          data_0211a664
#define g_MenuMgrRaw            G_0211A664
#define g_HudPaletteCache       DAT_0211a680
#define g_HudPaletteTail        DAT_0211a980
#define g_DialogMgrRaw          G_0211A984
#define g_DialogMgrWords        data_0211a984
#define g_ChatPanelState        DAT_0211a994
#define g_ChatPanelRaw          G_0211A994
#define g_StampFmtA             D_020fc38c
#define g_StampFmtB             D_020fc3a0
#define g_FieldTimerRaw         G_0211A99C
#define g_FieldTimerState       DAT_0211a99c
#define g_ActivePlayer          DAT_02108d04
#define g_AreaMgr               DAT_02108c64

extern u32 D_0211a658;
extern u8 DAT_0211a51c[];
extern AreaIdTable DAT_020f4c4c;
extern void *DAT_02108c54;
extern void *DAT_02108cf4;
extern HudTextLayout UNK_020f4d44;
extern s32 DAT_0211a660[];
extern s32 D_020f4d34[];
extern TouchMenuMgrState DAT_0211a664;
extern TouchMenuMgrState data_0211a664;
extern TouchMenuMgrState G_0211A664;
extern HudPaletteCache DAT_0211a680;
extern u8 DAT_0211a980[HUD_PALETTE_TAIL_BYTES];
extern HudDialogMgrState G_0211A984;
extern HudDialogMgrState data_0211a984;
extern HudChatPanelState DAT_0211a994;
extern HudChatPanelState G_0211A994;
extern const char D_020fc38c[];
extern const char D_020fc3a0[];
extern FieldTimerMgrState G_0211A99C;
extern FieldTimerMgrState DAT_0211a99c;
extern ActivePlayerActor *DAT_02108d04;
extern AreaMgrState *DAT_02108c64;

/* ---- Function #define bridges (Batch 7A: 100 functions) ---- */

/* Stage interactive objects, triggers & field helpers (24) */
#define StageAreaObj_IsTriggered        FUN_020a00e4
#define StageToggleObj_SetMode          FUN_020a055c
#define StageActionTag_Init             FUN_020a05a8
#define StageDualTrigger_CheckState     FUN_020a0684
#define StageTriggerObj_ArmPrimary      FUN_020a06b0
#define StageAnchorObj_SetPos           FUN_020a09d8
#define StageAnchorObj_SetYaw           FUN_020a09e8
#define PlaySession_TickCounter         FUN_020a0cfc
#define StageBarrierObj_SetState        FUN_020a1874
#define StagePortalObj_CheckCondition   FUN_020a1a10
#define StagePortalObj_GetRadius        FUN_020a1a8c
#define StageNetSync_BuildSwitchPkt     FUN_020a2978
#define StageLcgRng_Next                FUN_020a2f34
#define StageMultiSwitch_OnHit          FUN_020a3060
#define StageSwitchA_GetPos             FUN_020a30ec
#define StageSwitchA_GetYaw             FUN_020a30fc
#define StageSwitchA_ApplySyncFlag      FUN_020a3100
#define StageWarpPad_TeleportParty      FUN_020a3274
#define StageSwitchB_GetPos             FUN_020a37cc
#define StageSwitchB_GetYaw             FUN_020a37dc
#define StageDoorObj_SetMode            FUN_020a3a58
#define StageDoorObj_GetPos             FUN_020a3ad0
#define StageGateObj_GetPos             FUN_020a418c
#define StageGateObj_GetYaw             FUN_020a419c

/* Play record, item encyclopedia & title progress (11) */
#define PlayRecord_RecordMaxDamage      FUN_020a10c8
#define PlayRecord_Clear                FUN_020a1264
#define ItemCatalog_SetGridBit          FUN_020a1278
#define ItemCatalog_RegisterItem        FUN_020a12a4
#define ItemCatalog_CountGridBits       FUN_020a12ec
#define ItemCatalog_CountCategory       FUN_020a1320
#define PlayRecord_UpdateMaxStat        FUN_020a13c8
#define EnemyKillLedger_Increment       FUN_020a13ec
#define AreaClearLedger_Increment       FUN_020a14c4
#define PlayRecord_SetClearBit          FUN_020a1544
#define TitleFlag_IsSet                 FUN_020a1580

/* 2D HUD, party status panel & touch menu system (37) */
#define HudSys_IsStateHudEnabled        FUN_020a4354
#define HudTextBox_Init                 FUN_020a439c
#define HudSys_GetGlobalState           FUN_020a4448
#define MainBg1_ConfigureControl        FUN_020a45c8
#define HudBg1_ResetAndClearVram        FUN_020a45f4
#define PartyHud_IsSlotOccupied         FUN_020a47f0
#define PartyHud_GetSlotTransform       FUN_020a4810
#define PartyHud_RenderSlotText         FUN_020a4840
#define PartyHud_RefreshAllSlots        FUN_020a4888
#define PartyHud_UpdateCycle            FUN_020a48d4
#define HudPanel_GetState               FUN_020a49d8
#define HudPanel_GetVramBase            FUN_020a49dc
#define TouchMenu_Update                FUN_020a4be0
#define TouchBtn_OnPress                FUN_020a4c80
#define TouchBtn_OnRelease              FUN_020a4c9c
#define TouchMenu_SetBtnMask            FUN_020a4cbc
#define TouchMenu_ClearBtnMask          FUN_020a4cd0
#define TouchMenuMgr_Shutdown           FUN_020a5130
#define TouchMenu_SubmitRequest         FUN_020a5148
#define TouchMenuMgr_Cancel             FUN_020a521c
#define TouchMenuMgr_GetState           FUN_020a5240
#define HudPaletteCache_Store           FUN_020a5298
#define HudPaletteCache_GetPtr          FUN_020a52d4
#define TouchMenu_SelectBtn             FUN_020a5398
#define TouchMenu_DeselectBtn           FUN_020a53a8
#define TouchMenu_LockBtn               FUN_020a53b8
#define TouchMenuMgr_QueueRequest       FUN_020a53c8
#define HudDialogEntry_Copy             FUN_020a57a0
#define HudDialogMgr_FreeBuffer         FUN_020a59ac
#define HudDialogMgr_CloseObj           FUN_020a5f14
#define TouchMenu_GetConfirmChoice      FUN_020a5f7c
#define HudDialogMgr_GetState           FUN_020a5fdc
#define HudChatPanel_ClearFlags         FUN_020a65c8
#define HudStampArray_InitAll           FUN_020a6750
#define HudStampMgr_LoadPresetGroupA    FUN_020a6774
#define HudStampMgr_LoadPresetGroupB    FUN_020a67bc
#define HudChatPanel_DestroyObj         FUN_020a6804

/* Visual-chat drawing canvas (11) */
#define DrawCanvas_Delete               FUN_020a75c4
#define DrawCanvas_Clear                FUN_020a75d0
#define DrawCanvas_SafePlotPixel        FUN_020a76b4
#define DrawCanvas_PlotPixel            FUN_020a76c0
#define DrawCanvas_InBounds             FUN_020a76e8
#define DrawCanvas_SafeErasePixel       FUN_020a7704
#define DrawCanvas_ErasePixel           FUN_020a7710
#define DrawCanvas_SafeEraseBrush3x3    FUN_020a7730
#define DrawCanvas_EraseBrush3x3        FUN_020a773c
#define DrawCanvas_SafePaintBrush2x2    FUN_020a7784
#define DrawCanvas_PaintBrush2x2        FUN_020a7790

/* Item drop roll, Mag feeding cooldown & RTC clock (4) */
#define ItemDrop_RollElementAttr        FUN_020a7844
#define MagFeed_CanFeedNow              FUN_020a8b1c
#define MagFeed_AddMeter                FUN_020a8f40
#define RtcClock_GetMonthSeconds        FUN_020a8f68

/* Field event timers & active player conditions (13) */
#define FieldTimerMgr_MarkDirty         FUN_020a8fac
#define FieldTimerMgr_IsActive          FUN_020a9040
#define FieldTimerObj_Delete            FUN_020a9090
#define ActivePlayer_CheckStatusRecord  FUN_020a9248
#define PlayerCond_Evaluate             FUN_020a92d4
#define PlayerCond_CheckAlive           FUN_020a9328
#define PlayerCond_CheckAreaOpen        FUN_020a9348
#define PlayerCond_CheckMeterFull       FUN_020a9384
#define PlayerCond_CheckEquipMatch      FUN_020a9440
#define ActivePlayer_GrantPrimaryItem   FUN_020a9604
#define ActivePlayer_GrantSecondaryItem FUN_020a9644
#define SpawnTimer_RollInterval         FUN_020a96f0
#define ActivePlayer_Teardown           FUN_020a9c9c

/* ---- External callee bridges ---- */
#define StageChildTrigger_GetArg        FUN_0203068c
#define StageChildTrigger_IsActive      FUN_02030700
#define StageChildTrigger_Arm           FUN_02030808
#define AreaFlagTable_GetEntry          FUN_02030a98
#define StageObj_GetNetKey              FUN_02030da8
#define AreaMgr_GetAreaKey              FUN_02032dfc
#define StageSfx_PlayAtPos              FUN_02033658
#define StageSfx_IsMuted                FUN_02033704
#define PartyActorMgr_GetSlot           FUN_020352a4
#define StageRng_RandRange              FUN_02035b60
#define PartyActor_SetPosition          FUN_02037ff0
#define PartyActor_Resolve              FUN_02039200
#define ItemId_MatchesCategory          FUN_0203a1a8
#define ItemId_IsValid                  FUN_0203a820
#define ActivePlayer_IsAlive            FUN_0203ae60
#define PartyActor_IsActive             FUN_0203bf48
#define ActivePlayer_FinishTeardown     FUN_0203e504
#define ActivePlayer_ReleaseEffect      FUN_020472bc
#define ItemDesc_BuildGrant             FUN_0204e994
#define ItemOwner_DeliverGrant          FUN_0204ee04
#define FX_Atan2Idx                     FUN_0205c9e4
#define GxBg1_GetCharVramPtr            FUN_0205e1dc
#define GxBg1_GetScreenVramPtr          FUN_0205e40c
#define RTC_GetDate                     FUN_02068b3c
#define RTC_GetTime                     FUN_02068be8
#define AreaKey_IsSpecialOpen           FUN_0206d45c
#define GameState_GetInfo               FUN_02072af0
#define StagePortal_IsGlobalReady       FUN_02078a3c
#define ActivePlayer_ResetSubBlock      FUN_0207f4fc
#define EquipSnap_FindMatch             FUN_0207f770
#define LocalPlayer_IsHardMode          FUN_02084bf8
#define LocalPlayer_GetId               FUN_02084cc0
#define SaveMgr_GetInstance             FUN_02086e3c
#define SaveMgr_GetActiveHost           FUN_0208724c
#define StatusRecord_Validate           FUN_0208a094
#define ActivePlayer_SendCleanupNotify  FUN_0208d7e4
#define HudStampEntry_Init              FUN_020963b0
#define PlaySession_UpdateFrame         FUN_020a0d10
#define PlayRecord_OnPlayerTeardown     FUN_020a113c
#define PartyHud_InitSlots              FUN_020a4640
#define TouchMenu_PollInput             FUN_020a4ce4
#define TouchMenu_TickWidgets           FUN_020a4f28
#define TouchMenu_CanTransition         FUN_020a5310
#define PlayerCond_CheckCase3           FUN_020a93a8
#define PlayerCond_CheckCase5           FUN_020a9488
#define StageBarrierNode_Activate       FUN_020aeb9c
#define HudStampBank_Register           FUN_020aff74
#define HudStampFile_Load               FUN_020ba2d4
#define NetSession_SendSwitchPkt        FUN_020bce3c
#define DisplayCtrl_GetInstance         FUN_020c1fc8
#define DisplayCtrl_SetLayerMode        FUN_020c212c
#define SoundFade_Trigger               FUN_020c2d94
#define HudTextBox_Ctor                 FUN_020c3564
#define HudTextBox_ApplyLayout          FUN_020c35d4
#define HudTextBox_DrawSecondary        FUN_020c3864
#define HudTextBox_DrawPrimary          FUN_020c38a0
#define HudTextBox_CalcExtent           FUN_020c38c8
#define HudTextBox_Clear                FUN_020c38f0

/* ---- Prototypes for Batch 7A functions ---- */
extern int FUN_020a00e4(StageAreaObj *area_obj, int query_mode);
extern void FUN_020a055c(StageToggleObj *toggle_obj, int mode);
extern void FUN_020a05a8(StageActionTag *tag_obj, u32 param_a, u32 param_b);
extern int FUN_020a0684(StageDualTriggerObj *dual_obj, int mode);
extern void FUN_020a06b0(StageSingleTriggerObj *trig_obj, int selector);
extern void FUN_020a09d8(StageAnchorObj *anchor_obj, const VecFx32 *src_pos);
extern void FUN_020a09e8(StageAnchorObj *anchor_obj, u32 yaw_val);
extern void FUN_020a0cfc(void);
extern void FUN_020a10c8(int player_id, int delta, u32 stat_slot);
extern void *FUN_020a1264(void *record_buf);
extern void FUN_020a1278(ItemCatalogGrid *grid, const ItemCatalogId *item_id);
extern void FUN_020a12a4(ItemCatalogLedger *catalog, const ItemCatalogId *item_id);
extern int FUN_020a12ec(const ItemCatalogGrid *grid);
extern int FUN_020a1320(const ItemCatalogLedger *catalog, int category_id);
extern void FUN_020a13c8(PlayRecordStats *stats, u32 raw_value, u32 slot_idx);
extern void FUN_020a13ec(EnemyKillLedger *ledger, u32 enemy_idx);
extern void FUN_020a14c4(AreaClearLedger *ledger, int area_id, int diff_idx);
extern void FUN_020a1544(PlayRecordClearFlags *flags, int category_id);
extern int FUN_020a1580(u32 title_idx, const u8 *flag_bytes);
extern void FUN_020a1874(StageBarrierObj *barrier, int mode);
extern int FUN_020a1a10(StagePortalObj *portal, int mode);
extern u32 FUN_020a1a8c(const StagePortalObj *portal);
extern void FUN_020a2978(StageSwitchSyncPkt *out_pkt, const StageSwitchNetKey *net_key, s8 switch_arg, int action_code);
extern u32 FUN_020a2f34(StageLcgRng *rng, u32 bound);
extern void FUN_020a3060(StageMultiSwitchObj *sw_obj);
extern void FUN_020a30ec(VecFx32 *out_pos, const StageSpatialObj *sw_obj);
extern int FUN_020a30fc(const StageSpatialObj *sw_obj);
extern void FUN_020a3100(StageSwitchSyncPkt *pkt);
extern void FUN_020a3274(StageWarpPadObj *warp_pad);
extern void FUN_020a37cc(VecFx32 *out_pos, const StageSpatialObj *sw_obj);
extern int FUN_020a37dc(const StageSpatialObj *sw_obj);
extern void FUN_020a3a58(StageDoorObj *door_obj, int mode);
extern void FUN_020a3ad0(VecFx32 *out_pos, const StageSpatialObj *door_obj);
extern void FUN_020a418c(VecFx32 *out_pos, const StageSpatialObj *gate_obj);
extern int FUN_020a419c(const StageSpatialObj *gate_obj);
extern int FUN_020a4354(void);
extern HudTextBox *FUN_020a439c(HudTextBox *text_box, int layout_id, int width_arg, int height_arg);
extern int FUN_020a4448(void);
extern void FUN_020a45c8(u32 screen_size, u32 color_mode, u32 screen_base, u32 char_base, u32 area_over);
extern void FUN_020a45f4(HudBg1VramDesc **desc_handle);
extern int FUN_020a47f0(const PartyHudPanel *panel, int slot_idx);
extern void FUN_020a4810(void *unused_ctx, VecFx32 *out_pos, u16 *out_yaw, int slot_idx);
extern void FUN_020a4840(PartyHudPanel *panel, int slot_idx, void *primary_text, void *secondary_text);
extern void FUN_020a4888(PartyHudPanel *panel, int show_status);
extern void FUN_020a48d4(PartyHudPanel *panel);
extern int FUN_020a49d8(const HudPanelBase *panel);
extern u32 FUN_020a49dc(void);
extern void FUN_020a4be0(TouchMenuController *ctrl);
extern void FUN_020a4c80(void *unused_ctx, const TouchBtnDesc *btn_desc, u16 *btn_flags);
extern void FUN_020a4c9c(int unused_ctx, const TouchBtnDesc *btn_desc, u16 *btn_flags);
extern void FUN_020a4cbc(TouchMenuController *ctrl, u32 btn_idx, u32 flag_mask);
extern void FUN_020a4cd0(TouchMenuController *ctrl, u32 btn_idx, u32 flag_mask);
extern void FUN_020a5130(void);
extern void FUN_020a5148(TouchMenuController *ctrl, u32 request_id);
extern void FUN_020a521c(void);
extern int FUN_020a5240(void);
extern void FUN_020a5298(void *unused_ctx, const HudPaletteInput *src_palette);
extern void *FUN_020a52d4(void);
extern void FUN_020a5398(TouchMenuController *ctrl, u32 btn_idx);
extern void FUN_020a53a8(TouchMenuController *ctrl, u32 btn_idx);
extern void FUN_020a53b8(TouchMenuController *ctrl, u32 btn_idx);
extern int FUN_020a53c8(u32 request_id);
extern HudDialogEntry *FUN_020a57a0(HudDialogEntry *dst_entry, const HudDialogEntry *src_entry);
extern void FUN_020a59ac(void);
extern void FUN_020a5f14(void);
extern int FUN_020a5f7c(const TouchMenuController *ctrl);
extern int FUN_020a5fdc(void);
extern void FUN_020a65c8(void);
extern HudStampEntry *FUN_020a6750(HudStampEntry *entries);
extern void FUN_020a6774(HudStampMgr *stamp_mgr);
extern void FUN_020a67bc(HudStampMgr *stamp_mgr);
extern void FUN_020a6804(void);
extern DrawCanvas *FUN_020a75c4(DrawCanvas *canvas);
extern void FUN_020a75d0(DrawCanvas *canvas);
extern void FUN_020a76b4(DrawCanvas *canvas, int pos_x, int pos_y);
extern void FUN_020a76c0(DrawCanvas *canvas, int pos_x, int pos_y);
extern int FUN_020a76e8(int pos_x, int pos_y);
extern void FUN_020a7704(DrawCanvas *canvas, int pos_x, int pos_y);
extern void FUN_020a7710(DrawCanvas *canvas, int pos_x, int pos_y);
extern void FUN_020a7730(DrawCanvas *canvas, int pos_x, int pos_y);
extern void FUN_020a773c(DrawCanvas *canvas, int pos_x, int pos_y);
extern void FUN_020a7784(DrawCanvas *canvas, int pos_x, int pos_y);
extern void FUN_020a7790(DrawCanvas *canvas, int pos_x, int pos_y);
extern int FUN_020a7844(ItemDropRecord *drop_rec);
extern int FUN_020a8b1c(const MagFeedData *mag_data);
extern void FUN_020a8f40(MagFeedData *mag_data, int delta);
extern u32 FUN_020a8f68(void);
extern void FUN_020a8fac(void);
extern int FUN_020a9040(void);
extern void *FUN_020a9090(void *timer_obj);
extern int FUN_020a9248(void);
extern int FUN_020a92d4(void *cond_ctx, u32 cond_id);
extern int FUN_020a9328(void *cond_ctx);
extern int FUN_020a9348(void *cond_ctx);
extern int FUN_020a9384(void *cond_ctx);
extern int FUN_020a9440(void *cond_ctx);
extern void FUN_020a9604(int use_primary);
extern void FUN_020a9644(int use_primary);
extern void FUN_020a96f0(SpawnTimerState *timer_state, const SpawnIntervalDesc *desc, int slot_idx);
extern void FUN_020a9c9c(ActivePlayerActor *actor, const s16 *notify_code);

/* ---- Prototypes for external callees ---- */
extern int FUN_0203068c(void *obj);
extern int FUN_02030700(StageChildTrigger *trigger);
extern void FUN_02030808(StageChildTrigger *trigger, int arg_a, int arg_b);
extern u8 *FUN_02030a98(void *flag_table, void *area_key);
extern void FUN_02030da8(StageSwitchNetKey *out_key, void *obj);
extern void FUN_02032dfc(AreaKeyDesc *out_key, AreaMgrState *area_mgr);
extern void FUN_02033658(int sfx_group, int sfx_id, VecFx32 *pos);
extern int FUN_02033704(void);
extern void *FUN_020352a4(void *actor_mgr, int slot_idx);
extern int FUN_02035b60(int range);
extern void FUN_02037ff0(void *actor, VecFx32 *dest_pos);
extern void *FUN_02039200(void *actor_slot);
extern int FUN_0203a1a8(const ItemDropKey *key, int item_kind);
extern int FUN_0203a820(const void *item_key, int check_mode);
extern int FUN_0203ae60(ActivePlayerActor *actor);
extern int FUN_0203bf48(void *actor);
extern void FUN_0203e504(ActivePlayerActor *actor);
extern void FUN_020472bc(void *effect_obj);
extern void FUN_0204e994(ActorItemDesc *out_desc, int grant_mode, int count);
extern void FUN_0204ee04(void *item_owner, ActorItemDesc *item_desc);
extern int FUN_0205c9e4(int dy, int dx);
extern void *FUN_0205e1dc(void);
extern void *FUN_0205e40c(void);
extern int FUN_02068b3c(RtcDateBuf *out_date);
extern int FUN_02068be8(RtcTimeBuf *out_time);
extern int FUN_0206d45c(AreaKeyDesc *area_key);
extern HudGameStateInfo *FUN_02072af0(void);
extern int FUN_02078a3c(void);
extern void FUN_0207f4fc(ActorEquipSnapshot *equip_snap);
extern int FUN_0207f770(ActorEquipSnapshot *equip_snap);
extern int FUN_02084bf8(void *player_info);
extern int FUN_02084cc0(void *player_info);
extern void *FUN_02086e3c(void);
extern SavePlayRecordHost *FUN_0208724c(void *save_mgr);
extern int FUN_0208a094(ActorStatusRecord *status_rec);
extern void FUN_0208d7e4(void *notify_buf, void *item_owner, int notify_code, int arg_c, int arg_d);
extern void FUN_020963b0(HudStampEntry *entry);
extern void FUN_020a0d10(void);
extern void FUN_020a113c(void);
extern void FUN_020a4640(PartyHudPanel *panel);
extern void FUN_020a4ce4(TouchMenuController *ctrl);
extern void FUN_020a4f28(TouchMenuController *ctrl);
extern int FUN_020a5310(TouchMenuController *ctrl);
extern int FUN_020a93a8(void *cond_ctx);
extern int FUN_020a9488(void *cond_ctx);
extern void FUN_020aeb9c(StageBarrierNode *node);
extern void FUN_020aff74(s32 stamp_bank, int slot_idx, HudStampEntry *entry);
extern void FUN_020ba2d4(const char *path, HudStampEntry *out_entry);
extern void FUN_020bce3c(StageSwitchSyncPkt *pkt);
extern void *FUN_020c1fc8(void);
extern void FUN_020c212c(void *disp_ctrl, int layer_mode);
extern int FUN_020c2d94(int arg_a, int arg_b, int arg_c);
extern void FUN_020c3564(HudTextBox *text_box);
extern void FUN_020c35d4(HudTextBox *text_box, HudTextLayout *layout);
extern void FUN_020c3864(void *text_box, void *text_ptr, int x_off, int y_off, int align_mode);
extern void FUN_020c38a0(void *text_box, void *text_ptr, int x_off, int y_off, int align_mode);
extern int FUN_020c38c8(HudTextBox *text_box, int base_px, int count);
extern void FUN_020c38f0(void *text_box, int clear_val);

/* ---- Codegen-preserving inline/macro helpers (zero casts / E4 / W7 in bodies) ---- */
enum {
    HUD_BOOL_FALSE = 0,
    HUD_BOOL_TRUE  = 1
};

#define Hud_BoolEnum(cond) \
    ((cond) ? HUD_BOOL_TRUE : HUD_BOOL_FALSE)

#define Hud_BitU8(bit_idx) \
    ((u8)(1u << ((bit_idx) & 7u)))

#define Hud_NarrowU16(val) \
    ((u16)(val))

#define Hud_NarrowS16(val) \
    ((s16)(val))

#define Hud_ZeroMemoryFast(dst_ptr, byte_len) \
    MI_CpuFillFast((void *)0, (u32)(dst_ptr), (u32)(byte_len))

#define MainBg1_SetFields(preserve_mask, f_size, f_color, f_screen, f_char, f_wrap) \
    do { \
        vu16 *_bg1_reg = REG_BG1CNT_PTR; \
        *_bg1_reg = (*_bg1_reg & (preserve_mask)) | (f_size) | (f_color) | (f_screen) | (f_char) | (f_wrap); \
    } while (0)

#define EnemyKillLedger_ReadSlotRaw(ledger_ptr, idx) \
    (*(const vu16 *)((const u8 *)(ledger_ptr) + (idx) * 2 + 4))

#define HudVirtualObj_SafeDelete(obj_ptr) \
    do { \
        if (obj_ptr) { \
            if (obj_ptr) \
                (obj_ptr)->vtable->deleting_dtor(obj_ptr); \
        } \
    } while (0)

#define StageLcg_High32(val64) \
    ((u32)((val64) >> 32))

#define StageLcg_MulHigh(val64, bound) \
    (((val64) >> 32) * (u64)(bound))

#define DrawCanvas_CellIdx(x_coord, y_coord) \
    ((u32)((x_coord) + ((y_coord) << DRAW_CANVAS_ROW_SHIFT)))

#define MagFeed_UnpackTimestamp(word) \
    ((((s32)((word) & (s32)0xfffffc00)) >> 10) & (s32)((u32)0xfffffc00 >> 10))

#define MagFeed_UnpackMeter(word) \
    ((((s32)((word) & 0xfe000000u)) >> MAG_METER_VALUE_SHIFT) & 0x7f)

#define PlayRecord_GetBlock(host_ptr) \
    (&(host_ptr)->play_rec)

#ifdef __cplusplus
}
#endif

#endif /* PSZ_HUD_SYS_H */
