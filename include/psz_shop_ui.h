/* Clean-room structs, constants, helpers, and symbol bridges for Phantasy Star Zero
 * actor stat/motion helpers, shop/stage UI panels & scroll lists, inventory & equip
 * bag managers, sub-screen touch/room-map generators, and area zone table managers
 * (0x020aa4b4..0x020b4b30).
 */
#ifndef PSZ_SHOP_UI_H
#define PSZ_SHOP_UI_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Hardware MMIO registers ---- */
#define REG_MAIN_BG1CNT_PTR         ((vu16 *)0x0400000A)
#define REG_SUB_BG3CNT_PTR          ((vu16 *)0x0400100E)
#define BGCNT_PRESERVE_MASK         0x0043u
#define BGCNT_SIZE_SHIFT            14
#define BGCNT_WRAP_SHIFT            13
#define BGCNT_SCREEN_SHIFT          8
#define BGCNT_COLOR_SHIFT           7
#define BGCNT_CHAR_SHIFT            2

/* ---- Domain constants ---- */
#define ACTOR_FLAG_BONUS_BLOCK      0x00008000u
#define ACTOR_FLAG_POWER_OVERRIDE   0x00010000u
#define ACTOR_HIT_PCT_DIVISOR       100
#define ACTOR_HIT_FLAG_ACTIVE       0x00000001u
#define ACTOR_RANK_GROUP_COUNT      2
#define ACTOR_RANK_ITEM_COUNT       3
#define ACTOR_PANEL_SLOT_TARGET     3
#define ACTOR_PANEL_QUERY_INDEX     0

#define SHOP_VOICE_MODE_NORMAL      0
#define SHOP_VOICE_MODE_HARD        1
#define SHOP_VOICE_MODE_SUPER       2
#define SHOP_VOICE_ID_NORMAL        0x778cu
#define SHOP_VOICE_ID_HARD          0x171du
#define SHOP_VOICE_ID_SUPER         0x2d9eu
#define SHOP_BANNER_STATE_LIMIT     2
#define SHOP_PANEL_ROW_COUNT        4
#define SHOP_PANEL_ROW_BYTES        0x88u
#define SHOP_PANEL_INIT_OFFSET      0x200
#define SHOP_PANEL_BASE_ARG         0x3e
#define SHOP_PANEL_ARG_STRIDE       0x1f
#define SHOP_PANEL_TYPE_DEFAULT     4
#define SHOP_ICON_INDEX_MIN         1
#define SHOP_ICON_INDEX_MAX         5
#define SHOP_WIDGET_ALLOC_BYTES     0x110u
#define SHOP_QUEUE_CAPACITY         4
#define SHOP_QUEUE_SCROLL_MAX       0x0ffff000u
#define SHOP_STATE_ARRAY_COUNT      28
#define SHOP_STATE_ARRAY_BYTES      112
#define SHOP_SCROLL_ROW_STRIDE      772
#define SHOP_SCROLL_VISIBLE_MIN     3

#define ITEM_KEY_EMPTY_ID           (~0u)
#define ITEM_CAT_WEAPON_OR_MAG      0
#define ITEM_CAT_ARMOR              1
#define ITEM_SUBTYPE_MAG            0x11
#define EQUIP_FLAG_WEAPON           0x00000001u
#define EQUIP_FLAG_ARMOR            0x00000002u
#define EQUIP_FLAG_MAG              0x00000004u
#define EQUIP_ARMOR_UNIT_SLOTS      4
#define EQUIP_SLOT_NONE             (-1)
#define UI_WIDGET_FLAG_DIRTY        0x00000001u
#define UI_DIALOG_STATE_READY       5

#define TOUCH_FLAG_ACTIVE           0x00000001u
#define TOUCH_FLAG_RELEASE          0x00000002u
#define TOUCH_FLAG_CURSOR           0x00000004u
#define TOUCH_SAMPLE_RELEASE_IDX    1

#define ROOM_BUCKET_CAPACITY        7
#define ROOM_TABLE_CAPACITY         20
#define ROOM_TIER_COUNT             3
#define ROOM_EXPAND_LIMIT_MIN       2u
#define ROOM_EXPAND_LIMIT_MAX       19u
#define ROOM_EXPAND_MAX_ITEMS       20
#define ROOM_NEIGHBOR_COUNT         4
#define ROOM_EDGE_MASK_COUNT        4
#define ROOM_FLAG_LOCKED            0x04u
#define ROOM_FLAG_USED              0x08u
#define ROOM_FLAG_BRANCH            0x20u
#define ROOM_FLAG_MARKED            0x40u
#define ROOM_KIND_EXPANDABLE        1
#define ROOM_EXIT_LIMIT             2
#define ROOM_PERCENT_SCALE          100
#define ROOM_TAG_NONE               (-1)

#define ZONE_BANNER_STATE_LIMIT     1
#define ZONE_CARD_GUARD_INIT        0x00000001u
#define ZONE_MGR_ALLOC_BYTES        16u
#define ZONE_MGR_TAG_NONE           0xffu

/* ---- Struct definitions ---- */

typedef struct ShopVec3 {
    s32 x;                    /* +0x00 */
    s32 y;                    /* +0x04 */
    s32 z;                    /* +0x08 */
} ShopVec3;

typedef struct ShopTripleU32 {
    u32 x;                    /* +0x00 */
    u32 y;                    /* +0x04 */
    u32 z;                    /* +0x08 */
} ShopTripleU32;

typedef struct ShopPairS32 {
    s32 first;                /* +0x00 */
    s32 second;               /* +0x04 */
} ShopPairS32;

