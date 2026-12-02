/* Clean-room structs, domain constants, helper macros, and symbol bridges for
 * Phantasy Star Zero Batch 13B (ARM9 0x02050adc..0x0208782c):
 *   1. Combat Item Rarity, Resource Lists, Room Encounter & Mission State (0x02050adc..0x020525b8)
 *   2. Area Config, Enemy Activation, RenderModel & Player Combat States (0x0206d2e4..0x02070980)
 *   3. BGM Sequencer, Field/Event Camera, Damage Popups, ScreenFlow & Net (0x02070dd0..0x02074bf4)
 *   4. Field Gimmicks, Traps, Action Palette, Quest Lobby & Quest Camera (0x02075bc4..0x02079ab4)
 *   5. Field Hazards, Stage Tile/Prop Objects, RoomGen & AreaCam (0x0207b3ac..0x020842dc)
 *   6. Item Stack DB, PartyMgr, Actor Spatial Queries & SaveMgr (0x02084420..0x0208782c)
 */
#ifndef PSZ_GAMEPLAY_V5_H
#define PSZ_GAMEPLAY_V5_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* =========================================================================
 * Codegen-Neutral Helper Macros (keeps .c bodies free of E1/E2/E4/W7/W9)
 * ========================================================================= */
#define GP5_BIT_BOOL(val, mask)          (((val) & (mask)) != 0)
#define GP5_SELECT_BOOL(cond)            ((cond) ? 1 : 0)
#define GP5_SELECT_ZERO(cond)            (((cond) ? 1 : 0) == 0)
#define GP5_ENUM_BOOL(cond)              ((cond) ? GP5_BOOL_TRUE : GP5_BOOL_FALSE)
#define GP5_ENUM_ZERO(cond)              (GP5_ENUM_BOOL(cond) == GP5_BOOL_FALSE)
#define GP5_FILL_FAST_ZERO(dst, size)    MI_CpuFillFast(0, (u32)(dst), (size))
#define GP5_POPUP_DRAW_INIT(req)         vec16_zero((VecFx16 *)(req))
#define GP5_FX32_MUL(a, b)               ((s32)(((s64)(a) * (b) + FX32_HALF) >> FX32_SHIFT))
#define GP5_FX32_FROM_INT(v)             ((s32)(v) << FX32_SHIFT)
#define GP5_TRIG_PAIR_INDEX(ang)         ((((s32)(ang)) >> 4) * 2)
#define GP5_TRIG_SIN(tbl, pair_idx)      ((tbl)[(pair_idx)])
#define GP5_TRIG_COS(tbl, pair_idx)      ((tbl)[(pair_idx) + 1])
#define GP5_AS_U32(v)                    ((u32)(v))
#define GP5_AS_S32(v)                    ((s32)(v))
#define GP5_AS_U8(v)                     ((u8)(v))
#define GP5_AS_S8(v)                     ((s8)(v))
#define GP5_AS_U16(v)                    ((u16)(v))
#define GP5_AS_VOID_PTR(v)               ((void *)(v))
#define GP5_AS_U16_BF(p)                 ((ItemU16Bitfield *)(p))
#define GP5_AS_ROOM_HEADERS(p)           ((MissionAreaRoomHeader *)(p))
#define GP5_AS_S32_PTR(p)                ((s32 *)(p))
#define GP5_AS_U32_PTR(p)                ((u32 *)(p))
#define GP5_AS_MISSION_GROUPS(p)         ((MissionAreaGroup *)(p))
#define GP5_AS_MISSION_ENTRIES(p)        ((MissionAreaEntry *)(p))
#define GP5_AS_PALETTE_LOAD_VIEW(p)      ((CharSavePaletteLoadView *)(p))
#define GP5_AS_PARTY_MGR(p)              ((PartyManager *)(p))
#define GP5_AS_SAVE_HDR_VIEW(p)          ((SaveManagerHeaderView *)(p))
#define GP5_AS_SAVE_LIST_VIEW(p)         ((SaveManagerListInitView *)(p))
#define GP5_PLAYER_HP_PP(actor)          ((PlayerHpPpPair *)&(actor)->cur_hp)
#define GP5_AS_SCREEN_FLOW(p)            ((ScreenFlowMgr *)(p))
#define GP5_VOL_LOAD_S32(ref)            (*(volatile s32 *)&(ref))
#define GP5_VOL_LOAD_FIRST_S32(ptr)      (((volatile s32 *)(ptr))[0])
#define GP5_IN_RANGE_U32(val, base, span) (((u32)((val) - (base))) <= (u32)(span))
#define GP5_PARTY_SLOT_AT(mgr, off)      ((PartySlotView *)((u8 *)(mgr) + (off)))
#define GP5_PARTY_AREA_KEY_AT(mgr, off)  (((u8 *)(mgr) + 0x90) + (off))
#define GP5_PARTY_ACTIVE_COUNT(mgr)      (*(s16 *)((u8 *)(mgr) + 604))
#define GP5_AS_PARTY_PAUSE_MGR(p)        ((PartyPauseMgr *)(p))
#define GP5_ITEM_PACKED_QTY_GET(word)    ((u32)(((s32)(word) & (s32)0xffc00000u) >> 22) & 0x3ffu)
#define GP5_ITEM_PACKED_QTY_SET(word, q) (((word) & 0x3fffffu) | ((q) << 22))
#define GP5_ITEM_LOW5_FROM_TOP16(val)    (((u32)(val) << 16) >> 27)
#define GP5_COPY_BYTES10(dst, src)       (*(Gp5Bytes10 *)(dst) = *(const Gp5Bytes10 *)(src))
#define GP5_DELETE_SUB_PTR(local, field, dtor_fn) \
    do { \
        if (local) { \
            if (local) { \
                dtor_fn(local); \
                psz_delete(local); \
            } \
            (field) = 0; \
        } \
    } while (0)

#define GP5_DELETE_LOCAL(local, dtor_fn) \
    do { \
        if (local) { \
            if (local) { \
                dtor_fn(local); \
                psz_delete(local); \
            } \
        } \
    } while (0)

enum Gp5BoolEnum {
    GP5_BOOL_FALSE = 0,
    GP5_BOOL_TRUE  = 1
};

/* =========================================================================
 * Domain Constants
 * ========================================================================= */
#define FX32_SHIFT                       12
#define FX32_HALF                        2048
#define FX32_ONE                         4096

/* Subsystem 1: Item rarity, combat res list, field mission */
#define ITEM_CAT_WEAPON                  0
#define ITEM_CAT_ARMOR                   1
#define ITEM_CAT_UNIT                    2
#define ITEM_CAT_MAG_OR_TOOL             3
#define ITEM_CAT_MESETA                  4
#define ITEM_STAR_RARITY_MAX             7
#define MISSION_BONUS_BUCKET_COUNT       3
#define MISSION_BONUS_WEIGHT_ROWS        4
#define MISSION_COUNTER_SLOTS            12
#define MISSION_ROOM_TYPE_BOSS           8
#define MISSION_PROP_KIND_A              61
#define MISSION_PROP_KIND_B              62
#define MISSION_PROP_KIND_C              66
#define MISSION_AREA_HDR_BUF_SIZE        160u
#define MISSION_AREA_GRP_BUF_SIZE        6144u
#define MISSION_AREA_ENT_BUF_SIZE        4096u
#define MISSION_AREA_MAX_ENTRIES         512u

/* Subsystem 2: Area config, enemy activation, render model, player combat */
#define AREA_CODE_BUF_SIZE               9u
#define AREA_CFG_VAL_MIN                 1
#define AREA_CFG_VAL_MAX_EXCL            8
#define ENEMY_SPAWN_GROUP_SLOTS          8
#define ENEMY_PARAM_ID_MIN               1
#define ENEMY_PARAM_ID_MAX               100
#define GFX_RENDER_FLAG_CLEAR_MASK       0xa4u
#define RENDER_MODEL_FLAG_ACTIVE         1u
#define PLAYER_FLAG_SPECIAL_KB           128u
#define PLAYER_FLAG_STATUS_LOCK          0x100u
#define PLAYER_FLAG_STATUS_ACTIVE        0x40u
#define PLAYER_ACTION_STAGGER            3
#define PLAYER_ACTION_KB_A               15
#define PLAYER_ACTION_KB_B               16
#define PLAYER_STATE_EMOTE               7
#define PLAYER_STATE_KB_A                10
#define PLAYER_STATE_KB_B                11
#define PLAYER_STATE_DEAD_A              14
#define PLAYER_STATE_STAGGER             15
#define PLAYER_STATE_DEAD_B              16
#define PLAYER_STATE_STATUS_CLEAR        18
#define PLAYER_STATUS_SLOTS              3
#define PLAYER_STATUS_COOLDOWN_RESET     (-10)
#define PLAYER_BUFF_FX_ID_A              36u
#define PLAYER_BUFF_FX_ID_B              37u
#define PLAYER_BUFF_FX_PARAM_A           16u
#define PLAYER_BUFF_FX_PARAM_B           18u
#define PLAYER_BUFF_FX_FLAG_ATTACH       0x08000000u
#define POPUP_KIND_HP_RECOVER            1
#define POPUP_KIND_PP_RECOVER            9
#define POPUP_DEFAULT_DURATION           10

/* Subsystem 3: BGM, cameras, popups, screen flow, net sessions */
#define BGM_PLAY_PRIORITY                5
#define FIELD_CAM_SHAKE_SCALE            41
#define FIELD_CAM_DEFAULT_PITCH          2048
#define FIELD_CAM_DEFAULT_DIST           20480
#define FIELD_CAM_DEFAULT_YAW_LIMIT      32768
#define FIELD_CAM_FLAG_READY             1
#define POPUP_MIN_DURATION               30
#define POPUP_MAX_DURATION               150
#define POPUP_INIT_STEP                  5
#define POPUP_CRIT_MAX_AGE               30
#define POPUP_DIGIT_SLOTS                4
#define POPUP_DIGIT_NONE                 (-1)
#define POPUP_GLYPH_CRIT_PREFIX          10
#define POPUP_GLYPH_EXP_SUFFIX           65
#define POPUP_X_ORIGIN_OFFSET            15
#define POPUP_DIGIT_STEP_X               15
#define POPUP_SUFFIX_STEP_X              16
#define POPUP_Y_CLAMP_FX                 491520
#define SCREEN_FLOW_MAX_STATES           19
#define SCREEN_FLOW_STATE_NONE           (-1)
#define SCREEN_FLOW_PHASE_RUN            0
#define SCREEN_FLOW_PHASE_EXIT           1
#define SCREEN_FLOW_PHASE_CLEANUP        2
#define SCREEN_FLOW_PHASE_ENTER          3
#define SCREEN_FLOW_PHASE_FADE           4
#define SCREEN_FADE_PARAM                2
#define NET_MODE_OFFLINE                 1
#define NET_MODE_LOCAL                   2
#define NET_MODE_WIFI                    3
#define NET_OBJ_SIZE_OFFLINE             36u
#define NET_OBJ_SIZE_LOCAL               116u
#define NET_OBJ_SIZE_WIFI                372u
#define NET_PRESENCE_COOLDOWN            0x1e
#define NET_MAX_PEERS                    4
#define NET_PKT_GROUP_PRESENCE           6
#define NET_PKT_SUB_PRESENCE             2
#define NET_PKT_SIZE_PRESENCE            0x58
#define WIFI_PEER_STATE_WAIT_ACK         2
#define WIFI_PEER_STATE_JOINING          3
#define WIFI_PEER_STATE_READY            4

/* Subsystem 4: Gimmicks, traps, action palette, quest lobby, quest cam */
#define GIMMICK_FLAG_TRIGGERED           1
#define GIMMICK_FLAG_ALT                 2
#define GIMMICK_FLAG_BUSY_MASK           3
#define FIELD_GATE_DIST_SQ_LIMIT         0x254d33
#define CHEST_DROP_FX_COUNT              5u
#define CHEST_OPEN_STATE                 15
#define CHEST_OPEN_SUBSTATE              6
#define PALETTE_MAX_ENTRIES              3
#define PALETTE_BANK_COUNT               2
#define PALETTE_SLOTS_PER_BANK           3
#define PALETTE_SLOT_EMPTY               (-1)
#define PALETTE_LOCK_STATE_MIN           3
#define PALETTE_LOCK_STATE_MAX           4
#define QUEST_ID_BASE                    110000
#define QUEST_ID_LEVEL_STRIDE            100
#define QUEST_CAM_BLEND_STEPS            16
#define QUEST_RES_PATH_BUF_SIZE          0x40
#define QUEST_RES_ALIGN                  0x10
#define QUEST_RES_ID_STR_SIZE            8
#define NPC_RES_SLOT_COUNT               2
#define NPC_RES_ID_NONE                  65535u

/* Subsystem 5: Hazards, stage props, room gen, AreaCam */
#define HAZARD_FX_PRIMARY                32
#define HAZARD_FX_SECONDARY              102
#define TILE_GRID_MAX_CELLS              0x80
#define TILE_GRID_SUBCELLS               4
#define STATUS_DOT_MAX_LEVEL             5
#define QUEST_SYNC_PKT_GROUP             7
#define QUEST_SYNC_PKT_SIZE              24
#define PROP_RENDER_FLAG_ACTIVE          1u
#define PROP_RENDER_FLAG_CALLBACK        16u
#define PROP_RENDER_SPECIAL_TYPE         18
#define OVERLAY_RES_PATH_SIZE            0x14
#define OVERLAY_RES_ALIGN                0x10
#define OVERLAY_RES_ID_NONE              0xffu
#define MINIMAP_GRID_COLS                16
#define MINIMAP_GRID_ROWS                48
#define MINIMAP_CELL_PX                  8
#define MINIMAP_TOTAL_PX                 128
#define MINIMAP_MIN_SPAN_PX              48
#define ROOMGEN_OBJ_SIZE                 2208u
#define ROOMGEN_MAX_ROOMS                20
#define ROOMGEN_MAX_BRANCHES             9
#define ROOMGEN_DEFAULT_ROOMS            10
#define ROOMGEN_MAX_NEIGHBORS            4
#define ROOMGEN_CELL_FLAG_START          4u
#define ROOMGEN_CELL_FLAG_ROOT_INIT      6u
#define ROOMGEN_CELL_FLAG_EXIT           8u
#define ROOMGEN_CELL_FLAG_BRANCHED       0x10u
#define ROOM_RARE_ROLL_MAX               10000u
#define ROOM_RARE_MODE                   5
#define ROOM_KIND_COUNT                  4
#define BOSS_ACTOR_SLOT                  4
#define BOSS_ACTOR_TYPE_TAG              61
#define AREACAM_PRESET_COUNT             5

