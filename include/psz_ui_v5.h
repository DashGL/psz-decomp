/* Clean-room structs, constants, inline helpers, and symbol bridges for
 * Phantasy Star Zero Batch 13C readable layer: NPC Party AI & Tactical Slot
 * Manager, Stage Collision Proxy & Loot Drop Table, Quest Action Scheduler &
 * Stage Door/Switch Objects, Stage Mechanisms / PictoChat Canvas / Item
 * Classification, and Combat / Enemy Motion / UI Text & Buffer Helpers
 * (ARM9 0x02097b28..0x020af55c).
 */
#ifndef PSZ_UI_V5_H
#define PSZ_UI_V5_H

/* Override nitro_sdk.h's swapped MI_CpuFill16/MI_CpuFillFast and narrow
 * crt_clear prototypes so calls use the true NitroSDK ABI without editing
 * nitro_sdk.h. */
#define FUN_0200c938 _nitro_narrow_FUN_0200c938
#define FUN_020654b4 _nitro_swapped_FUN_020654b4
#define FUN_0206557c _nitro_swapped_FUN_0206557c
#include <psz_core.h>
#undef FUN_0200c938
#undef FUN_020654b4
#undef FUN_0206557c

#ifdef __cplusplus
extern "C" {
#endif

/* ---- True-ABI NitroSDK memory helpers ---- */
extern void FUN_0200c938(void *dst, u32 byte_len);
extern void FUN_020654b4(u32 fill_val, void *dst, u32 byte_len);
extern void FUN_0206557c(u32 fill_val, void *dst, u32 byte_len);

#define Ui_MemZero(dst, len)            FUN_0200c938((dst), (len))
#define Ui_CpuClear16(dst, len)         FUN_020654b4(0u, (dst), (len))
#define Ui_CpuClearFast(dst, len)       FUN_0206557c(0u, (dst), (len))

/* ---- Codegen-neutral math, bit, and cast helpers ---- */
typedef enum UiSelectBool {
    UI_SEL_FALSE = 0,
    UI_SEL_TRUE  = 1
} UiSelectBool;

#define UI_FLAG_BOOL(expr)              ((expr) ? 1 : 0)
#define UI_FLAG_BIT(val, mask)          ((((val) & (mask)) != 0) ? 1 : 0)
#define UI_ENUM_BIT(val, mask)          (((val) & (mask)) ? UI_SEL_TRUE : UI_SEL_FALSE)
#define UI_PACKED_RARE_BIT(packed)      (!!((packed) >> 15))
#define UI_IS_NONZERO(val)              ((val) != 0)
#define UI_ROLL_BELOW(roll, limit)      (!!((roll) < (limit)))
#define UI_FX32_MUL_ROUND(a, b)         ((s32)(((s64)(a) * (b) + 2048) >> 12))
#define UI_READ_BE32(p) \
    ((u32)(p)[0] << 24 | (u32)(p)[1] << 16 | (u32)(p)[2] << 8 | (u32)(p)[3])
#define UI_PTR_DIFF_HALF(p, base)       ((u32)((const char *)(p) - (const char *)(base)) >> 1)
#define UI_SUB_OBJ_VRAM_BANK(bank)      ((u8 *)0x06600000 + (((bank) << 12) + 0x1d000))
#define UI_SIGNED_HIGH_BIT(val)         ((((val) & (s32)0x80000000) >> 31) & 1)
#define UI_TO_S16(val)                  ((s16)(val))
#define UI_TO_U16(val)                  ((u16)(val))
#define UI_TO_U32(val)                  ((u32)(val))
#define UI_U32_SUB(a, b)                ((u32)((a) - (b)))

/* ---- Domain constants: Group 1 (NPC Party AI & Data Tables) ---- */
#define NPC_PARTY_AI_MGR_BYTES          300u
#define NPC_PARTY_SLOT_COUNT            5
#define NPC_PARTY_SLOT_ARRAY_BYTES      20u
#define NPC_PARTY_TACTIC_DEFAULT        6
#define NPC_PARTY_COOLDOWN_DEFAULT      150
#define NPC_PARTY_TARGET_NONE           (-1)
#define NPC_PARTY_CMD_REFRESH_TACTIC    21
#define NPC_PARTY_RESULT_NONE           (-1)

#define NPC_FOLLOW_REAR_ANGLE_MIN       16384u
#define NPC_FOLLOW_REAR_ANGLE_MAX       49152u
#define NPC_FOLLOW_FX32_SHIFT           12

#define NPC_MOVE_FLAG_LOCK_A            1u
#define NPC_MOVE_FLAG_LOCK_B            2u
#define NPC_TASK_STATE_BYTES            4u

#define NPC_TABLE_PRESET_COUNT          5
#define NPC_TABLE_WEAPON_SLOTS          4u
#define NPC_TABLE_ACTION_SLOTS          7
#define NPC_TABLE_GRID_DIM              5
#define NPC_TABLE_PARAM_COPY_COUNT      11
#define NPC_TABLE_HP_SCALE_FX           7168
#define NPC_TABLE_DFP_SCALE_FX          5120
#define NPC_TABLE_STAT_FX_SHIFT         12
#define NPC_TABLE_MAG_LEVEL_MASK        0xfffff80fu
#define NPC_TABLE_MAG_LEVEL_SHIFT       4
#define NPC_TABLE_ACTION_NONE           (-1)

#define STAGE_EFFECT_CURVE_DEFAULT_ID   (-1)

/* ---- Domain constants: Group 2 (Stage Hit Proxy, Loot Drop Table & Containers) ---- */
#define STAGE_HIT_FLAG_ACTIVE_A         1u
#define STAGE_HIT_FLAG_ACTIVE_B         2u
#define STAGE_HIT_COLLIDER_PARAM_16     16
#define STAGE_HIT_COLLIDER_TYPE_3       3
#define STAGE_HIT_COLLIDER_NOTIFY_2     2
#define STAGE_HIT_COLLIDER_DESC_BYTES   12u
#define STAGE_HIT_COLLIDER_OPT_BYTES    8u
#define STAGE_HIT_PROXY_FLAG_REG        32u
#define STAGE_HIT_PROXY_NONE            (-1)
#define STAGE_HIT_PROXY_MODE_MAX        5

#define LOOT_MGR_RARE_SCALE_DEFAULT     225u
#define LOOT_MGR_CAT_COUNT              2
#define LOOT_MGR_CAT_ARRAY_BYTES        8u
#define LOOT_MGR_PENDING_CAP            16
#define LOOT_MGR_STATE_IDLE             0u
#define LOOT_MGR_STATE_LOAD             1u
#define LOOT_MGR_STATE_READY            2u
#define LOOT_MGR_MAX_ROLLS_DEFAULT      10

#define LOOT_TIER_ROLL_MAX              50000u
#define LOOT_TIER_ENTRY_COUNT           255
#define LOOT_PACKED_OFFSET_MASK         0x7ff
#define LOOT_PACKED_COUNT_SHIFT         11
#define LOOT_PACKED_COUNT_MASK          0xf
#define LOOT_WEIGHT_FACTOR_DEFAULT      100
#define LOOT_WEIGHT_ROLL_MAX            5000000u
#define LOOT_CATEGORY_INDEX_NONE        (-1)
#define LOOT_ITEM_KIND_MESETA           4u
#define LOOT_MESETA_MAX                 100000

#define STAGE_CONTAINER_ALLOC_BYTES     356u
#define STAGE_CONTAINER_OWNER_NONE      (-1)
#define STAGE_CONTAINER_SLOT_EMPTY      255
#define STAGE_CONTAINER_SUB_TYPE_A      5
#define STAGE_CONTAINER_SUB_TYPE_B      7
#define STAGE_CONTAINER_STATE_READY     7
#define STAGE_CONTAINER_TICKS_SPEC_A    150
#define STAGE_CONTAINER_TICKS_SPEC_B    75
#define STAGE_CONTAINER_TICKS_NORM      45
#define STAGE_CONTAINER_TICKS_HARD      30
#define STAGE_CONTAINER_TICKS_SHARD     15
#define STAGE_CONTAINER_DIFF_IDX        13
#define STAGE_CONTAINER_DMG_TYPE        34
#define STAGE_CONTAINER_PLAYER_SLOTS    4

#define UI_PTR_LT(a, b)                 ((const void *)(a) < (const void *)(b))

/* ---- Domain constants: Group 3 (Quest Scheduler, Route & Stage Objects) ---- */
#define AI_COND_TARGET_NONE             (-1)
#define WARP_GATE_FLAG_NOTIFY           1u
#define WARP_GATE_FLAG_NO_FADE          2u
#define WARP_GATE_AUDIO_EVENT_ID        12
#define WARP_DEST_MODE_COUNT            21
#define WARP_DEST_ENTRY_LIMIT           3

#define STAGE_DOOR_ALLOC_BYTES          336u
#define STAGE_FENCE_ALLOC_BYTES         324u
#define STAGE_SWITCH_ALLOC_BYTES        424u
#define STAGE_LOCK_GATE_ALLOC_BYTES     112u
#define STAGE_TRAP_GATE_ALLOC_BYTES     108u
#define STAGE_TRIGGER_BIT_OPEN          1u

#define VOICE_BANK_GROUP_SHIFT          8
#define NPC_NAV_MAX_NODES_DEFAULT       15
#define NPC_NAV_SLOT_COUNT              3
#define NPC_NAV_NODE_POOL_BYTES         0x90u
#define NPC_NAV_EDGE_POOL_BYTES         0x300u
#define NPC_NAV_POOL_ALIGN              0x10

#define STAGE_FLOAT_ICON_TYPE_ID        25
#define STAGE_FLOAT_ICON_Y_LIFT         8192
#define STAGE_FLOAT_BOB_STEP            3840
#define STAGE_FLOAT_BOB_ANGLE_SHIFT     4
#define STAGE_FLOAT_BOB_AMP_FX          819

#define STAGE_LOCK_GATE_KEY_NONE        (-1)
#define STAGE_LOCK_GATE_AUDIO_GROUP     5
#define STAGE_LOCK_GATE_AUDIO_LEVEL     2

#define STAGE_TIME_DIAL_TYPE_ID         28
#define STAGE_TIME_DIAL_STEP_1          0x2000u
#define STAGE_TIME_DIAL_STEP_2          0x4000u
#define STAGE_TIME_DIAL_STEP_3          0x6000u
#define STAGE_TIME_DIAL_STEP_4          0x8000u
#define STAGE_TIME_DIAL_STEP_5          0xa000u
#define STAGE_TIME_DIAL_STEP_6          0xc000u
#define STAGE_TIME_DIAL_STEP_7          0xe000u
#define STAGE_TIME_DIAL_FULL_TURN       0x10000u

#define STAGE_BARRIER_TYPE_ID           22
#define STAGE_WARP_PAD_TYPE_ID          27
#define STAGE_WARP_PAD_COLL_MODE        8
#define STAGE_WARP_PAD_SUB_STATE_B      21
#define STAGE_WARP_PAD_RADIUS           364
#define STAGE_WARP_PAD_FLAG_USED        1
#define STAGE_WARP_PAD_PLAYER_COUNT     4
#define STAGE_WARP_PKT_CMD_A            5
#define STAGE_WARP_PKT_CMD_B            10
#define STAGE_WARP_PKT_TYPE             3

#define STAGE_BEACON_FLAG_ACTIVE        1
#define STAGE_BEACON_FLAG_SFX_PLAYED    2
#define STAGE_BEACON_AUDIO_GROUP        2
#define STAGE_BEACON_AUDIO_LEVEL        1
#define STAGE_BEACON_SFX_BANK           4
#define STAGE_BEACON_SFX_ID             1
#define STAGE_BEACON_SFX_PAN_NONE       (-1)

#define STAGE_GUIDE_TYPE_ID             23
#define NPC_DIALOG_ALT_OFFSET           1000

/* ---- Domain constants: Group 4 (Stage Mechanisms, PictoChat & Items) ---- */
#define STAGE_LASER_BIT_0               1u
#define STAGE_LASER_BIT_1               2u
#define STAGE_LASER_BIT_2               4u
#define STAGE_LASER_BIT_3               8u
#define STAGE_LASER_FLAG_ACTIVE         4

#define STAGE_PULSE_FLAG_ON             1
#define STAGE_PULSE_STATE_OPENING       2u
#define STAGE_PULSE_STATE_CLOSING       3u
#define STAGE_PULSE_BASE_TICKS          30
#define STAGE_PULSE_MAX_TIER            4
#define STAGE_PULSE_SFX_GROUP           4
#define STAGE_PULSE_SFX_ID              11

#define STAGE_AREA_SW_PKT_CMD_A         5
#define STAGE_AREA_SW_PKT_CMD_B         11
#define STAGE_AREA_SW_PKT_TYPE          4

#define VISUAL_CHAT_SLOT_BYTES          12u
#define VISUAL_CHAT_SLOT_INIT_X         0xff2cu
#define VISUAL_CHAT_SLOT_INIT_Y         0xff36u
#define VISUAL_CHAT_ARRAY_BYTES         16u
#define VISUAL_CHAT_SLOT_COUNT          4

#define PICTOCHAT_SLOT_NONE             (-1)
#define PICTOCHAT_HISTORY_BYTES         32u
#define PICTOCHAT_HISTORY_CAP           16
#define PICTOCHAT_GAME_STATE_ACTIVE     1
#define PICTOCHAT_IMAGE_BYTES           768u
#define PICTOCHAT_CANVAS_TILE_ROWS      6
#define PICTOCHAT_CANVAS_TILE_COLS      16
#define PICTOCHAT_TILE_LINES            8
#define PICTOCHAT_CANVAS_STRIDE         128
#define PICTOCHAT_VRAM_UPLOAD_MODE      0x23
#define PICTOCHAT_VRAM_UPLOAD_OFF       0x1f000
#define PICTOCHAT_VRAM_UPLOAD_BYTES     0x1000
#define PICTOCHAT_SUB_OBJ_VRAM_BASE     ((u8 *)0x06600000)
#define PICTOCHAT_VRAM_BANK_SHIFT       12
#define PICTOCHAT_VRAM_BANK_OFF         0x1d000
#define PICTOCHAT_PREVIEW_BYTES         0x1000u
#define PICTOCHAT_GALLERY_MODE_FILE     3
#define PICTOCHAT_PATH_BUF_BYTES        0x40
#define PICTOCHAT_HISTORY_STRIDE        772

#define ITEM_TYPE_MIN                   1
#define ITEM_TYPE_MAX_EXCL              6
#define ITEM_TYPE_UNIT_OR_ARMOR         3
#define ITEM_TYPE_SPECIAL               4
#define ITEM_SUBTYPE_SPECIAL_BASE       9
#define ITEM_SUBTYPE_SPECIAL_SPAN       3u
#define ITEM_ELEM_MASK                  0x1c
#define ITEM_ELEM_SHIFT                 2

#define STATUS_BONUS_SCALE_ONE          4096
#define STATUS_BONUS_ARRAY_BYTES        24u
#define STATUS_BONUS_SLOT_COUNT         6
#define EQUIP_ELEM_RATE_ROUND           9
#define EQUIP_ELEM_RATE_DIV_A           10
#define EQUIP_ELEM_RATE_DIV_B           20

/* ---- Domain constants: Group 5 (Combat, Enemy Motion & UI Text/Buffer Helpers) ---- */
#define ACTOR_STATUS_BIT_COUNT          6
#define ACTOR_STANCE_SPECIAL_VAL        2
#define ACTOR_STATUS_MASK_STANCE        16
#define ACTOR_STATUS_MASK_B             3
#define ACTOR_STATUS_MASK_C             1

#define BOSS_TENTACLE_SIDE_COUNT        2
#define BOSS_TENTACLE_SEG_COUNT         3
#define BOSS_TENTACLE_RADIUS_INIT       6144
#define BOSS_TENTACLE_ARC_INIT          12288u
#define BOSS_TENTACLE_CORE_RADIUS       8192
#define BOSS_TENTACLE_CORE_ARC          65535

#define ENEMY_ORBIT_HALF_TURN           0x8000
#define ENEMY_ORBIT_FULL_TURN           0x10000
#define ENEMY_ORBIT_ANGLE_SHIFT         4
#define ENEMY_ORBIT_FX32_SHIFT          12
#define ENEMY_ORBIT_COLL_MASK           0x100

#define PLAYER_UNEQUIP_IDLE_ANIM        24
#define UI_TEXT_RADIX_DEC               10
#define UI_TEXT_ASCII_ZERO              0x30
#define UI_TEXT_ERR_NULL_BUF            (-1)

#define ITEM_CAT_TEXT_TABLE_ID          9
#define UI_BANNER_TEXT_X                8
#define UI_BANNER_TEXT_ALIGN            2

/* ---- Clean-room structs: Group 1 ---- */

typedef struct NpcPartyTargetRef {
    s32     target_id;      /* +0x00 */
    s16     state_val;      /* +0x04 */
    s16     _pad06;         /* +0x06 */
} NpcPartyTargetRef;        /* 0x08 bytes */

typedef struct NpcActorSlot {
    u32     actor_id;       /* +0x00 */
} NpcActorSlot;

typedef struct NpcPartyAiMgr {
    NpcActorSlot       *actor_slots[5];     /* +0x00 */
    void               *behavior_slots[5];  /* +0x14 */
    NpcPartyTargetRef   target_refs[5];     /* +0x28 */
    s16                *cooldown_tables[5]; /* +0x50 */
    s32                 formation_mode;     /* +0x64 */
    s32                 tactic_mode;        /* +0x68 */
    s32                 sync_counter;       /* +0x6c */
    s16                 timer_a;            /* +0x70 */
    s16                 timer_b;            /* +0x72 */
    s16                 default_cooldown;   /* +0x74 */
    s16                 flags;              /* +0x76 */
    u8                  nav_sub[120];       /* +0x78 */
    u8                  aux_sub[56];        /* +0xf0 */
    void               *shared_handle;      /* +0x128 */
} NpcPartyAiMgr;                            /* 0x12c (300) bytes */

typedef struct NpcFollowCtrl {
    s32     actor_id;       /* +0x00 */
} NpcFollowCtrl;

typedef struct FieldActorSpatial {
    u8      _pad00[0x9c];
    VecFx32 pos;            /* +0x9c */
    u8      _padA8[0x18];
    u16     yaw;            /* +0xc0 */
} FieldActorSpatial;

typedef struct NpcMoveActor {
    u8      _pad00[0x2b4];
    u32     move_flags;     /* +0x2b4 */
} NpcMoveActor;

typedef struct NpcTaskNode {
    u32     task_id;        /* +0x00 */
    u32     state_word;     /* +0x04 */
    u32     counter;        /* +0x08 */
    u32     owner_ref;      /* +0x0c */
    u32     flags;          /* +0x10 */
} NpcTaskNode;

typedef struct NpcTaskWaitOwner {
    u8      _pad00[0x08];
    void   *move_ctrl;      /* +0x08 */
    u8      _pad0C[0x24];
    u32     active_flag;    /* +0x30 */
} NpcTaskWaitOwner;

typedef struct NpcTaskWait {
    u8                  _pad00[0x08];
    s32                 remaining_ticks; /* +0x08 */
    NpcTaskWaitOwner   *owner;           /* +0x0c */
} NpcTaskWait;

typedef struct NpcPresetProfileOut {
    u8      name_buf[32];   /* +0x00 */
    s8      appearance_a;   /* +0x20 */
    s8      appearance_b;   /* +0x21 */
    s8      appearance_c;   /* +0x22 */
} NpcPresetProfileOut;

typedef struct NpcPresetParamsOut {
    u32     _pad00;           /* +0x00 */
    s32     preset_id;        /* +0x04 */
    u32     _pad08;           /* +0x08 */
    s16     hp;               /* +0x0c */
    s16     pp;               /* +0x0e */
    s16     atp;              /* +0x10 */
    s16     dfp;              /* +0x12 */
    s16     ata;              /* +0x14 */
    s16     evp;              /* +0x16 */
    s16     mst;              /* +0x18 */
    s16     lck;              /* +0x1a */
    u8      class_param;      /* +0x1c */
    u8      _pad1D[0x0d];
    s8      base_level;       /* +0x2a */
    s8      skill_levels[11]; /* +0x2b */
} NpcPresetParamsOut;

typedef struct NpcPresetRow {
    u16     hp_base;          /* +0x00 */
    u16     pp_base;          /* +0x02 */
    u16     atp_base;         /* +0x04 */
    u16     dfp_base;         /* +0x06 */
    u16     ata_base;         /* +0x08 */
    u16     evp_base;         /* +0x0a */
    u16     mst_base;         /* +0x0c */
    u16     lck_base;         /* +0x0e */
    u8      class_param;      /* +0x10 */
    u8      _pad11[3];        /* +0x11 */
    s32     preset_id;        /* +0x14 */
} NpcPresetRow;               /* 0x18 (24) bytes */

typedef struct NpcNameEntry {
    u8      bytes[16];      /* +0x00 */
} NpcNameEntry;             /* 0x10 (16) bytes */

typedef struct NpcWeaponCell {
    u8      bytes[4];       /* +0x00 */
} NpcWeaponCell;            /* 0x04 bytes */

typedef struct NpcGridCell {
    s16     col_a;          /* +0x00 */
    s16     col_b;          /* +0x02 */
    s16     weight;         /* +0x04 */
    s16     col_d;          /* +0x06 */
} NpcGridCell;              /* 0x08 bytes */

typedef struct NpcActionSlotOut {
    s16     grid_row;       /* +0x00 */
    s16     param_a;        /* +0x02 */
    s16     param_b;        /* +0x04 */
    s16     weight;         /* +0x06 */
} NpcActionSlotOut;

typedef struct NpcMagDesc {
    u32     header;         /* +0x00 */
    u32     stat_bits;      /* +0x04 */
} NpcMagDesc;

typedef struct NpcDataTable {
    u8              _pad00[0x18];
    NpcGridCell    *grid_cells;     /* +0x18 */
    u32             _pad1C;         /* +0x1c */
    NpcWeaponCell  *weapon_cells;   /* +0x20 */
    u32             mag_seed;       /* +0x24 */
    s32             slot_levels[5]; /* +0x28 */
    NpcPresetRow   *preset_rows;    /* +0x3c */
    u32             _pad40;         /* +0x40 */
    NpcNameEntry   *name_entries;   /* +0x44 */
} NpcDataTable;

typedef struct StageEffectObj {
    u8      base_obj[0x20];     /* +0x00 */
    u8      curve_sub[0x6c];    /* +0x20 */
    s32     phase_state;        /* +0x8c */
    u8      _pad90[0x3c];
    u8      active_flag;        /* +0xcc */
    u8      _padCD[3];
    s32     timer_a;            /* +0xd0 */
    s32     timer_b;            /* +0xd4 */
} StageEffectObj;

/* ---- Clean-room structs: Group 2 ---- */

typedef struct StageHitProxyVtable {
    void  (*slots[6])(void *);
} StageHitProxyVtable;

typedef struct StageHitTarget {
    StageHitProxyVtable *vtable; /* +0x00 */
} StageHitTarget;

typedef struct StageHitCollider {
    s32     hit_handle;         /* +0x00 */
    VecFx32 pos_a;              /* +0x04 */
    VecFx32 pos_b;              /* +0x10 */
    u16     radius_or_yaw;      /* +0x1c */
    u8      _pad1E[0x12];
    s32     proxy_id;           /* +0x30 */
    u8      _pad34[0x14];
    u32     state_flags;        /* +0x48 */
} StageHitCollider;

typedef struct StageHitDesc12 {
    s32     word_a;             /* +0x00 */
    s32     kind_id;            /* +0x04 */
    s32     word_c;             /* +0x08 */
} StageHitDesc12;

typedef struct StageHitOpt8 {
    s32     word_a;             /* +0x00 */
    s32     param_val;          /* +0x04 */
} StageHitOpt8;

typedef struct StageHitProxy {
    void   *vtable;             /* +0x00 */
    u32     flags;              /* +0x04 */
    u32     proxy_id;           /* +0x08 */
    s16     sub_a;              /* +0x0c */
    s16     sub_b;              /* +0x0e */
    s32     state_val;          /* +0x10 */
    s32     owner_id;           /* +0x14 */
} StageHitProxy;

typedef struct LootRawItem4 {
    u8      bytes[4];           /* +0x00 */
} LootRawItem4;

typedef struct LootTierEntry {
    u16     threshold;          /* +0x00 */
    u16     packed_id;          /* +0x02 */
} LootTierEntry;

typedef struct LootDropTable {
    LootRawItem4   *items;           /* +0x00 */
    u16            *weights;         /* +0x04 */
    u16            *direct_packed;   /* +0x08 */
    LootTierEntry  *tier_entries;    /* +0x0c */
    u16             fallback_packed; /* +0x10 */
    u16             meseta_min;      /* +0x12 */
    u16             meseta_max;      /* +0x14 */
} LootDropTable;

typedef struct LootRawDesc {
    u8      item_kind;          /* +0x00 */
    u8      sub_kind;           /* +0x01 */
    u16     amount_or_id;       /* +0x02 */
} LootRawDesc;

typedef struct LootItemOut {
    u8      item_kind;          /* +0x00 */
    u8      _rest[3];           /* +0x01 */
} LootItemOut;

typedef struct LootCategoryRecord {
    s8          extra_param;    /* +0x00 */
    u8          _pad01;         /* +0x01 */
    LootRawDesc raw_item;       /* +0x02 */
} LootCategoryRecord;           /* 0x06 bytes */

typedef struct LootPendingEntry {
    s16         drop_id;        /* +0x00 */
    u8          tag;            /* +0x02 */
    u8          _pad03;         /* +0x03 */
    LootRawDesc raw_item;       /* +0x04 */
} LootPendingEntry;             /* 0x08 bytes */

typedef struct LootActiveTableVtable {
    void  (*dtor)(void *);
    void  (*destroy)(void *);
} LootActiveTableVtable;

typedef struct LootActiveTable {
    LootActiveTableVtable *vtable; /* +0x00 */
} LootActiveTable;

typedef struct LootDropMgr {
    u32                 state;              /* +0x00 */
    u8                  rare_rate_scale;    /* +0x04 */
    u8                  _pad05[3];          /* +0x05 */
    s32                 max_rolls;          /* +0x08 */
    LootCategoryRecord *category_records;   /* +0x0c */
    s32                 category_counts[2]; /* +0x10 */
    s32                 reserved_18;        /* +0x18 */
    LootPendingEntry    pending_drops[16];  /* +0x1c */
    s32                 pending_count;      /* +0x9c */
    LootActiveTable    *active_table;       /* +0xa0 */
    u32                 aux_a;              /* +0xa4 */
    u32                 aux_b;              /* +0xa8 */
    u32                 aux_c;              /* +0xac */
} LootDropMgr;

typedef struct StageContainerDesc {
    s32     words[4];           /* +0x00 */
    u8      _pad10[2];          /* +0x10 */
    s8      container_kind;     /* +0x12 */
    u8      _pad13[5];          /* +0x13 */
} StageContainerDesc;           /* 0x18 (24) bytes */

typedef struct StageContainerSubState {
    s8      state_flags;        /* +0x00 */
    s8      reserved_01;        /* +0x01 */
    s8      sub_type_a;         /* +0x02 */
    s8      sub_type_b;         /* +0x03 */
    u32     obj_tag;            /* +0x04 */
    s32     timer_a;            /* +0x08 */
    s32     timer_b;            /* +0x0c */
    s32     timer_c;            /* +0x10 */
    s32     owner_id;           /* +0x14 */
    s8      mode_param;         /* +0x18 */
    s8      flags_19;           /* +0x19 */
    s8      slot_id;            /* +0x1a */
    s8      flags_1b;           /* +0x1b */
} StageContainerSubState;       /* 0x1c (28) bytes */

typedef struct StageContainerObj {
    void                    *vtable;            /* +0x00 */
    StageContainerDesc      *desc_ptr;          /* +0x04 */
    u8                       _pad08[0x28];
    StageHitProxy            hit_proxy;         /* +0x30 (0x18 bytes) */
    StageContainerSubState  *sub_state;         /* +0x48 */
    u32                      _pad4C;            /* +0x4c */
    u8                       effect_sub[0xd8];  /* +0x50 */
    u8                       anim_a[8];         /* +0x128 */
    u8                       anim_b[8];         /* +0x130 */
    u8                       anim_c[8];         /* +0x138 */
    u8                       _pad140[0x20];
    s32                      respawn_ticks;     /* +0x160 */
} StageContainerObj;                            /* 0x164 (356) bytes */

/* ---- Clean-room structs: Group 3 ---- */

typedef struct AiConditionRule {
    u8      flag_bits;          /* +0x00 */
    u8      _pad01[5];          /* +0x01 */
    s16     cooldown_limit;     /* +0x06 */
    u8      _pad08[4];          /* +0x08 */
} AiConditionRule;              /* 0x0c (12) bytes */

typedef struct WarpDestDesc {
    u16     warp_id;            /* +0x00 */
    s8      area_a;             /* +0x02 */
    s8      area_b;             /* +0x03 */
    s8      room_a;             /* +0x04 */
    s8      room_b;             /* +0x05 */
    s8      spawn_a;            /* +0x06 */
    s8      spawn_b;            /* +0x07 */
    s32     route_id;           /* +0x08 */
    s8      entry_x;            /* +0x0c */
    s8      entry_y;            /* +0x0d */
    s8      flags_a;            /* +0x0e */
    s8      flags_b;            /* +0x0f */
} WarpDestDesc;                 /* 0x10 (16) bytes */

typedef struct StageWarpGate {
    u32             _pad00;     /* +0x00 */
    WarpDestDesc    dest_src;   /* +0x04 */
    u8              gate_flags; /* +0x14 */
    s8              override_mode; /* +0x15 */
} StageWarpGate;

typedef struct StageTriggerEvt {
    u32     _pad00;             /* +0x00 */
    u32     tag_id;             /* +0x04 */
    s8      trigger_mode;       /* +0x08 */
} StageTriggerEvt;

typedef struct StageDoorObj {
    u8              _pad00[0x30];
    StageHitProxy   hit_proxy;      /* +0x30 */
    u8              _pad48[0x08];
    u8              effect_sub[0xd8]; /* +0x50 */
    u8              anim_a[8];      /* +0x128 */
    u8              anim_b[8];      /* +0x130 */
    u8              anim_c[8];      /* +0x138 */
    u8              anim_d[8];      /* +0x140 */
} StageDoorObj;

typedef struct StageFenceObj {
    u8              _pad00[0x30];
    StageHitProxy   hit_proxy;      /* +0x30 */
    u8              _pad48[0x08];
    u8              effect_sub[0xdc]; /* +0x50 */
    u8              anim_a[8];      /* +0x12c */
    u8              anim_b[8];      /* +0x134 */
} StageFenceObj;

typedef struct VoiceBankOffsetTable {
    s16     offsets[89];        /* +0x00 */
} VoiceBankOffsetTable;

typedef struct VoiceBankPlayer {
    u8      _pad00[0x08];
    void   *zarc;               /* +0x08 */
    s32     loaded_key;         /* +0x0c */
    u8      clip_buf[0x60];     /* +0x10 */
    s32     loading;            /* +0x70 */
} VoiceBankPlayer;

typedef struct StringArchive {
    s32     header;             /* +0x00 */
    u16    *group_bases;        /* +0x04 */
    u16    *str_offsets;        /* +0x08 */
    char   *str_pool;           /* +0x0c */
} StringArchive;

typedef struct StageSwitchData {
    u8      _pad00[0x20];
    s8      kind_idx;           /* +0x20 */
} StageSwitchData;

typedef struct SubHudSwitchState {
    u8      _pad00[0x2c];
    s32     active_flag;        /* +0x2c */
} SubHudSwitchState;

typedef struct StageSwitchObj {
    void            *vtable;            /* +0x00 */
    u8               _pad04[0x2c];
    StageHitProxy    hit_proxy;         /* +0x30 (0x18 bytes) */
    u8               effect_sub[0xd8];  /* +0x48 */
    StageSwitchData *switch_data;       /* +0x120 */
    u8               anim_a[8];         /* +0x124 */
    u8               anim_b[8];         /* +0x12c */
    u8               anim_c[8];         /* +0x134 */
    u8               anim_d[8];         /* +0x13c */
} StageSwitchObj;

typedef struct NpcNavNode {
    s16     node_id;            /* +0x00 */
    s16     cost;               /* +0x02 */
} NpcNavNode;

typedef struct NpcNavBranch {
    s16     node_a;             /* +0x00 */
    s16     node_b;             /* +0x02 */
    s32     state;              /* +0x04 */
} NpcNavBranch;

typedef struct NpcNavGraph {
    s16             cur_x;       /* +0x00 */
    s16             cur_y;       /* +0x02 */
    s32             max_nodes;   /* +0x04 */
    s32             flags;       /* +0x08 */
    NpcNavNode      nodes[3];    /* +0x0c */
    NpcNavBranch    branches[3]; /* +0x18 */
    void           *node_pool;   /* +0x30 */
    void           *edge_pool;   /* +0x34 */
} NpcNavGraph;

typedef struct NpcFollowRing {
    s32     head_idx;           /* +0x00 */
    s32     capacity;           /* +0x04 */
    VecFx32 entries[1];         /* +0x08 */
} NpcFollowRing;

typedef struct NpcFollowOwnerBuf {
    u8              _pad00[0xf0];
    NpcFollowRing   ring;       /* +0xf0 */
} NpcFollowOwnerBuf;

typedef struct NpcFollowState {
    u32                 _pad00;      /* +0x00 */
    NpcFollowOwnerBuf  *owner_buf;   /* +0x04 */
    void               *move_ctrl;   /* +0x08 */
    s32                 owner_id;    /* +0x0c */
    u8                  _pad10[0x20];
    s32                 active_flag; /* +0x30 */
} NpcFollowState;

typedef struct NpcFollowTask {
    u8              _pad00[0x0c];
    NpcFollowState *follow_state; /* +0x0c */
} NpcFollowTask;

typedef struct StageWorldClock {
    u8      _pad00[0x1c];
    s32     stage_seed;         /* +0x1c */
} StageWorldClock;

typedef struct StageCameraEntry {
    u8      _pad00[0x82];
    u16     yaw;                /* +0x82 */
} StageCameraEntry;

typedef struct StageCameraMgr {
    u8                  _pad00[0x40];
    StageCameraEntry   *entries[9]; /* +0x40 */
    s32                 active_idx; /* +0x64 */
} StageCameraMgr;

typedef struct StageFloatIconObj {
    void   *vtable;             /* +0x00 */
    s8    **desc_holder;        /* +0x04 */
    u8      _pad08[0x14];
    VecFx32 spawn_pos;          /* +0x1c */
    u8      _pad28[0x08];
    s8     *icon_desc;          /* +0x30 */
    u16     bob_phase;          /* +0x34 */
    u16     _pad36;             /* +0x36 */
    VecFx32 base_pos;           /* +0x38 */
    s32     seed_val;           /* +0x44 */
} StageFloatIconObj;

typedef struct StageLockGateObj {
    void   *vtable;             /* +0x00 */
    u8      _pad04[0x2c];
    void   *sub_vtable;         /* +0x30 */
    u8      _pad34[0x10];
    s32    *key_id_ptr;         /* +0x44 */
    u8     *flag_byte_ptr;      /* +0x48 */
    u8      anim_a[8];          /* +0x4c */
    u8      anim_b[8];          /* +0x54 */
    u8      anim_c[8];          /* +0x5c */
    void   *effect_handle;      /* +0x64 */
    s32     unlocked_flag;      /* +0x68 */
    s32     cooldown_ticks;     /* +0x6c */
} StageLockGateObj;

typedef struct QuestTimeState {
    s32     _pad00[3];          /* +0x00 */
    s32     hour_slot;          /* +0x0c */
} QuestTimeState;

typedef struct StageTimeDialObj {
    void   *vtable;             /* +0x00 */
    u32    *desc_holder;        /* +0x04 */
    u8      _pad08[0x28];
    u32     desc_word;          /* +0x30 */
    u32     cur_angle;          /* +0x34 */
    u32     target_angle;       /* +0x38 */
} StageTimeDialObj;

typedef struct StageBarrierDesc {
    u32     _pad00;             /* +0x00 */
    u8      anim_c[8];          /* +0x04 */
    u8      anim_d[8];          /* +0x0c */
    u8      anim_a[8];          /* +0x14 */
    u8      anim_b[8];          /* +0x1c */
} StageBarrierDesc;

typedef struct StageBarrierObj {
    void               *vtable;      /* +0x00 */
    StageBarrierDesc  **desc_holder; /* +0x04 */
    u8                  _pad08[0x28];
    StageBarrierDesc   *desc;        /* +0x30 */
    u8                  anim_a[8];   /* +0x34 */
    u8                  anim_b[8];   /* +0x3c */
    u8                  anim_c[8];   /* +0x44 */
    u8                  anim_d[8];   /* +0x4c */
    s32                 state_a;     /* +0x54 */
    s32                 state_b;     /* +0x58 */
} StageBarrierObj;

typedef struct StageTrapGateObj {
    void   *vtable;             /* +0x00 */
    u8      _pad04[0x2c];
    void   *sub_vtable;         /* +0x30 */
    u8      _pad34[0x14];
    u8      anim_a[8];          /* +0x48 */
    u8      anim_b[8];          /* +0x50 */
    u8      anim_c[8];          /* +0x58 */
} StageTrapGateObj;

typedef struct StageWarpPadObj {
    void   *vtable;             /* +0x00 */
    void  **desc_holder;        /* +0x04 */
    u8      _pad08[0x14];
    VecFx32 spawn_pos;          /* +0x1c */
    u8      _pad28[0x08];
    void   *sub_vtable;         /* +0x30 */
    u8      _pad34[0x0c];
    s16     sub_state_a;        /* +0x40 */
    s16     sub_state_b;        /* +0x42 */
    void   *desc;               /* +0x44 */
    s32     state_flags;        /* +0x48 */
    u8     *flag_byte_ptr;      /* +0x4c */
    s32     timer;              /* +0x50 */
    VecFx32 base_pos;           /* +0x54 */
    s16     radius_val;         /* +0x60 */
} StageWarpPadObj;

typedef union StageWarpPktBuf {
    s8      sbytes[16];
    u8      ubytes[16];
} StageWarpPktBuf;

typedef struct StageBeaconObj {
    u8      _pad00[0x34];
    s32     state_flags;        /* +0x34 */
    u8      effect_sub[0x20];   /* +0x38 */
    u16     beacon_flags;       /* +0x58 */
    u16     _pad5A;             /* +0x5a */
    u16     bob_phase;          /* +0x5c */
    u16     _pad5E;             /* +0x5e */
    VecFx32 base_pos;           /* +0x60 */
} StageBeaconObj;

typedef struct StageGuideDesc {
    s32     mode;               /* +0x00 */
    s32     arg_a;              /* +0x04 */
    s32     arg_b;              /* +0x08 */
    s32     arg_c;              /* +0x0c */
    u8      anim_c[8];          /* +0x10 */
    u8      anim_a[8];          /* +0x18 */
    u8      anim_b[8];          /* +0x20 */
} StageGuideDesc;

typedef struct StageGuideObj {
    void            *vtable;      /* +0x00 */
    StageGuideDesc **desc_holder; /* +0x04 */
    u8               _pad08[0x28];
    StageGuideDesc  *desc;        /* +0x30 */
    u8               anim_a[8];   /* +0x34 */
    u8               anim_b[8];   /* +0x3c */
    u8               anim_c[8];   /* +0x44 */
    s32              state;       /* +0x4c */
} StageGuideObj;

typedef struct NpcDialogBank {
    s32     _pad00;             /* +0x00 */
    s32     primary_slot;       /* +0x04 */
    s32     alt_slot;           /* +0x08 */
    s32     pool_kind;          /* +0x0c */
    s32     cursor;             /* +0x10 */
    s32    *remap_table;        /* +0x14 */
} NpcDialogBank;

/* ---- Clean-room structs: Group 4 ---- */

typedef struct StageLaserObj {
    void           *vtable;            /* +0x00 */
    u8              _pad04[0x2c];
    StageHitProxy   hit_proxy;         /* +0x30 */
    u32             _pad48;            /* +0x48 */
    u8             *flag_byte_ptr;     /* +0x4c */
    u8              anim_a[8];         /* +0x50 */
    u8              anim_b[8];         /* +0x58 */
    u8              effect_sub[0xd8];  /* +0x60 */
    s32             laser_flags;       /* +0x138 */
} StageLaserObj;

typedef struct StagePulseGateConfig {
    u8      _pad00[0x21];
    s8      disabled_flag;      /* +0x21 */
    s8      speed_tier;         /* +0x22 */
} StagePulseGateConfig;

typedef struct StagePulseGateObj {
    u8                      _pad00[0x1c];
    VecFx32                 pos;            /* +0x1c */
    u8                      _pad28[0x06];
    u8                      gate_state;     /* +0x2e */
    u8                      _pad2F[0x19];
    StagePulseGateConfig   *cfg;            /* +0x48 */
    u8                      effect_sub[0xd8]; /* +0x4c */
    u8                      anim_a[8];      /* +0x124 */
    u8                      anim_b[8];      /* +0x12c */
    u8                      anim_c[8];      /* +0x134 */
    u8                      anim_d[8];      /* +0x13c */
    s32                     pulse_flags;    /* +0x144 */
    s32                     pulse_timer;    /* +0x148 */
} StagePulseGateObj;

typedef struct StageAreaSwitchObj {
    u8      _pad00[0x13c];
    u8      anim_slot[8];       /* +0x13c */
} StageAreaSwitchObj;

typedef union StageAreaSwitchPkt {
    s32     words[5];
    s8      sbytes[20];
    u8      ubytes[20];
} StageAreaSwitchPkt;

typedef struct VisualChatSlot {
    u16     x_pos;              /* +0x00 */
    u16     y_pos;              /* +0x02 */
    u16     reserved[4];        /* +0x04 */
} VisualChatSlot;               /* 0x0c (12) bytes */

typedef struct VisualChatCell {
    u16     flag_a;             /* +0x00 */
    u16     _pad02[8];          /* +0x02 */
    u16     flag_b;             /* +0x12 */
} VisualChatCell;               /* 0x14 (20) bytes */

typedef struct VisualChatPanel {
    s32             base_word;  /* +0x00 */
    s32             state_a;    /* +0x04 */
    s32             state_b;    /* +0x08 */
    s32             entries_a[4]; /* +0x0c */
    s32             entries_b[4]; /* +0x1c */
    VisualChatCell  cells[4];   /* +0x2c */
    VisualChatSlot  slots[4];   /* +0x7c */
} VisualChatPanel;

typedef struct PictoChatSysState {
    u32     _pad00;             /* +0x00 */
    s32     state_a;            /* +0x04 */
    s32     state_b;            /* +0x08 */
    s32     dirty_flag;         /* +0x0c */
    void   *history_mgr;        /* +0x10 */
    s32     active_ui;          /* +0x14 */
    u8      _pad18[0xe8];       /* +0x18..0xff */
} PictoChatSysState;

typedef struct PictoChatUi {
    void   *vtable;             /* +0x00 */
    u8      _pad04[0x1c];
    void   *sub_vtable;         /* +0x20 */
    u8      _pad24[0x14];
    s32     sprite_slot;        /* +0x38 */
} PictoChatUi;

typedef union PictoChatDrawingBuf {
    u32     words[193];
    u8      bytes[772];
} PictoChatDrawingBuf;

typedef struct PictoChatBtnRec {
    u8      _pad00[14];
    s8      radio_group;        /* +0x0e */
    u8      _pad0F[5];
} PictoChatBtnRec;              /* 0x14 (20) bytes */

typedef struct PictoChatToolbar {
    u8                  _pad00[0x4c];
    PictoChatBtnRec    *buttons;         /* +0x4c */
    s32                 button_count;    /* +0x50 */
    u16                 item_states[64]; /* +0x54 */
    s32                 active_btn;      /* +0xd4 */
} PictoChatToolbar;

typedef struct PictoChatCanvas {
    u8      _pad00[0xf8];
    u8      pixel_mask[48 * 128]; /* +0xf8 */
    u8      _pad18F8[0x10];
    s32     uploaded_flag;        /* +0x1908 */
    u32     _pad190C;             /* +0x190c */
    u32    *tile_buf;             /* +0x1910 */
} PictoChatCanvas;

typedef struct PictoChatGalleryBank {
    u8      _pad00[0x08];
    s32     page_offset;        /* +0x08 */
    u32     _pad0C;             /* +0x0c */
    s32     dirty_flag;         /* +0x10 */
} PictoChatGalleryBank;

typedef struct PictoChatGalleryUi {
    u8                      _pad00[0xf4];
    s32                     gallery_mode; /* +0xf4 */
    u32                     _padF8;       /* +0xf8 */
    PictoChatGalleryBank   *bank;         /* +0xfc */
    u8                      _pad100[0x3c];
    s32                     cursor_state; /* +0x13c */
} PictoChatGalleryUi;

typedef struct PictoChatSlotEntry {
    u8      pixels[0x300];      /* +0x000 */
    char    meta_byte;          /* +0x300 */
} PictoChatSlotEntry;

typedef struct ItemKey4 {
    u8      byte_0;             /* +0x00 */
    u8      byte_1;             /* +0x01 */
    u8      byte_2;             /* +0x02 */
    u8      subtype;            /* +0x03 */
} ItemKey4;

typedef struct ItemRarityLimits {
    s32     thresholds[5];      /* +0x00 */
} ItemRarityLimits;

typedef struct ItemRecord12 {
    ItemKey4    key;            /* +0x00 */
    s32         stat_word;      /* +0x04 */
    s32         flag_word;      /* +0x08 */
} ItemRecord12;

typedef struct StatusBonusTable {
    void   *vtable;             /* +0x00 */
    s32     base_scale;         /* +0x04 */
    s32     bonus_a[6];         /* +0x08 */
    s32     bonus_b[6];         /* +0x20 */
} StatusBonusTable;

typedef struct EquipItemBlock {
    s32     words[4];           /* +0x00 */
} EquipItemBlock;

typedef struct LocalPlayerEquipView {
    u8              _pad00[0x1a0];
    EquipItemBlock  weapon_item; /* +0x1a0 */
} LocalPlayerEquipView;

typedef struct PictoChatHistory {
    void                   *vtable;      /* +0x00 */
    s32                     capacity;    /* +0x04 */
    s32                     head_idx;    /* +0x08 */
    PictoChatDrawingBuf    *entries;     /* +0x0c */
    s32                     count;       /* +0x10 */
    s32                     write_idx;   /* +0x14 */
    s32                     flags;       /* +0x18 */
    s32                     active;      /* +0x1c */
} PictoChatHistory;                      /* 0x20 (32) bytes */

/* ---- Clean-room structs: Group 5 ---- */

typedef struct ActorStatusSource {
    u8      _pad00[0x20];
    u8      status_sub[0x24];   /* +0x20 */
    s8      stance_mode;        /* +0x44 */
} ActorStatusSource;

typedef struct ActorActionPacket {
    s32     action_kind;        /* +0x00 */
    s32     _pad04[11];         /* +0x04 */
    s32     status_mask_a;      /* +0x30 */
    s32     status_mask_b;      /* +0x34 */
    s32     status_mask_c;      /* +0x38 */
} ActorActionPacket;

typedef struct BossTentacleObj {
    u8      _pad00[0x9c];
    u8      sub_ctrl[0x24];     /* +0x9c */
    u16     base_yaw;           /* +0xc0 */
    u8      _padC2[0x1d6];
    s32     handles[4];         /* +0x298 */
    u8      _pad2A8[0x510];
    s32     radius_tbl[2][4];   /* +0x7b8 */
    u16     arc_tbl[2][4];      /* +0x7d8 */
    u8      active_tbl[2][4];   /* +0x7e8 */
    u8      phase_tbl[2][4];    /* +0x7f0 */
} BossTentacleObj;

typedef struct EnemyOrbitObj {
    u8      _pad00[0x104];
    s32     orbit_radius;       /* +0x104 */
    u8      _pad108[0x14];
    s32     offset_x;           /* +0x11c */
    s32     offset_y;           /* +0x120 */
    s32     offset_z;           /* +0x124 */
} EnemyOrbitObj;

typedef struct PlayerEquipActor {
    u8      _pad00[0xfc];
    s32     actor_id;           /* +0xfc */
    u8      _pad100[0x80];
    u8      weapon_slot[0xc0];  /* +0x180 */
    s32     idle_anim_id;       /* +0x240 */
    u8      _pad244[0x08];
    u8      net_sync_sub[4];    /* +0x24c */
} PlayerEquipActor;

typedef struct UiLabelDesc {
    s32     vram_off;           /* +0x00 */
    s32     width;              /* +0x04 */
    s32     height;             /* +0x08 */
    s32     pos_x;              /* +0x0c */
    s32     pos_y;              /* +0x10 */
    s32     extra[3];           /* +0x14 */
} UiLabelDesc;

typedef struct UiLabelPool {
    u8      _pad00[0x80];
    s32     vram_base;          /* +0x80 */
    s32     vram_cursor;        /* +0x84 */
} UiLabelPool;

typedef struct UiBannerDescBlock {
    u32     words[8];           /* +0x00 */
} UiBannerDescBlock;

typedef struct UiHeaderBanner {
    u8      _pad00[0x18];
    u8      label_ctrl[4];      /* +0x18 */
} UiHeaderBanner;

typedef struct UiScreenLayoutInfo {
    u8      _pad00[0x50];
    u32     main_buf_bytes;     /* +0x50 */
    u32     sub_buf_bytes;      /* +0x54 */
} UiScreenLayoutInfo;

typedef struct UiScreenBufferMgr {
    u8                  _pad00[0x14];
    UiScreenLayoutInfo *layout_info; /* +0x14 */
} UiScreenBufferMgr;

/* ---- Global symbol bridges: Group 1 ---- */
#define g_NpcPartyAiMgr         DAT_0211a610
#define g_NpcPoolHeapPtr        DAT_0211a618
#define g_NpcPresetColA         data_020f466a
#define g_NpcPresetColB         data_020f466b
#define g_NpcPresetColC         data_020f466c
#define g_NpcMagStyleA          G_020F4660
#define g_NpcMagStyleB          G_020F4661
#define g_NpcActionCol0         D_020f467e
#define g_NpcActionCol1         D_020f4680
#define g_NpcActionCol2         D_020f4682
#define g_NpcActionCol3         D_020f4684
#define g_NpcDefaultGridCell    DAT_020f4658
#define g_ZeroVecConst          DAT_020fc958

extern NpcPartyAiMgr   *DAT_0211a610;
extern void           **DAT_0211a618;
extern s8               data_020f466a[];
extern s8               data_020f466b[];
extern s8               data_020f466c[];
extern u8               G_020F4660[];
extern u8               G_020F4661[];
extern s16              D_020f467e[];
extern s16              D_020f4680[];
extern s16              D_020f4682[];
extern s16              D_020f4684[];
extern NpcGridCell      DAT_020f4658[];
extern u8               DAT_020fc958[];

/* ---- Global symbol bridges: Group 2 ---- */
#define g_StageHitRegistry      DAT_02108cf4
#define g_StageHitProxyVtable   DAT_020fb3c8
#define g_LootDropMgr           DAT_0211a61c
#define g_StageDifficultyTable  UNK_0211a3c4
#define g_LocalPlayerActorRef   UNK_02108d04
#define g_StageRngOverride      DAT_0211a508
#define g_StageRngFallback      DAT_0211c844

extern void            *DAT_02108cf4;
extern u8               DAT_020fb3c8[];
extern LootDropMgr     *DAT_0211a61c;
extern s8               UNK_0211a3c4[];
extern void            *UNK_02108d04;
extern void            *DAT_0211a508;
extern u8               DAT_0211c844[];

/* ---- Global symbol bridges: Group 3 ---- */
#define g_FieldRouteCfg         UNK_0211a51c
#define g_RouteIdOverrideTable  UNK_020f495c
#define g_StageAudioCtrlRef     UNK_02108c68
#define g_StageAudioCtrl        DAT_02108c68
#define g_StageFlagTable        DAT_02108c54
#define g_VoiceBankGroupOffsets DAT_020f49c0
#define g_StageSwitchVtable     UNK_020fb6cc
#define g_StageSwitchSubVtable  UNK_020fb6fc
#define g_StageSwitchKindMap    UNK_020fb624
#define g_StageSwitchKindConsts UNK_020fb604
#define g_ZeroVecConstRef       UNK_020fc958
#define g_StageWorldClock       DAT_02108c64
#define g_StageFloatIconVtable  DAT_020fb7f4
#define g_StageCameraMgr        UNK_02108c84
#define g_SinCosTableRef        UNK_020ed83c
#define g_StageLockGateVtable   DAT_020fb814
#define g_StageLockGateSubVtable DAT_020fb838
#define g_StageTimeDialVtable   DAT_020fb850
#define g_StageBarrierVtable    UNK_020fb870
#define g_StageTrapGateVtable   DAT_020fb890
#define g_StageTrapGateSubVtable DAT_020fb8b4
#define g_StageWarpPadVtable    UNK_020fb8cc
#define g_StageWarpPadSubVtable UNK_020fb8f4
#define g_LocalPlayerActor      DAT_02108d04
#define g_StageGuideVtable      UNK_020fb92c
#define g_NpcDialogPoolLimits   UNK_020f4bcc

extern char                     UNK_0211a51c[];
extern s32                      UNK_020f495c[];
extern void                    *UNK_02108c68;
extern void                    *DAT_02108c68;
extern void                    *DAT_02108c54;
extern const VoiceBankOffsetTable DAT_020f49c0;
extern char                     UNK_020fb6cc[];
extern char                     UNK_020fb6fc[];
extern s32                      UNK_020fb624[];
extern s32                      UNK_020fb604[];
extern char                     UNK_020fc958[];
extern StageWorldClock         *DAT_02108c64;
extern u8                       DAT_020fb7f4[];
extern StageCameraMgr          *UNK_02108c84;
extern s16                      UNK_020ed83c[];
extern u8                       DAT_020fb814[];
extern u8                       DAT_020fb838[];
extern u8                       DAT_020fb850[];
extern char                     UNK_020fb870[];
extern u8                       DAT_020fb890[];
extern u8                       DAT_020fb8b4[];
extern char                     UNK_020fb8cc[];
extern char                     UNK_020fb8f4[];
extern LocalPlayerEquipView    *DAT_02108d04;
extern char                     UNK_020fb92c[];
extern s32                      UNK_020f4bcc[];

/* ---- Global symbol bridges: Group 4 ---- */
#define g_StageLaserVtable      DAT_020fbe6c
#define g_StageLaserSubVtable   DAT_020fbe9c
#define g_PictoChatUiVtable     DAT_020fc018
#define g_PictoChatUiSubVtable  DAT_020fc034
#define g_PictoChatSys          DAT_0211a664
#define g_PictoChatSlotCursor   DAT_020fc1dc
#define g_PictoChatFileFmt      DAT_020fc3b8
#define g_ItemRarityLimits      DAT_020f5120
#define g_StatusBonusVtable     DAT_020fc3e8
#define g_PictoChatHistVtable   DAT_020fc3f8

extern u8                       DAT_020fbe6c[];
extern u8                       DAT_020fbe9c[];
extern u8                       DAT_020fc018[];
extern u8                       DAT_020fc034[];
extern PictoChatSysState        DAT_0211a664;
extern s8                       DAT_020fc1dc[];
extern const char               DAT_020fc3b8[];
extern const ItemRarityLimits   DAT_020f5120;
extern u32                      DAT_020fc3e8[];
extern u8                       DAT_020fc3f8[];

/* ---- Global symbol bridges: Group 5 ---- */
#define g_SinCosTable           DAT_020ed83c
#define g_UiLabelDescTemplate   UNK_020f55c4
#define g_UiBannerDescTemplate  UNK_020f55a4
#define g_UiBannerDefaultText   DAT_020fc540

extern s16                      DAT_020ed83c[];
extern UiLabelDesc              UNK_020f55c4;
extern const UiBannerDescBlock  UNK_020f55a4;
extern u8                       DAT_020fc540[];

/* ---- Batch 13C function bridges: Group 5 ---- */
#define ActorAction_BuildStatusMask     FUN_020aaa4c
#define BossTentacle_InitSegments       FUN_020aad48
#define EnemyOrbit_TestStepCollision    FUN_020ac06c
#define PlayerActor_UnequipWeaponAndSync FUN_020ac6fc
#define UiText_FormatDecimalU16         FUN_020ae50c
#define ItemCatalog_GetCategoryLabel    FUN_020ae5d8
#define UiLabelPool_AllocComponent      FUN_020aec44
#define UiHeaderBanner_SetupLabel       FUN_020af4d0
#define UiScreenBuffer_ClearAndRefresh  FUN_020af55c

/* ---- External callee bridges: Group 5 ---- */
#define StageMap_TestPointCollision     FUN_02034b8c
#define PlayerActor_ApplyWeaponSlot     FUN_0203a6f8
#define PlayerActor_HasQueuedMotion     FUN_0203b6c4
#define NetItem_DropOrUnequip           FUN_0204f0c4
#define BossSegment_AllocHandle         FUN_020526c8
#define GxBg_GetMainScreenPtr           FUN_0205e1dc
#define GxBg_GetSubScreenPtr            FUN_0205e40c
#define PlayerProfile_GetInstance       FUN_02086e3c
#define NetSync_SendWeaponSlot          FUN_0208d748
#define TextTable_GetEntry              FUN_02093c1c
#define ActorAction_DispatchMelee       FUN_020aaae0
#define ActorAction_DispatchTech        FUN_020aac88
#define BossTentacle_ResetSegment       FUN_020aae80
#define BossTentacle_SyncSegments       FUN_020ab554
#define UiScreen_SetupBgLayers          FUN_020af4a4
#define PlayerProfile_RefreshEquip      FUN_020b057c
#define ActorStatus_HasFlag             FUN_020b6d7c
#define ActorStatus_HasGroupB           FUN_020b6da4
#define ActorStatus_HasGroupC           FUN_020b6db0
#define SpriteMgr_SetRefreshFlag        FUN_020c212c
#define UiLabel_Configure               FUN_020c35d4
#define UiLabel_SetText                 FUN_020c3788
#define UiLabel_CalcTileSpan            FUN_020c38c8
#define UiLabel_SetVisible              FUN_020c38f0

/* ---- Batch 13C function bridges: Group 4 ---- */
#define StageLaserObj_Dtor              FUN_020a2bf4
#define StageLaserObj_Delete            FUN_020a2c38
#define StageLaserObj_CheckCondition    FUN_020a2c80
#define StagePulseGateObj_CheckCondition FUN_020a355c
#define StagePulseGateObj_Update        FUN_020a360c
#define StageAreaSwitchObj_SendEvent    FUN_020a41e4
#define VisualChatSlot_Init             FUN_020a4454
#define VisualChatPanel_Ctor            FUN_020a4478
#define PictoChatUi_DtorBase            FUN_020a4a78
#define PictoChatUi_Delete              FUN_020a4ac4
#define PictoChatUi_Dtor                FUN_020a4b18
#define PictoChatSys_ResetSession       FUN_020a4b64
#define PictoChatSys_SubmitDrawing      FUN_020a524c
#define PictoChatToolbar_SelectButton   FUN_020a5330
#define PictoChatCanvas_UploadTiles     FUN_020a5cdc
#define PictoChatBank_UploadPreviewTiles FUN_020a7170
#define PictoChatGallery_SelectSlot     FUN_020a73e8
#define ItemData_IsHighTierOrSpecial    FUN_020a7bd8
#define ItemData_GetElementCategory     FUN_020a8bb0
#define StatusBonusTable_Ctor           FUN_020a904c
#define PlayerEquip_CalcElementalRate   FUN_020a9278
#define PictoChatHistory_Ctor           FUN_020a9734

/* ---- External callee bridges: Group 4 ---- */
#define VecPool_AllocArray              FUN_0200c2dc
#define GxTex_UploadRegion              FUN_020205dc
#define StageAnim_SetState              FUN_02030808
#define StageSfx_PlayAtPos              FUN_02033658
#define StageAudio_IsMuted              FUN_02033704
#define PictoChatSlot_Clear             FUN_02080d10
#define PictoChatSlot_GetRowByte        FUN_02080d4c
#define ItemData_GetRarityScore         FUN_0208a094
#define PictoChatBuf_Init               FUN_020963b0
#define StageEffectObj_Tick             FUN_02099f50
#define StageLaserObj_ReleaseBeams      FUN_020a3218
#define VisualChatPanel_ResetLayout     FUN_020a452c
#define PictoChatUiSub_Dtor             FUN_020a4988
#define PictoChatToolbar_SelectItem     FUN_020a4c80
#define PictoChatToolbar_DeselectItem   FUN_020a4c9c
#define PictoChatUi_ClearResources      FUN_020a4fc8
#define PictoChatGallery_SetTabState    FUN_020a53a8
#define PictoChatSys_ClearCanvas        FUN_020a5978
#define PictoChatSys_ResetToolbar       FUN_020a65c8
#define PictoChatGallery_SelectIndex    FUN_020a73a0
#define PictoChatGallery_OnSlotReady    FUN_020a7478
#define PictoChatGallery_SetCallback    FUN_020a7490
#define PictoChatSys_NotifyUpdated      FUN_020a751c
#define ItemData_GetEquipCategory       FUN_020a7c64
#define PictoChatHistory_Push           FUN_020a97f8
#define PictoChatGallery_GetSlotPtr     FUN_020aff4c
#define UiBaseWindow_Dtor               FUN_020b9e28
#define SaveFile_LoadPictoSlot          FUN_020ba2d4
#define UiHeap_Free                     FUN_020ba940
#define SpriteMgr_GetInstance           FUN_020c1fc8
#define SpriteMgr_ReleaseSlot           FUN_020c2624
#define UiPanelBase_Ctor                FUN_020c2b50

/* ---- Batch 13C function bridges: Group 3 ---- */
#define AiCondition_ScanMatchingRule    FUN_0209c8c0
#define QuestMgr_AttachObserver         FUN_0209ccb4
#define QuestMgr_DetachObserver         FUN_0209ccc4
#define StageWarpGate_ExecuteTransition FUN_0209ccd4
#define StageWarpGate_BuildDestination  FUN_0209ce8c
#define StageDoorObj_Create             FUN_0209d09c
#define StageDoorObj_Dtor               FUN_0209d200
#define StageDoorObj_Delete             FUN_0209d248
#define StageDoorTrigger_MarkTriggered  FUN_0209d6e4
#define StageFenceObj_Create            FUN_0209d7b0
#define StageFenceObj_Dtor              FUN_0209d900
#define StageFenceObj_Delete            FUN_0209d934
#define StageFenceTrigger_UpdateBit     FUN_0209dbcc
#define VoiceBank_RequestClipAsync      FUN_0209e0f0
#define StringArchive_CopyEntry         FUN_0209e238
#define StageSwitchObj_Create           FUN_0209e40c
#define StageSwitchObj_Dtor             FUN_0209e704
#define StageSwitchObj_Delete           FUN_0209e788
#define StageSwitchObj_EvalCondition    FUN_0209e814
#define NpcNavGraph_CanInsertNode       FUN_0209efc8
#define NpcNavGraph_Ctor                FUN_0209f074
#define NpcFollowRing_UpdateGoal        FUN_0209f414
#define StageFloatIconObj_Ctor          FUN_0209f498
#define StageFloatIconObj_Update        FUN_0209f508
#define StageLockGateObj_Create         FUN_0209f5f4
#define StageLockGateObj_Dtor           FUN_0209f6fc
#define StageLockGateObj_Delete         FUN_0209f748
#define StageLockGateObj_CheckCondition FUN_0209f7b0
#define StageLockGateTrigger_MarkOpened FUN_0209f908
#define StageTimeDialObj_Ctor           FUN_0209f998
#define StageTimeDialObj_CalcTargetAngle FUN_0209fa44
#define StageBarrierObj_Ctor            FUN_0209facc
#define StageTrapGateObj_Create         FUN_0209fd38
#define StageTrapGateObj_Dtor           FUN_0209fe1c
#define StageTrapGateObj_Delete         FUN_0209fe60
#define StageWarpPadObj_Ctor            FUN_020a0044
#define StageWarpPadObj_TriggerWarp     FUN_020a0100
#define StageBeaconObj_Update           FUN_020a0474
#define StageGuideObj_Ctor              FUN_020a05b4
#define NpcDialogBank_ResolveLine       FUN_020a0c28

/* ---- External callee bridges: Group 3 ---- */
#define Mem_CopyBytes                   FUN_020014d4
#define StageObj_Ctor                   FUN_0203020c
#define StageObj_UpdateBase             FUN_0203041c
#define StageObj_ApplyPos               FUN_020304b8
#define StageObj_SetPos                 FUN_02030658
#define StageObj_SetYaw                 FUN_0203067c
#define StageObj_GetObjId               FUN_0203068c
#define StageAnim_BindTrack             FUN_020306e4
#define StageAnim_IsComplete            FUN_02030700
#define StageFlagTable_Lookup           FUN_02030a98
#define StageObj_ReadNetTag             FUN_02030da8
#define StageObj_GetFlagPtr             FUN_02030dd0
#define QuestMgr_GetTimeState           FUN_02031c88
#define QuestMgr_RequestRoute           FUN_02031e60
#define QuestMgr_SetPendingCoord        FUN_02031f10
#define QuestMgr_AddObserver            FUN_02031fc0
#define QuestMgr_RemoveObserver         FUN_02031fec
#define StageAudio_PlayEvent            FUN_02033400
#define StageAudio_CheckChannel         FUN_02033418
#define StageAudio_CheckCondition       FUN_02033430
#define LocalPlayer_ClearActionState    FUN_0203d1ec
#define StageBeaconFx_Update            FUN_0204492c
#define StageEffectHandle_Release       FUN_020472bc
#define StageTransition_SyncState       FUN_0204f3a4
#define StageSubObj_Init                FUN_02076574
#define StageSubObj_Dtor                FUN_020765f8
#define StageGuide_CalcPosFromId        FUN_02076c4c
#define WarpMgr_GetInstance             FUN_020780f4
#define WarpMgr_ActivateWarp            FUN_02078148
#define WarpMgr_ValidateDest            FUN_0207836c
#define QuestCoord_Set                  FUN_0207f40c
#define StageSeed_NextHash              FUN_020834c0
#define FieldRoute_IsActive             FUN_02084be8
#define FieldRoute_UsesOverride         FUN_02084bf8
#define FieldSession_ResetFlags         FUN_020852fc
#define LocalPlayer_GetActorId          FUN_0208546c
#define NetPlayer_FindBySlot            FUN_020856bc
#define MsgTableMgr_LookupEntry         FUN_0208efa8
#define MsgTableMgr_GetInstance         FUN_0208f068
#define SubHudMgr_GetInstance           FUN_02090c20
#define NetPlayer_SetActionState        FUN_020959f8
#define NpcFollowTask_QueryFallbackPos  FUN_02098ed0
#define AiCondition_EvalSubject         FUN_0209c7a4
#define AiCondition_CheckMask           FUN_0209c864
#define AiCondition_SelectTarget        FUN_0209c888
#define StageDoorObj_Ctor               FUN_0209d0b4
#define StageFenceObj_Ctor              FUN_0209d7c8
#define VoiceBank_OnAsyncReadDone       FUN_0209e164
#define StageSwitchObj_Ctor             FUN_0209e424
#define NpcNavNode_IsValid              FUN_0209ed38
#define NpcNavBranch_Reset              FUN_0209ede8
#define NpcNavGraph_GetNodeCount        FUN_0209ef64
#define NpcNavGraph_HasNode             FUN_0209ef80
#define StageLockGateObj_Ctor           FUN_0209f60c
#define StageTrapGateObj_Ctor           FUN_0209fd50
#define StageTrapGate_OnCleanup         FUN_0209ffbc
#define StageGuide_CalcPosFromPair      FUN_020a05a8
#define StageIcon_IsVisible             FUN_020b80f0
#define NetSync_SendStageEvent          FUN_020bce3c
#define Sound_PlaySfx                   FUN_020c193c

/* ---- Batch 13C function bridges: Group 2 ---- */
#define StageHitProxy_ReleaseAndNotify  FUN_0209a300
#define StageHitProxy_ActivateCollider  FUN_0209a33c
#define StageHitProxy_Ctor              FUN_0209a3d4
#define StageHitProxy_DtorBase          FUN_0209a414
#define StageHitProxy_Delete            FUN_0209a434
#define StageHitProxy_Dtor              FUN_0209a458
#define StageHitProxy_MapModeIndex      FUN_0209a4f4
#define LootDropMgr_Ctor                FUN_0209a81c
#define LootDropMgr_UpdateActive        FUN_0209a8dc
#define LootTable_RollEntry             FUN_0209ad88
#define LootTable_RollPackedRange       FUN_0209adfc
#define LootDropMgr_ResolveCategoryItem FUN_0209aea4
#define LootTable_FlattenCategoryIndex  FUN_0209af04
#define LootDropMgr_EnqueuePendingDrop  FUN_0209af64
#define LootDropMgr_FindPendingDrop     FUN_0209af98
#define LootDrop_MaterializeItem        FUN_0209afe0
#define LootDropMgr_ReleaseActiveTable  FUN_0209b0b8
#define StageContainerObj_Create        FUN_0209b0e8
#define StageContainerObj_Dtor          FUN_0209b224
#define StageContainerObj_Delete        FUN_0209b260
#define StageContainerState_Init        FUN_0209b680
#define StageContainerObj_InitRespawnTimer FUN_0209b8c4
#define StageContainerObj_ApplyAreaDamage FUN_0209baf0
#define StageRng_NextBounded            FUN_0209beac

/* ---- External callee bridges: Group 2 ---- */
#define StageObj_Dtor                   FUN_020303bc
#define StageAnim_Release               FUN_020306fc
#define StageObjTag_Copy                FUN_02030d5c
#define QuestMgr_GetInstance            FUN_02031a74
#define QuestMgr_GetDropRateBonus       FUN_020322c0
#define StageHitRegistry_Add            FUN_0203526c
#define StageHitRegistry_Remove         FUN_0203528c
#define StageHitRegistry_Find           FUN_020352a4
#define PlayerActor_CanTakeHit          FUN_0203bf3c
#define PlayerActor_ApplyDamageKind     FUN_0203d200
#define StageHitCollider_Attach         FUN_02044bd4
#define StageHitCollider_BuildShape     FUN_02044c84
#define StageHitProxyBase_Init          FUN_0206e760
#define ItemDesc_SetCountOrMeseta       FUN_02084a1c
#define PartySlot_GetKind               FUN_020855bc
#define StageEffectObj_Dtor             FUN_02099f10
#define StageEffectObj_IsSlotInRange    FUN_0209a3b4
#define StageHitTarget_FromEntry        FUN_0209a4b4
#define LootPendingEntry_Init           FUN_0209a80c
#define LootDropMgr_TickLoad            FUN_0209a908
#define LootDropMgr_TickReady           FUN_0209a920
#define LootRng_NextBounded             FUN_0209ad1c
#define LootDrop_MakeMesetaRange        FUN_0209ae8c
#define LootDropMgr_IsReady             FUN_0209aeec
#define StageContainerObj_Ctor          FUN_0209b100
#define StageRng_Roll                   FUN_0209bed0
#define ItemDesc_ApplyExtraMod          FUN_0209bf08
#define CollisionSys_GetInstance        FUN_020be450
#define CollisionSys_ReleaseHandle      FUN_020be4b4
#define CollisionSys_SetHandleMode      FUN_020be4f8
#define CollisionShape_SetMask          FUN_020c0484
#define CollisionShape_Init             FUN_020c0488

/* ---- Batch 13C function bridges: Group 1 ---- */
#define NpcPartyAi_CreateSingleton      FUN_02097b28
#define NpcPartyAi_DestroySingleton     FUN_02097b58
#define NpcPartyAi_Ctor                 FUN_02097b98
#define NpcPartyAi_Dtor                 FUN_02097c1c
#define NpcPartyAi_SetTacticMode        FUN_02097fd0
#define NpcPartyAi_DispatchMemberCmd    FUN_0209803c
#define NpcPartyAi_QuerySlotTarget      FUN_020980dc
#define NpcPartyAi_ResetActionCooldown  FUN_02098214
#define NpcPartyAi_HandleActorEvent     FUN_020982e8
#define NpcFollowCtrl_ComputeFlankTarget FUN_02098660
#define NpcFollowCtrl_ProjectRayStep    FUN_020986f0
#define NpcFollowCtrl_CheckReverseOffset FUN_0209875c
#define NpcNet_ReadBe32                 FUN_02098d84
#define NpcMoveCtrl_ApplyGoalVector     FUN_02098d9c
#define NpcTaskNode_Init                FUN_02098e04
#define VecFx32_ScaleInPlace            FUN_020991c0
#define NpcTaskWait_Tick                FUN_02099228
#define NpcPool_AllocAligned            FUN_0209945c
#define NpcTable_CopyPresetProfile      FUN_0209999c
#define NpcTable_FillPresetParams       FUN_020999ec
#define NpcTable_CopyWeaponEntry        FUN_02099c4c
#define NpcTable_BuildMagAppearance     FUN_02099c90
#define NpcTable_BuildActionSlot        FUN_02099cd0
#define NpcTable_GetGridCell            FUN_02099e14
#define StageEffectObj_Ctor             FUN_02099ec8

/* ---- External callee bridges: Group 1 ---- */
#define VecFx32_Sub                     FUN_02036348
#define VecFx32_Add                     FUN_0203647c
#define NpcMoveActor_SetTargetVec       FUN_02037ff0
#define ItemDesc_Reset                  FUN_0203955c
#define FieldActor_IsDownOrLocked       FUN_0203ae60
#define StageEffectBase_Ctor            FUN_02044b80
#define ItemDesc_CopyFromRaw            FUN_02045990
#define FX_Atan2Idx                     FUN_0205c9e4
#define ActorId_IsPlayer                FUN_02078188
#define ActorId_IsNpc                   FUN_02078198
#define VecFx32_ScaleFromPtr            FUN_02083d30
#define FieldActor_FindSpatial          FUN_0208555c
#define StageCurveSub_Init              FUN_020926d0
#define NpcBehaviorSlot_Dtor            FUN_02096d84
#define NpcBehaviorSlot_SetTactic       FUN_02097884
#define NpcAuxSub_Init                  FUN_02097b90
#define NpcPartyAi_ResolveTargetPos     FUN_02098110
#define NpcPartyAi_IssueActionCmd       FUN_0209825c
#define NpcPartyAi_ProcessNpcEvent      FUN_02098494
#define NpcActorSlot_GetFieldActor      FUN_0209854c
#define NpcMoveCtrl_GetMoveActor        FUN_02098558
#define NpcFollowCtrl_CalcRaySteps      FUN_02098574
#define NpcFollowCtrl_SubmitMoveGoal    FUN_020985c4
#define NpcMoveCtrl_OnGoalApplied       FUN_0209882c
#define NpcMoveCtrl_AdvanceWait         FUN_02098bc8
#define NpcActorSlot_Dtor               FUN_02098e00
#define NpcTaskWait_IsActive            FUN_02098f20
#define NpcDataTable_Get                FUN_02099444
#define NpcPool_FreeBlock               FUN_02099480
#define StageEffectObj_ResetTimers      FUN_02099f1c
#define NpcDataTable_GetActionCount     FUN_02099de0
#define NpcNavSub_Init                  FUN_0209c588
#define NpcSharedHandle_Init            FUN_0209ec60
#define NpcSharedHandle_Release         FUN_0209ec8c
#define MagDesc_InitFromStyle           FUN_020a7800
#define ActorCmd_NotifyPlayer           FUN_020b7c20
#define ActorCmd_FindNpcEntry           FUN_020b7c38
#define ActorCmd_SendMemberMsg          FUN_020b7c7c
#define VecFx32_RotateYaw               FUN_020bbfbc
#define Heap_AllocAligned               FUN_020c13c8
#define NpcName_CopyRaw                 FUN_020c44e4

/* ---- Batch 13C function prototypes: Group 1 ---- */
extern s32              FUN_02097b28(NpcPartyAiMgr **out_mgr);
extern s32              FUN_02097b58(NpcPartyAiMgr **mgr_slot);
extern NpcPartyAiMgr   *FUN_02097b98(NpcPartyAiMgr *mgr);
extern NpcPartyAiMgr   *FUN_02097c1c(NpcPartyAiMgr *mgr);
extern void             FUN_02097fd0(NpcPartyAiMgr *mgr, s32 tactic_mode);
extern s32              FUN_0209803c(NpcPartyAiMgr *mgr, s32 slot_idx, u32 cmd_id, void *payload);
extern s32              FUN_020980dc(NpcPartyAiMgr *mgr, s32 slot_idx, void *out_pos);
extern void             FUN_02098214(NpcPartyAiMgr *mgr, s32 member_idx, s32 action_idx);
extern void             FUN_020982e8(void *mgr, s32 actor_id, s32 event_mode);
extern void             FUN_02098660(NpcFollowCtrl *ctrl, s32 param_a, s32 param_b, VecFx32 *target_pos, VecFx32 *heading_vec, VecFx32 *flank_offset, s32 move_mode);
extern s32              FUN_020986f0(NpcFollowCtrl *ctrl, VecFx32 *out_delta, s32 *out_steps, VecFx32 *origin_pos, VecFx32 *ray_dir);
extern s32              FUN_0209875c(NpcFollowCtrl *ctrl, VecFx32 *unused_out, s32 *step_dist, VecFx32 *origin_pos, VecFx32 *ray_dir);
extern u32              FUN_02098d84(const u8 *bytes);
extern void             FUN_02098d9c(void *move_ctrl, const void *goal_vec);
extern NpcTaskNode     *FUN_02098e04(NpcTaskNode *node, u32 task_id, u32 owner_ref);
extern VecFx32         *FUN_020991c0(VecFx32 *vec, const s32 *scale_ptr);
extern void             FUN_02099228(NpcTaskWait *wait_task);
extern void            *FUN_0209945c(u32 byte_len, s32 align);
extern s32              FUN_0209999c(NpcDataTable *table, NpcPresetProfileOut *out_profile, s32 preset_idx);
extern s32              FUN_020999ec(NpcDataTable *table, NpcPresetParamsOut *out_params, s32 preset_idx);
extern s32              FUN_02099c4c(NpcDataTable *table, void *out_item, s32 preset_idx, u32 slot_idx);
extern s32              FUN_02099c90(NpcDataTable *table, NpcMagDesc *out_mag, s32 preset_idx);
extern s32              FUN_02099cd0(NpcDataTable *table, NpcActionSlotOut *out_slot, s32 preset_idx, s32 action_idx);
extern NpcGridCell     *FUN_02099e14(NpcDataTable *table, s32 col_idx, s32 row_idx);
extern StageEffectObj  *FUN_02099ec8(StageEffectObj *obj, const void *init_vec, s32 init_mode);

/* ---- External callee prototypes: Group 1 ---- */
extern void             FUN_02036348(VecFx32 *out_vec, const VecFx32 *lhs, const VecFx32 *rhs);
extern void             FUN_0203647c(VecFx32 *out_vec, const VecFx32 *lhs, const VecFx32 *rhs);
extern void             FUN_02037ff0(NpcMoveActor *move_actor, const void *goal_vec);
extern void             FUN_0203955c(void *item_desc);
extern s32              FUN_0203ae60(void *actor);
extern void             FUN_02044b80(void *obj, const void *init_vec, s32 init_mode);
extern void             FUN_02045990(void *dst_item, const void *raw_desc);
extern s32              FUN_0205c9e4(s32 x, s32 z);
extern s32              FUN_02078188(s32 actor_id);
extern s32              FUN_02078198(s32 actor_id);
extern void             FUN_02083d30(VecFx32 *out_vec, const s32 *scale_ptr, const VecFx32 *dir_vec);
extern FieldActorSpatial *FUN_0208555c(s32 actor_id);
extern void             FUN_020926d0(void *curve_sub, const void *origin_vec, s32 arg_a, s32 arg_b, s32 arg_c, s32 arg_d);
extern void             FUN_02096d84(void *behavior_slot);
extern void             FUN_02097884(void *behavior_slot, s32 tactic_mode, s32 reset_flag);
extern void             FUN_02097b90(void *aux_sub);
extern s32              FUN_02098110(NpcPartyAiMgr *mgr, s32 slot_idx, u32 target_id, void *out_pos);
extern void             FUN_0209825c(NpcPartyAiMgr *mgr, s32 slot_idx, s32 cmd_id, s32 arg);
extern void             FUN_02098494(void *mgr, void *npc_entry, s32 event_mode);
extern void            *FUN_0209854c(NpcActorSlot *actor_slot);
extern NpcMoveActor    *FUN_02098558(void *move_ctrl);
extern s32              FUN_02098574(NpcFollowCtrl *ctrl, const VecFx32 *origin_pos, const VecFx32 *ray_dir);
extern void             FUN_020985c4(NpcFollowCtrl *ctrl, s32 param_a, s32 param_b, const VecFx32 *goal_pos, const VecFx32 *heading_vec, s32 move_mode);
extern void             FUN_0209882c(void *move_ctrl);
extern void             FUN_02098bc8(void *move_ctrl);
extern void             FUN_02098e00(NpcActorSlot *actor_slot);
extern s32              FUN_02098f20(NpcTaskWait *wait_task);
extern NpcDataTable    *FUN_02099444(void);
extern void             FUN_02099480(void *mem_block);
extern void             FUN_02099f1c(StageEffectObj *obj);
extern s32              FUN_02099de0(NpcDataTable *table, s32 member_idx);
extern void             FUN_0209c588(void *nav_sub);
extern void             FUN_0209ec60(void **handle_slot);
extern void             FUN_0209ec8c(void **handle_slot);
extern s32              FUN_020a7800(NpcMagDesc *out_mag, s32 style_a, s32 style_b);
extern void             FUN_020b7c20(s32 actor_id);
extern void            *FUN_020b7c38(s32 actor_id);
extern s32              FUN_020b7c7c(u32 actor_id, u32 cmd_id, void *payload);
extern void             FUN_020bbfbc(VecFx32 *vec, s32 yaw_angle);
extern void            *FUN_020c13c8(void *heap, u32 byte_len, s32 align);
extern void             FUN_020c44e4(void *dst_name, const void *src_name);

/* ---- Inline deletion helpers: Group 1 ---- */
static inline void NpcPartyAi_DeletePtr(NpcPartyAiMgr *mgr)
{
    if (mgr) {
        NpcPartyAi_Dtor(mgr);
        psz_delete(mgr);
    }
}

static inline void NpcActorSlot_DeletePtr(NpcActorSlot *slot)
{
    if (slot) {
        NpcActorSlot_Dtor(slot);
        psz_delete(slot);
    }
}

static inline void NpcBehaviorSlot_DeletePtr(void *slot)
{
    if (slot) {
        NpcBehaviorSlot_Dtor(slot);
        psz_delete(slot);
    }
}

/* ---- Batch 13C function prototypes: Group 2 ---- */
extern void             FUN_0209a300(StageHitCollider *collider);
extern void             FUN_0209a33c(StageHitCollider *collider, s32 opt_param);
extern StageHitProxy   *FUN_0209a3d4(StageHitProxy *proxy, u32 proxy_id);
extern StageHitProxy   *FUN_0209a414(StageHitProxy *proxy);
extern StageHitProxy   *FUN_0209a434(StageHitProxy *proxy);
extern StageHitProxy   *FUN_0209a458(StageHitProxy *proxy);
extern s32              FUN_0209a4f4(void *proxy, s32 hit_mode);
extern LootDropMgr     *FUN_0209a81c(LootDropMgr *mgr);
extern void             FUN_0209a8dc(void);
extern s32              FUN_0209ad88(LootDropTable *table, s32 slot_idx, void *out_item);
extern s32              FUN_0209adfc(LootDropTable *table, s32 packed_id, void *out_item);
extern s32              FUN_0209aea4(s32 cat_idx, s32 item_idx, void *out_item);
extern s32              FUN_0209af04(LootDropMgr *mgr, s32 cat_idx, s32 item_idx);
extern void             FUN_0209af64(u32 drop_id, u32 drop_tag);
extern s32              FUN_0209af98(s32 drop_id, void *out_item);
extern void             FUN_0209afe0(const LootRawDesc *raw_desc, LootItemOut *out_item, s32 extra_mod);
extern void             FUN_0209b0b8(LootDropMgr *mgr);
extern StageContainerObj *FUN_0209b0e8(void *spawn_desc);
extern StageContainerObj *FUN_0209b224(StageContainerObj *obj);
extern StageContainerObj *FUN_0209b260(StageContainerObj *obj);
extern StageContainerSubState *FUN_0209b680(StageContainerSubState *sub_state, void *tag_desc, s32 mode_param);
extern void             FUN_0209b8c4(StageContainerObj *obj);
extern void             FUN_0209baf0(StageContainerObj *obj);
extern u32              FUN_0209beac(u32 upper_bound);

/* ---- External callee prototypes: Group 2 ---- */
extern void             FUN_020303bc(void *obj);
extern void             FUN_020306fc(void *anim_slot);
extern void             FUN_02030d5c(void *dst_tag, void *src_desc);
extern void            *FUN_02031a74(void);
extern s32              FUN_020322c0(void *quest_mgr);
extern void             FUN_0203526c(void *registry, u32 proxy_id, void *proxy);
extern void             FUN_0203528c(void *registry, u32 proxy_id);
extern void            *FUN_020352a4(void *registry, s32 proxy_id);
extern s32              FUN_0203bf3c(void *actor);
extern void             FUN_0203d200(void *actor, s32 dmg_type);
extern s32              FUN_02044bd4(StageHitCollider *collider, void *shape, StageHitDesc12 *desc, StageHitOpt8 *opt);
extern s32              FUN_02044c84(void *out_bounds, void *pos_a, void *pos_b, u16 radius_or_yaw);
extern void             FUN_0206e760(void *proxy);
extern void             FUN_02084a1c(void *out_item, s32 amount);
extern s32              FUN_020855bc(s32 slot_idx);
extern void             FUN_02099f10(void *effect_sub);
extern s32              FUN_0209a3b4(void *effect_sub, s32 slot_idx);
extern StageHitTarget  *FUN_0209a4b4(void *entry);
extern void             FUN_0209a80c(LootPendingEntry *entry);
extern void             FUN_0209a908(LootDropMgr *mgr);
extern void             FUN_0209a920(LootDropMgr *mgr);
extern u32              FUN_0209ad1c(u32 upper_bound);
extern void             FUN_0209ae8c(void *out_item, s32 min_val, s32 max_val);
extern s32              FUN_0209aeec(void);
extern StageContainerObj *FUN_0209b100(StageContainerObj *obj, void *spawn_desc);
extern u32              FUN_0209bed0(void *rng, u32 upper_bound);
extern void             FUN_0209bf08(void *out_item, s32 extra_mod);
extern void            *FUN_020be450(void);
extern void             FUN_020be4b4(void *coll_sys, s32 handle);
extern void             FUN_020be4f8(void *coll_sys, s32 handle, s32 mode);
extern void             FUN_020c0484(void *shape, s32 mask);
extern void             FUN_020c0488(void *shape);

static inline void LootActiveTable_DeletePtr(LootActiveTable *table)
{
    if (table)
        table->vtable->destroy(table);
}

/* ---- Batch 13C function prototypes: Group 3 ---- */
extern s32              FUN_0209c8c0(void *ai_ctx, s32 *out_target_id, s32 subject_arg, s32 filter_arg, s32 rule_count, AiConditionRule *rules, s16 *last_ticks, s16 cur_tick, s32 mask_bits, s32 mode_arg);
extern void             FUN_0209ccb4(void *observer_node, u32 unused_arg);
extern void             FUN_0209ccc4(void *observer_node, u32 unused_arg);
extern void             FUN_0209ccd4(StageWarpGate *gate);
extern void             FUN_0209ce8c(WarpDestDesc *out_dest, const WarpDestDesc *src_dest, s32 override_mode);
extern StageDoorObj    *FUN_0209d09c(void *spawn_desc);
extern StageDoorObj    *FUN_0209d200(StageDoorObj *door);
extern StageDoorObj    *FUN_0209d248(StageDoorObj *door);
extern void             FUN_0209d6e4(StageTriggerEvt *evt);
extern StageFenceObj   *FUN_0209d7b0(void *spawn_desc);
extern StageFenceObj   *FUN_0209d900(StageFenceObj *fence);
extern StageFenceObj   *FUN_0209d934(StageFenceObj *fence);
extern void             FUN_0209dbcc(StageTriggerEvt *evt);
extern void            *FUN_0209e0f0(VoiceBankPlayer *player, s32 group_idx, s32 clip_idx);
extern s32              FUN_0209e238(StringArchive *arc, char *out_buf, s32 buf_cap, u32 group_idx, s32 entry_idx);
extern StageSwitchObj  *FUN_0209e40c(void *spawn_desc);
extern StageSwitchObj  *FUN_0209e704(StageSwitchObj *sw);
extern StageSwitchObj  *FUN_0209e788(StageSwitchObj *sw);
extern s32              FUN_0209e814(StageSwitchObj *sw, s32 cond_mode);
extern s32              FUN_0209efc8(NpcNavGraph *graph, s16 *node_key);
extern NpcNavGraph     *FUN_0209f074(NpcNavGraph *graph);
extern void             FUN_0209f414(NpcFollowTask *task);
extern StageFloatIconObj *FUN_0209f498(StageFloatIconObj *icon, void *spawn_desc);
extern void             FUN_0209f508(StageFloatIconObj *icon);
extern StageLockGateObj *FUN_0209f5f4(void *spawn_desc);
extern StageLockGateObj *FUN_0209f6fc(StageLockGateObj *gate);
extern StageLockGateObj *FUN_0209f748(StageLockGateObj *gate);
extern s32              FUN_0209f7b0(StageLockGateObj *gate, s32 cond_mode);
extern void             FUN_0209f908(StageTriggerEvt *evt);
extern StageTimeDialObj *FUN_0209f998(StageTimeDialObj *dial, void *spawn_desc);
extern u32              FUN_0209fa44(StageTimeDialObj *dial);
extern StageBarrierObj *FUN_0209facc(StageBarrierObj *barrier, void *spawn_desc);
extern StageTrapGateObj *FUN_0209fd38(void *spawn_desc);
extern StageTrapGateObj *FUN_0209fe1c(StageTrapGateObj *gate);
extern StageTrapGateObj *FUN_0209fe60(StageTrapGateObj *gate);
extern StageWarpPadObj *FUN_020a0044(StageWarpPadObj *pad, void *spawn_desc);
extern void             FUN_020a0100(StageWarpPadObj *pad);
extern void             FUN_020a0474(StageBeaconObj *beacon);
extern StageGuideObj   *FUN_020a05b4(StageGuideObj *guide, void *spawn_desc);
extern void            *FUN_020a0c28(NpcDialogBank *bank, s32 line_idx, s32 *out_chosen);

/* ---- External callee prototypes: Group 3 ---- */
extern void             FUN_020014d4(void *dst, const void *src, s32 byte_len);
extern void             FUN_0203020c(void *obj, void *spawn_desc, s32 obj_type);
extern void             FUN_0203041c(void *obj);
extern void             FUN_020304b8(void *obj, const VecFx32 *pos);
extern void             FUN_02030658(void *obj, const VecFx32 *pos);
extern void             FUN_0203067c(void *obj, u16 yaw);
extern s32              FUN_0203068c(void *obj);
extern void             FUN_020306e4(void *anim_slot, void *track_desc, s32 arg_a, s32 arg_b);
extern s32              FUN_02030700(void *anim_slot);
extern u8              *FUN_02030a98(void *flag_table, u32 *tag_id);
extern void             FUN_02030da8(void *out_tag, void *obj);
extern u8              *FUN_02030dd0(void *obj);
extern QuestTimeState  *FUN_02031c88(void *quest_mgr);
extern void             FUN_02031e60(void *quest_mgr, s32 route_id, s32 arg_a, s32 use_fade, s32 arg_b);
extern void             FUN_02031f10(void *quest_mgr, void *coord);
extern void             FUN_02031fc0(void *quest_mgr, void *observer_node);
extern void             FUN_02031fec(void *quest_mgr, void *observer_node);
extern void             FUN_02033400(void *audio_ctrl, s32 event_id);
extern s32              FUN_02033418(void *audio_ctrl, s32 group_id, s32 level_id);
extern s32              FUN_02033430(void *audio_ctrl, s32 group_id, s32 level_id, s32 key_id);
extern void             FUN_0203d1ec(void *actor);
extern void             FUN_0204492c(void *effect_sub);
extern void             FUN_020472bc(void *effect_handle);
extern void             FUN_0204f3a4(void);
extern void             FUN_02076574(void *sub_obj, s32 obj_id, s32 coll_mode);
extern void             FUN_020765f8(void *sub_obj);
extern void             FUN_02076c4c(VecFx32 *out_pos, s32 point_id);
extern void            *FUN_020780f4(void);
extern void             FUN_02078148(void *warp_mgr, u16 warp_id, s32 active);
extern s32              FUN_0207836c(WarpDestDesc *dest);
extern void             FUN_0207f40c(void *coord, s32 area_type, s32 stage_idx, s32 room_idx);
extern s32              FUN_020834c0(s32 seed);
extern s32              FUN_02084be8(void *route_cfg);
extern s32              FUN_02084bf8(void *route_cfg);
extern void             FUN_020852fc(void);
extern s32              FUN_0208546c(void);
extern void            *FUN_020856bc(s32 slot_idx);
extern void            *FUN_0208efa8(void *msg_mgr, s32 bank_slot, s32 group_id, s32 entry_id);
extern void            *FUN_0208f068(void);
extern SubHudSwitchState *FUN_02090c20(void);
extern void             FUN_020959f8(void *actor, s32 action_state);
extern s32              FUN_02098ed0(NpcFollowTask *task, VecFx32 *out_pos);
extern s32              FUN_0209c7a4(void *ai_ctx, s32 subject_arg, AiConditionRule *rule);
extern s32              FUN_0209c864(void *ai_ctx, s32 mode_arg, AiConditionRule *rule);
extern s32              FUN_0209c888(void *ai_ctx, s32 eval_val, s32 filter_arg, AiConditionRule *rule);
extern StageDoorObj    *FUN_0209d0b4(StageDoorObj *door, void *spawn_desc);
extern StageFenceObj   *FUN_0209d7c8(StageFenceObj *fence, void *spawn_desc);
extern void             FUN_0209e164(void *arg);
extern StageSwitchObj  *FUN_0209e424(StageSwitchObj *sw, void *spawn_desc);
extern s32              FUN_0209ed38(s16 *node_key);
extern void             FUN_0209ede8(NpcNavBranch *branch);
extern u32              FUN_0209ef64(NpcNavGraph *graph);
extern s32              FUN_0209ef80(NpcNavGraph *graph, s16 *node_key);
extern StageLockGateObj *FUN_0209f60c(StageLockGateObj *gate, void *spawn_desc);
extern StageTrapGateObj *FUN_0209fd50(StageTrapGateObj *gate, void *spawn_desc);
extern void             FUN_0209ffbc(void);
extern void             FUN_020a05a8(VecFx32 *out_pos, s32 arg_a, s32 arg_b);
extern s32              FUN_020b80f0(s32 icon_kind);
extern void             FUN_020bce3c(void *pkt_body);
extern void             FUN_020c193c(s32 bank, s32 sfx_id, s32 arg_a, s32 arg_b, s32 pan);

static inline void VoiceBank_ReadZarcAsync(void *zarc, s32 entry_idx, void *out_buf, void (*on_done)(void *))
{
    ZARC_ReadEntryAsync(zarc, (u32)entry_idx, out_buf, (u32)on_done);
}

static inline s32 StageFlag_TestBit0(const u8 *flag_ptr)
{
    return (*flag_ptr & 1) ? 1 : 0;
}

/* ---- Batch 13C function prototypes: Group 4 ---- */
extern StageLaserObj       *FUN_020a2bf4(StageLaserObj *laser);
extern StageLaserObj       *FUN_020a2c38(StageLaserObj *laser);
extern s32                  FUN_020a2c80(StageLaserObj *laser, s32 cond_mode);
extern s32                  FUN_020a355c(StagePulseGateObj *gate, s32 cond_mode);
extern void                 FUN_020a360c(StagePulseGateObj *gate);
extern void                 FUN_020a41e4(StageAreaSwitchObj *sw, s32 trigger_mode);
extern VisualChatSlot      *FUN_020a4454(VisualChatSlot *slot);
extern VisualChatPanel     *FUN_020a4478(VisualChatPanel *panel);
extern PictoChatUi         *FUN_020a4a78(PictoChatUi *ui);
extern PictoChatUi         *FUN_020a4ac4(PictoChatUi *ui);
extern PictoChatUi         *FUN_020a4b18(PictoChatUi *ui);
extern void                 FUN_020a4b64(void);
extern void                 FUN_020a524c(const void *pixel_src, s32 tag_a, s32 tag_b);
extern void                 FUN_020a5330(PictoChatToolbar *toolbar, s32 btn_idx);
extern void                 FUN_020a5cdc(PictoChatCanvas *canvas);
extern void                 FUN_020a7170(void *unused_ctx, void *source_img, s32 vram_bank, u32 *tile_buf);
extern void                 FUN_020a73e8(PictoChatGalleryUi *gallery, s32 slot_delta);
extern s32                  FUN_020a7bd8(const ItemRecord12 *item);
extern s32                  FUN_020a8bb0(const ItemRecord12 *item);
extern StatusBonusTable    *FUN_020a904c(StatusBonusTable *table);
extern s32                  FUN_020a9278(s32 rate_mode);
extern PictoChatHistory    *FUN_020a9734(PictoChatHistory *hist, s32 max_entries);

/* ---- External callee prototypes: Group 4 ---- */
extern void                *FUN_0200c2dc(s32 count, s32 stride, s32 arg, void (*ctor)(void *), void (*dtor)(void *));
extern s32                  FUN_020205dc(s32 mode, s32 vram_off, void *src_buf, s32 byte_len);
extern void                 FUN_02030808(void *anim_slot, s32 state_a, s32 state_b);
extern void                 FUN_02033658(s32 group_id, s32 sfx_id, const VecFx32 *pos);
extern s32                  FUN_02033704(void);
extern void                 FUN_02080d10(void *slot_entry);
extern u8                  *FUN_02080d4c(void *source_img, s32 x_px, s32 y_px);
extern s32                  FUN_0208a094(const void *item);
extern void                 FUN_020963b0(void *buf);
extern void                 FUN_02099f50(void *effect_sub);
extern void                 FUN_020a3218(StageLaserObj *laser);
extern void                 FUN_020a452c(VisualChatPanel *panel);
extern void                 FUN_020a4988(void *sub_ui);
extern void                 FUN_020a4c80(PictoChatToolbar *toolbar, PictoChatBtnRec *rec, u16 *item_state);
extern void                 FUN_020a4c9c(PictoChatToolbar *toolbar, PictoChatBtnRec *rec, u16 *item_state);
extern void                 FUN_020a4fc8(PictoChatUi *ui);
extern void                 FUN_020a53a8(PictoChatGalleryUi *gallery, s32 tab_state);
extern void                 FUN_020a5978(void);
extern void                 FUN_020a65c8(void);
extern void                 FUN_020a73a0(PictoChatGalleryUi *gallery, s32 sel_idx);
extern void                 FUN_020a7478(void);
extern void                 FUN_020a7490(PictoChatGalleryUi *gallery, void (*callback)(void));
extern void                 FUN_020a751c(void);
extern s32                  FUN_020a7c64(s32 item_subtype);
extern void                 FUN_020a97f8(void *hist_mgr, void *drawing_buf);
extern PictoChatSlotEntry  *FUN_020aff4c(PictoChatGalleryBank *bank, s32 slot_idx);
extern void                 FUN_020b9e28(void *ui);
extern void                 FUN_020ba2d4(const char *path, void *dst_entry);
extern void                 FUN_020ba940(void *ptr);
extern void                *FUN_020c1fc8(void);
extern void                 FUN_020c2624(void *sprite_mgr, s32 *slot_ptr);
extern void                 FUN_020c2b50(void *panel);

/* ---- Batch 13C function prototypes: Group 5 ---- */
extern void                 FUN_020aaa4c(ActorStatusSource *src, ActorActionPacket *pkt, s32 extra_arg);
extern void                 FUN_020aad48(BossTentacleObj *boss);
extern s32                  FUN_020ac06c(EnemyOrbitObj *orbit, const VecFx32 *center_pos, s32 base_angle, s32 angle_delta, u16 *out_yaw);
extern void                 FUN_020ac6fc(PlayerEquipActor *actor);
extern s32                  FUN_020ae50c(u16 *out_chars, u32 width_digits, s32 value, u16 pad_char);
extern u32                  FUN_020ae5d8(s32 item_id, s32 item_kind, s32 alt_flag);
extern void                 FUN_020aec44(UiLabelPool *pool, void *label_ctrl, s32 pos_x, s32 pos_y, s32 width, s32 height);
extern void                 FUN_020af4d0(UiHeaderBanner *banner);
extern void                 FUN_020af55c(UiScreenBufferMgr *mgr);

/* ---- External callee prototypes: Group 5 ---- */
extern s32                  FUN_02034b8c(const VecFx32 *point, s32 mask);
extern void                 FUN_0203a6f8(PlayerEquipActor *actor, void *weapon_slot);
extern s32                  FUN_0203b6c4(PlayerEquipActor *actor);
extern void                 FUN_0204f0c4(s32 actor_id, void *weapon_slot, s32 mode);
extern s32                  FUN_020526c8(void *sub_ctrl, s32 radius, s32 yaw, s32 arc, s32 active, s32 seg_idx);
extern void                *FUN_0205e1dc(void);
extern void                *FUN_0205e40c(void);
extern void                *FUN_02086e3c(void);
extern void                 FUN_0208d748(void *net_sync_sub, s32 actor_id, void *weapon_slot);
extern u32                  FUN_02093c1c(s32 bank_idx, u32 table_id, u32 entry_idx);
extern void                 FUN_020aaae0(ActorStatusSource *src, ActorActionPacket *pkt, s32 extra_arg);
extern void                 FUN_020aac88(ActorStatusSource *src, ActorActionPacket *pkt, s32 extra_arg);
extern void                 FUN_020aae80(BossTentacleObj *boss, s32 side_idx, s32 seg_idx);
extern void                 FUN_020ab554(BossTentacleObj *boss);
extern void                 FUN_020af4a4(s32 a, s32 b, s32 c, s32 d, s32 e);
extern void                 FUN_020b057c(void *profile);
extern s32                  FUN_020b6d7c(void *status_sub, s32 bit_idx);
extern s32                  FUN_020b6da4(void *status_sub);
extern s32                  FUN_020b6db0(void *status_sub);
extern void                 FUN_020c212c(void *sprite_mgr, s32 flag);
extern void                 FUN_020c35d4(void *label_ctrl, void *desc);
extern void                 FUN_020c3788(void *label_ctrl, void *text_ptr, s32 pos_x, s32 pos_y, s32 align);
extern s32                  FUN_020c38c8(void *label_ctrl, s32 size_val, s32 pos_val);
extern void                 FUN_020c38f0(void *label_ctrl, s32 visible);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_UI_V5_H */