/* Actor stat / combat modifier object (FUN_020aa4b4, FUN_020aa9e4, FUN_020aad1c) */
typedef struct ActorStatObj {
    u8 _pad00[0x20];          /* +0x00..+0x1f */
    u8 base_block[0x3c];      /* +0x20..+0x5b: fallback stat sub-object */
    u16 base_power;           /* +0x5c */
    u16 base_accuracy;        /* +0x5e */
    u8 _pad60[0x98];          /* +0x60..+0xf7 */
    u32 flags;                /* +0xf8 */
    u8 _padfc[0xec];          /* +0xfc..+0x1e7 */
    u32 bonus_block;          /* +0x1e8 */
    s32 power_override;       /* +0x1ec */
    u8 _pad1f0[0x04];         /* +0x1f0..+0x1f3 */
    s16 power_scale_pct;      /* +0x1f4 (500) */
    s16 hit_option;           /* +0x1f6 (502) */
} ActorStatObj;

typedef struct ActorHitInfo {
    s32 active;               /* +0x00 */
    u8 _pad04[0xa4];          /* +0x04..+0xa7 */
    s32 scaled_power;         /* +0xa8 (168) */
    s32 scaled_accuracy;      /* +0xac (172) */
    s32 hit_flags;            /* +0xb0 (176) */
    s32 status_flags;         /* +0xb4 (180) */
} ActorHitInfo;

/* Score ranking table (FUN_020ab554) */
typedef struct ActorRankTable {
    u8 _pad00[0x7b8];         /* +0x000..+0x7b7 */
    s32 scores[2][4];         /* +0x7b8..+0x7d7 */
    u8 _pad7d8[0x300];        /* +0x7d8..+0xad7 */
    s32 rank[2][3];           /* +0xad8..+0xaef */
} ActorRankTable;

/* Actor offset transform holder (FUN_020ab740) */
typedef struct ActorTransformHolder {
    u8 _pad00[0x20];          /* +0x00..+0x1f */
    ShopTripleU32 offset_pos; /* +0x20..+0x2b */
} ActorTransformHolder;

/* Actor motion/transform state copy record (FUN_020abd28) */
typedef struct ActorMotionMatrix {
    s32 elem[9];              /* +0x00..+0x23 */
} ActorMotionMatrix;

typedef struct ActorMotionRec {
    u8 flags[4];              /* +0x00..+0x03 */
    u64 stamp_start;          /* +0x08..+0x0f */
    ActorMotionMatrix matrix; /* +0x10..+0x33 */
    s32 param_a;              /* +0x34 */
    s32 param_b;              /* +0x38 */
    s32 param_c;              /* +0x3c */
    u64 stamp_end;            /* +0x40..+0x47 */
} ActorMotionRec;

/* Actor sub-panel entry (FUN_020ac3cc) */
typedef struct ActorSubPanel {
    u8 _pad00[0x110];         /* +0x000..+0x10f */
    u8 active;                /* +0x110 (272) */
} ActorSubPanel;

/* Shop/Stage UI actor & banner panels (FUN_020ae9c0..FUN_020af518) */
typedef struct ShopActorObj {
    u8 _pad00[0xb8];          /* +0x00..+0xb7 */
    ShopTripleU32 position;   /* +0xb8..+0xc3 (184) */
    u16 angle;                /* +0xc4 (196) */
} ShopActorObj;

typedef struct ShopDifficultyState {
    u8 _pad00[0x0d];          /* +0x00..+0x0c */
    s8 mode;                  /* +0x0d */
} ShopDifficultyState;

typedef struct ShopBannerDesc {
    s8 param_a;               /* +0x00 */
    s8 param_b;               /* +0x01 */
    u8 param_c;               /* +0x02 */
} ShopBannerDesc;

typedef struct ShopBannerEntry {
    s32 min_val;              /* +0x00 */
    s32 max_val;              /* +0x04 */
} ShopBannerEntry;

typedef struct ShopBannerPanel {
    u8 _pad00[0x68];          /* +0x00..+0x67 */
    void *anim_handle;        /* +0x68 (104) */
    ShopBannerDesc desc;      /* +0x6c..+0x6e (108..110) */
    u8 _pad6f;                /* +0x6f */
    s32 state;                /* +0x70 (112) */
} ShopBannerPanel;

typedef struct ShopPanelRow {
    u8 _pad00[0x84];          /* +0x00..+0x83 */
    s32 tile_stride;          /* +0x84 */
} ShopPanelRow;

typedef struct ShopMenuRows {
    u8 _pad00[0x68];          /* +0x00..+0x67 */
    ShopPanelRow *rows[SHOP_PANEL_ROW_COUNT]; /* +0x68..+0x77 */
} ShopMenuRows;

/* Shop 4-slot queue & state array (FUN_020afb70..FUN_020affc0) */
typedef struct ShopQueueCtrl {
    u32 _pad00[14];           /* +0x00..+0x37 */
    u32 count;                /* +0x38 (word 14) */
    u32 _pad3c;               /* +0x3c (word 15) */
    u32 cursor_pos;           /* +0x40 (word 16) */
    u32 scroll_limit;         /* +0x44 (word 17) */
} ShopQueueCtrl;

typedef struct ShopStateArray {
    u32 slots[SHOP_STATE_ARRAY_COUNT]; /* +0x00..+0x6f (112 bytes) */
} ShopStateArray;

typedef struct ShopScrollRow {
    u8 data[SHOP_SCROLL_ROW_STRIDE]; /* 772 bytes per row */
} ShopScrollRow;