/* Subsystem 6: Item stack, party mgr, spatial queries, save mgr */
#define ITEM_DEFAULT_MAX_STACK           99
#define ITEM_SUB_MATERIAL                2
#define CHAR_TYPE_MATERIAL_MIN           10
#define CHAR_TYPE_MATERIAL_MAX           13
#define PARTY_MAX_SLOTS                  4
#define PARTY_SLOT_STRIDE                0x94
#define PARTY_PEER_STAT_LIMIT            102400
#define PARTY_PEER_STATE_REDIRECT        3
#define PARTY_NET_PKT_GROUP              8
#define PARTY_NET_PROFILE_SIZE           0x90
#define PARTY_NET_ACTION_SUB             3
#define PARTY_NET_ACTION_SIZE            16
#define PARTY_NET_ACTION_DEFAULT_VAL     150
#define ENEMY_DIST_INF                   0x0ffff000
#define SAVE_CHAR_SLOT_COUNT             3
#define SAVE_CHAR_SLOT_BASE              4
#define SAVE_CHAR_BACKUP_BASE            7
#define SAVE_SYS_PRIMARY_SLOT            2
#define SAVE_SYS_BACKUP_SLOT             3
#define SAVE_FLASH_ERR_CORRUPT           102
#define SAVE_CHAR_DATA_SIZE              3444u
#define SAVE_SYS_DATA_SIZE               2936u
#define SAVE_BUF_ALIGN                   16
#define CHAR_SAVE_INV_SLOTS              100
#define CHAR_SAVE_DEFAULT_CAPACITY       100
#define FIELD_ENEMY_DEFAULT_CAP          128

/* =========================================================================
 * Typed Structs (exact byte layouts verified against twins)
 * ========================================================================= */
typedef struct Gp5Bytes10 {
    u8 bytes[10];
} Gp5Bytes10;

typedef struct AreaDescWords5 {
    u32 words[5];
} AreaDescWords5;

/* --- Subsystem 1 --- */
typedef struct ItemKey4 {
    u8 bytes[4];
} ItemKey4;

typedef struct ItemWeaponParam {
    u8 _pad00[10];
    u16 rarity_bits;           /* +0x0a: bits 11..15 */
} ItemWeaponParam;

typedef struct ItemU16Bitfield {
    u16 low5 : 5;
} ItemU16Bitfield;

typedef struct ItemU8Bitfield {
    u8 low5 : 5;
} ItemU8Bitfield;

typedef struct CombatResTriple {
    u32 res_id;                /* +0x00 */
    u32 param_a;               /* +0x04 */
    u32 param_b;               /* +0x08 */
} CombatResTriple;

typedef struct CombatResList {
    u32 _head;                 /* +0x00 */
    CombatResTriple entries[64]; /* +0x04..+0x303 */
    u32 count;                 /* +0x304 */
} CombatResList;

typedef struct MissionBonusWeight {
    s32 weight;                /* +0x00 */
    s32 bonus_count;           /* +0x04 */
} MissionBonusWeight;

typedef struct MissionAreaRoomHeader {
    s16 first_group;           /* +0x00 */
    s8 group_count;            /* +0x02 */
    s8 _pad03;                 /* +0x03 */
    s8 trigger_group;          /* +0x04 */
    u8 _pad05[3];              /* +0x05..+0x07 */
} MissionAreaRoomHeader;       /* 8 bytes */

typedef struct MissionAreaGroup {
    u8 _pad00;                 /* +0x00 */
    s8 entry_count;            /* +0x01 */
    s16 first_entry;           /* +0x02 */
    u8 _pad04;                 /* +0x04 */
    s8 trigger_flags;          /* +0x05 */
    u8 _pad06[6];              /* +0x06..+0x0b */
} MissionAreaGroup;            /* 12 bytes */

typedef struct MissionAreaEntry {
    s8 kind;                   /* +0x00 */
    u8 _pad01[7];              /* +0x01..+0x07 */
} MissionAreaEntry;            /* 8 bytes */

typedef struct MissionAreaTableDesc {
    u32 header_buf;            /* +0x00 */
    u32 header_count;          /* +0x04 */
    u32 group_buf;             /* +0x08 */
    u32 group_capacity;        /* +0x0c */
    u32 group_count_ptr;       /* +0x10 */
    u32 entry_buf;             /* +0x14 */
    u32 entry_capacity;        /* +0x18 */
    u32 entry_count_ptr;       /* +0x1c */
} MissionAreaTableDesc;

typedef struct MissionSubGate {
    u8 _pad00[0x48];
    s32 pending_flag;          /* +0x48 (72) */
} MissionSubGate;

typedef struct FieldMissionCtrl {
    MissionAreaRoomHeader *room_headers; /* +0x00 (s[0]) */
    s32 *room_header_count;    /* +0x04 (s[1]) */
    MissionAreaGroup *groups;  /* +0x08 (s[2]) */
    s32 *group_count;          /* +0x0c (s[3]) */
    MissionAreaEntry *entries; /* +0x10 (s[4]) */
    s32 *entry_count;          /* +0x14 (s[5]) */
    u32 *area_arg_ptr;         /* +0x18 (s[6]) */
    s32 counters[12];          /* +0x1c..+0x4b (s[7..18]) */
    s32 active_room_idx;       /* +0x4c (s[19]) */
    s32 prev_room_idx;         /* +0x50 (s[20]) */
    s32 has_remote_peer;       /* +0x54 (s[21]) */
    s32 trigger_requested;     /* +0x58 (s[22]) */
    u32 state;                 /* +0x5c (s[23]) */
    s32 *clear_counter_ptr;    /* +0x60 (s[24]) */
    MissionSubGate *sub_gate;  /* +0x64 (s[25]) */
    u32 _unk68;                /* +0x68 (s[26]) */
    s32 target_room_x;         /* +0x6c (s[27]) */
    s32 target_room_y;         /* +0x70 (s[28]) */
    u32 sub_cache[1];          /* +0x74 (s[29]) */
} FieldMissionCtrl;

typedef struct FieldGameState {
    u8 _pad00[4];
    u16 mode_flags;            /* +0x04 */
    u8 _pad06[14];
    s8 area_state;             /* +0x14 (20) */
    s8 cur_room_x;             /* +0x15 (21) */
    s8 cur_room_y;             /* +0x16 (22) */
    u8 _pad17[13];
    u32 area_desc_words[5];    /* +0x24..+0x37 (36..52) */
    u8 _pad38[48];
    s32 quest_entity_active;   /* +0x68 (104) */
} FieldGameState;

typedef struct SpawnRecordBlock {
    u32 words[9];
} SpawnRecordBlock;

typedef struct SpawnRecordPair {
    u32 first;
    u32 second;
} SpawnRecordPair;

typedef struct FieldSpawnRecord {
    u8 header_bytes[4];
    SpawnRecordPair head_pair;
    SpawnRecordBlock body_block;
    u32 param_a;
    u32 param_b;
    u32 param_c;
    SpawnRecordPair tail_pair;
} FieldSpawnRecord;

typedef struct FieldSpawnTable {
    u8 _pad00[152];
    FieldSpawnRecord *records[28]; /* +0x98..+0x107 */
    u8 record_ids[8];          /* +0x108 (264) */
    u8 record_count;           /* +0x110 (272) */
} FieldSpawnTable;

/* --- Subsystem 2 --- */
typedef struct AreaCodeFields {
    s32 prefix;                /* +0x00 */
    s32 part_a;                /* +0x04 */
    s32 part_b;                /* +0x08 */
    s32 part_c;                /* +0x0c */
    s32 suffix;                /* +0x10 */
} AreaCodeFields;

typedef struct GfxRenderState {
    u8 _pad00[0x7c];
    u32 render_flags;          /* +0x7c */
} GfxRenderState;

typedef void (*RenderModelCallback)(s32 ctx);

typedef struct ModelRenderObj {
    void *vtable;              /* +0x00 */
    u32 _unk04;                /* +0x04 */
    u32 _unk08;                /* +0x08 */
    u32 _unk0c;                /* +0x0c */
    u32 _unk10;                /* +0x10 */
    u16 model_id;              /* +0x14 */
    u16 _pad16;                /* +0x16 */
    u32 flags;                 /* +0x18 */
    void *resource;            /* +0x1c */
    u32 res_arg;               /* +0x20 */
    u8 mesh_data[0x48];        /* +0x24..+0x6b */
    VecFx32 pos;               /* +0x6c..+0x77 */
    VecFx32 scale;             /* +0x78..+0x83 */
    VecFx32 base_scale;        /* +0x84..+0x8f */
    MtxFx33 rot_mtx;           /* +0x90..+0xb3 */
    u16 yaw_angle;             /* +0xb4 */
    u16 pitch_angle;           /* +0xb6 */
    RenderModelCallback pre_draw_cb;  /* +0xb8 */
    RenderModelCallback post_draw_cb; /* +0xbc */
    s32 pre_draw_ctx;          /* +0xc0 */
    s32 post_draw_ctx;         /* +0xc4 */
    u32 init_param;            /* +0xc8 */
    s32 draw_param_a;          /* +0xcc */
    s32 draw_param_b;          /* +0xd0 */
} ModelRenderObj;

typedef struct EnemyParamRawEntry {
    u16 stats[8];              /* +0x00..+0x0f */
    u8 element_tag;            /* +0x10 */
    u8 _pad11[3];              /* +0x11..+0x13 */
    u32 model_id;              /* +0x14 */
} EnemyParamRawEntry;          /* 24 bytes */

typedef struct EnemyParamOut {
    u32 _pad00;                /* +0x00 */
    u32 model_id;              /* +0x04 */
    u32 _pad08;                /* +0x08 */
    u16 stats[8];              /* +0x0c..+0x1b */
    u8 element_tag;            /* +0x1c */
} EnemyParamOut;

typedef struct EnemyParamDatabase {
    u8 _pad00[0x198];
    EnemyParamRawEntry *entries; /* +0x198 */
} EnemyParamDatabase;

typedef struct PlayerStatSnapshot {
    u8 _pad00[0x38];
    u16 max_hp;                /* +0x38 */
    u16 max_pp;                /* +0x3a */
    u8 _pad3c[0x28];
} PlayerStatSnapshot;          /* 100 bytes */

typedef struct PopupRequest {
    s32 kind;                  /* +0x00 */
    VecFx32 pos;               /* +0x04..+0x0f */
    s32 amount;                /* +0x10 */
    s32 duration;              /* +0x14 */
    s16 age;                   /* +0x18 */
    s16 y_offset;              /* +0x1a */
    s16 step;                  /* +0x1c */
    s16 _pad1e;                /* +0x1e */
} PopupRequest;                /* 32 bytes */

typedef struct VolatilePopupRecord {
    volatile s32 kind;
    volatile s32 x;
    volatile s32 y;
    volatile s32 z;
    volatile s32 amount;
    volatile s32 duration;
    volatile s16 age;
    volatile s16 y_offset;
    volatile s16 step;
    volatile s16 _pad;
} VolatilePopupRecord;

typedef struct PlayerActor {
    u8 _pad00[0x24];
    u32 stat_block[11];        /* +0x24..+0x4f */
    u16 live_stats[8];         /* +0x50..+0x5f ([6]=max_hp, [7]=max_pp) */
    u8 _pad60[0x2c];
    void *motion_ctrl;         /* +0x8c */
    u8 _pad90[0x08];
    u8 actor_slot_byte;        /* +0x98 (152) */
    u8 _pad99[0x03];
    VecFx32 pos;               /* +0x9c..+0xa7 */
    u8 _pada8[0x0c];
    VecFx32 effect_pos;        /* +0xb4..+0xbf */
    u16 heading;               /* +0xc0 (192) */
    u16 target_heading;        /* +0xc2 */
    u8 _padc4[0x10];
    u32 anim_bank_a;           /* +0xd4 */
    u32 anim_bank_b;           /* +0xd8 */
    u8 _paddc[0x04];
    void *attached_fx;         /* +0xe0 (224) */
    u8 _pade4[0x14];
    u32 actor_flags;           /* +0xf8 (248) */
    s32 party_slot;            /* +0xfc (252) */
    u8 _pad100[0x41];
    u8 kb_flag;                /* +0x141 */
    u8 _pad142[0x0c];
    u16 cur_hp;                /* +0x14e */
    u16 cur_pp;                /* +0x150 */
    u8 _pad152[0x66];
    void *status_fx_slots[3];  /* +0x1b8..+0x1c3 */
    u8 _pad1c4[0x3b];
    s8 emote_idx;              /* +0x1ff (511) */
    s8 status_cooldown;        /* +0x200 */
    u8 _pad201[0x37];
    s32 sub_timer;             /* +0x238 (568) */
    u32 _pad23c;
    u32 state;                 /* +0x240 (576) */
} PlayerActor;

typedef struct PlayerHpPpPair {
    u16 hp;
    u16 pp;
} PlayerHpPpPair;

typedef struct FieldEffectSpawn {
    u32 header[7];             /* +0x00..+0x1b */
    u32 flags;                 /* +0x1c (word 7) */
    VecFx32 pos;               /* +0x20..+0x2b (words 8..10) */
    u8 _pad2c[0x0e];           /* +0x2c..+0x39 */
    s16 yaw;                   /* +0x3a (58) */
    u8 _pad3c[0x08];           /* +0x3c..+0x43 */
    u32 param_a;               /* +0x44 (word 17) */
    u32 param_b;               /* +0x48 (word 18) */
    u32 param_c;               /* +0x4c (word 19) */
    u32 _pad50;                /* +0x50 (word 20) */
    u32 effect_id;             /* +0x54 (word 21) */
    s32 owner_slot;            /* +0x58 (word 22) */
    s32 power;                 /* +0x5c (word 23) */
    u32 _pad60;                /* +0x60 (word 24) */
} FieldEffectSpawn;            /* 100 bytes */

/* --- Subsystem 3 --- */
typedef struct BgmTrackDesc {
    s32 _unk00;                /* +0x00 */
    s32 phase1_base;           /* +0x04 */
    s32 phase2_base;           /* +0x08 */
    s32 phase3_base;           /* +0x0c */
    s32 phase4_base;           /* +0x10 */
    s32 phase5_track;          /* +0x14 */
    s32 phase6_track;          /* +0x18 */
    s32 phase7_track;          /* +0x1c */
    s32 segment_count;         /* +0x20 (32) */
    s32 group_count;           /* +0x24 (36) */
    s32 _unk28;                /* +0x28 */
    s32 *group_lengths;        /* +0x2c (44) */
} BgmTrackDesc;

typedef struct BgmSequencer {
    s32 _unk00;                /* +0x00 */
    s32 active_track;          /* +0x04 */
    s32 segment_idx;           /* +0x08 */
    s32 group_idx;             /* +0x0c */
    s32 playing_flag;          /* +0x10 */
    u32 phase;                 /* +0x14 (20) */
    s32 _unk18;                /* +0x18 */
    BgmTrackDesc *track_desc;  /* +0x1c (28) */
    s32 _pad20[2];             /* +0x20..+0x27 */
    s32 stop_requested;        /* +0x28 (40) */
} BgmSequencer;

typedef struct FieldCamera {
    void *vtable;              /* +0x00 */
    u32 _pad04[5];             /* +0x04..+0x17 */
    VecFx32 eye;               /* +0x18..+0x23 (24..32) */
    VecFx32 target;            /* +0x24..+0x2f (36..44) */
    VecFx32 up;                /* +0x30..+0x3b (48..56) */
    u32 _pad3c[12];            /* +0x3c..+0x6b */
    VecFx32 focus;             /* +0x6c..+0x77 (108..116) */
    u32 cam_flags;             /* +0x78 (120) */
    fx32 distance;             /* +0x7c (124) */
    u16 pitch;                 /* +0x80 (128) */
    u16 yaw;                   /* +0x82 (130) */
    u16 roll;                  /* +0x84 (132) */
    u16 event_mode_flags;      /* +0x86 (134) */
    s32 preset_idx;            /* +0x88 (136) */
    fx32 target_y_offset;      /* +0x8c (140) */
    u16 yaw_min;               /* +0x90 (144) */
    u16 yaw_max;               /* +0x92 (146) */
    s32 zoom_vel;              /* +0x94 (148) */
    s32 _unk98;                /* +0x98 (152) */
    fx32 base_distance;        /* +0x9c (156) */
    fx32 shake_amp;            /* +0xa0 (160) */
    s32 shake_frames;          /* +0xa4 (164) */
} FieldCamera;

typedef struct PopupDrawSprite {
    s16 glyph_id;              /* +0x00 */
    s16 palette_idx;           /* +0x02 */
    s16 anim_frame;            /* +0x04 */
    s16 _pad06;                /* +0x06 */
    fx32 screen_x;             /* +0x08 */
    fx32 screen_y;             /* +0x0c */
} PopupDrawSprite;

typedef struct DamagePopupMgr {
    u8 _pad00[0x280];
    s32 sprite_layer;          /* +0x280 (640) */
} DamagePopupMgr;

typedef struct FieldCacheEntry {
    s32 key_a;                 /* +0x00 */
    s32 key_b;                 /* +0x04 */
    u16 tag;                   /* +0x08 */
    u16 payload_size;          /* +0x0a */
    u32 payload[1];            /* +0x0c */
} FieldCacheEntry;

typedef struct FieldCacheTable {
    s32 capacity;              /* +0x00 */
} FieldCacheTable;

typedef struct ScreenFlowMgr {
    s32 _unk00;                /* +0x00 */
    s32 next_state;            /* +0x04 */
    s32 curr_state;            /* +0x08 */
    s32 return_state;          /* +0x0c */
    s32 ready_flag;            /* +0x10 */
    s32 pending_hook;          /* +0x14 */
    s32 _unk18;                /* +0x18 */
    s32 _unk1c;                /* +0x1c */
    s32 phase;                 /* +0x20 */
} ScreenFlowMgr;

typedef struct VolatileScreenFlowMgr {
    volatile s32 _unk00;       /* +0x00 */
    volatile s32 next_state;   /* +0x04 */
    volatile s32 curr_state;   /* +0x08 */
    volatile s32 return_state; /* +0x0c */
    volatile s32 ready_flag;   /* +0x10 */
    volatile s32 pending_hook; /* +0x14 */
} VolatileScreenFlowMgr;

typedef struct NetSessionManager {
    u32 _unk00;                /* +0x00 */
    s8 mode;                   /* +0x04 */
    u8 _pad05[3];
    s32 status_a;              /* +0x08 */
    s32 status_b;              /* +0x0c */
    u32 _pad10[4];             /* +0x10..+0x1f */
    void *offline_session;     /* +0x20 (32) */
    void *local_session;       /* +0x24 (36) */
    void *wifi_session;        /* +0x28 (40) */
} NetSessionManager;

typedef struct NetPresenceHeader {
    u8 _pad00[12];
    s8 is_host;                /* +0x0c */
    u8 broadcast_cooldown;     /* +0x0d */
} NetPresenceHeader;

typedef struct NetPresenceSlot {
    u8 data[80];
} NetPresenceSlot;

typedef struct NetPresencePacket {
    s32 header;                /* +0x00 */
    s32 peer_slot;             /* +0x04 */
    s32 payload[20];           /* +0x08..+0x57 */
} NetPresencePacket;

typedef struct WifiLobbyPeerSlot {
    s8 state;                  /* +0x00 */
    s8 ack_received;           /* +0x01 */
    s8 disconnected;           /* +0x02 */
    s8 _pad03;                 /* +0x03 */
    s32 param_a;               /* +0x04 */
    s32 param_b;               /* +0x08 */
    u8 key_data[12];           /* +0x0c..+0x17 */
    u8 payload_a[20];          /* +0x18..+0x2b */
    u8 payload_b[16];          /* +0x2c..+0x3b */
} WifiLobbyPeerSlot;           /* 0x3c (60) bytes */

typedef struct WifiLobbySession {
    u8 _pad00[0x2c];
    s32 session_handle;        /* +0x2c */
    u8 _pad30[0x08];
    s32 join_notified;         /* +0x38 */
    u8 _pad3c[0x34];
    WifiLobbyPeerSlot peers[4]; /* +0x70..+0x15f */
} WifiLobbySession;

typedef struct WifiAckPacket {
    u8 _pad00;                 /* +0x00 */
    s8 sender_byte;            /* +0x01 */
    u8 _pad02[2];              /* +0x02..+0x03 */
    s32 sender_slot;           /* +0x04 */
    s32 target_slot;           /* +0x08 */
} WifiAckPacket;

typedef struct WifiAckReply {
    s32 header;                /* +0x00 */
    s32 from_slot;             /* +0x04 */
    s32 to_slot;               /* +0x08 */
} WifiAckReply;

/* --- Subsystem 4 --- */
typedef struct FieldGimmickObj {
    u8 _pad00[0x44];
    void *gate_cfg;            /* +0x44 */
    u8 *flag_ptr;              /* +0x48 */
    u8 _pad4c;                 /* +0x4c */
    s8 countdown;              /* +0x4d */
    u8 _pad4e[2];              /* +0x4e..+0x4f */
    u32 runtime_flags;         /* +0x50 */
    u8 cond_a[8];              /* +0x54..+0x5b */
    u8 cond_b[8];              /* +0x5c..+0x63 */
    u8 trigger_out[8];         /* +0x64..+0x6b */
} FieldGimmickObj;

typedef struct FieldPropInitCfg {
    s32 cfg_id;                /* +0x00 */
    s8 anim_idx;               /* +0x04 */
} FieldPropInitCfg;

typedef struct FieldPropDescSlot {
    FieldPropInitCfg *cfg;     /* +0x00 */
    u8 _pad04[14];
    s8 sfx_id;                 /* +0x12 (18) */
} FieldPropDescSlot;

typedef struct FieldPropObj {
    void *vtable;              /* +0x00 */
    FieldPropDescSlot *desc_slot; /* +0x04 */
    u8 _pad08[0x14];
    VecFx32 pos;               /* +0x1c (28) */
    u8 _pad28[0x08];
    void *sub_vtable;          /* +0x30 (48) */
    u8 _pad34[0x10];
    FieldPropInitCfg *init_cfg; /* +0x44 (68) */
    s32 state_word;            /* +0x48 (72) */
    s32 open_state;            /* +0x4c (76) */
    s32 open_substate;         /* +0x50 (80) */
    s32 drop_fx_id;            /* +0x54 (84) */
    VecFx32 drop_pos;          /* +0x58 (88) */
    s32 drop_spawned;          /* +0x64 (100) */
} FieldPropObj;

typedef struct FieldGateCfg {
    u32 _unk00;                /* +0x00 */
    s16 required_score;        /* +0x04 */
} FieldGateCfg;

typedef struct FieldGateObj {
    u8 _pad00[0x44];
    FieldGateCfg *cfg;         /* +0x44 */
} FieldGateObj;

typedef struct FieldCamManager {
    u8 _pad00[0x40];
    FieldCamera *cameras[9];   /* +0x40..+0x63 */
    s32 active_cam_idx;        /* +0x64 (100) */
} FieldCamManager;

typedef struct ActionPaletteEntry {
    s32 icon_id;               /* +0x00 */
    s32 action_id;             /* +0x04 */
    u32 category : 3;          /* +0x08 bits 0..2 */
    u32 _reserved_bits : 2;    /* +0x08 bits 3..4 */
    u32 target_mode : 2;       /* +0x08 bits 5..6 */
    u32 _rest_bits : 25;       /* +0x08 bits 7..31 */
    s32 level;                 /* +0x0c */
    s32 cost;                  /* +0x10 */
    s32 params[2];             /* +0x14..+0x1b */
    s32 _pad1c[4];             /* +0x1c..+0x2b */
} ActionPaletteEntry;          /* 44 bytes */

typedef struct ActionPaletteSrc {
    ActionPaletteEntry entries[3];
    s32 count;
} ActionPaletteSrc;

typedef struct ActionPaletteDst {
    s32 _pad00[9];
    ActionPaletteEntry entries[3];
    s32 count;
} ActionPaletteDst;

typedef struct PaletteSlotPair {
    s32 state;                 /* +0x00 */
    s32 action_id;             /* +0x04 */
} PaletteSlotPair;

typedef struct VolatilePaletteSlot {
    volatile s32 state;        /* +0x00 */
    s32 action_id;             /* +0x04 */
} VolatilePaletteSlot;

typedef struct ActionPaletteUi {
    u8 _pad00[0xd4];
    u32 active_bank;           /* +0xd4 (212) */
    PaletteSlotPair banks[2][3]; /* +0xd8 (216) */
    s32 selected_action;       /* +0x108 (264) */
} ActionPaletteUi;

typedef struct VolatileActionPaletteUi {
    u8 _pad00[0xd4];
    u32 active_bank;           /* +0xd4 */
    VolatilePaletteSlot banks[2][3]; /* +0xd8 */
} VolatileActionPaletteUi;

typedef struct QuestStartDesc {
    s32 _unk00;                /* +0x00 */
    u16 session_key;           /* +0x04 */
    u16 _unk06;                /* +0x06 */
    s32 _unk08;                /* +0x08 */
    s32 quest_id;              /* +0x0c */
    s8 area_slot;              /* +0x10 */
    s8 difficulty;             /* +0x11 */
    s8 _unk12;                 /* +0x12 */
    s8 _unk13;                 /* +0x13 */
    u8 flag_a : 1;             /* +0x14 bit 0 */
    u8 is_online : 1;          /* +0x14 bit 1 */
    u8 flag_rest : 6;          /* +0x14 bits 2..7 */
    s8 area_code;              /* +0x15 */
    s16 _unk16;                /* +0x16 */
} QuestStartDesc;

typedef struct QuestReadyState {
    u32 _unk00;                /* +0x00 */
    s32 ready_mode;            /* +0x04 */
} QuestReadyState;

typedef struct QuestLobbyState {
    u16 lobby_flags;           /* +0x00 */
    u16 _pad02;                /* +0x02 */
    s32 selected_sub_mode;     /* +0x04 */
    s32 _pad08[3];             /* +0x08..+0x13 */
    s32 active_quest_idx;      /* +0x14 (20) */
    s8 current_sub_mode;       /* +0x18 (24) */
} QuestLobbyState;

typedef struct FieldNpcObj {
    void *vtable;              /* +0x00 */
    u8 _pad04[0x1c];
    void *sub_vtable;          /* +0x20 (32) */
    u8 _pad24[0x68];
    void *model_handle;        /* +0x8c (140) */
    u8 _pad90[0x08];
    u8 npc_slot;               /* +0x98 (152) */
    u8 _pad99[0x5b];
    s32 active_variant_timer;  /* +0xf4 (244) */
    s32 active_variant_idx;    /* +0xf8 (248) */
    u16 res_ids[2];            /* +0xfc..+0xff (252..254) */
} FieldNpcObj;

typedef struct QuestCamPreset {
    u16 pitch;                 /* +0x00 */
    u16 yaw;                   /* +0x02 */
    u16 roll;                  /* +0x04 */
    u16 _pad06;                /* +0x06 */
    fx32 distance;             /* +0x08 */
    fx32 height_offset;        /* +0x0c */
} QuestCamPreset;              /* 16 bytes */

typedef struct QuestCamera {
    u8 _pad00[0x18];
    VecFx32 eye;               /* +0x18..+0x23 */
    VecFx32 target;            /* +0x24..+0x2f */
    VecFx32 up;                /* +0x30..+0x3b */
    u8 _pad3c[0x30];
    VecFx32 focus;             /* +0x6c..+0x77 */
    u8 _pad78[0x0a];
    u16 yaw;                   /* +0x82 (130) */
    u8 _pad84[0x04];
    s32 preset_idx;            /* +0x88 (136) */
    u32 _pad8c;                /* +0x8c (140) */
    QuestCamPreset presets[4]; /* +0x90 (144) */
} QuestCamera;

typedef struct QuestResLoader {
    s32 res_id;                /* +0x00 */
    s32 heap_id;               /* +0x04 */
    void *data_buf;            /* +0x08 */
    s32 parsed_handle;         /* +0x0c */
    u16 load_state;            /* +0x10 */
    u16 load_flags;            /* +0x12 */
} QuestResLoader;