typedef struct ShopScrollList {
    s32 _pad00;               /* +0x00 */
    s32 capacity;             /* +0x04 (word 1) */
    s32 scroll_top;           /* +0x08 (word 2) */
    ShopScrollRow *rows;      /* +0x0c (word 3) */
    u32 dirty;                /* +0x10 (word 4) */
} ShopScrollList;

/* Inventory & equipment bags (FUN_020b00d0..FUN_020b0ed0) */
typedef struct ItemKey4 {
    u8 bytes[4];              /* +0x00..+0x03 */
} ItemKey4;

typedef struct ItemBagEntry {
    ItemKey4 key;             /* +0x00..+0x03 (bytes[0]=category, bytes[1]=subtype) */
    u8 payload[12];           /* +0x04..+0x0f */
} ItemBagEntry;               /* 16 bytes */

typedef struct ItemStorageBag {
    u32 _unk00;               /* +0x00 */
    ItemBagEntry *entries;    /* +0x04 */
    s16 count;                /* +0x08 */
} ItemStorageBag;

typedef struct EquipItemBag {
    u32 _unk00;               /* +0x00 */
    ItemBagEntry *entries;    /* +0x04 */
    u32 *equip_flags;         /* +0x08 */
    s16 capacity;             /* +0x0c */
} EquipItemBag;

typedef struct UiWidgetVtable {
    void (*slot0)(void *widget); /* +0x00 */
    void (*slot1)(void *widget); /* +0x04 */
    void (*slot2)(void *widget); /* +0x08 */
} UiWidgetVtable;

typedef struct UiWidgetObj {
    UiWidgetVtable *vtable;   /* +0x00 */
    u32 flags;                /* +0x04 */
} UiWidgetObj;

typedef struct UiDialogObj {
    u8 _pad00[0x70];          /* +0x00..+0x6f */
    s32 state;                /* +0x70 (112) */
} UiDialogObj;

/* Touch pad / sub-screen input state (FUN_020b2200..FUN_020b2278) */
typedef struct TouchSample {
    s16 x;                    /* +0x00 */
    s16 y;                    /* +0x02 */
    u32 value;                /* +0x04 */
} TouchSample;                /* 8 bytes */

typedef struct TouchPadState {
    u32 _pad00;               /* +0x00 */
    s32 active_idx;           /* +0x04 */
    u32 _pad08[2];            /* +0x08..+0x0f */
    s32 state;                /* +0x10 */
    u32 _pad14[17];           /* +0x14..+0x57 */
    TouchSample samples[2];   /* +0x58..+0x67 ([0]=+0x58, [1]=+0x60) */
    u32 flags;                /* +0x68 (word 26) */
} TouchPadState;

/* Dungeon / Room map generator (FUN_020b2380..FUN_020b2b50) */
typedef struct RoomBudget {
    u32 _pad00;               /* +0x00 */
    u32 limit;                /* +0x04 */
    u32 target;               /* +0x08 */
    u32 used;                 /* +0x0c */
    u32 initial;              /* +0x10 */
} RoomBudget;

typedef struct RoomBucket {
    u32 entries[ROOM_BUCKET_CAPACITY]; /* +0x00..+0x1b */
    s32 count;                /* +0x1c (word 7) */
} RoomBucket;                 /* 32 bytes */

typedef struct RoomTierBuckets {
    RoomBucket tiers[ROOM_TIER_COUNT]; /* +0x00..+0x5f (96 bytes) */
} RoomTierBuckets;

typedef struct RoomNode {
    u8 flags;                 /* +0x00 */
    s8 room_id;               /* +0x01 */
    u8 kind;                  /* +0x02 */
    u8 _pad03;                /* +0x03 */
    u8 exit_count;            /* +0x04 */
    u8 sub_count;             /* +0x05 */
    u8 grid_x;                /* +0x06 */
    u8 grid_y;                /* +0x07 */
    s32 exit_dir;             /* +0x08 */
    u8 _pad0c[4];             /* +0x0c..+0x0f */
    s8 neighbor_ids[ROOM_NEIGHBOR_COUNT]; /* +0x10..+0x13 */
    u8 edge_masks[ROOM_EDGE_MASK_COUNT];  /* +0x14..+0x17 */
    u8 _pad18;                /* +0x18 */
    s8 tag;                   /* +0x19 */
} RoomNode;

typedef struct RoomTable {
    RoomNode *slots[ROOM_TABLE_CAPACITY]; /* +0x00..+0x4f */
} RoomTable;

typedef struct RoomSourceList {
    u32 _pad00[20];           /* +0x00..+0x4f */
    u32 count;                /* +0x50 (word 20) */
} RoomSourceList;

typedef struct RoomExpandList {
    s32 room_ids[ROOM_EXPAND_MAX_ITEMS]; /* +0x00..+0x4f */
    s32 count;                /* +0x50 (word 20) */
    s32 max_branches;         /* +0x54 (word 21) */
} RoomExpandList;

typedef struct RoomGenParams {
    u8 _pad00[4];             /* +0x00..+0x03 */
    s8 branch_chance;         /* +0x04 */
} RoomGenParams;

typedef struct RoomGenCtx {
    RoomTable *room_table;    /* +0x00 */
    RoomExpandList *expand_list; /* +0x04 */
    u32 target_count;         /* +0x08 */
    u32 placed_count;         /* +0x0c */
    RoomGenParams *params;    /* +0x10 */
} RoomGenCtx;

/* LCG RNG state (FUN_020b3410) */
typedef struct ShopLcgRng {
    u64 state;                /* +0x00 */
    u64 multiplier;           /* +0x08 */
    u64 increment;            /* +0x10 */
} ShopLcgRng;