typedef struct QuestResDirTable2 {
    s32 dirs[2];
} QuestResDirTable2;

typedef struct QuestResDirTable4 {
    s32 dirs[4];
} QuestResDirTable4;

typedef struct QuestResPathTables {
    u8 _pad00[0x10];
    QuestResDirTable2 prefix_dirs; /* +0x10 */
} QuestResPathTables;

/* --- Subsystem 5 --- */
typedef struct FieldHazardObj {
    u8 _pad00[0x5c];
    VecFx32 pos;               /* +0x5c (92) */
    u16 _pad68;                /* +0x68 */
    u16 yaw;                   /* +0x6a (106) */
    u8 _pad6c[0x7c];
    s32 owner_slot;            /* +0xe8 (232) */
    u8 _padec[0x28];
    s32 fx_group;              /* +0x114 (276) */
    u8 _pad118[0x64];
    s32 primary_timer;         /* +0x17c (380) */
    s32 primary_interval;      /* +0x180 (384) */
    s32 base_power;            /* +0x184 (388) */
    s32 secondary_timer;       /* +0x188 (392) */
    s32 secondary_interval;    /* +0x18c (396) */
} FieldHazardObj;

typedef struct FieldEnemyStats {
    u8 _pad00[0x2c];
    u32 status_flags;          /* +0x2c (44) */
} FieldEnemyStats;

typedef struct FieldEnemyActor {
    u8 _pad00[0x10];
    FieldEnemyStats *stats;    /* +0x10 (16) */
    s8 **type_desc_ptr;        /* +0x14 (20) */
    s16 max_hp;                /* +0x18 (24) */
    u8 _pad1a[0x1a];
    s32 cur_hp;                /* +0x34 (52) */
    VecFx32 pos;               /* +0x38 (56) */
    u16 heading;               /* +0x44 (68) */
} FieldEnemyActor;

typedef struct QuestEventSrc {
    s32 _unk00;                /* +0x00 */
    s32 _unk04;                /* +0x04 */
    s32 quest_id;              /* +0x08 */
    s8 area_slot;              /* +0x0c */
    s8 difficulty;             /* +0x0d */
    u8 event_flags;            /* +0x0e */
} QuestEventSrc;

typedef struct QuestSyncEventPacket {
    s32 header;                /* +0x00 */
    s16 sender_id;             /* +0x04 */
    s8 reserved_a[6];          /* +0x06..+0x0b */
    s32 quest_id;              /* +0x0c */
    s8 area_slot;              /* +0x10 */
    s8 difficulty;             /* +0x11 */
    s8 reserved_b[2];          /* +0x12..+0x13 */
    u8 event_flags;            /* +0x14 */
    s8 area_code;              /* +0x15 */
    s8 reserved_c[2];          /* +0x16..+0x17 */
} QuestSyncEventPacket;

typedef struct PropModelSlot {
    u32 _pad00[6];
    u32 render_flags;          /* +0x18 (24) */
} PropModelSlot;

typedef struct FieldPropRenderObj {
    u8 _pad00[0x30];
    PropModelSlot *model_slot; /* +0x30 (48) */
    u8 _pad34[0x1c];
    VecFx32 scale;             /* +0x50 (80) */
    VecFx32 pos;               /* +0x5c (92) */
    u32 _pad68[2];             /* +0x68..+0x6f */
    MtxFx33 rot_mtx;           /* +0x70 (112) */
    u8 _pad94[0x50];
    u32 state_flags;           /* +0xe4 (228) */
    u8 _pade8[0x15];
    u8 render_mode_bits;       /* +0xfd (253) */
    s8 prop_type;              /* +0xfe (254) */
} FieldPropRenderObj;

typedef struct StageOverlayRes {
    s32 load_handle;           /* +0x00 */
    s32 _pad04[3];             /* +0x04..+0x0f */
    s16 _unk10;                /* +0x10 */
    s8 display_mode;           /* +0x12 */
    s8 slot_tag;               /* +0x13 */
    s8 ready_flag;             /* +0x14 */
    s8 loading_flag;           /* +0x15 */
    s8 _unk16;                 /* +0x16 */
    u8 active_res_id;          /* +0x17 */
    u8 param_a;                /* +0x18 */
    u8 param_b;                /* +0x19 */
} StageOverlayRes;

typedef struct StagePortalObj {
    void *vtable;              /* +0x00 */
    u8 _pad04[0x2c];
    void *sub_vtable;          /* +0x30 (48) */
    u8 _pad34[0x18];
    void *sub_res_obj;         /* +0x4c (76) */
    u8 _pad50[0x10];
    void *owned_buf;           /* +0x60 (96) */
} StagePortalObj;

typedef struct StageSwitchCfg {
    u8 _pad00[8];
    s8 target_count;           /* +0x08 */
} StageSwitchCfg;

typedef struct StageSwitchObj {
    u8 _pad00[0x44];
    StageSwitchCfg *cfg;       /* +0x44 (68) */
    u8 *flag_ptr;              /* +0x48 (72) */
    void *trigger_out;         /* +0x4c (76) */
    u32 runtime_flags;         /* +0x50 (80) */
    u8 _pad54;                 /* +0x54 */
    s8 hit_count;              /* +0x55 (85) */
} StageSwitchObj;

typedef struct StageSwitchPacket {
    s8 raw_id[3];              /* +0x00..+0x02 */
    u8 raw_id_idx;             /* +0x03 */
    s8 pkt_type;               /* +0x04 */
    s8 sub_type;               /* +0x05 */
    s8 group_id;               /* +0x06 */
    s8 event_code;             /* +0x07 */
    s8 copy_id[3];             /* +0x08..+0x0a */
    s8 copy_id_idx;            /* +0x0b */
    s8 payload[4];             /* +0x0c..+0x0f */
} StageSwitchPacket;

typedef struct RoomGenCell {
    u8 flags;                  /* +0x00 */
    u8 room_index;             /* +0x01 */
    u8 degree;                 /* +0x02 */
    s8 depth;                  /* +0x03 */
    u8 _pad04[8];              /* +0x04..+0x0b */
    s8 grid_x;                 /* +0x0c (12) */
    s8 grid_y;                 /* +0x0d (13) */
    u8 _pad0e[2];              /* +0x0e..+0x0f */
} RoomGenCell;

typedef struct RoomGenNode {
    u8 _pad00[16];
    s8 neighbors[4];           /* +0x10..+0x13 */
} RoomGenNode;

typedef struct RoomGenState {
    u32 branch_quota;          /* +0x00 */
    u32 main_quota;            /* +0x04 */
    u8 _pad08[0x58];
    u32 cell_list[20];         /* +0x60 (96) */
    u32 cell_count;            /* +0xb0 (176) */
    u8 grid_storage[0x7c4];    /* +0xb4 (180) .. +0x877 */
    s32 placed_rooms;          /* +0x878 (2168) */
    s32 target_rooms;          /* +0x87c (2172) */
    s32 start_x;               /* +0x880 (2176) */
    s32 start_y;               /* +0x884 (2180) */
    s32 exit_x;                /* +0x888 (2184) */
    s32 exit_y;                /* +0x88c (2188) */
    s32 min_x;                 /* +0x890 (2192) */
    s32 max_x;                 /* +0x894 (2196) */
    s32 min_y;                 /* +0x898 (2200) */
    s32 max_y;                 /* +0x89c (2204) */
} RoomGenState;

typedef struct RoomGenSettings {
    s8 min_rooms;              /* +0x00 */
    s8 max_rooms;              /* +0x01 */
    s8 min_branches;           /* +0x02 */
    s8 max_branches;           /* +0x03 */
    s8 _pad04[5];              /* +0x04..+0x08 */
    s8 start_mode;             /* +0x09 */
    s8 shuffle_exit;           /* +0x0a */
    s8 _pad0b;                 /* +0x0b */
    s16 _pad0c[10];            /* +0x0c..+0x1f (2-byte aligned, 32 bytes total) */
} RoomGenSettings;             /* 32 bytes */

typedef struct RoomRareSettings {
    s16 _pad00[9];             /* +0x00..+0x11 */
    s8 _unk12;                 /* +0x12 */
    s8 rare_tier_idx;          /* +0x13 */
    s16 _pad14;                /* +0x14 */
    u16 rare_thresholds[5];    /* +0x16..+0x1f */
} RoomRareSettings;            /* 32 bytes */

typedef struct RoomVariantCandidates {
    s8 *pairs;                 /* +0x00 */
    u32 count;                 /* +0x04 */
} RoomVariantCandidates;

typedef struct RoomMapEntry {
    u32 _pad00[2];             /* +0x00..+0x07 */
    s32 category;              /* +0x08 */
    s32 variant_a;             /* +0x0c */
    s32 variant_b;             /* +0x10 */
    u32 _pad14[4];             /* +0x14..+0x23 */
    s32 rotation;              /* +0x24 (36) */
    u32 _pad28[3];             /* +0x28..+0x33 */
} RoomMapEntry;                /* 52 bytes */

typedef struct RoomMapLayout {
    RoomMapEntry entries[20];  /* +0x000..+0x40f (1040 bytes) */
    s32 room_count;            /* +0x410 (1040) */
    s32 build_status;          /* +0x414 (1044) */
    u8 _pad418[0xd4];          /* +0x418..+0x4eb */
    RoomMapEntry *active_rooms; /* +0x4ec */
    s32 active_room_count;     /* +0x4f0 */
} RoomMapLayout;

typedef struct RoomKindMaskTable {
    u16 masks[4];
} RoomKindMaskTable;

typedef struct RoomWarpPortals {
    s32 *exit_pts[4];          /* +0x00..+0x0f */
    s32 *entry_pts[4];         /* +0x10..+0x1f */
} RoomWarpPortals;

typedef struct AreaCamPresetRow {
    fx32 target_x;
    fx32 target_y;
    fx32 target_z;
    fx32 offset_x;
    fx32 offset_y;
    fx32 offset_z;
} AreaCamPresetRow;            /* 24 bytes */

typedef struct AreaCamKeyframe {
    s32 header;                /* +0x00 */
    VecFx32 start_eye;         /* +0x04 */
    VecFx32 start_target;      /* +0x10 */
    VecFx32 end_eye;           /* +0x1c */
    VecFx32 end_target;        /* +0x28 */
} AreaCamKeyframe;

typedef struct AreaCamera {
    void *vtable;              /* +0x00 */
    u8 _pad04[0x14];
    VecFx32 eye;               /* +0x18 (24) */
    VecFx32 target;            /* +0x24 (36) */
    u8 _pad30[0x3c];
    VecFx32 preset_target;     /* +0x6c (108) */
    u8 _pad78[0x10];
    VecFx32 preset_offset;     /* +0x88 (136) */
    s16 cam_state;             /* +0x94 (148) */
    s16 _pad96;                /* +0x96 */
    s32 preset_mode;           /* +0x98 (152) */
    u8 _pad9c[0x9c];
    AreaCamKeyframe keyframe;  /* +0x138 (312) */
} AreaCamera;

/* --- Subsystem 6 --- */
typedef struct ItemSlotRecord {
    ItemKey4 key;              /* +0x00..+0x03 */
    u32 packed_data;           /* +0x04..+0x07 */
} ItemSlotRecord;

typedef struct PartyMemberSlot {
    s32 peer_id;               /* +0x00 (+0x88 in mgr) */
    void *actor;               /* +0x04 (+0x8c in mgr) */
    u8 area_key[4];            /* +0x08 (+0x90 in mgr) */
    u8 role_state;             /* +0x0c (+0x94 in mgr) */
    u8 paused;                 /* +0x0d (+0x95 in mgr) */
    u8 _pad0e[0x86];           /* +0x0e..+0x93 */
} PartyMemberSlot;             /* 0x94 (148) bytes */

typedef struct PartySlotView {
    u8 _pad00[0x88];
    s32 peer_id;               /* +0x88 */
    void *actor;               /* +0x8c */
    u8 area_key[4];            /* +0x90 */
    u8 role_state;             /* +0x94 */
    u8 paused;                 /* +0x95 */
    u8 _pad96[2];
} PartySlotView;

typedef struct PartyPauseSlot {
    void *actor;               /* +0x00 (+0x8c in mgr) */
    u8 _pad04[5];              /* +0x04..+0x08 */
    u8 paused;                 /* +0x09 (+0x95 in mgr) */
    u8 _pad0a[0x8a];           /* +0x0a..+0x93 */
} PartyPauseSlot;              /* 0x94 (148) bytes */

typedef struct PartyPauseMgr {
    u8 _pad00[0x8c];
    PartyPauseSlot slots[4];   /* +0x8c..+0x2db */
} PartyPauseMgr;

typedef struct PartyManager {
    u8 _pad00[0x88];
    PartyMemberSlot slots[4];  /* +0x88..+0x2d7 */
} PartyManager;

typedef struct PartyManagerFull {
    u8 _pad00[0x88];
    PartyMemberSlot slots[4];  /* +0x88..+0x2d7 */
} PartyManagerFull;

typedef union PartyManagerHeader {
    struct {
        u8 _pad00[0x88];
        PartyMemberSlot slots[3];  /* +0x88..+0x243 */
        u8 _pad244[0x10];
        s32 local_peer_id;         /* +0x254 (596) */
        s32 _unk258;               /* +0x258 */
        s16 active_count;          /* +0x25c (604) */
    };
    struct {
        u8 _ppad00[0x8c];
        PartyPauseSlot pause_slots[4]; /* +0x8c..+0x2db */
    };
} PartyManagerHeader;

typedef struct PartyPeerActorInfo {
    u8 _pad00[0x248];
    s32 peer_stat;             /* +0x248 (584) */
} PartyPeerActorInfo;

typedef struct PartyProfilePacket {
    s32 header;                /* +0x00 */
    u8 profile_head[0x10];     /* +0x04..+0x13 */
    u8 profile_body[0x54];     /* +0x14..+0x67 */
    u8 equip_a[0x10];          /* +0x68..+0x77 */
    u8 equip_b[0x10];          /* +0x78..+0x87 */
    s32 metric_val;            /* +0x88 */
    s16 sender_slot;           /* +0x8c */
    u8 flag_byte;              /* +0x8e */
    u8 _pad8f;                 /* +0x8f */
} PartyProfilePacket;          /* 0x90 bytes */

typedef struct PartyActionPacket {
    s32 header;                /* +0x00 */
    s32 actor_id;              /* +0x04 */
    s32 target_id;             /* +0x08 */
    u16 target_metric;         /* +0x0c */
    s8 action_code;            /* +0x0e */
    s8 sub_param;              /* +0x0f */
} PartyActionPacket;           /* 16 bytes */

typedef struct FieldNpcVtable {
    u32 _pad00[8];
    s32 (*get_heading)(void *self); /* +0x20 (32) */
} FieldNpcVtable;

typedef struct FieldNpcHeadingObj {
    FieldNpcVtable *vtable;    /* +0x00 */
} FieldNpcHeadingObj;

typedef struct CharSaveInvSlot {
    u8 data[16];
} CharSaveInvSlot;

typedef struct CharSaveProfile {
    u8 name_a[0x10];           /* +0x00..+0x0f */
    u8 name_b[0x10];           /* +0x10..+0x1f */
    u8 _pad20[0x36];           /* +0x20..+0x55 */
    u8 level;                  /* +0x56 (86) */
    u8 _pad57[0x0d];           /* +0x57..+0x63 */
    u8 cleared_flag;           /* +0x64 (100) */
    u8 capacity_val;           /* +0x65 (101) */
    u8 flags_pair[2];          /* +0x66..+0x67 */
    s32 play_counter;          /* +0x68 (104) */
    s32 timestamp;             /* +0x6c (108) */
    u8 storage_a[0x644];       /* +0x70 (112) .. +0x6b3 */
    CharSaveInvSlot inv[100];  /* +0x6b4..+0xcf3 */
    s32 meseta;                /* +0xcf4 */
    PaletteSlotPair palette_slots[2][3]; /* +0xcf8..+0xd27 (3320..3367) */
    u8 quest_flags_a;          /* +0xd28 */
    u8 quest_flags_b;          /* +0xd29 */
    u8 quest_byte_c;           /* +0xd2a */
    u8 quest_byte_d;           /* +0xd2b */
    u8 quest_byte_e;           /* +0xd2c */
    u8 quest_byte_f;           /* +0xd2d */
    u8 quest_byte_g;           /* +0xd2e */
    u8 quest_byte_h;           /* +0xd2f */
    u8 _pad_d30[6];            /* +0xd30..+0xd35 */
    u8 quest_byte_i;           /* +0xd36 */
    u8 quest_byte_j;           /* +0xd37 */
    s32 score_a;               /* +0xd38 */
    s32 score_b;               /* +0xd3c */
    u8 counters_u8[12];        /* +0xd40..+0xd4b */
    s32 counters_s32[8];       /* +0xd4c..+0xd6b */
    s16 summary_s16;           /* +0xd6c */
    u8 summary_bytes[6];       /* +0xd6e..+0xd73 */
} CharSaveProfile;             /* 0xd74 (3444) bytes */

typedef struct CharSavePaletteLoadView {
    u8 _pad00[0xcfc];
    PaletteSlotPair slots[2][3]; /* +0xcfc: action_id at +0, next state at +4 */
} CharSavePaletteLoadView;

typedef struct SaveManager {
    u8 list_view_0[16];        /* +0x00..+0x0f */
    u8 list_view_1[12];        /* +0x10..+0x1b (16) */
    u8 list_view_2[12];        /* +0x1c..+0x27 (28) */
    u8 list_view_3[12];        /* +0x28..+0x33 (40) */
    s32 busy_flag;             /* +0x34 (52) */
    s32 active_slot;           /* +0x38 (56) */
    CharSaveProfile char_save; /* +0x3c (60) .. +0xdaf (3444 bytes) */
    u8 sys_save[0xb78];        /* +0xdb0 (3504) .. +0x1927 (2936 bytes) */
    void *flash_buf;           /* +0x1928 (6440) */
    u32 _pad192c[2];
    s32 flash_state;           /* +0x1934 */
} SaveManager;

typedef struct SaveManagerHeaderView {
    u8 _pad00[24];
    s16 slot_tag;              /* +0x18 (24) */
    u8 _pad1a[26];
    s32 busy_flag;             /* +0x34 (52) */
    s32 active_slot;           /* +0x38 (56) */
    u8 char_save_raw[3444];    /* +0x3c (60) */
} SaveManagerHeaderView;

typedef struct SaveManagerListInitView {
    u8 list_a[16];             /* +0x00 */
    u8 list_b[12];             /* +0x10 (16) */
    u8 list_c[12];             /* +0x1c (28) */
    u8 list_d[12];             /* +0x28 (40) */
    s32 busy_flag;             /* +0x34 (52) */
    s32 active_slot;           /* +0x38 (56) */
    u8 char_save_head[112];    /* +0x3c (60) .. +0xab */
    u8 char_inv_a[0x500];      /* +0xac (172) .. +0x5ab */
    u8 char_inv_b[0x144];      /* +0x5ac .. +0x6ef */
    u8 char_inv_c[0x6c0];      /* +0x6f0 .. +0xdaf */
    u8 sys_save[0xb78];        /* +0xdb0 .. +0x1927 */
    s32 flash_buf_word;        /* +0x1928 */
    u32 _pad192c[2];
    s32 flash_state;           /* +0x1934 */
} SaveManagerListInitView;

typedef struct FieldEnemyBase {
    void *vtable;              /* +0x00 */
    u8 _pad04[0x100];
    s32 counters_a[10];        /* +0x104..+0x12b (260..296) */
    u32 _pad12c[3];            /* +0x12c..+0x137 */
    s32 counters_b[4];         /* +0x138..+0x147 (312..324) */
    u32 _pad148[3];            /* +0x148..+0x153 */
    s32 state_zero;            /* +0x154 (340) */
    s32 capacity;              /* +0x158 (344) */
    s32 counters_c[9];         /* +0x15c..+0x17f (348..380) */
} FieldEnemyBase;

/* =========================================================================
 * Exact-Symbol Global Bridges (preserves exact twin relocation symbol names)
 * ========================================================================= */
#define g_MissionBonusWeights            DAT_020ed720
#define g_TrigSinCosTable                DAT_020ed83c
#define g_TrigSinCosTableUnk             UNK_020ed83c
#define g_PlayerEmoteAnimTable           DAT_020f25d4
#define g_FieldPropAnimTable             UNK_020f2870
#define g_ChestDropFxTable               UNK_020f2880
#define g_QuestResDirTable               DAT_020f2910
#define g_QuestResSubdirTable            DAT_020f2928
#define g_StatusDotRateTable             DAT_020f2dd0
#define g_RoomKindMaskTable              UNK_020f2edc
#define g_AreaCamPresetTable             DAT_020f2f3c
#define g_MaterialCapTable               DAT_020f3060
#define g_AreaCodeFmt                    DAT_020f9770
#define g_RenderModelVtable              DAT_020f9818
#define g_FieldCamVtable                 DAT_020f99a8
#define g_EventCamVtable                 DAT_020f9a2c
#define g_ScreenFlowPendingReq           UNK_020f9aa8
#define g_FieldPropVtable                UNK_020fa108
#define g_FieldPropSubVtable             UNK_020fa130
#define g_QuestReadyState                DAT_020fa284
#define g_FieldNpcVtable                 DAT_020fa294
#define g_FieldNpcSubVtable              DAT_020fa2b0
#define g_QuestResIdFmt                  DAT_020fa388
#define g_QuestResPathFmt                DAT_020fa390
#define g_QuestEntityVtable              DAT_020fa3b4
#define g_StageOverlayPathFmt            DAT_020fa6e4
#define g_StagePortalVtable              DAT_020fa718
#define g_StagePortalSubVtable           DAT_020fa740
#define g_AreaCamVtable                  UNK_020fa898
#define g_FieldEnemyBaseVtable           UNK_020fa9a4
#define g_AreaCamKeyframeTag             UNK_020fc988
#define g_NetHeapHandle                  DAT_02101dd4
#define g_GfxRenderState                 DAT_0210579c
#define g_GfxIdentityMtx                 DAT_021057d8
#define g_FieldGameState                 DAT_02108c64
#define g_FieldGameStateUnk              UNK_02108c64
#define g_FieldDropSpawner               UNK_02108c68
#define g_FieldCamMgr                    DAT_02108c84
#define g_FieldCamMgrUnk                 UNK_02108c84
#define g_FieldActorTable                DAT_02108cf4
#define g_FieldActorTableUnk             UNK_02108cf4
#define g_FieldMinimapMgr                UNK_02108d08
#define g_StageWarpMgr                   DAT_02108d64
#define g_MissionEntryCountBuf           DAT_0210e248
#define g_FieldEnemyListMgr              DAT_0210e24c
#define g_MissionGroupCountBuf           DAT_0210e250
#define g_MissionHeaderCountBuf          DAT_0210e254
#define g_MissionAreaArgBuf              DAT_0210e258
#define g_MissionHeaderBuf               DAT_0210e25c
#define g_MissionEntryBuf                DAT_0210e2fc
#define g_MissionGroupBuf                DAT_0210f2fc
#define g_EnemyParamDB                   DAT_0211a1f4
#define g_ScreenFlowHookActive           UNK_0211a200
#define g_NetSessionMgr                  DAT_0211a210
#define g_NetPresenceState               DAT_0211a230
#define g_NetPresenceStateUnk            UNK_0211a230
#define g_NetPresenceSlots               UNK_0211a250
#define g_QuestLobbyState                DAT_0211a3b8
#define g_MissionRuleFlags               DAT_0211a3c4
#define g_QuestPeerReadyFlags            DAT_0211a3d4
#define g_QuestSaveState                 UNK_0211a500
#define g_NetOnlineState                 DAT_0211a51c
#define g_PartyMgr                       DAT_0211a52c
#define g_PartyMgrUnk                    UNK_0211a52c
#define g_MaterialCapEnabled             DAT_0211a530
#define g_GimmickGlobalStatePtr          DAT_0211a61c
#define g_FieldRngState                  DAT_0211c844

extern MissionBonusWeight DAT_020ed720[];
extern const s16 DAT_020ed83c[];
extern s16 UNK_020ed83c[];
extern const s8 DAT_020f25d4[];
extern s8 UNK_020f2870[];
extern s32 UNK_020f2880[];
extern QuestResPathTables DAT_020f2910;
extern QuestResDirTable4 DAT_020f2928;
extern s32 DAT_020f2dd0[][5];
extern const RoomKindMaskTable UNK_020f2edc;
extern const AreaCamPresetRow DAT_020f2f3c[];
extern s8 DAT_020f3060[4][4][11];
extern const char DAT_020f9770[];
extern u8 DAT_020f9818[];
extern u8 DAT_020f99a8[];
extern u8 DAT_020f9a2c[];
extern s32 UNK_020f9aa8;
extern u8 UNK_020fa108[];
extern u8 UNK_020fa130[];
extern QuestReadyState DAT_020fa284;
extern u8 DAT_020fa294[];
extern u8 DAT_020fa2b0[];
extern const char DAT_020fa388[];
extern const char DAT_020fa390[];
extern u8 DAT_020fa3b4[];
extern char DAT_020fa6e4[];
extern u8 DAT_020fa718[];
extern u8 DAT_020fa740[];
extern u8 UNK_020fa898[];
extern u8 UNK_020fa9a4[];
extern s32 UNK_020fc988;
extern s32 DAT_02101dd4;
extern GfxRenderState DAT_0210579c;
extern s32 DAT_021057d8[];
extern FieldGameState *DAT_02108c64;
extern FieldGameState *UNK_02108c64;
extern void *UNK_02108c68;
extern FieldCamManager *DAT_02108c84;
extern void *UNK_02108c84;
extern void *DAT_02108cf4;
extern void *UNK_02108cf4;
extern void *UNK_02108d08;
extern void *DAT_02108d64;
extern u8 DAT_0210e248[];
extern void *DAT_0210e24c;
extern u8 DAT_0210e250[];
extern u8 DAT_0210e254[];
extern u8 DAT_0210e258[];
extern u8 DAT_0210e25c[];
extern u8 DAT_0210e2fc[];
extern u8 DAT_0210f2fc[];
extern EnemyParamDatabase *DAT_0211a1f4;
extern s32 UNK_0211a200;
extern NetSessionManager DAT_0211a210;
extern NetPresenceHeader DAT_0211a230;
extern NetPresenceHeader UNK_0211a230;
extern NetPresenceSlot UNK_0211a250[];
extern QuestLobbyState DAT_0211a3b8;
extern s8 DAT_0211a3c4[];
extern s32 DAT_0211a3d4[];
extern s32 UNK_0211a500[];
extern u8 DAT_0211a51c[];
extern PartyManagerHeader *DAT_0211a52c;
extern PartyManagerHeader *UNK_0211a52c;
extern s32 DAT_0211a530;
extern s32 *DAT_0211a61c;
extern u64 DAT_0211c844[3];

/* =========================================================================
 * External Callee Bridges & Prototypes
 * ========================================================================= */