/* Zone banner, cards & manager (FUN_020b3b4c..FUN_020b4b30) */
typedef struct ZoneBannerPanel {
    u32 _pad00;               /* +0x00 */
    void *anim_handle;        /* +0x04 */
    ShopBannerDesc desc;      /* +0x08..+0x0a */
    u8 _pad0b;                /* +0x0b */
    s32 state;                /* +0x0c */
    u8 _pad10[0x3c];          /* +0x10..+0x4b */
    s32 enabled;              /* +0x4c (76) */
} ZoneBannerPanel;

typedef struct ZoneCard {
    u16 header_a;             /* +0x00 */
    u8 _pad02[0x10];          /* +0x02..+0x11 */
    u16 header_b;             /* +0x12 */
} ZoneCard;

typedef struct ZoneCardSource {
    u8 _pad00[0x44];          /* +0x00..+0x43 */
    u32 lookup_key;           /* +0x44 (68) */
} ZoneCardSource;

typedef struct ZoneCardRecord {
    u8 _pad00[0x10];          /* +0x00..+0x0f */
    ZoneCard card;            /* +0x10 */
} ZoneCardRecord;

typedef struct ZoneCardDefaultGuard {
    u32 init_flags;           /* +0x00 (0x0211aa5c) */
    s16 header_a;             /* +0x04 (0x0211aa60) */
    u8 _pad06[0x10];          /* +0x06..+0x15 */
    s16 header_b;             /* +0x16 (0x0211aa72) */
} ZoneCardDefaultGuard;

typedef struct ZoneMgrVtable {
    void (*slot0)(void *mgr); /* +0x00 */
    void (*destroy)(void *mgr); /* +0x04 (slot 1) */
} ZoneMgrVtable;

typedef struct ZoneMgrObj {
    ZoneMgrVtable *vtable;    /* +0x00 */
    s32 state_a;              /* +0x04 */
    s32 state_b;              /* +0x08 */
    u8 tag;                   /* +0x0c (12) */
} ZoneMgrObj;

typedef struct ZoneFocusActor {
    u8 _pad00[0x48];          /* +0x00..+0x47 */
    s32 focus_flag;           /* +0x48 (72) */
} ZoneFocusActor;

typedef struct ZoneMgrGlobalState {
    void *slot0;              /* +0x00 */
    ZoneMgrObj *active_mgr;   /* +0x04 */
    void *active_slot;        /* +0x08 */
    u32 pending_flag;         /* +0x0c */
    s32 entry_count;          /* +0x10 */
    ZoneFocusActor *focus_actor; /* +0x14 */
} ZoneMgrGlobalState;

typedef struct ZoneTableEntry {
    void *obj;                /* +0x00 */
    u8 _pad04[0x1c];          /* +0x04..+0x1f */
    u8 coord_tag[4];          /* +0x20..+0x23 (32: area coord & tag at +36/+37) */
    u8 tag;                   /* +0x24 (36) */
    u8 category;              /* +0x25 (37) */
    u8 _pad26[2];             /* +0x26..+0x27 */
} ZoneTableEntry;             /* 40 bytes */

typedef struct ZonePayloadBody {
    u32 word_a;               /* +0x00 */
    u32 word_b;               /* +0x04 */
    u32 word_c;               /* +0x08 */
} ZonePayloadBody;

typedef struct ZoneEntrySrc {
    u32 _pad00;               /* +0x00 */
    ItemKey4 key;             /* +0x04..+0x07 */
    ZonePayloadBody body;     /* +0x08..+0x13 */
} ZoneEntrySrc;

typedef struct ZoneEntryDst {
    ItemKey4 key;             /* +0x00..+0x03 */
    ZonePayloadBody body;     /* +0x04..+0x0f */
} ZoneEntryDst;

/* ---- Global symbol bridges (exact twin relocation names preserved) ---- */
#define g_ShopDifficultyState       DAT_0211a3c4
#define g_ShopBannerDefaultEntries  DAT_020f5584
#define g_ShopBannerStateEntries    DAT_020f558c
#define g_ShopIconIdTable           D_020f55e4
#define g_ShopQueueSlots            D_0211a9a8
#define g_ShopWordParamTable        data_020f5644
#define g_ShopHalfParamTable        G_020F55EC
#define g_EmptyEquipItem            DAT_0211aa44
#define g_ZoneBannerDefaultEntries  DAT_020f57b8
#define g_ZoneBannerStateEntries    DAT_020f57c0
#define g_ZoneCardGuard             DAT_0211aa5c
#define g_ZoneCardDefault           DAT_0211aa60
#define g_ZoneMgrVtable             DAT_020fc760
#define g_ZoneDefaultPos            DAT_020fc958
#define g_ZoneMgrState              DAT_0211aa74
#define g_ZoneMgrGlobalWords        G_0211AA74
#define g_ZoneMgrPtrTable           D_0211aa74
#define g_ZoneCurrentPos            DAT_0211aa8c
#define g_ZoneCurrentCoord          DAT_0211aa9e
#define g_ZoneTableEntries          DAT_0211aaa4

extern ShopDifficultyState DAT_0211a3c4;
extern const ShopBannerEntry DAT_020f5584[];
extern const ShopBannerEntry DAT_020f558c[];
extern u16 D_020f55e4[];
extern u32 D_0211a9a8[];
extern u32 data_020f5644[];
extern u16 G_020F55EC[];
extern ItemBagEntry DAT_0211aa44;
extern const ShopBannerEntry DAT_020f57b8[];
extern const ShopBannerEntry DAT_020f57c0[];
extern ZoneCardDefaultGuard DAT_0211aa5c;
extern ZoneCard DAT_0211aa60[];
extern ZoneMgrVtable DAT_020fc760;
extern const ShopTripleU32 DAT_020fc958;
extern ZoneMgrGlobalState DAT_0211aa74;
extern ZoneMgrGlobalState G_0211AA74;
extern ZoneMgrGlobalState D_0211aa74;
extern ShopTripleU32 DAT_0211aa8c;
extern u8 DAT_0211aa9e;
extern ZoneTableEntry DAT_0211aaa4[];

/* ---- Batch 7B function bridges ---- */

/* Subsystem 1: Actor stat/motion & combat helpers (0x020aa4b4..0x020ac930) */
#define ActorStat_GetBonusBlock       FUN_020aa4b4
#define ActorVec3_Zero                FUN_020aa4d8
#define ActorAttack_BuildScaledHit    FUN_020aa9e4
#define ActorStat_GetPowerOrFallback  FUN_020aad1c
#define ActorScore_SortRankGroups     FUN_020ab554
#define ActorTransform_SetOffsetPos   FUN_020ab740
#define ActorMotionRec_Copy           FUN_020abd28
#define ActorPanel_QueryActiveSlot3   FUN_020ac3cc
#define EquipBag_GetActiveMagSlot     FUN_020ac930

/* Subsystem 2: Shop/stage UI panels, widgets & scroll lists (0x020ae7b4..0x020affc0) */
#define ShopActor_Dtor                FUN_020ae7b4
#define ShopActor_Delete              FUN_020ae7c0
#define ShopActor_SetAngle            FUN_020ae9c0
#define ShopActor_SetPosition         FUN_020ae9c8
#define ShopProp_Dtor                 FUN_020aea0c
#define ShopProp_Delete               FUN_020aea18
#define ShopProp_UpdateVoiceMode      FUN_020aea2c
#define ShopBanner_InitDescriptor     FUN_020aeb64
#define ShopBanner_Activate           FUN_020aeb9c
#define ShopBanner_SetState           FUN_020aeba8
#define MainBg1_ConfigureControl      FUN_020af4a4
#define ShopMenu_AllocPanelRows       FUN_020af518
#define ShopUi_GetEntryByIndex        FUN_020af5a0
#define ShopUi_ClearCursorPair        FUN_020af5ac
#define ShopUi_GetEntryCount          FUN_020af5b4
#define ShopUi_LookupIconId           FUN_020af5bc
#define ShopWidget_Create             FUN_020af5d8
#define ShopWidgetA_Dtor              FUN_020af62c
#define ShopWidgetA_Delete            FUN_020af638
#define ShopWidgetB_Dtor              FUN_020af7e4
#define ShopWidgetB_Delete            FUN_020af7f0
#define ShopWidget_NoOpA              FUN_020af9c4
#define ShopWidgetBase_Delete         FUN_020af9c8
#define ShopWidget_NoOpB              FUN_020af9d4
#define ShopQueue_PushSlot            FUN_020afb70
#define ShopQueue_Reset               FUN_020afb88
#define ShopParam_GetWord             FUN_020afdf4
#define ShopParam_GetHalfword         FUN_020afe00
#define ShopStateArray_Get            FUN_020afe98
#define ShopStateArray_Clear          FUN_020afeac
#define ShopScrollList_GetWrappedRow  FUN_020aff4c
#define ShopScrollList_GetVisibleRow  FUN_020aff68
#define ShopScrollList_CanScrollBy    FUN_020affa8
#define ShopScrollList_SetScrollTop   FUN_020affc0

/* Subsystem 3: Inventory, equipment & bag management (0x020b001c..0x020b0ed0) */
#define BagPanel_Dtor                 FUN_020b001c
#define BagPanel_Delete               FUN_020b0028
#define ItemBag_GetSlot               FUN_020b00d0
#define ItemKey_IsEmpty               FUN_020b0244
#define ItemBag_TryEquipSlot          FUN_020b03bc
#define ItemBag_CountOccupied         FUN_020b0494
#define ItemBag_NoOp                  FUN_020b053c
#define ItemBag_Delete                FUN_020b0540
#define EquipBag_UnequipWeapon        FUN_020b057c
#define EquipBag_UnequipArmor         FUN_020b05f0
#define EquipBag_UnequipMag           FUN_020b0684
#define EquipBag_FindWeaponSlot       FUN_020b077c
#define EquipBag_GetWeaponItem        FUN_020b07b0
#define EquipBag_FindArmorSlot        FUN_020b07f4
#define EquipBag_GetArmorItem         FUN_020b0828
#define EquipBag_FindMagSlot          FUN_020b086c
#define EquipBag_GetMagItem           FUN_020b08a0
#define BagWidget_NoOp                FUN_020b0980
#define BagWidget_Delete              FUN_020b0984
#define UiWidget_InvokeSlot2          FUN_020b0a44
#define UiWidget_MarkDirtyAndSync     FUN_020b0a54
#define UiDialog_IsStateReady         FUN_020b0ed0