#define Math_DivS32                      FUN_0200a3a0
#define ModelRes_InitMesh                FUN_02018a84
#define ModelRes_GetBounds               FUN_02018e34
#define ModelRes_GetId                   FUN_02018eec
#define Gfx_FlushRenderState             FUN_02019784
#define Gfx_SetPosition                  FUN_020197fc
#define Gfx_SetScale                     FUN_0201982c
#define Gfx_DrawMesh                     FUN_0201a178
#define Gfx_DrawIndexedModel             FUN_0201c5fc
#define Actor_GetModelRes                FUN_0201d774
#define FieldProp_InitBase               FUN_0203020c
#define FieldProp_GetPosition            FUN_020302e8
#define FieldObj_DestroyBase             FUN_020303bc
#define FieldProp_SetBounds              FUN_020304b8
#define FieldProp_GetOwner               FUN_0203068c
#define FieldSubObj_Dtor                 FUN_020306fc
#define FieldGimmick_TestSubCond         FUN_02030700
#define FieldGimmick_TriggerOutput       FUN_02030808
#define FieldObj_BuildNetId              FUN_02030da8
#define FieldArea_BuildKey               FUN_020316e8
#define StageCtrl_GetInstance            FUN_02031a74
#define StageCtrl_IsReady                FUN_02031c44
#define StageCtrl_GetRoomSettings        FUN_02031ce8
#define StageCtrl_RequestTransition      FUN_02031f88
#define FieldGame_GetRoomHeaderCount     FUN_02032bd4
#define FieldGame_IsRoomLocked           FUN_0203306c
#define FieldGame_IsRoomCleared          FUN_020330dc
#define FieldDrop_SpawnItem              FUN_02033430
#define FieldNpc_BindPrimaryRes          FUN_02033dec
#define FieldNpc_BindSecondaryRes        FUN_02033e0c
#define FieldNpc_ApplyCombinedRes        FUN_02033e74
#define AreaCam_CommitTransform          FUN_0203454c
#define Vec3_Assign                      FUN_02034680
#define FieldHandleMgr_GetInstance       FUN_02034b78
#define FieldHandleMgr_Release           FUN_02035144
#define FieldActorTable_GetEntry         FUN_020352a4
#define FieldActorEntry_AsEnemy          FUN_020352c0
#define FieldEntity_Show                 FUN_020357e8
#define NetPacket_InitHeader             FUN_02036094
#define NetPacket_SetMeta                FUN_020360a4
#define Vec3_Sub                         FUN_02036348
#define Vec3_Add                         FUN_0203647c
#define FieldEffect_InitSpawn            FUN_0203666c
#define Vec3_AddInPlace                  FUN_02036848
#define FieldEntity_ResetTransform       FUN_02036af0
#define Vec3_LengthSq                    FUN_02037390
#define FieldCamMgr_ReleaseRes           FUN_02037d20
#define FieldActor_ResetCollision        FUN_02038154
#define CharProfile_PackSummary          FUN_020381f4
#define CharProfile_InitSummary          FUN_02038a84
#define FieldNpc_DestroyBase             FUN_02038e00
#define PlayerActor_SetUpdateCallback    FUN_02039050
#define PlayerActor_DestroyRemote        FUN_02039058
#define PlayerActor_SetPaused            FUN_02039068
#define PlayerActor_IsActionLocked       FUN_020390f4
#define PlayerActor_PlayAction           FUN_02039108
#define PlayerActor_PlayBlendedAction    FUN_02039140
#define PlayerActor_ResetAnimPhase       FUN_020391cc
#define FieldActorEntry_AsPlayer         FUN_02039200
#define EquipSlot_Pack                   FUN_02039534
#define EquipSlot_Init                   FUN_0203955c
#define ItemKey_HasCategory              FUN_0203a820
#define PlayerActor_ResetCombatFlags     FUN_0203a834
#define PlayerActor_SetTargetLock        FUN_0203a9a4
#define PlayerActor_ApplyHitReaction     FUN_0203aa58
#define PlayerActor_IsIncapacitated      FUN_0203ae60
#define PlayerActor_TriggerSfx           FUN_0203b8ec
#define PlayerActor_IsVisible            FUN_0203bf3c
#define PlayerActor_ClearHitbox          FUN_0203bfb4
#define PlayerActor_DestroyLocal         FUN_0203c2a8
#define FieldMinimap_RemoveMarker        FUN_0203eee4
#define CameraBase_Ctor                  FUN_020407cc
#define StageWarpMgr_GetPortals          FUN_02041b2c
#define MotionCtrl_GetDisplacement       FUN_02042668
#define FieldEffect_Spawn                FUN_02046d94
#define FieldEffect_Release              FUN_020472bc
#define FieldEnemy_InitBase              FUN_0204734c
#define FieldHazard_IsActive             FUN_0204771c
#define FieldActorMgr_GetInstance        FUN_0204a580
#define FieldActorMgr_UnbindSlot         FUN_0204a670
#define Sound_PlaySe                     FUN_0204a88c
#define FieldProp_UpdateBase             FUN_0204b5cc
#define FieldProp_DrawDefault            FUN_0204c048
#define FieldTimer_Schedule              FUN_02050018
#define CombatResList_GetActive          FUN_02050cfc
#define MissionProp_CheckTrigger         FUN_020510dc
#define MissionCtrl_OnSpecialProp        FUN_020510f4
#define MissionCtrl_PostUpdate           FUN_020511a0
#define MissionCtrl_ChangeState          FUN_02051358
#define FieldEnemyList_GetStartId        FUN_02051bd4
#define FieldEnemyList_GetCount          FUN_02051c10
#define Mtx_RotY33                       FUN_0205abac
#define Math_Atan2Fx                     FUN_0205c9e4
#define Display_ResetLayer00             FUN_0205dee0
#define Display_ResetLayer01             FUN_0205def4
#define Display_ResetLayer02             FUN_0205df08
#define Display_ResetLayer03             FUN_0205df2c
#define Display_ResetLayer04             FUN_0205df50
#define Display_ResetLayer05             FUN_0205df64
#define Display_ResetLayer06             FUN_0205df78
#define Display_ResetLayer07             FUN_0205df8c
#define Display_ResetLayer08             FUN_0205dfa0
#define Display_ResetLayer09             FUN_0205dfb4
#define Display_ResetLayer10             FUN_0205dfc8
#define Display_ResetLayer11             FUN_0205dfdc
#define Display_ResetLayer12             FUN_0205e004
#define StageDesc_SetBand                FUN_0206d0c4
#define QuestState_IsSpecial             FUN_0206d158
#define RoomDesc_Init                    FUN_0206d188
#define AreaConfig_Reset                 FUN_0206d198
#define AreaConfig_SetParams             FUN_0206d1ec
#define AreaCode_Validate                FUN_0206d1fc
#define AreaCode_EncodePartA             FUN_0206d248
#define AreaCode_EncodePartB             FUN_0206d27c
#define AreaCode_EncodePartC             FUN_0206d2b0
#define QuestSave_ParseSelection         FUN_0206d3dc
#define FieldRoom_ValidateDesc           FUN_0206d45c
#define MissionCtrl_RegisterTables       FUN_0206d60c
#define MissionCtrl_RandRange            FUN_0206d9f4
#define MissionCtrl_OnRoomCleared        FUN_0206dba8
#define PropModelSlot_SetDrawCb          FUN_0206e728
#define PlayerActor_KnockbackTickA       FUN_0206ed5c
#define PlayerActor_KnockbackTickB       FUN_0206ee80
#define PopupRequest_Init                FUN_0206f558
#define PlayerActor_BuildStatSnapshot    FUN_0206f750
#define PlayerActor_LevelUpFollowup      FUN_02070760
#define BgmSequencer_FindGroup           FUN_02070f94
#define FieldCam_RandShakeSample         FUN_02071188
#define DamagePopupMgr_GetInstance       FUN_020718e0
#define DamagePopupMgr_Enqueue           FUN_020719d8
#define DamagePopup_SplitDigits          FUN_02071be4
#define DamagePopup_GetDigitGlyph        FUN_02071c64
#define EventCam_ApplyPreset             FUN_02072124
#define FieldCache_Init                  FUN_020728a0
#define FieldCache_GetEntry              FUN_020728d4
#define ScreenFlow_OnEnter               FUN_02072ba4
#define ScreenFlow_OnExit                FUN_02072bd0
#define ScreenFlow_OnUpdate              FUN_02072bf8
#define ScreenFlow_TickTransition        FUN_02072d60
#define ScreenFlow_DeferredHook          FUN_02072dac
#define NetSession_GetLocalSlot          FUN_02073198
#define NetSession_IsPeerConnected       FUN_02073218
#define NetPresence_IsReady              FUN_020736a0
#define NetPresence_InitPayload          FUN_020737a0
#define NetPresence_OnPeersChanged       FUN_020737c0
#define QuestLobby_GetPendingParams      FUN_02073974
#define NetOffline_Ctor                  FUN_02073d0c
#define NetWifi_Ctor                     FUN_02073de4
#define WifiLobby_GetLocalSlot           FUN_02073fd8
#define WifiAckReply_Init                FUN_02074984
#define NetLocal_Ctor                    FUN_02074a48
#define NetLocal_UpdatePhase0            FUN_02074c4c
#define NetLocal_UpdatePhase1            FUN_02074c80
#define NetLocal_UpdatePhase2            FUN_02074cb8
#define FieldPropSub_Init                FUN_02076574
#define FieldProp_BuildBounds            FUN_02076c4c
#define FieldPropSub_PlayAnim            FUN_02076c58
#define StagePortalSub_Dtor              FUN_02076f90
#define FieldChest_CanOpen               FUN_02077664
#define QuestRng_GetInstance             FUN_020780f4
#define FieldActor_GetLocalId            FUN_02078158
#define QuestRng_NextRange               FUN_0207816c
#define FieldActor_IsPlayerId            FUN_02078188
#define FieldActor_IsEnemyId             FUN_02078198
#define FieldActor_IsNpcId               FUN_020781b0
#define CharSave_InitQuestFlags          FUN_020783b0
#define QuestStartDesc_Init              FUN_020787c0
#define QuestLobby_IsSpecialReady        FUN_02078a98
#define QuestLobby_GetStatePair          FUN_02078b3c
#define FieldNpc_Unregister              FUN_02078d90
#define QuestResLoader_OnAsyncDone       FUN_020799a0
#define QuestEntity_CleanupVisuals       FUN_02079f10
#define QuestEntity_CleanupSpecial       FUN_0207a070
#define FieldHazard_UpdateBase           FUN_0207a5dc
#define FieldArea_KeysEqual              FUN_0207f45c
#define FieldProp_DrawSpecial            FUN_020800a4
#define FieldProp_DrawNormal             FUN_0208011c
#define FieldProp_SyncTransform          FUN_02080330
#define StageOverlayRes_OnLoaded         FUN_02080b10
#define StageOverlayRes_Unload           FUN_02080b24
#define StagePortal_Cleanup              FUN_020819d8
#define RoomGen_Ctor                     FUN_02081e40
#define RoomGen_Dtor                     FUN_02081ea4
#define RoomGen_ApplyBossOverride        FUN_02081f4c
#define RoomGen_GrowPath                 FUN_02082050
#define RoomGen_AttachCell               FUN_0208209c
#define RoomGen_FinalizeGraph            FUN_020821d0
#define RoomGen_ConvertToMap             FUN_02082364
#define RoomMapEntry_Init                FUN_0208286c
#define RoomMap_CommitDescriptor         FUN_02082be4
#define RoomMap_ApplyFallbackMode        FUN_02082c78
#define RoomMap_GetEntryByIdx            FUN_02082fac
#define RoomGen_RandRange                FUN_020832b4
#define RoomGen_GetGridCell              FUN_02083350
#define RoomGen_InitQuotas               FUN_02083378
#define RoomGen_ConsumeQuota             FUN_0208340c
#define RoomMap_DirToIndex               FUN_020834c0
#define RoomCellList_Init                FUN_020834f0
#define RoomCellList_Push                FUN_02083504
#define RoomCellList_GetAt               FUN_02083534
#define RoomCellList_GetFirst            FUN_02083544
#define RoomCellList_PopBack             FUN_02083564
#define RoomCellList_Shuffle             FUN_02083590
#define ItemParam_FindWeapon             FUN_02084568
#define ItemParam_FindArmor              FUN_020845a8
#define ItemParam_FindUnit               FUN_020845fc
#define ItemParam_FindMagOrTool          FUN_02084638
#define ItemSlot_HasQuantity             FUN_02084900
#define QuestSave_Begin                  FUN_02084b34
#define NetOnline_IsOffline              FUN_02084be4
#define NetOnline_IsLocalArea            FUN_02084be8
#define NetOnline_IsMultiplayer          FUN_02084bf8
#define NetOnline_IsHost                 FUN_02084c2c
#define NetOnline_GetLocalPeerIdx        FUN_02084cc0
#define NetOnline_IsConnected            FUN_02084ce8
#define PartyMgr_GetActivePeerCount      FUN_02085438
#define PartyMgr_GetPeerActorInfo        FUN_0208555c
#define PartyMgr_GetSlotStatus           FUN_020855fc
#define PartyMgr_GetPeerMetric           FUN_0208641c
#define SaveMgr_GetInstance              FUN_02086e3c
#define SaveMgr_OnSlotLoaded             FUN_02086ecc
#define CharSave_UpdateTimestamp         FUN_02086f80
#define SaveMgr_PrepareWrite             FUN_02086ff0
#define SaveMgr_GetActiveCharSave        FUN_020870c4
#define SaveMgr_HasActiveChar            FUN_02087138
#define SysSave_ResetDefaults            FUN_020871b0
#define SysSave_Ctor                     FUN_02087384
#define CharSave_ResetStorage            FUN_02091880
#define FieldAudio_GetInstance           FUN_02096488
#define FieldAudio_PlayActorCue          FUN_02096af8
#define FieldActorEntry_AsNpc            FUN_0209a4b4
#define QuestMgr_OnResLoaded             FUN_0209cc0c
#define QuestMgr_StartQuest              FUN_0209ccd4
#define QuestMgr_GetAreaCode             FUN_0209ce58
#define CharSave_GetClassType            FUN_0209e350
#define SaveMgr_RefreshHud               FUN_020a0e1c
#define Sound_PlayFieldSe                FUN_020a1218
#define ScreenFlow_RegisterHook          FUN_020a53c8
#define SaveListView_Init3               FUN_020b0528
#define SaveListView_Init4               FUN_020b0960
#define NetPresence_ClearSlot            FUN_020b3bc0
#define NetPresence_IsSlotDirty          FUN_020b3bc8
#define NetPresence_PackSlot             FUN_020b3bd8
#define ScreenProj_WorldToScreen         FUN_020b8118
#define FileSys_LoadAsync                FUN_020ba0c8
#define FileSys_LoadOverlayAsync         FUN_020ba174
#define FileSys_GetFileSize              FUN_020ba288
#define FileSys_LoadSync                 FUN_020ba2d4
#define FileSys_ParseArchive             FUN_020ba440
#define psz_free_buf                     FUN_020ba8b4
#define psz_new_aligned                  FUN_020ba8bc
#define psz_new_net                      FUN_020ba918
#define psz_delete_npc                   FUN_020ba940
#define NetTransport_SendPacket          FUN_020bce3c
#define WifiSession_NotifyJoin           FUN_020bde84
#define NetProfile_GetLocalId            FUN_020c0788
#define NetProfile_GetLocalPos           FUN_020c0ca8
#define WifiAuth_VerifyPeerJoin          FUN_020c0da8
#define Heap_AllocAligned                FUN_020c13c8
#define AudioBgm_PlayTrack               FUN_020c18d8
#define ScreenFade_Start                 FUN_020c2d94
#define ScreenFade_IsActive              FUN_020c2e38
#define ScreenFade_Cancel                FUN_020c3064
#define Sprite2D_Draw                    FUN_020c32b4
#define CharName_Init                    FUN_020c4434
#define FlashSave_IsReady                FUN_020c4848
#define FlashSave_WriteSlot              FUN_020c4870
#define FlashSave_ReadSlot               FUN_020c49e8
#define FlashSave_GetLastError           FUN_020c4ec8
#define WifiSession_CanAcceptJoins       FUN_020e2628