/* Subsystem 4: Touch input & dungeon room map generator (0x020b2090..0x020b2b50) */
#define SubBg3_ConfigureControl       FUN_020b2090
#define TouchPad_ReadActiveSample     FUN_020b2200
#define TouchPad_ReadReleaseSample    FUN_020b2248
#define TouchPad_StepCursor           FUN_020b2278
#define RoomBudget_Init               FUN_020b2380
#define RoomBucket_Push               FUN_020b238c
#define RoomTable_Get                 FUN_020b23d4
#define RoomBucket_Remove             FUN_020b2404
#define RoomTierBuckets_Clear         FUN_020b2430
#define RoomTierBuckets_PickRandom    FUN_020b247c
#define RoomExpandList_Collect        FUN_020b24f0
#define RoomExpandList_GetAt          FUN_020b2630
#define RoomMask_OrFlag               FUN_020b2854
#define RoomGen_CanPlaceBranch        FUN_020b2978
#define RoomGen_ShiftChainCoords      FUN_020b2a14
#define RoomList_AssignFirstTag       FUN_020b2afc
#define RoomList_ProcessUntagged      FUN_020b2b50

/* Subsystem 5: Sprite/RNG utilities & area zone table manager (0x020b3074..0x020b4b30) */
#define SpriteMgr_AttachObject        FUN_020b3074
#define ShopLcgRng_NextBounded        FUN_020b3410
#define ZoneBanner_InitDescriptor     FUN_020b3b4c
#define ZoneBanner_SetState           FUN_020b3b88
#define ZoneCard_ClearHeaders         FUN_020b3bc0
#define ZoneCard_IsEmpty              FUN_020b3bc8
#define ZoneCard_ResolveOrDefault     FUN_020b3cbc
#define ZoneMgr_GetActive             FUN_020b3d04
#define ZoneMgr_Create                FUN_020b3d10
#define ZoneMgr_Destroy               FUN_020b3d34
#define ZoneMgr_FlushPending          FUN_020b3e5c
#define ZoneMgr_MarkPending           FUN_020b3e78
#define ZoneTable_FindByTag           FUN_020b4324
#define ZoneTable_FindByCoordAndKind  FUN_020b435c
#define ZoneMgr_Ctor                  FUN_020b43b0
#define ZoneMgr_ClearActiveSlot       FUN_020b45d4
#define ZoneMgr_ResetState            FUN_020b48d8
#define ZoneEntry_CopyPayload         FUN_020b4b30

/* ---- External callee bridges ---- */
#define StageObjBase_Dtor             FUN_020303bc
#define StageObjBase_Update           FUN_0203041c
#define ShopProp_PlayVoice            FUN_020306cc
#define BannerAnim_BindDesc           FUN_02034720
#define BannerAnim_Transition         FUN_020347b8
#define EquipItem_Clear               FUN_0203955c
#define ShopWidgetBase_Dtor           FUN_02047434
#define ZoneSlot_Release              FUN_02048578
#define ActorSubPanel_QueryEntry      FUN_02052630
#define ShopActorBase_Dtor            FUN_02071870
#define AreaCoord_Reset               FUN_0207f418
#define AreaCoord_Equals              FUN_0207f45c
#define AreaGen_RandBounded           FUN_020832b4
#define RoomGridCell_GetExit          FUN_02083308
#define RoomList_GetEntry             FUN_02083534
#define EquipBag_GetGlobal            FUN_02086e3c
#define ListCursor_StepDefault        FUN_0208e6b4
#define ItemKey_ResolveId             FUN_02098d84
#define ActorPanel_GetSlot            FUN_020ac3b4
#define ShopPanelRow_Ctor             FUN_020aebe0
#define ShopWidget_Ctor               FUN_020af604
#define ShopWidget_Init               FUN_020af64c
#define ItemBag_EquipAt               FUN_020b0410
#define EquipBag_UnequipUnitSlot      FUN_020b0714
#define UiWidget_SyncVisual           FUN_020b1f48
#define TouchSample_Copy              FUN_020b2234
#define RoomBucket_PickRandom         FUN_020b23e8
#define RoomList_ApplyTagAction       FUN_020b2ba4
#define ZoneBanner_ApplyEnabled       FUN_020b35a4
#define ZoneMgr_FlushInternal         FUN_020b42c0
#define ActorStat_QueryFallback       FUN_020b7134
#define ZoneCard_LookupId             FUN_020c0f9c
#define ShopUi_QueryGlobalCount       FUN_020c10ec
#define ZoneCard_GetRecordById        FUN_020c1138
#define ShopUi_QueryEntryByIndex      FUN_020c1154
#define SpriteMgr_GetInstance         FUN_020c1fc8
#define SpriteMgr_RegisterObj         FUN_020c2624

/* ---- Prototypes for Batch 7B functions ---- */
extern void *FUN_020aa4b4(ActorStatObj *actor);
extern void FUN_020aa4d8(ShopVec3 *vec);
extern void FUN_020aa9e4(ActorStatObj *actor, ActorHitInfo *out_hit);
extern int FUN_020aad1c(ActorStatObj *actor);
extern void FUN_020ab554(ActorRankTable *table);
extern void FUN_020ab740(ActorTransformHolder *holder, const ShopTripleU32 *src_pos);
extern ActorMotionRec *FUN_020abd28(ActorMotionRec *dst, const ActorMotionRec *src);
extern void *FUN_020ac3cc(void *owner);
extern int FUN_020ac930(void);

extern void *FUN_020ae7b4(void *actor);
extern void *FUN_020ae7c0(void *actor);
extern void FUN_020ae9c0(ShopActorObj *actor, u32 angle_val);
extern void FUN_020ae9c8(ShopActorObj *actor, const ShopTripleU32 *src_pos);
extern void *FUN_020aea0c(void *prop);
extern void *FUN_020aea18(void *prop);
extern void FUN_020aea2c(void *prop);
extern void FUN_020aeb64(ShopBannerPanel *panel, const ShopBannerDesc *desc);
extern void FUN_020aeb9c(ShopBannerPanel *panel);
extern void FUN_020aeba8(ShopBannerPanel *panel, int next_state);
extern void FUN_020af4a4(u32 screen_size, u32 color_mode, u32 screen_base, u32 char_base, u32 wrap_flag);
extern void FUN_020af518(ShopMenuRows *menu);
extern void *FUN_020af5a0(void *unused_ctx, int entry_idx);
extern void FUN_020af5ac(void *unused_ctx, ShopPairS32 *out_pair);
extern int FUN_020af5b4(void *unused_ctx);
extern u32 FUN_020af5bc(int icon_idx);
extern u32 *FUN_020af5d8(int init_a, int init_b);
extern void *FUN_020af62c(void *widget);
extern void *FUN_020af638(void *widget);
extern void *FUN_020af7e4(void *widget);
extern void *FUN_020af7f0(void *widget);
extern void FUN_020af9c4(void);
extern void *FUN_020af9c8(void *widget);
extern void FUN_020af9d4(void);
extern void FUN_020afb70(ShopQueueCtrl *queue, u32 entry_val);
extern void FUN_020afb88(ShopQueueCtrl *queue);
extern u32 FUN_020afdf4(u32 table_idx);
extern u32 FUN_020afe00(u32 table_idx);
extern u32 FUN_020afe98(const ShopStateArray *arr, int slot_idx);
extern ShopStateArray *FUN_020afeac(ShopStateArray *arr);
extern ShopScrollRow *FUN_020aff4c(ShopScrollList *list, int row_idx);
extern ShopScrollRow *FUN_020aff68(ShopScrollList *list, int visible_idx);
extern int FUN_020affa8(const ShopScrollList *list, int delta);
extern void FUN_020affc0(ShopScrollList *list, u32 top_idx);

extern void *FUN_020b001c(void *panel);
extern void *FUN_020b0028(void *panel);
extern ItemBagEntry *FUN_020b00d0(ItemStorageBag *bag, int slot_idx);
extern int FUN_020b0244(const ItemKey4 *key);
extern int FUN_020b03bc(void *target, int slot_idx, int check_equipped, int equip_arg);
extern int FUN_020b0494(const ItemStorageBag *bag);
extern void FUN_020b053c(void);
extern void *FUN_020b0540(void *bag);
extern int FUN_020b057c(EquipItemBag *bag);
extern int FUN_020b05f0(EquipItemBag *bag);
extern int FUN_020b0684(EquipItemBag *bag);
extern int FUN_020b077c(const EquipItemBag *bag);
extern ItemBagEntry *FUN_020b07b0(const EquipItemBag *bag);
extern int FUN_020b07f4(const EquipItemBag *bag);
extern ItemBagEntry *FUN_020b0828(const EquipItemBag *bag);
extern int FUN_020b086c(const EquipItemBag *bag);
extern ItemBagEntry *FUN_020b08a0(const EquipItemBag *bag);
extern void FUN_020b0980(void);
extern void *FUN_020b0984(void *widget);
extern void FUN_020b0a44(UiWidgetObj *widget);
extern void FUN_020b0a54(UiWidgetObj *widget);
extern int FUN_020b0ed0(const UiDialogObj *dialog);

extern void FUN_020b2090(u32 screen_size, u32 color_mode, u32 screen_base, u32 char_base);
extern int FUN_020b2200(TouchPadState *pad, TouchSample *out_sample);
extern int FUN_020b2248(TouchPadState *pad, TouchSample *out_sample);
extern u32 FUN_020b2278(TouchPadState *pad, u32 input_a, u32 input_b);
extern void FUN_020b2380(RoomBudget *budget, u32 target_val, u32 limit_val);
extern void FUN_020b238c(RoomBucket *bucket, u32 room_id);
extern RoomNode *FUN_020b23d4(const RoomTable *table, int room_idx);
extern int FUN_020b2404(RoomBucket *bucket, u32 room_id);
extern void FUN_020b2430(RoomTierBuckets *tiers);
extern int FUN_020b247c(RoomTierBuckets *tiers);
extern RoomExpandList *FUN_020b24f0(RoomExpandList *list, RoomSourceList *source);
extern int FUN_020b2630(const RoomExpandList *list, int elem_idx);
extern void FUN_020b2854(RoomNode *room, int edge_idx, u32 mask);
extern int FUN_020b2978(RoomGenCtx *ctx, const RoomNode *candidate, const RoomNode *anchor);
extern void FUN_020b2a14(RoomGenCtx *ctx, RoomNode *node, int dx, int dy);
extern void FUN_020b2afc(void *unused_ctx, RoomSourceList *source, int tag_val);
extern void FUN_020b2b50(void *handler_ctx, RoomSourceList *source);

extern void *FUN_020b3074(void *sprite_obj);
extern u32 FUN_020b3410(ShopLcgRng *rng, u32 bound);
extern void FUN_020b3b4c(ZoneBannerPanel *panel, const ShopBannerDesc *desc, int enable_flag);
extern void FUN_020b3b88(ZoneBannerPanel *panel, int next_state);
extern void FUN_020b3bc0(ZoneCard *card);
extern int FUN_020b3bc8(const ZoneCard *card);
extern void *FUN_020b3cbc(ZoneCardSource *src, int allow_fallback);
extern ZoneMgrObj *FUN_020b3d04(void);
extern void FUN_020b3d10(void);
extern void FUN_020b3d34(void);
extern void FUN_020b3e5c(void *ctx);
extern void FUN_020b3e78(void);
extern void *FUN_020b4324(const ZoneMgrObj *query);
extern void *FUN_020b435c(void *unused_ctx, void *coord_desc, int category);
extern ZoneMgrObj *FUN_020b43b0(ZoneMgrObj *mgr);
extern void FUN_020b45d4(void);
extern void FUN_020b48d8(void);
extern void FUN_020b4b30(const ZoneEntrySrc *src, ZoneEntryDst *dst);