extern s32 FUN_0200a3a0(s32 numer, s32 denom);
extern void FUN_02018a84(void *dst, void *resource);
extern void FUN_02018e34(void *res, u32 *out_a, u32 *out_b);
extern u32 FUN_02018eec(void *res);
extern void FUN_02019784(void);
extern void FUN_020197fc(void *pos);
extern void FUN_0201982c(void *scale);
extern void FUN_0201a178(void *mesh_data);
extern void FUN_0201c5fc(void *resource, s32 param_a, s32 param_b, s32 flag);
extern void *FUN_0201d774(void *actor);
extern void FUN_0203020c(void *prop, void *source, s32 kind);
extern void FUN_020302e8(VecFx32 *out_pos, void *prop);
extern void FUN_020303bc(void *obj);
extern void FUN_020304b8(void *prop, void *bounds);
extern s32 FUN_0203068c(void *prop);
extern void FUN_020306fc(void *sub);
extern s32 FUN_02030700(void *cond);
extern void FUN_02030808(void *out, s32 a, s32 b);
extern void FUN_02030da8(void *out_id, void *obj);
extern void FUN_020316e8(void *out_key, void *area_state);
extern void *FUN_02031a74(void);
extern s32 FUN_02031c44(void *ctrl);
extern void FUN_02031ce8(void *out_settings, void *ctrl);
extern void FUN_02031f88(void *ctrl, s32 x, s32 y, s32 c, s32 d);
extern s32 FUN_02032bd4(void *game_state);
extern s32 FUN_0203306c(void *game_state);
extern s32 FUN_020330dc(void *game_state);
extern s32 FUN_02033430(void *spawner, s32 a, s32 b, s32 item_id);
extern void FUN_02033dec(void *mgr, void *obj, u16 res_id);
extern void FUN_02033e0c(void *mgr, void *obj, u16 res_a, u16 res_b);
extern void FUN_02033e74(void *mgr, void *obj, u16 res_id);
extern void FUN_0203454c(void *cam);
extern void FUN_02034680(volatile void *dst, const volatile void *src);
extern void *FUN_02034b78(void);
extern void FUN_02035144(void *mgr, s32 handle);
extern void *FUN_020352a4(void *table, s32 actor_id);
extern FieldEnemyActor *FUN_020352c0(void *entry);
extern void FUN_020357e8(void *entity);
extern void FUN_02036094(void *pkt);
extern void FUN_020360a4(void *pkt, s32 group, s32 sub, s32 size);
extern void FUN_02036348(VecFx32 *out, VecFx32 *a, VecFx32 *b);
extern void FUN_0203647c(VecFx32 *out, const VecFx32 *a, const VecFx32 *b);
extern void FUN_0203666c(void *effect);
extern void FUN_02036848(VecFx32 *dst, VecFx32 *addend);
extern void FUN_02036af0(void *entity);
extern void FUN_02037390(s32 *out_dist, VecFx32 *delta);
extern void FUN_02037d20(void *mgr, u32 res_id);
extern void FUN_02038154(void *actor);
extern void FUN_020381f4(void *dst, void *src);
extern void FUN_02038a84(void *dst);
extern void FUN_02038e00(void *npc);
extern void FUN_02039050(void *actor, void (*cb)(void));
extern void FUN_02039058(void *actor);
extern void FUN_02039068(void *actor, s32 paused);
extern s32 FUN_020390f4(void *actor);
extern s32 FUN_02039108(void *actor, s32 action, u32 bank, s32 param);
extern s32 FUN_02039140(void *actor, s32 action, u32 bank, s32 blend);
extern s32 FUN_020391cc(void *actor, s32 phase);
extern PlayerActor *FUN_02039200(void *entry);
extern void FUN_02039534(void *dst, void *src);
extern void FUN_0203955c(void *slot);
extern s32 FUN_0203a820(void *key, s32 category);
extern void FUN_0203a834(void *actor);
extern void FUN_0203a9a4(void *actor, s32 lock_val);
extern void FUN_0203aa58(void *actor, s32 kind, void *stat_block);
extern s32 FUN_0203ae60(void *actor);
extern void *FUN_0203b8ec(void *actor, s32 sfx_id, s32 param);
extern s32 FUN_0203bf3c(void *actor);
extern void FUN_0203bfb4(void *actor);
extern void FUN_0203c2a8(void);
extern void FUN_0203eee4(void *minimap, u8 slot_byte);
extern void FUN_020407cc(void *cam);
extern RoomWarpPortals *FUN_02041b2c(void *warp_mgr);
extern void FUN_02042668(void *motion, VecFx32 *out_offset);
extern void *FUN_02046d94(void *effect, s32 group, s32 flags);
extern void FUN_020472bc(void *fx);
extern void FUN_0204734c(void *enemy);
extern s32 FUN_0204771c(void *hazard);
extern void *FUN_0204a580(void);
extern void FUN_0204a670(void *mgr, s32 slot);
extern void FUN_0204a88c(s32 a, s32 b, s32 c, s32 d, s32 e);
extern s32 FUN_0204b5cc(void *prop);
extern void FUN_0204c048(void *prop);
extern void FUN_02050018(s32 delay, void (*cb)(void *, s32), void *ctx, s32 arg);
extern CombatResList *FUN_02050cfc(void);
extern s32 FUN_020510dc(void *entry);
extern void FUN_020510f4(void *ctrl);
extern void FUN_020511a0(void *ctrl);
extern void FUN_02051358(void *ctrl, s32 next_state);
extern s32 FUN_02051bd4(void *mgr, s32 group);
extern s32 FUN_02051c10(void *mgr);
extern void FUN_0205abac(void *mtx, s32 sin_val, s32 cos_val);
extern s16 FUN_0205c9e4(s32 dx, s32 dz);
extern void FUN_0205dee0(void);
extern void FUN_0205def4(void);
extern void FUN_0205df08(void);
extern void FUN_0205df2c(void);
extern void FUN_0205df50(void);
extern void FUN_0205df64(void);
extern void FUN_0205df78(void);
extern void FUN_0205df8c(void);
extern void FUN_0205dfa0(void);
extern void FUN_0205dfb4(void);
extern void FUN_0205dfc8(void);
extern void FUN_0205dfdc(void);
extern void FUN_0205e004(void);
extern void FUN_0206d0c4(void *mgr, s32 area, s32 band);
extern s32 FUN_0206d158(void *state_pair);
extern void FUN_0206d188(void *desc, s32 a, s32 b, s32 c, s32 d, s32 e);
extern void FUN_0206d198(void *cfg);
extern void FUN_0206d1ec(void *cfg, s32 val, s32 mode, s32 a, s32 b, s32 c);
extern s32 FUN_0206d1fc(const AreaCodeFields *code);
extern s32 FUN_0206d248(s8 *out_ch, s32 val);
extern s32 FUN_0206d27c(s8 *out_ch, s32 val);
extern s32 FUN_0206d2b0(s8 *out_ch, s32 val);
extern s32 FUN_0206d3dc(void *desc_words, s32 *out_sel);
extern s32 FUN_0206d45c(void *desc_words);
extern void FUN_0206d60c(void *ctrl, void *table_desc);
extern u32 FUN_0206d9f4(void *ctrl, s32 bound);
extern void FUN_0206dba8(void *ctrl);
extern void FUN_0206e728(void *slot, void (*draw_cb)(void *));
extern void FUN_0206ed5c(void);
extern void FUN_0206ee80(void);
extern void FUN_0206f558(void *req);
extern void *FUN_0206f750(void *out_snap, const void *stat_block);
extern void FUN_02070760(void *actor, s32 arg);
extern s32 FUN_02070f94(void *seq);
extern s32 FUN_02071188(void);
extern DamagePopupMgr *FUN_020718e0(void);
extern s32 FUN_020719d8(void *mgr, void *req);
extern void FUN_02071be4(void *mgr, s16 *out_digits, s32 amount);
extern s16 FUN_02071c64(void *mgr, void *req, s32 digit);
extern void FUN_02072124(void *cam, s32 preset);
extern void FUN_020728a0(void *cache);
extern FieldCacheEntry *FUN_020728d4(void *cache, s32 idx);
extern void FUN_02072ba4(ScreenFlowMgr *mgr, s32 state);
extern void FUN_02072bd0(ScreenFlowMgr *mgr, s32 state);
extern void FUN_02072bf8(ScreenFlowMgr *mgr, s32 state);
extern void FUN_02072d60(ScreenFlowMgr *mgr);
extern void FUN_02072dac(void);
extern s32 FUN_02073198(void);
extern s32 FUN_02073218(s32 peer_slot);
extern s32 FUN_020736a0(void);
extern void FUN_020737a0(void *payload);
extern void FUN_020737c0(void);
extern s32 FUN_02073974(s32 *out_mode, s32 *out_level, u16 *out_key);
extern void *FUN_02073d0c(void *obj, s32 heap);
extern void *FUN_02073de4(void *obj, s32 heap);
extern s32 FUN_02073fd8(void *session);
extern void FUN_02074984(void *reply);
extern void *FUN_02074a48(void *obj, s32 heap);
extern void FUN_02074c4c(void *ctrl);
extern void FUN_02074c80(void *ctrl);
extern void FUN_02074cb8(void *ctrl);
extern void FUN_02076574(void *sub, s32 owner, s32 arg);
extern void FUN_02076c4c(void *out_bounds, s32 cfg_val);
extern void FUN_02076c58(void *sub, s32 channel, s32 anim_id);
extern void FUN_02076f90(void *sub);
extern s32 FUN_02077664(void *chest);
extern void *FUN_020780f4(void);
extern s32 FUN_02078158(void);
extern u32 FUN_0207816c(void *rng, u32 bound);
extern s32 FUN_02078188(s32 actor_id);
extern s32 FUN_02078198(s32 actor_id);
extern s32 FUN_020781b0(s32 actor_id);
extern void FUN_020783b0(void *flags);
extern void FUN_020787c0(void *desc);
extern s32 FUN_02078a98(void);
extern void FUN_02078b3c(void *out_pair);
extern void FUN_02078d90(void *npc, s32 slot);
extern void FUN_020799a0(void);
extern void FUN_02079f10(void *entity);
extern void FUN_0207a070(void *entity);
extern s32 FUN_0207a5dc(void *hazard);
extern s32 FUN_0207f45c(void *a, void *b);
extern void FUN_020800a4(void *prop);
extern void FUN_0208011c(void *prop);
extern void FUN_02080330(void *prop);
extern void FUN_02080b10(void);
extern void FUN_02080b24(StageOverlayRes *res);
extern void FUN_020819d8(void *portal);
extern RoomGenState *FUN_02081e40(void *raw_mem);
extern void FUN_02081ea4(void *gen);
extern void FUN_02081f4c(void *gen, void *settings, s32 seed_param);
extern s32 FUN_02082050(void *gen, void *cell, s32 amount);
extern void FUN_0208209c(void *gen, void *cell, s32 depth);
extern void FUN_020821d0(void *gen);
extern s32 FUN_02082364(void *gen, void *layout, s32 count, void *input);
extern void FUN_0208286c(void *entry);
extern void FUN_02082be4(void *map, void *desc, s32 rare_mode);
extern void FUN_02082c78(void *map, s32 mode);
extern RoomMapEntry *FUN_02082fac(void *map, s32 room_idx);
extern u32 FUN_020832b4(u32 bound);
extern RoomGenCell *FUN_02083350(void *grid, s32 x, s32 y);
extern void FUN_02083378(void *gen, s32 rooms, s32 branches);
extern void FUN_0208340c(void *gen, s32 used);
extern s32 FUN_020834c0(s32 dir);
extern void FUN_020834f0(void *list);
extern void FUN_02083504(void *list, void *cell);
extern RoomGenCell *FUN_02083534(void *list, u32 idx);
extern RoomGenCell *FUN_02083544(void *list);
extern RoomGenCell *FUN_02083564(void *list);
extern void FUN_02083590(void *list);
extern ItemWeaponParam *FUN_02084568(void *key);
extern ItemU16Bitfield *FUN_020845a8(void *key);
extern ItemU8Bitfield *FUN_020845fc(void *key);
extern u16 *FUN_02084638(void *key);
extern s32 FUN_02084900(void *slot);
extern void FUN_02084b34(void);
extern s32 FUN_02084be4(void *net_state);
extern s32 FUN_02084be8(void *net_state);
extern s32 FUN_02084bf8(void *net_state);
extern s32 FUN_02084c2c(void *net_state);
extern s32 FUN_02084cc0(void *net_state);
extern s32 FUN_02084ce8(void *net_state);
extern s32 FUN_02085438(void);
extern PartyPeerActorInfo *FUN_0208555c(s32 peer_id);
extern s32 FUN_020855fc(s32 slot);
extern u16 FUN_0208641c(s32 peer_id);
extern SaveManager *FUN_02086e3c(void);
extern void FUN_02086ecc(void *mgr, s16 tag);
extern void FUN_02086f80(void *timestamp_ptr);
extern void FUN_02086ff0(void *mgr);
extern CharSaveProfile *FUN_020870c4(void *mgr);
extern s32 FUN_02087138(void *mgr);
extern void FUN_020871b0(void *sys_save);
extern void FUN_02087384(void *sys_save);
extern void FUN_02091880(void *storage);
extern void *FUN_02096488(void);
extern void FUN_02096af8(void *audio, s32 cue_id, s32 flag);
extern FieldNpcHeadingObj *FUN_0209a4b4(void *entry);
extern void FUN_0209cc0c(s32 handle);
extern void FUN_0209ccd4(void *desc);
extern s32 FUN_0209ce58(s32 quest_id);
extern s32 FUN_0209e350(void *char_save);
extern void FUN_020a0e1c(void);
extern void FUN_020a1218(s32 sfx_id);
extern s32 FUN_020a53c8(void (*hook)(void));
extern void FUN_020b0528(void *view, void *buf, s32 a, s32 b);
extern void FUN_020b0960(void *view, void *buf_a, void *buf_b, s32 a, s32 b);
extern void FUN_020b3bc0(void *slot);
extern s32 FUN_020b3bc8(void *slot);
extern void FUN_020b3bd8(void *dst, s32 profile_id, void *char_save, void *pos);
extern s32 FUN_020b8118(VecFx32 *world_pos, s32 *out_x, s32 *out_y);
extern s32 FUN_020ba0c8(char *path, void *buf, void (*cb)(void), void *ctx);
extern s32 FUN_020ba174(char *path, void (*cb)(void), void *ctx, s32 align);
extern s32 FUN_020ba288(char *path);
extern void FUN_020ba2d4(char *path, void *buf);
extern s32 FUN_020ba440(void *buf);
extern void FUN_020ba8b4(void *ptr);
extern void *FUN_020ba8bc(u32 size, s32 align);
extern void *FUN_020ba918(u32 size);
extern void FUN_020ba940(void *ptr);
extern void FUN_020bce3c(void *pkt);
extern void FUN_020bde84(s32 session_handle);
extern s32 FUN_020c0788(void);
extern void FUN_020c0ca8(void *out_pos);
extern s32 FUN_020c0da8(void *key, s32 a, s32 b, void *pay_a, void *pay_b, s32 *out_err);
extern void *FUN_020c13c8(s32 heap_id, s32 size, s32 align);
extern void FUN_020c18d8(s32 track_id, s32 priority);
extern void FUN_020c2d94(s32 a, s32 b, s32 c);
extern s32 FUN_020c2e38(void);
extern void FUN_020c3064(s32 param);
extern void FUN_020c32b4(void *sprite, s32 layer);
extern void FUN_020c4434(void *name_buf);
extern s32 FUN_020c4848(void);
extern s32 FUN_020c4870(s32 slot_id, void *buf, s32 flag);
extern s32 FUN_020c49e8(s32 slot_id, void *dst);
extern s32 FUN_020c4ec8(void);
extern s32 FUN_020e2628(void);