/* ---- Prototypes for external callees ---- */
extern void FUN_020303bc(void *obj);
extern void FUN_0203041c(void *obj);
extern void FUN_020306cc(void *obj, u32 voice_id);
extern void FUN_02034720(void *anim_handle, ShopBannerDesc *desc);
extern void FUN_020347b8(void *anim_handle, ShopBannerDesc *desc,
                         const ShopBannerEntry *prev, const ShopBannerEntry *cur);
extern void FUN_0203955c(ItemBagEntry *entry);
extern void FUN_02047434(void *widget);
extern void FUN_02048578(void *slot_obj, int arg);
extern void *FUN_02052630(ActorSubPanel *panel, u32 entry_idx);
extern void FUN_02071870(void *actor);
extern void FUN_0207f418(void *coord);
extern int FUN_0207f45c(void *lhs_coord, void *rhs_coord);
extern u32 FUN_020832b4(int bound);
extern int FUN_02083308(RoomNode *room, int exit_dir);
extern RoomNode *FUN_02083534(RoomSourceList *source, u32 idx);
extern EquipItemBag *FUN_02086e3c(void);
extern u32 FUN_0208e6b4(TouchPadState *pad, u32 input_a, u32 input_b);
extern u32 FUN_02098d84(const ItemKey4 *key);
extern ActorSubPanel *FUN_020ac3b4(void *owner, int slot_idx);
extern ShopPanelRow *FUN_020aebe0(void *raw_mem, int panel_type, int row_arg, int tile_offset);
extern u32 *FUN_020af604(u32 *widget);
extern int FUN_020af64c(u32 *widget, int init_a, int init_b);
extern int FUN_020b0410(void *target, int slot_idx, int equip_arg);
extern void FUN_020b0714(EquipItemBag *bag, u8 unit_slot);
extern void FUN_020b1f48(UiWidgetObj *widget);
extern void FUN_020b2234(TouchSample *dst, const TouchSample *src);
extern int FUN_020b23e8(RoomBucket *bucket);
extern void FUN_020b2ba4(void *handler_ctx, RoomNode *room);
extern void FUN_020b35a4(ZoneBannerPanel *panel);
extern void FUN_020b42c0(void *ctx);
extern int FUN_020b7134(void *base_block);
extern int FUN_020c0f9c(void *lookup_key);
extern int FUN_020c10ec(void);
extern ZoneCardRecord *FUN_020c1138(int record_id);
extern void *FUN_020c1154(int entry_idx);
extern void *FUN_020c1fc8(void);
extern void FUN_020c2624(void *sprite_mgr, void *sprite_obj);

/* ---- Codegen-preserving inline/macro helpers (zero casts / E4 / W7 in bodies) ---- */
enum {
    SHOP_UI_FALSE = 0,
    SHOP_UI_TRUE  = 1
};

#define ShopUi_BoolEnum(cond) \
    ((cond) ? SHOP_UI_TRUE : SHOP_UI_FALSE)

#define ShopUi_BoolInt(cond) \
    ((cond) ? 1 : 0)

#define ShopUi_HasFlagEnum(val, mask) \
    (ShopUi_BoolEnum((val) & (mask)) != SHOP_UI_FALSE)

#define ShopUi_HasFlagEqTrue(val, mask) \
    (ShopUi_BoolEnum((val) & (mask)) == SHOP_UI_TRUE)

#define ShopUi_HasBitExact(val, mask) \
    (ShopUi_BoolEnum(((val) & (mask)) == (mask)) != SHOP_UI_FALSE)

#define ShopUi_IsFlagClear(val, mask) \
    ((((val) & (mask)) == 0 ? SHOP_UI_FALSE : SHOP_UI_TRUE) == SHOP_UI_FALSE)

#define ShopUi_HasBitInt(val, mask) \
    (ShopUi_BoolInt((val) & (mask)) != 0)

#define ShopUi_ZeroBytes(ptr, byte_count) \
    crt_clear((u8 *)(ptr), (int)(byte_count))

#define MainBg1_ReadControl() \
    (*REG_MAIN_BG1CNT_PTR)

#define MainBg1_WriteControl(val) \
    (*REG_MAIN_BG1CNT_PTR = (u16)(val))

#define SubBg3_ReadControl() \
    (*REG_SUB_BG3CNT_PTR)

#define SubBg3_WriteControl(val) \
    (*REG_SUB_BG3CNT_PTR = (u16)(val))

#define ShopUi_TouchStateInRange(state_val) \
    ((u32)((state_val) - 1) <= 1u)

#define ShopUi_SignedByteToU32(val) \
    ((u32)(s8)(val))

#define ShopLcgRng_High32(val64) \
    ((u32)((val64) >> 32))

#define ShopLcgRng_MulHigh(val64, bound) \
    (((val64) >> 32) * (u64)(bound))

#define ZoneMgr_SafeVirtualDelete(slot) \
    do { \
        ZoneMgrObj *_zm = (slot); \
        if (_zm) { \
            if (_zm) { \
                if (_zm) \
                    _zm->vtable->destroy(_zm); \
                (slot) = 0; \
            } \
        } \
    } while (0)

#ifdef __cplusplus
}
#endif

#endif /* PSZ_SHOP_UI_H */