/* =========================================================================
 * Batch 13B Target Function Bridges (#define DomainName FUN_<addr>)
 * ========================================================================= */
/* Subsystem 1 */
#define ItemParam_GetStarRarity          FUN_02050adc
#define CombatResList_AppendFromActor    FUN_02050d64
#define FieldMissionCtrl_Ctor            FUN_02050e5c
#define FieldMissionCtrl_RollBonusCounts FUN_02050ed0
#define FieldMissionCtrl_SetupAreaTables FUN_02050f8c
#define FieldMissionCtrl_ScanSpecialProps FUN_02051050
#define FieldMissionCtrl_UpdateState     FUN_0205115c
#define FieldMissionCtrl_TryEnterRoom    FUN_0205120c
#define FieldMissionCtrl_ExitState       FUN_02051314
#define DisplayLayers_ResetAll           FUN_02051c70
#define FieldSpawnTable_CopyEntryById    FUN_020525b8

/* Subsystem 2 */
#define AreaCode_FormatString            FUN_0206d2e4
#define AreaConfig_ApplyPreset           FUN_0206d4bc
#define FieldMissionCtrl_CheckRoomTrigger FUN_0206dafc
#define EnemySpawnGroup_TickActivate     FUN_0206e248
#define ModelRenderObj_DrawWithCallbacks FUN_0206e454
#define ModelRenderObj_Ctor              FUN_0206e4d0
#define ModelRenderObj_DrawMesh          FUN_0206e5d8
#define EnemyParamDB_GetEntryById        FUN_0206e930
#define PlayerActor_StartKnockbackA      FUN_0206eca0
#define PlayerActor_StartKnockbackB      FUN_0206edc4
#define PlayerActor_StartStagger         FUN_0206f1e0
#define PlayerActor_SpawnBuffEffectA     FUN_0206f570
#define PlayerActor_SpawnBuffEffectB     FUN_0206f5f0
#define PlayerActor_RecoverHpPp          FUN_0206f6bc
#define PlayerActor_ClearStatusSlots     FUN_0206ffbc
#define PlayerActor_ShowLevelUpRecovery  FUN_02070650
#define PlayerActor_StartEmoteAction     FUN_02070980

/* Subsystem 3 */
#define BgmSequencer_StartPhase          FUN_02070dd0
#define BgmSequencer_AdvancePhase        FUN_02070e6c
#define FieldCam_ApplyShakeOffset        FUN_020710a4
#define FieldCam_UpdateOrbit             FUN_020711bc
#define FieldCam_CtorA                   FUN_020715a8
#define FieldCam_CtorB                   FUN_020716fc
#define DamagePopup_InitEntry            FUN_02071ab8
#define DamagePopup_DrawCritDigits       FUN_02071eb0
#define DamagePopup_DrawExpDigits        FUN_02072020
#define EventCam_UpdateOrbit             FUN_02072178
#define EventCam_Ctor                    FUN_02072278
#define FieldCache_InsertOrUpdate        FUN_020729a4
#define ScreenFlow_Update                FUN_02072b34
#define ScreenFlow_RequestState          FUN_02072c20
#define ScreenFlow_AbortToFallback       FUN_02072d28
#define NetManager_InitMode              FUN_02072fec
#define NetPresence_UpdatePeers          FUN_020736b8
#define NetPresence_BroadcastSelf        FUN_02073744
#define WifiLobby_ProcessPendingJoins    FUN_020745ac
#define WifiLobby_HandlePeerAck          FUN_020749a4
#define NetLocalCtrl_Update              FUN_02074bf4

/* Subsystem 4 */
#define FieldActor_ReleaseAndRestore     FUN_02075bc4
#define FieldGimmick_TestCondition       FUN_020767ec
#define FieldGimmick_CountdownTrigger    FUN_02076990
#define FieldPropObj_Ctor                FUN_02076c60
#define FieldGate_CheckUnlock            FUN_020774dc
#define FieldChest_OpenOrSpawnDrop       FUN_020775cc
#define ActionPalette_CopySlots          FUN_020779b0
#define ActionPalette_LoadFromSave       FUN_02077b64
#define ActionPalette_SetSlot            FUN_02077cd8
#define ActionPalette_SwitchBank         FUN_02077d58
#define QuestLobby_StartOnlineQuest      FUN_02078810
#define QuestLobby_SetReadyMode          FUN_02078ae0
#define QuestLobby_CanStartMode          FUN_02078b6c
#define FieldNpcObj_Dtor                 FUN_02078e9c
#define FieldNpcObj_DeletingDtor         FUN_02078ef0
#define FieldNpcObj_SelectModelVariant   FUN_02078f88
#define QuestCam_UpdatePresetOrbit       FUN_02079534
#define QuestCam_BlendPreset             FUN_0207975c
#define QuestResLoader_BeginLoad         FUN_02079874
#define QuestResLoader_FormatPath        FUN_020798d4
#define QuestEntity_Dtor                 FUN_02079a50
#define QuestEntity_DeletingDtor         FUN_02079ab4

/* Subsystem 5 */
#define FieldHazard_TickEffects          FUN_0207b3ac
#define StageTileGrid_SetCellFlag        FUN_0207f34c
#define StatusDamage_CalcScaledDot       FUN_0207f808
#define QuestSync_SendEventPacket        FUN_0207ffe0
#define FieldPropRender_Draw             FUN_02080130
#define FieldPropRender_Update           FUN_020804fc
#define StageOverlayRes_RequestLoad      FUN_020808c4
#define MinimapGrid_CalcHorizontalBounds FUN_02080c54
#define StagePortalObj_DeletingDtor      FUN_02081018
#define StageSwitchObj_IncrementAndTrigger FUN_02081c3c
#define RoomGen_GenerateLayout           FUN_02081ea8
#define RoomGen_InitStartRoom            FUN_02081f98
#define RoomGen_ExpandBranch             FUN_02082228
#define RoomGen_SelectBossRoom           FUN_020822ac
#define RoomGen_PickNonRepeatingVariant  FUN_02082628
#define RoomMap_BuildFromSettings        FUN_02082a98
#define RoomMap_ApplyRoomTypeWithRareRoll FUN_02082b30
#define RoomMap_GetRoomKindMask          FUN_02082f20
#define RoomMap_GetWarpTarget            FUN_02082fd0
#define RoomMap_SelectFloorLayout        FUN_020831a0
#define RoomMap_ApplyProgressBand        FUN_02083244
#define RoomGen_RollBranchLength         FUN_020833ac
#define FieldActor_GetBossActor          FUN_020837e8
#define AreaCam_CaptureBossKeyframes     FUN_02083df4
#define AreaCam_ApplyPresetMode          FUN_020841d0
#define AreaCam_Ctor                     FUN_020842dc

/* Subsystem 6 */
#define QuestSave_CheckAndBegin          FUN_02084420
#define ItemParam_GetMaxStackCount       FUN_02084944
#define ItemSlot_GetQuantity             FUN_020849d4
#define ItemSlot_SetQuantity             FUN_02084a1c
#define PartyMgr_RemoveMember            FUN_02084e9c
#define PartyMgr_SetMemberPaused         FUN_02085488
#define PartyMgr_FindLastEligiblePeer    FUN_02085504
#define PartyMgr_GetActivePeerArea       FUN_020856f4
#define PartyMgr_CountPeersInArea        FUN_02085750
#define PartyMgr_IsSlotInCurrentArea     FUN_02085880
#define PartyNet_SendProfilePacket       FUN_02085f0c
#define PartyNet_SendActionPacket        FUN_02086180
#define FieldActor_GetHeadingById        FUN_02086868
#define FieldActor_FindNearestEnemy      FUN_02086b2c
#define FieldActor_CountEnemiesWithinDist FUN_02086cb8
#define SaveMgr_LoadCharacterSlot        FUN_02086e48
#define CharSave_ResetProfile            FUN_02086edc
#define SaveMgr_SaveCharacterSlot        FUN_0208703c
#define SaveMgr_LoadSystemData           FUN_02087150
#define SaveMgr_SaveSystemData           FUN_020871d8
#define CharSave_Ctor                    FUN_020872d8
#define SaveMgr_Ctor                     FUN_020873a8
#define FieldEnemyBase_Ctor              FUN_0208782c

/* Inter-batch cross-call prototypes for Batch 13B functions */
extern void FUN_0206ffbc(PlayerActor *actor);
extern s32 FUN_020710a4(FieldCamera *cam, VecFx32 *position);
extern s32 FUN_02072c20(ScreenFlowMgr *mgr, s32 request, s32 use_fade);
extern void FUN_020736b8(void);
extern void FUN_02073744(void);
extern void FUN_020798d4(QuestResLoader *loader, char *out_path);
extern void FUN_02081ea8(RoomGenState *gen, RoomGenSettings *settings);
extern void FUN_02081f98(RoomGenState *gen, s32 start_mode);
extern void FUN_02082228(RoomGenState *gen);
extern void FUN_020822ac(RoomGenState *gen, s32 shuffle_exit);
extern u32 FUN_020833ac(RoomGenState *gen, s32 remaining_limit);
extern FieldEnemyActor *FUN_020837e8();
extern s32 FUN_02085880(s32 slot_idx);
extern void FUN_02086edc(CharSaveProfile *profile);
extern CharSaveProfile *FUN_020872d8(CharSaveProfile *profile);

#ifdef __cplusplus
}

/* =========================================================================
 * C++-Only Virtual Classes & Member-Pointer State Tables (//cpp twins)
 * ========================================================================= */
struct MissionStateReceiver {
    u8 _pad00[92];
    u32 state;
};
typedef void (MissionStateReceiver::*MissionStateFn)();
struct MissionStateRow {
    MissionStateFn enter;
    MissionStateFn update;
    MissionStateFn exit;
};
extern MissionStateRow DAT_020f9798[];
#define g_MissionStateTable DAT_020f9798

struct SpawnableEnemyEntity {
    virtual ~SpawnableEnemyEntity();
    virtual void vslot_1();
    virtual void vslot_2();
    virtual void vslot_3();
    virtual void activate();
    s32 entity_id;
    s32 flags;
    s32 audio_cue;
    u8 _tail[196];
};

struct EnemySpawnGroup {
    s32 group_id;
    SpawnableEnemyEntity *members[8];
    u16 spawn_frames[8];
    u32 elapsed_frames;
};

struct EnemySpawnOwner {
    u8 _pad00[0x64];
    EnemySpawnGroup *group;
};

struct NetLocalTransport {
    virtual void vslot_00();
    virtual void vslot_04();
    virtual void vslot_08();
    virtual void tick();
    virtual void vslot_10();
    virtual void vslot_14();
    virtual s32 get_status();
};

struct NetLocalCtrl {
    u8 _pad00[0x20];
    u32 phase;
    NetLocalTransport *transport;
    u32 _unk28;
    s32 last_status;
};

struct GimmickNetId {
    s8 area;
    s8 room;
    s8 kind;
    u8 index;
};

struct GimmickTriggerPacket {
    u8 packet_type;
    u8 sub_type;
    u8 group_id;
    u8 event_code;
    GimmickNetId net_id;
    u8 payload[4];
};

static inline bool Gp5_CheckFlagBit0(const u8 *flag_ptr)
{
    return (*flag_ptr & 1) ? 1 : 0;
}

struct QuestEntitySubObj {
    inline ~QuestEntitySubObj() { FieldSubObj_Dtor(this); }
    inline void operator delete(void *ptr) { psz_delete(ptr); }
};

struct QuestEntityObj {
    void *vtable;
    u8 _pad04[0x38];
    QuestEntitySubObj *sub_obj;
    s32 field_handle;
};

struct StageTileCellArray {
    virtual void apply_flag(s32 flat_idx);
};

struct StageTileGrid {
    StageTileCellArray *cells;
    s32 section_count;
};

typedef void (StageTileCellArray::*StageTileFlagFn)(s32);
extern "C" {
extern const StageTileFlagFn DAT_020fa678[];
}
#define g_StageTileFlagTable DAT_020fa678

#endif /* __cplusplus */

#endif /* PSZ_GAMEPLAY_V5_H */
