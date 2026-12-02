/* Clean-room structs, constants, inline helpers, and symbol bridges for
 * Phantasy Star Zero Batch 12C readable layer: Overhead HUD Markers & Stage
 * Trigger Objects, Item Classification / Info Window & Sub-HUD Overlay,
 * Message Table Loader / Network Player & Consumable Sync Dispatch, Curve
 * Mesh Buffers / Stage Projectiles / Text Bank & Quest Stage Transitions,
 * Quest Rule Matching & Remote Player Actor Sync, and Field NPC Party Roster
 * & Action Controller (ARM9 0x020883c0..0x02097acc).
 */
#ifndef PSZ_UI_V4_H
#define PSZ_UI_V4_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Domain constants ---- */
#define HUD_MARKER_STATE_LOBBY_A        4
#define HUD_MARKER_STATE_LOBBY_B        5
#define HUD_MARKER_ACTOR_STATE_SPECIAL  15
#define HUD_MARKER_HEAD_Y_OFFSET        6963
#define HUD_MARKER_SCREEN_HALF_W        128
#define HUD_MARKER_SCREEN_HALF_H        96
#define HUD_MARKER_PROJ_SCALE_X         2986
#define HUD_MARKER_PROJ_SCALE_Y         (-2239)
#define HUD_MARKER_TEX_MASK             65535u
#define HUD_MARKER_TEX_SHIFT            3
#define HUD_MARKER_TEX_BYTES            2048u

#define STAGE_PROP_SOUND_NONE           (-1)
#define STAGE_PROP_MODE_PLAY            0
#define STAGE_PROP_MODE_PAUSE           1
#define STAGE_PROP_MODE_STOP            2

#define STAGE_TRIGGER_OBJ_TYPE          10
#define STAGE_TRIGGER_SUB_MODE          2
#define STAGE_TRIGGER_SFX_GROUP         4
#define STAGE_TRIGGER_SFX_ID            2

#define ITEM_INFO_LABEL_BYTES           60u
#define ITEM_INFO_LABEL_ALT_PARAM       2081
#define ITEM_INFO_KEY_NEXT              256
#define ITEM_INFO_KEY_PREV              512
#define ITEM_INFO_SFX_CURSOR            2
#define ITEM_INFO_SFX_NONE              (-1)

#define ITEM_CLASS_MAX_TIER             10
#define ITEM_CLASS_EQUIP_WEAPON         0
#define ITEM_CLASS_EQUIP_ARMOR          1
#define ITEM_CLASS_EQUIP_UNIT           2
#define ITEM_CLASS_EQUIP_MAG            3
#define ITEM_CLASS_EQUIP_CONSUMABLE     4
#define ITEM_CLASS_EQUIP_OTHER          5
#define ITEM_CLASS_EQUIP_SPECIAL        6
#define ITEM_CLASS_EQUIP_UNKNOWN        7
#define ITEM_ICON_WEAPON_MELEE          0x20
#define ITEM_ICON_WEAPON_RANGED         0x21
#define ITEM_ICON_WEAPON_FORCE          0x22
#define ITEM_ICON_ARMOR                 0x23
#define ITEM_ICON_UNIT                  0x24
#define ITEM_ICON_MAG                   0x25
#define ITEM_ICON_CONSUMABLE_A          0x26
#define ITEM_ICON_CONSUMABLE_B          0x27
#define ITEM_ICON_MATERIAL              0x28
#define ITEM_ICON_NONE                  (-1)
#define ITEM_BADGE_MELEE                56
#define ITEM_BADGE_RANGED               57
#define ITEM_BADGE_FORCE                58
#define ITEM_BADGE_ARMOR                59
#define ITEM_EQUIP_UNIT_SLOT_COUNT      4

#define SUB_HUD_TEXT_ALIGN_MODE         2
#define SUB_HUD_WARN_GROUP              2
#define SUB_HUD_WARN_LEVEL              2
#define SUB_HUD_BLINK_PERIOD            8
#define SUB_HUD_ALERT_CRITICAL          100
#define SUB_HUD_ALERT_ICON_ID           31
#define SUB_HUD_ICON_SCALE              16384
#define SUB_HUD_ICON_DEPTH              0xcd000

#define MSG_TABLE_DUPLICATE_KEY         (-10)
#define MSG_TABLE_SLOT_COUNT            0x11
#define MSG_TABLE_LOAD_ALIGN            0x20u
#define MSG_TABLE_SLOT_NONE             (-1)

#define NET_ACTOR_FLAG_SYNC_LOCK        128u
#define NET_ACTOR_STATE_ATTACK_A        9
#define NET_ACTOR_STATE_ATTACK_B        10
#define NET_ACTOR_ACTION_BASE_A         11
#define NET_ACTOR_ACTION_BASE_B         12
#define NET_ACTOR_ACTION_CMD_13         13
#define NET_ACTOR_ACTION_CMD_14         14
#define NET_ACTOR_ACTION_CMD_15         15
#define NET_ACTOR_ACTION_CMD_16         16
#define NET_ACTOR_ACTION_CMD_17         17
#define NET_ACTOR_ACTION_CMD_18         18
#define NET_ACTOR_ACTION_CMD_19         19
#define NET_ACTOR_ACTION_CMD_20         20
#define NET_ACTOR_ACTION_CMD_21         21
#define NET_ACTOR_ACTION_CMD_22         22

#define NET_CONSUMABLE_SLOT_0           0
#define NET_CONSUMABLE_SLOT_1           1
#define NET_CONSUMABLE_SLOT_2           2
#define NET_CONSUMABLE_SLOT_3           3
#define NET_CONSUMABLE_SLOT_4           4
#define NET_CONSUMABLE_SLOT_5           5
#define NET_CONSUMABLE_SLOT_6           6
#define NET_CONSUMABLE_SLOT_7           7
#define NET_CONSUMABLE_SLOT_8           8
#define NET_CONSUMABLE_USE_COUNT        1

#define NET_MOVE_PKT_WALK               1
#define NET_MOVE_PKT_STOP               2
#define NET_MOVE_PKT_RUN                3
#define NET_MOVE_PKT_WARP               5
#define SUB_HUD_MGR_BYTES               60u
#define SUB_HUD_MGR_SLOT_NONE           (-1)

#define STAGE_TARGET_COUNT              80
#define STAGE_TARGET_HALF_CAP           40
#define CURVE_VERTEX_STRIDE             12
#define FX32_HALF_ROUND                 2048
#define FX32_SHIFT                      12

#define STAGE_PROJ_DEFAULT_MODE         3u
#define STAGE_PROJ_COLL_NONE            (-1)
#define STAGE_PROJ_FLAG_HIT             1
#define STAGE_PROJ_FLAG_EXPIRED         2
#define STAGE_PROJ_STATE_ACTIVE         1
#define STAGE_PROJ_MAX_TICKS            60u
#define STAGE_PROJ_TRAIL_DELAY          2u
#define STAGE_TRIGGER_CHILD_COUNT       3

#define TEXT_BANK_REF_BYTES             8u
#define TEXT_BANK_PAIR_BYTES            8
#define TEXT_BANK_SLOT_NONE             (-1)
#define TEXT_BANK_KEY_SECONDARY         6
#define TEXT_BANK_KEY_PRIMARY           4

#define QUEST_ROUTE_TRANSITION_STATE    1
#define QUEST_RULE_KIND_INTRO           0
#define QUEST_RULE_KIND_FALLBACK        1
#define QUEST_RULE_KIND_EVENT_A         5
#define QUEST_RULE_KIND_EVENT_B         6
#define QUEST_RULE_KIND_EVENT_C         7
#define QUEST_RULE_NONE                 (-1)

#define NET_PLAYER_SYNC_INTERVAL        10
#define NET_PLAYER_STATE_WALK           1
#define NET_PLAYER_STATE_RUN            2
#define NET_PLAYER_ACTION_KIND_A        0
#define NET_PLAYER_ACTION_KIND_B        1
#define NET_PLAYER_ACTION_KIND_C        2
#define NET_PLAYER_SYNC_COOLDOWN_RESET  (-10)
#define NET_PLAYER_ACTION_NONE          (-1)
#define NET_PLAYER_SOUND_NONE           0xffffffffu
#define NET_PLAYER_ALLOC_BYTES          796u
#define NET_PLAYER_DMG_TYPE_HALF        34
#define NET_PLAYER_DMG_TYPE_ONE         39
#define NET_PLAYER_DMG_SYNC_KIND        5
#define NET_PLAYER_COMBO_SLOT_COUNT     8u
#define NET_PLAYER_COMBO_SLOT_EMPTY     255
#define NET_PLAYER_REVIVE_FULL          0
#define NET_PLAYER_REVIVE_PARTIAL       1
#define NET_PLAYER_FLAG_DOWN            1u
#define NET_PLAYER_FLAG_LOCKED          4u
#define NET_PLAYER_REVIVE_HP_DIVISOR    20
#define NET_PLAYER_ATTACK_SPAN          2u

#define NPC_PARTY_SLOT_COUNT            5
#define NPC_PARTY_FORMATION_DEFAULT     0u
#define NPC_PARTY_TACTIC_DEFAULT        6u
#define NPC_ROLL_PERCENT_MAX            100
#define NPC_DELAY_KIND_MATCH            4
#define NPC_DELAY_SUBKIND_MATCH         2
#define NPC_DELAY_CLOSE_MODE            3
#define NPC_DELAY_CLOSE_DIST_SQ         262144
#define NPC_DELAY_CLOSE_BASE            30
#define NPC_DELAY_CLOSE_RAND            30
#define NPC_DELAY_FAR_BASE              60
#define NPC_DELAY_FAR_RAND              90
#define NPC_TARGET_NONE                 (-1)
#define NPC_WEIGHT_LAST_IDX             6
#define NPC_ACTION_MAX_INDEX            32
#define NPC_CTRL_FLAG_ACTION_LOCK       16u
#define NPC_RANGE_SHIFT                 9

/* ---- Clean-room structs ---- */

typedef struct ItemHeader4 {
    u8 bytes[4];
} ItemHeader4;

typedef struct HudTrackedActor {
    u8      _pad00[0x9c];
    VecFx32 pos;            /* +0x9c */
    u8      _padA8[0x198];
    s32     state;          /* +0x240 */
} HudTrackedActor;

typedef struct ActorHudMarker {
    u8      _pad00[0xe8];
    s32     actor_id;       /* +0xe8 */
    u8      _padEC[0x20];
    u32     icon_flags;     /* +0x10c */
    u8      _pad110[0x34];
    s32     visible;        /* +0x144 */
    s32     screen_x;       /* +0x148 */
    s32     screen_y;       /* +0x14c */
    u8      _pad150[0x20];
    s32     enabled;        /* +0x170 */
    u32     draw_active;    /* +0x174 */
    s32     special_state;  /* +0x178 */
    void   *tex_buf;        /* +0x17c */
} ActorHudMarker;

typedef struct StageAmbientProp {
    void   *vtable;         /* +0x00 */
    u8      _pad04[0x30];
    u8      track_a[8];     /* +0x34 */
    u8      track_b[8];     /* +0x3c */
    u8      track_c[8];     /* +0x44 */
    u8      track_d[8];     /* +0x4c */
    u32     _pad54;         /* +0x54 */
    s32     sound_handle;   /* +0x58 */
} StageAmbientProp;

typedef struct StageTriggerAnimSet {
    u8      anim_c[8];      /* +0x00 */
    u8      anim_a[8];      /* +0x08 */
    u8      anim_b[8];      /* +0x10 */
} StageTriggerAnimSet;

typedef struct StageTriggerResHolder {
    StageTriggerAnimSet *anim_set; /* +0x00 */
} StageTriggerResHolder;

typedef struct StageTriggerObj {
    void                  *vtable;       /* +0x00 */
    StageTriggerResHolder *res_holder;   /* +0x04 */
    u8                     _pad08[0x14];
    VecFx32                pos;          /* +0x1c */
    u8                     _pad28[0x08];
    void                  *sub_vtable;   /* +0x30 */
    u8                     _pad34[0x0c];
    u16                    flag_a;       /* +0x40 */
    u16                    flag_b;       /* +0x42 */
    StageTriggerAnimSet   *anim_set;     /* +0x44 */
    u8                     anim_slot_a[8]; /* +0x48 */
    u8                     anim_slot_b[8]; /* +0x50 */
    u8                     anim_slot_c[8]; /* +0x58 */
} StageTriggerObj;

typedef struct ItemLabelConfig {
    s32     fields[8];
} ItemLabelConfig;

typedef struct ItemInfoDesc {
    ItemHeader4 header;     /* +0x00 */
    VecFx32     params;     /* +0x04 */
} ItemInfoDesc;

typedef struct ItemInfoWin {
    ItemHeader4 header;          /* +0x00 */
    VecFx32     params;          /* +0x04 */
    u8          sub_ctrl[0x14];  /* +0x10 */
    s32         page_index;      /* +0x24 */
    s32         arg_a;           /* +0x28 */
    s32         arg_b;           /* +0x2c */
    void       *primary_label;   /* +0x30 */
    void       *secondary_label; /* +0x34 */
    s32         scroll_timer;    /* +0x38 */
} ItemInfoWin;

typedef struct ItemFilterRecord {
    u32     header;         /* +0x00 */
    s32     flags;          /* +0x04 */
} ItemFilterRecord;

typedef struct ItemStatBox {
    u8      _pad00[0x20];
    u32     palette_flags;  /* +0x20 */
} ItemStatBox;

typedef struct SubHudTextBox {
    void   *label_obj;      /* +0x00 */
    u8      text_buf[4];    /* +0x04 */
} SubHudTextBox;

typedef struct SubHudStatusIcon {
    u8      _pad00[0x25];
    u8      alert_kind;     /* +0x25 */
    u8      _pad26[0x12];
    s32     base_icon_id;   /* +0x38 */
    u8      _pad3C[0x14];
    s32     blink_counter;  /* +0x50 */
    s32     blink_phase;    /* +0x54 */
} SubHudStatusIcon;

typedef struct SubHudIconDesc {
    VecFx16 icon_vec;       /* +0x00 */
    u16     _pad06;         /* +0x06 */
    s32     scale;          /* +0x08 */
    s32     depth;          /* +0x0c */
} SubHudIconDesc;

typedef struct MsgTableEntry {
    void   *data;           /* +0x00 */
    s32     slot_id;        /* +0x04 */
    u32     key;            /* +0x08 */
} MsgTableEntry;

typedef struct NetActionDesc {
    s32     words[5];
} NetActionDesc;

typedef struct NetConsumableHead {
    u8      bytes[4];
} NetConsumableHead;

typedef struct NetConsumableTail {
    s32     words[3];
} NetConsumableTail;

typedef struct NetConsumablePkt {
    NetConsumableHead head; /* +0x00 */
    NetConsumableTail tail; /* +0x04 */
} NetConsumablePkt;

typedef struct SubHudMgr {
    void   *vtable;         /* +0x00 */
    s32     slot_a;         /* +0x04 */
    s32     slot_b;         /* +0x08 */
    s32     slot_c;         /* +0x0c */
    u32     sound_handle;   /* +0x10 */
    s32     state_a;        /* +0x14 */
    s32     state_b;        /* +0x18 */
    s32     target_a;       /* +0x1c */
    s32     target_b;       /* +0x20 */
    s32     target_c;       /* +0x24 */
    s32     target_d;       /* +0x28 */
    s32     aux_a;          /* +0x2c */
    s32     aux_b;          /* +0x30 */
    s32     active_id;      /* +0x34 */
    u16     active_flags;   /* +0x38 */
} SubHudMgr;

typedef struct StageTargetEntry {
    u8      raw[16];
} StageTargetEntry;

typedef struct StageTargetTable {
    StageTargetEntry entries[STAGE_TARGET_COUNT]; /* +0x000 */
    u32              flags[STAGE_TARGET_COUNT];   /* +0x500 */
    u16              capacity_half;               /* +0x640 */
} StageTargetTable;

typedef struct CurveMeshBuf {
    void   *vtable;          /* +0x00 */
    u32     _pad04;          /* +0x04 */
    void   *vertex_buf;      /* +0x08 */
    void   *index_buf;       /* +0x0c */
    s32     vertex_count;    /* +0x10 */
    u32     build_flags;     /* +0x14 */
    s32     build_result;    /* +0x18 */
    s32     vertex_external; /* +0x1c */
    s32     index_external;  /* +0x20 */
    u8      work_state[8];   /* +0x24 */
    void   *aux_buf_a;       /* +0x2c */
    void   *aux_buf_b;       /* +0x30 */
    u32     _pad34;          /* +0x34 */
    void   *ext_buf_0;       /* +0x38 */
    void   *ext_buf_1;       /* +0x3c */
    void   *ext_buf_2;       /* +0x40 */
    void   *ext_buf_3;       /* +0x44 */
    void   *ext_buf_4;       /* +0x48 */
    void   *ext_buf_5;       /* +0x4c */
    void   *ext_buf_6;       /* +0x50 */
    void   *ext_buf_7;       /* +0x54 */
    void   *ext_buf_8;       /* +0x58 */
    void   *ext_buf_9;       /* +0x5c */
} CurveMeshBuf;

typedef struct StageProjConfig {
    VecFx32 pos;             /* +0x00 */
    u16     tag;             /* +0x0c */
    u16     _pad0E;          /* +0x0e */
    u32     param_a;         /* +0x10 */
    u32     speed_cur;       /* +0x14 */
    u32     speed_max;       /* +0x18 */
    u32     flag_a;          /* +0x1c */
    u32     mode;            /* +0x20 */
    u32     flag_b;          /* +0x24 */
    u32     owner_param;     /* +0x28 */
    u16     extra_flags;     /* +0x2c */
} StageProjConfig;

typedef struct StageProjHolder {
    u8              _pad00[0x20];
    StageProjConfig config;  /* +0x20 */
} StageProjHolder;

typedef struct StageProjectile {
    void   *vtable;          /* +0x00 */
    u8      _pad04[0x18];
    VecFx32 pos;             /* +0x1c */
    u32     _pad28;          /* +0x28 */
    u16     yaw;             /* +0x2c */
    u8      active_state;    /* +0x2e */
    u8      _pad2F;          /* +0x2f */
    void   *sub_vtable;      /* +0x30 */
    u8      _pad34[0x14];
    u8      effect_ctrl[0xdc]; /* +0x48 */
    VecFx32 velocity;        /* +0x124 */
    s32     proj_flags;      /* +0x130 */
    u32     life_ticks;      /* +0x134 */
    VecFx32 spawn_pos;       /* +0x138 */
} StageProjectile;

typedef struct StageDestroyableVtable {
    void   *slot0;
    void   *slot1;
    void   *slot2;
    void  (*destroy)(void *obj);
} StageDestroyableVtable;

typedef struct StageDestroyable {
    StageDestroyableVtable *vtable; /* +0x00 */
} StageDestroyable;

typedef struct StageTriggerChildSlot {
    StageDestroyable *obj;   /* +0x00 */
    u8                _pad04[0x1c];
} StageTriggerChildSlot;

typedef struct StageTriggerB {
    void                  *vtable;           /* +0x00 */
    u8                     _pad04[0x2c];
    void                  *sub_vtable;       /* +0x30 */
    u8                     _pad34[0x40];
    u8                     effect_ctrl[0xd8]; /* +0x74 */
    u8                     anim_a[8];        /* +0x14c */
    u8                     anim_b[8];        /* +0x154 */
    u8                     anim_c[8];        /* +0x15c */
    u8                     anim_d[8];        /* +0x164 */
    u8                     anim_e[8];        /* +0x16c */
    u8                     _pad174[0x28];
    StageTriggerChildSlot *child_slots;      /* +0x19c */
} StageTriggerB;

typedef struct TextBankRef {
    void   *vtable;          /* +0x00 */
    s32     slot_id;         /* +0x04 */
} TextBankRef;

typedef struct TextBankPair {
    TextBankRef *primary;    /* +0x00 */
    TextBankRef *secondary;  /* +0x04 */
} TextBankPair;

typedef struct QuestCoord {
    s8      area_type;       /* +0x00 */
    s8      stage_idx;       /* +0x01 */
    s8      room_idx;        /* +0x02 */
    s8      sub_idx;         /* +0x03 */
} QuestCoord;

typedef struct QuestRouteCtrl {
    u8         _pad00[0x10];
    QuestCoord target_coord;  /* +0x10 */
    QuestCoord current_coord; /* +0x14 */
} QuestRouteCtrl;

typedef struct QuestExitDesc {
    QuestCoord coord;         /* +0x00 */
    s32        extra[6];      /* +0x04 */
} QuestExitDesc;

typedef struct QuestContext {
    u8      _pad00[0x1c];
    s32     owner_id;        /* +0x1c */
} QuestContext;

typedef struct GameSettingsBlock {
    u8      _pad00[0xd38];
    s32     difficulty;      /* +0xd38 */
    s32     story_flag;      /* +0xd3c */
} GameSettingsBlock;

typedef struct QuestRuleEntry {
    u8      raw[16];
} QuestRuleEntry;

typedef struct QuestRuleTable {
    u8              _pad00[0x3a];
    u8              rule_count; /* +0x3a */
    u8              _pad3B;
    QuestRuleEntry *rules;      /* +0x3c */
} QuestRuleTable;

typedef struct NetPlayerSoundCtrl {
    u8      _pad00[0x24];
    u8      voice_state[0x34]; /* +0x24 */
    u32     sound_handle;      /* +0x58 */
} NetPlayerSoundCtrl;

typedef struct NetPlayerActor {
    void              *vtable_main;     /* +0x00 */
    u8                 _pad04[0x1c];
    void              *vtable_iface;    /* +0x20 */
    u8                 _pad24[0x38];
    u16                max_hp;          /* +0x5c */
    u8                 _pad5E[0x2e];
    void              *anim_ctrl;       /* +0x8c */
    u8                 _pad90[0x0c];
    VecFx32            pos;             /* +0x9c */
    u8                 _padA8[0x18];
    u16                facing_yaw;      /* +0xc0 */
    u16                move_speed;      /* +0xc2 */
    u8                 _padC4[0x0c];
    s32                attack_id;       /* +0xd0 */
    u8                 _padD4[0x1c];
    void              *vtable_net;      /* +0xf0 */
    u32                _padF4;          /* +0xf4 */
    u32                status_flags;    /* +0xf8 */
    s32                net_actor_id;    /* +0xfc */
    u8                 _pad100[0x0c];
    s32                action_param;    /* +0x10c */
    u8                 _pad110[0x28];
    u16                move_sync_tick;  /* +0x138 */
    u16                state_sync_tick; /* +0x13a */
    u16                _pad13C;         /* +0x13c */
    u16                net_seq_yaw;     /* +0x13e */
    u8                 _pad140[0x0e];
    s16                current_hp;      /* +0x14e */
    u8                 _pad150[0x08];
    u8                 hp_bar_state[0xa7]; /* +0x158 */
    s8                 action_stance;   /* +0x1ff */
    s8                 sync_cooldown;   /* +0x200 */
    u8                 _pad201;         /* +0x201 */
    s8                 item_use_flag;   /* +0x202 */
    u8                 _pad203[0x3d];
    s32                actor_state;     /* +0x240 */
    u8                 _pad244[0x08];
    void              *vtable_sound;    /* +0x24c */
    u32                _pad250;         /* +0x250 */
    NetPlayerSoundCtrl sound_ctrl;      /* +0x254 */
    s32                max_damage_value; /* +0x2b0 */
} NetPlayerActor;

typedef struct PlayerAttackMotionDesc {
    u8      _pad00[4];
    u8      start_frame;     /* +0x04 */
    u8      end_frame;       /* +0x05 */
    u8      _pad06[2];
    u8      combo_slots[8];  /* +0x08 */
} PlayerAttackMotionDesc;

typedef struct NpcPartySlot {
    s32     actor_id;        /* +0x00 */
    s32     slot_index;      /* +0x04 */
} NpcPartySlot;

typedef struct NpcPartyMgr {
    s32          active;         /* +0x00 */
    s32          member_count;   /* +0x04 */
    NpcPartySlot members[3];     /* +0x08 */
    void        *ai_mgr;         /* +0x20 */
    u16          pending_mask;   /* +0x24 */
    u16          active_mask;    /* +0x26 */
    u8           party_state[6]; /* +0x28 */
    u8           formation_mode; /* +0x2e */
    u8           tactic_mode;    /* +0x2f */
} NpcPartyMgr;

typedef struct NpcActionRequest {
    s16     active;          /* +0x00 */
    s16     action_idx;      /* +0x02 */
    s32     arg_a;           /* +0x04 */
    u32     arg_b;           /* +0x08 */
} NpcActionRequest;

typedef struct NpcAiOwner {
    u8      _pad00[0x3c];
    void   *sub_state;       /* +0x3c */
} NpcAiOwner;

typedef struct NpcTriggerRecord {
    s16     _pad00[2];
    s16     action_id;       /* +0x04 */
    s16     chance_pct;      /* +0x06 */
} NpcTriggerRecord;

typedef struct NpcDelayDesc {
    s8      _pad00;
    s8      subkind;         /* +0x01 */
    s8      _pad02[2];
    s8      kind;            /* +0x04 */
    s8      close_mode;      /* +0x05 */
} NpcDelayDesc;

typedef struct NpcOwnerRef {
    s32     actor_id;        /* +0x00 */
} NpcOwnerRef;

typedef struct NpcWeightEntry {
    s16     action_id;       /* +0x00 */
    s8      weight;          /* +0x02 */
    s8      _pad03;          /* +0x03 */
} NpcWeightEntry;

typedef struct NpcWeaponStats {
    u8      _pad00[8];
    u8      range_units;     /* +0x08 */
    u8      _pad09[15];
} NpcWeaponStats;

typedef struct NpcActionCtrl {
    s32              slot_id;       /* +0x00 */
    void            *ai_mgr;        /* +0x04 */
    NpcOwnerRef     *owner_ref;     /* +0x08 */
    s32              target_id;     /* +0x0c */
    s16              table_row;     /* +0x10 */
    u8               _pad12[4];
    s16              weapon_id;     /* +0x16 */
    u32              _pad18;
    s32              attack_range;  /* +0x1c */
    u8               chat_tag[4];   /* +0x20 */
    NpcActionRequest request;       /* +0x24 */
    u8               _pad30[0x10];
    u8               goal_pos[12];  /* +0x40 */
    s32              table_col;     /* +0x4c */
    u32              ctrl_flags;    /* +0x50 */
} NpcActionCtrl;

/* ---- Inline helpers (keep bodies cast-free) ---- */
static inline int Ui_InRangeU32(s32 val, s32 base, u32 span)
{
    return (u32)(val - base) <= span;
}

static inline int Ui_IsTacticOutOfRange(u32 mode)
{
    return (u8)(mode + 251u) > 1u;
}

static inline fx32 Ui_Fx32Mul(fx32 value, fx32 factor)
{
    return (fx32)(((s64)value * factor + FX32_HALF_ROUND) >> FX32_SHIFT);
}

static inline s32 Ui_ShiftFramesFx32(u8 frames)
{
    return (s32)frames << FX32_SHIFT;
}

static inline s32 Ui_ItemTierFromFlags(s32 flags)
{
    return (flags & 0x3fc000) >> 14;
}

#define Ui_RollPercentBelow(roll, threshold) ((u32)(roll) < (u32)(s32)(threshold))

static inline void Ui_ZeroMem(void *dst, int size)
{
    crt_clear((u8 *)dst, size);
}

static inline void Ui_DrawStatBadge(s32 icon_id, u32 payload_a, u32 payload_b, u32 flags);

/* ---- Global symbol bridges (exact twin symbol names) ---- */
#define g_StageAmbientPropVtable   DAT_020fa9c4
#define g_StageTriggerVtableMain   UNK_020fa9e4
#define g_StageTriggerVtableSub    UNK_020faa08
#define g_ItemLabelDefaultDesc     UNK_020f3f50
#define g_SubHudSingleton          DAT_0211a56c
#define g_SubHudMissingLabelFmt    DAT_020faa4c
#define g_NetActionQueueDat        DAT_0211a578
#define g_NetActionQueue           UNK_0211a578
#define g_QuestCtx                 UNK_02108c64
#define g_QuestCtxDat              DAT_02108c64
#define g_NetConsumableHead        UNK_0211a588
#define g_NetConsumableTail        UNK_0211a58c
#define g_SubHudMgrVtable          DAT_020facc0
#define g_SubHudMgrInstance        DAT_0211a59c
#define g_StageTargetSentinel      DAT_0211a5a0
#define g_CurveMeshVtableDat       DAT_020faf24
#define g_CurveMeshVtable          UNK_020faf24
#define g_CurveMeshExtVtable       UNK_020faf48
#define g_StageProjVtableMain      DAT_020faf68
#define g_StageProjVtableSub       DAT_020faf98
#define g_StageCollMgr             DAT_02108cf4
#define g_StageTriggerBVtableMain  UNK_020fafe0
#define g_StageTriggerBVtableSub   UNK_020fb010
#define g_TextBankRefVtable        DAT_020fb040
#define g_TextBankPathSecondary    DAT_020fb048
#define g_TextBankPathPrimary      DAT_020fb064
#define g_StageTransitionMgr       UNK_02108c5c
#define g_QuestExitBlockedFlag     UNK_0211a3c0
#define g_NetPlayerSyncQueue       DAT_0211a5c4
#define g_NetPlayerVtableMain      DAT_020fb090
#define g_NetPlayerVtableIface     DAT_020fb0ac
#define g_NetPlayerVtableNet       DAT_020fb180
#define g_NetPlayerVtableSound     DAT_020fb1b0
#define g_NpcPartyGateCtx          UNK_0211a51c
#define g_NpcDefaultChatTag        DAT_020f4510

extern u8                DAT_020fa9c4[];
extern char              UNK_020fa9e4[];
extern char              UNK_020faa08[];
extern ItemLabelConfig   UNK_020f3f50;
extern void             *DAT_0211a56c;
extern char              DAT_020faa4c[];
extern u8                DAT_0211a578[];
extern char              UNK_0211a578[];
extern void             *UNK_02108c64;
extern QuestContext     *DAT_02108c64;
extern NetConsumableHead UNK_0211a588;
extern NetConsumableTail UNK_0211a58c;
extern u8                DAT_020facc0[];
extern SubHudMgr        *DAT_0211a59c;
extern u8                DAT_0211a5a0[];
extern u8                DAT_020faf24[];
extern char              UNK_020faf24[];
extern char              UNK_020faf48[];
extern u8                DAT_020faf68[];
extern u8                DAT_020faf98[];
extern void             *DAT_02108cf4;
extern char              UNK_020fafe0[];
extern char              UNK_020fb010[];
extern u8                DAT_020fb040[];
extern u8                DAT_020fb048[];
extern u8                DAT_020fb064[];
extern void             *UNK_02108c5c;
extern s32               UNK_0211a3c0;
extern u8                DAT_0211a5c4[];
extern u8                DAT_020fb090[];
extern u8                DAT_020fb0ac[];
extern u8                DAT_020fb180[];
extern u8                DAT_020fb1b0[];
extern char              UNK_0211a51c[];
extern u8                DAT_020f4510[];

/* ---- Target readable function bridges (120 functions) ---- */

/* Subsystem 1: Overhead HUD Markers, Stage Trigger Objects & Item Info Sub-Widgets (11) */
#define ActorHudMarker_ProjectPos         FUN_020883c0
#define ActorHudMarker_UploadTex          FUN_02088638
#define StageAmbientProp_Dtor             FUN_02088790
#define StageAmbientProp_Delete           FUN_020887dc
#define StageAmbientProp_SetSoundMode     FUN_020889a8
#define StageTriggerObj_Ctor              FUN_02088a08
#define StageTriggerObj_Dtor              FUN_02088a7c
#define StageTriggerObj_Delete            FUN_02088aa8
#define StageTriggerObj_ResetOnTrigger    FUN_02088b18
#define ItemInfoWin_SetItemDesc           FUN_02088e10
#define ItemInfoWin_InitLabels            FUN_02088e68

/* Subsystem 2: Item Classification, Info Window Navigation, Equip Filter & Sub-HUD Overlay (13) */
#define ItemClass_ClassifyEquipGroup      FUN_0208b0b4
#define ItemInfoWin_UpdatePageInput       FUN_0208b14c
#define ItemClass_IsInspectableItem       FUN_0208b1e0
#define ItemClass_CanEquipInCategory      FUN_0208b21c
#define ItemStatBox_DrawPrimaryBadge      FUN_0208b52c
#define ItemStatBox_DrawSecondaryBadge    FUN_0208b55c
#define ItemClass_GetIconId               FUN_0208b604
#define ItemClass_GetWeaponArmorBadge     FUN_0208b670
#define ItemEquip_IsItemEquipped          FUN_0208b94c
#define ItemInfoWin_DrawLocalizedText     FUN_0208bbc0
#define SubHudOverlay_Destroy             FUN_0208bdb8
#define SubHudTextBox_Draw                FUN_0208bf7c
#define SubHudStatusIcon_UpdateAndDraw    FUN_0208bfa8

/* Subsystem 3: Message Table Loader, Network Action/Consumable Dispatch & Sub-HUD Mgr (28) */
#define MsgTable_LoadOrFindSlot           FUN_0208ef48
#define NetPlayer_ApplyHitSyncLock        FUN_0208f500
#define NetAction_DispatchCmd11           FUN_0208fc00
#define NetAction_DispatchCmd12           FUN_0208fc48
#define NetAction_DispatchCmd13           FUN_0208fc90
#define NetAction_DispatchCmd14           FUN_0208fcf4
#define NetAction_DispatchCmd15           FUN_0208fd58
#define NetAction_DispatchCmd16           FUN_0208fdbc
#define NetAction_DispatchCmd17           FUN_0208fe20
#define NetAction_DispatchCmd18           FUN_0208fe84
#define NetAction_DispatchCmd19           FUN_0208fee8
#define NetAction_DispatchCmd20           FUN_0208ff4c
#define NetAction_DispatchCmd21           FUN_0208ffb0
#define NetAction_DispatchCmd22           FUN_02090014
#define NetConsumable_SendSlot0           FUN_02090078
#define NetConsumable_SendSlot1           FUN_020900e8
#define NetConsumable_SendSlot2           FUN_02090158
#define NetConsumable_SendSlot8           FUN_020901c8
#define NetConsumable_SendSlot3           FUN_02090238
#define NetConsumable_SendSlot4           FUN_020902a8
#define NetConsumable_SendSlot5           FUN_02090318
#define NetConsumable_SendSlot6           FUN_02090388
#define NetConsumable_SendSlot7           FUN_020903f8
#define NetPlayer_SendStopPos             FUN_02090754
#define NetPlayer_SendStopPosRaw          FUN_02090780
#define NetPlayer_SendWarpPos             FUN_020907a0
#define SubHudMgr_Ctor                    FUN_02090b6c
#define SubHudMgr_EnsureInit              FUN_02090ba8

/* Subsystem 4: Stage Target Table, Curve Mesh Buffers, Stage Projectiles/Triggers, Text Bank & Quest Stage Actions (29) */
#define StageTargetTable_ResetAll         FUN_02091880
#define CurveMeshBuf_ReleaseBuffers       FUN_02091978
#define CurveMeshBuf_Delete               FUN_020919cc
#define CurveMeshBuf_Dtor                 FUN_02091a28
#define CurveMeshBuf_CopyVertices         FUN_02091a7c
#define CurveSpline_ScaleVec3             FUN_02091cc0
#define CurveMeshExt_Dtor                 FUN_02091e7c
#define CurveMeshExt_Delete               FUN_02091f20
#define CurveMeshBuf_BuildGeometry        FUN_02091fc8
#define CurveSpline_ScaleVec3InPlace      FUN_02092654
#define StageProjConfig_Init              FUN_020926d0
#define StageProjHolder_SetConfig         FUN_02092700
#define StageProjectile_Dtor              FUN_0209285c
#define StageProjectile_Delete            FUN_020928a4
#define StageProjectile_SetMode           FUN_02092920
#define StageProjectile_Update            FUN_0209297c
#define StageProjectile_Launch            FUN_02092a10
#define StageTriggerB_Dtor                FUN_02092d54
#define StageTriggerB_Delete              FUN_02092e00
#define TextBankRef_Ctor                  FUN_02093abc
#define TextBankRef_Delete                FUN_02093b08
#define TextBankRef_GetEntry              FUN_02093b2c
#define TextBankPair_Ctor                 FUN_02093b9c
#define QuestRoute_EnterRoom              FUN_02093c5c
#define QuestRoute_EnterStage             FUN_02093cc8
#define QuestRoute_ApplyCoord             FUN_02093d24
#define QuestRoute_HandleAreaExit         FUN_02093ebc
#define QuestRoute_TriggerRuleEvent       FUN_02093fa4
#define QuestRoute_FindMatchingRule       FUN_02093ff4

/* Subsystem 5: Quest Rule Matching & Remote/Network Player Actor Sync & Lifecycle (23) */
#define QuestRoute_StartIntroEvent        FUN_020940dc
#define QuestRuleTable_Search             FUN_02094288
#define NetPlayer_SyncMoveAction          FUN_020945e0
#define NetPlayer_SyncWalkPos             FUN_020947a0
#define NetPlayer_SyncRunPos              FUN_020947f4
#define NetPlayer_SendIdleSync            FUN_02094848
#define NetPlayer_SendActionKindA         FUN_02094890
#define NetPlayer_SendActionKindB         FUN_020948c0
#define NetPlayer_SendComboAction         FUN_020948f0
#define NetPlayer_SendActionKindC         FUN_02094928
#define NetPlayer_SendStanceEvent         FUN_020949e4
#define NetPlayer_SendStanceYawIfChanged  FUN_02094a10
#define NetPlayerSound_Release            FUN_02094a64
#define NetPlayerActor_Create             FUN_02094a8c
#define NetPlayerActor_Dtor               FUN_02094b3c
#define NetPlayerActor_Delete             FUN_02094b8c
#define NetPlayerActor_SyncHitDamage      FUN_02095508
#define NetPlayerActor_StartAttackA       FUN_02095564
#define NetPlayerActor_StartAttackB       FUN_020955cc
#define NetPlayerActor_StartAttackC       FUN_02095634
#define NetPlayerActor_ApplyPeakDamage    FUN_02095858
#define NetPlayerActor_ReviveOrRestoreHp  FUN_020959f8
#define NetPlayerActor_IsInAttackWindow   FUN_02095a8c

/* Subsystem 6: Field NPC Party Roster & NPC Action Controller (16) */
#define NpcPartyMgr_RemoveSlot            FUN_020966dc
#define NpcPartyMgr_InitAiSystem          FUN_020968e0
#define NpcPartyMgr_ClearAll              FUN_02096984
#define NpcPartyMgr_RestoreAllAndSyncAi   FUN_02096ab8
#define NpcPartyMgr_CalcFormationPos      FUN_02096b18
#define NpcPartyMgr_CalcFormationPosById  FUN_02096b70
#define NpcPartyMgr_FlushPending          FUN_02096c38
#define NpcActionRequest_Reset            FUN_02096c64
#define NpcAiOwner_Dtor                   FUN_02096d84
#define NpcActionCtrl_TryRollAction       FUN_020971dc
#define NpcActionCtrl_CalcFollowDelay     FUN_0209757c
#define NpcActionCtrl_CanTargetAction     FUN_020975d0
#define NpcActionCtrl_ResetIfStale        FUN_02097620
#define NpcActionCtrl_PickWeightedAction  FUN_02097820
#define NpcActionCtrl_QueueAction         FUN_02097960
#define NpcActionCtrl_RefreshWeaponRange  FUN_02097acc

/* ---- External callee bridges & prototypes ---- */
#define Mem_CopyBytes                     FUN_020014d4
#define Camera_WorldToScreen              FUN_0201cf98
#define GxTex_UploadRegion                FUN_020205dc
#define StageObj_Ctor                     FUN_0203020c
#define StageObj_Dtor                     FUN_020303bc
#define StageObj_TickBase                 FUN_0203041c
#define StageObj_SetTransform             FUN_020304c8
#define StageObj_SetPos                   FUN_02030658
#define StageObj_SetState                 FUN_0203067c
#define StageObj_GetCollId                FUN_0203068c
#define StageAnim_Bind                    FUN_020306e4
#define StageAnim_Release                 FUN_020306fc
#define StageTrans_TriggerEnabled         FUN_020313e0
#define StageTrans_TriggerDisabled        FUN_02031408
#define StageTrans_TriggerStage           FUN_02031418
#define StageTrans_TriggerRoom            FUN_02031428
#define QuestMgr_GetInstance              FUN_02031a74
#define QuestMgr_IsActive                 FUN_02031c44
#define QuestMgr_GetRuleTable             FUN_02031c74
#define QuestMgr_InitEntry                FUN_02031e60
#define QuestCoord_Copy                   FUN_02032838
#define QuestExit_ReadCurrent             FUN_020328d8
#define QuestRoute_BuildDesc              FUN_02032bfc
#define NetAction_InitDesc                FUN_02032dfc
#define StageSfx_PlayAtPos                FUN_02033658
#define StageSfx_IsMuted                  FUN_02033704
#define StageSoundMgr_Get                 FUN_02034b78
#define StageSoundMgr_Pause               FUN_0203510c
#define StageSoundMgr_Play                FUN_02035128
#define StageSoundMgr_Stop                FUN_02035144
#define StageCollMgr_ReleaseId            FUN_0203528c
#define Rng_NextMod                       FUN_02035b60
#define PlayerActor_GetAttackDesc         FUN_020384a4
#define PlayerActor_RegisterComboHook     FUN_02039038
#define PlayerActor_IsActionLocked        FUN_020390f4
#define PlayerActor_ClearMoveState        FUN_020391cc
#define ItemInfoSub_Reset                 FUN_02039534
#define StageTarget_ClearEntry            FUN_0203955c
#define PlayerBase_Dtor                   FUN_0203970c
#define ItemInfo_IsSpecialInspectable     FUN_0203a1a8
#define PlayerActor_IsIncapacitated       FUN_0203ae60
#define PlayerActor_GetComboValues        FUN_0203b844
#define PlayerActor_RecordPeakDamage      FUN_0203ba5c
#define PlayerAnim_GetCurrentFrameFx32    FUN_020424b4
#define StageEffect_SetTransform          FUN_02044c34
#define ItemClass_MatchCategory           FUN_0204db98
#define NetAction_CanExecute              FUN_0204ddd8
#define NetConsumable_BuildPkt            FUN_0204e994
#define NetConsumable_Validate            FUN_0204ea84
#define NetConsumable_CanUse              FUN_0204ec80
#define QuestRoute_ValidateDesc           FUN_0206d1fc
#define NetAction_IsBlocked               FUN_0206d36c
#define PlayerCombat_StartComboA          FUN_0206eb28
#define PlayerCombat_StartComboB          FUN_0206eca0
#define PlayerCombat_StartComboC          FUN_0206edc4
#define PlayerActor_BeginHitStun          FUN_0206f090
#define PlayerActor_SetMoveMode           FUN_0206f150
#define PlayerActor_EnterWalkState        FUN_0206f7b8
#define PlayerActor_EnterRunState         FUN_0206f7e4
#define Debug_LogWarn                     FUN_02074c44
#define StageTriggerSub_Init              FUN_02076574
#define StageTriggerSub_Dtor              FUN_020765f8
#define TextTableMgr_GetInstance          FUN_02077930
#define TextTableMgr_GetActiveSlot        FUN_02077d98
#define SubHudRender_GetMgr               FUN_02077f3c
#define SubHudRender_GetQueue             FUN_02077fec
#define QuestExit_GetExtraData            FUN_020781fc
#define QuestExit_Commit                  FUN_02078244
#define QuestExit_IsValid                 FUN_020782b4
#define QuestExit_GetDefaultId            FUN_0207832c
#define NpcTarget_IsPlayerActor           FUN_02078198
#define LobbyActor_FindById               FUN_02078d5c
#define QuestCoord_Set                    FUN_0207f40c
#define QuestCoord_Differs                FUN_0207f430
#define QuestCoord_IsValid                FUN_0207f4b4
#define PlayerHpBar_Refresh               FUN_0207f4fc
#define NpcWeapon_QueryStats              FUN_02084684
#define NpcPartyGate_IsReady              FUN_02084be8
#define FieldActor_DespawnById            FUN_02084e9c
#define FieldActor_FindPlayer             FUN_0208555c
#define FieldActor_FindById               FUN_020856bc
#define FieldActor_CalcDistSq             FUN_020867c8
#define GameProfile_GetInstance           FUN_02086e3c
#define GameProfile_GetSettings           FUN_020870c4
#define ItemClass_GetHeaderOffset         FUN_0208b09c
#define ItemInfoWin_GetPageCount          FUN_0208b514
#define ItemStatBox_BuildPayload          FUN_0208b58c
#define ItemStatBox_ResolveBadgeId        FUN_0208b768
#define SubHudOverlay_Dtor                FUN_0208bcc0
#define NetSync_SendMoveMode              FUN_0208d594
#define NetSync_SendActorPos              FUN_0208d638
#define NetSync_SendActionCmd             FUN_0208d6d0
#define NetSync_SendConsumable            FUN_0208d784
#define NetSync_SendDamageEvent           FUN_0208d7e4
#define NetSync_SendIdle                  FUN_0208d9b8
#define NetSync_SendPosAction             FUN_0208dac8
#define NetSync_SendComboAction           FUN_0208db58
#define NetSync_SendStanceEvent           FUN_0208dcec
#define NetSync_SendStanceYaw             FUN_0208ddcc
#define NetPlayerSub_Dtor                 FUN_0208ded0
#define MsgTable_FindFreeOrDupSlot        FUN_0208eefc
#define MsgTable_GetEntry                 FUN_0208efa8
#define MsgTable_ReleaseSlot              FUN_0208efd4
#define MsgTableMgr_GetInstance           FUN_0208f068
#define NetPlayer_ApplyHitCallback        FUN_0208f398
#define CurveMesh_BuildInternal           FUN_02091ff0
#define QuestRoute_DispatchTransition     FUN_02093f3c
#define QuestRoute_ExecRuleAction         FUN_02094040
#define QuestRule_MatchEntry              FUN_02094124
#define QuestRuleTable_GetStageCount      FUN_02094270
#define NetPlayerActor_Ctor               FUN_02094ab8
#define NetPlayerActor_ReleaseSubs        FUN_02094eb8
#define NetPlayerActor_OnComboHit         FUN_02094f8c
#define NetPlayerActor_CanChainCombo      FUN_020958a4
#define NpcPartyState_Reset               FUN_02096598
#define NpcPartyMgr_ProcessPendingSlot    FUN_020965cc
#define NpcPartyMgr_FindMemberSlot        FUN_020967f0
#define NpcPartyMgr_GetFormationIdx       FUN_0209680c
#define NpcPartyMgr_ResolveActorSlot      FUN_02096880
#define NpcPartyMgr_ClearSlotEffect       FUN_02096934
#define NpcPartyMgr_CollectPendingIds     FUN_02096958
#define NpcChatTag_Copy                   FUN_02096c84
#define NpcAiMgr_EnsureInit               FUN_02097b28
#define NpcAiMgr_ReleaseSlot              FUN_02097d5c
#define NpcAiMgr_SetPartyMode             FUN_02097fd0
#define NpcAiMgr_CheckActionTarget        FUN_02098154
#define NpcAiMgr_NotifyActionQueued       FUN_02098214
#define NpcAiMgr_QueueTimedAction         FUN_0209825c
#define NpcAiMgr_SyncPassA                FUN_02098414
#define NpcAiMgr_SyncPassB                FUN_02098444
#define NpcAiMgr_SyncPassC                FUN_02098458
#define NpcOwner_IsActionStale            FUN_02098dcc
#define NpcAiSub_Dtor                     FUN_02098e20
#define NpcDataTable_EnsureInit           FUN_020993f8
#define NpcDataTable_GetInstance          FUN_02099444
#define NpcDataTable_GetWeaponDesc        FUN_02099a80
#define NpcDataTable_GetFormationOffset   FUN_02099d8c
#define NpcDataTable_GetWeightRow         FUN_02099dac
#define StageEffect_Dtor                  FUN_02099f10
#define StageEffect_Reset                 FUN_02099f1c
#define StageEffect_Tick                  FUN_02099f50
#define StageSubBase_Dtor                 FUN_0209a458
#define EquipSlot_GetWeaponId             FUN_020b077c
#define EquipSlot_GetArmorId              FUN_020b07f4
#define EquipSlot_GetMagId                FUN_020b086c
#define EquipSlot_GetUnitId               FUN_020b08e4
#define NpcTarget_IsActive                FUN_020b7c5c
#define ResFile_LoadAligned               FUN_020ba374
#define psz_delete_buf                    FUN_020ba8b4
#define psz_new_pool                      FUN_020ba918
#define psz_delete_pool                   FUN_020ba940
#define Input_IsKeyPressed                FUN_020bbf94
#define Input_IsKeyHeld                   FUN_020bbfa8
#define VecFx32_RotateYaw                 FUN_020bbfbc
#define SoundSys_GetInstance              FUN_020be450
#define SoundSys_StopHandle               FUN_020bed1c
#define SoundVoice_Reset                  FUN_020c0488
#define SubHudAudio_GetHandle             FUN_020c1814
#define UiSfx_Play                        FUN_020c193c
#define SubHudSprite_Submit               FUN_020c32b4
#define SubHudBadge_Draw                  FUN_020c331c
#define UiLabel_Ctor                      FUN_020c3564
#define UiLabel_SetLayer                  FUN_020c35ac
#define UiLabel_ApplyConfig               FUN_020c35d4
#define UiLabel_DrawText                  FUN_020c3788
#define UiLabel_SetVisible                FUN_020c38f0

/* Prototypes for target functions called internally by siblings */
extern s32              FUN_0208ef48(MsgTableEntry **table, const void *res_path, u32 key);
extern SubHudMgr       *FUN_02090b6c(SubHudMgr *mgr);
extern CurveMeshBuf    *FUN_02091a28(CurveMeshBuf *buf);
extern TextBankRef     *FUN_02093abc(TextBankRef *ref, const void *res_path, u32 key);
extern s32              FUN_02093fa4(s32 kind, s32 stage_idx, void *desc, s32 mode, void *extra);
extern s32              FUN_02093ff4(s32 kind, s32 stage_idx);
extern s32              FUN_02094288(QuestRuleTable *table, s32 kind, s32 difficulty, s32 story_flag, s32 stage_idx);
extern void             FUN_02094a64(NetPlayerSoundCtrl *sound_ctrl);
extern void             FUN_020959f8(NetPlayerActor *actor, s32 mode);
extern void             FUN_020966dc(NpcPartyMgr *mgr, s32 slot_idx);
extern void             FUN_02096b18(NpcPartyMgr *mgr, VecFx32 *out_pos, s32 formation_slot, const VecFx32 *origin, u16 yaw);
extern void             FUN_02096c64(NpcActionRequest *req);

/* External callee prototypes */
extern void             FUN_020014d4(void *dst, const void *src, u32 byte_len);
extern s32              FUN_0201cf98(const VecFx32 *world_pos, s32 *out_x, s32 *out_y);
extern void             FUN_020205dc(s32 mode, u32 vram_off, void *src_buf, u32 byte_len);
extern void             FUN_0203020c(void *obj, void *source, s32 obj_type);
extern void             FUN_020303bc(void *obj);
extern void             FUN_0203041c(void *obj);
extern void             FUN_020304c8(void *obj, const VecFx32 *pos, u16 yaw);
extern void             FUN_02030658(void *obj, const VecFx32 *pos);
extern void             FUN_0203067c(void *obj, u32 state_val);
extern s32              FUN_0203068c(void *obj);
extern void             FUN_020306e4(void *slot, void *anim_data, s32 arg_a, s32 arg_b);
extern void             FUN_020306fc(void *slot);
extern void             FUN_020313e0(void *mgr);
extern void             FUN_02031408(void *mgr);
extern void             FUN_02031418(void *mgr, s32 option);
extern void             FUN_02031428(void *mgr);
extern void            *FUN_02031a74(void);
extern s32              FUN_02031c44(void *mgr);
extern QuestRuleTable  *FUN_02031c74(void *mgr);
extern void             FUN_02031e60(void *mgr, s32 entry_id, s32 a, s32 b, s32 c);
extern void             FUN_02032838(QuestCoord *dst, const QuestCoord *src);
extern void             FUN_020328d8(QuestExitDesc *out_desc);
extern void             FUN_02032bfc(NetActionDesc *out_desc, void *route_ctrl, s32 room_idx);
extern void             FUN_02032dfc(NetActionDesc *out_desc, void *quest_ctx);
extern void             FUN_02033658(s32 group, s32 sfx_id, const VecFx32 *pos);
extern s32              FUN_02033704(void);
extern void            *FUN_02034b78(void);
extern void             FUN_0203510c(void *mgr, s32 handle);
extern void             FUN_02035128(void *mgr, s32 handle);
extern void             FUN_02035144(void *mgr, s32 handle);
extern void             FUN_0203528c(void *coll_mgr, s32 coll_id);
extern s32              FUN_02035b60(s32 max_val);
extern PlayerAttackMotionDesc *FUN_020384a4(NetPlayerActor *actor, s32 attack_id);
extern void             FUN_02039038(NetPlayerActor *actor, u32 slot_idx, void (*cb)(void *, s32));
extern s32              FUN_020390f4(NetPlayerActor *actor);
extern void             FUN_020391cc(NetPlayerActor *actor, s32 arg);
extern void             FUN_02039534(void *sub_ctrl, void *owner);
extern void             FUN_0203955c(void *entry);
extern void             FUN_0203970c(void *actor);
extern s32              FUN_0203a1a8(const ItemHeader4 *desc, s32 mode);
extern s32              FUN_0203ae60(NetPlayerActor *actor);
extern void            *FUN_0203b844(NetPlayerActor *actor);
extern void             FUN_0203ba5c(NetPlayerActor *actor, s32 damage, s32 arg_a, s32 arg_b);
extern s32              FUN_020424b4(void *anim_ctrl, s32 track_idx);
extern void             FUN_02044c34(void *effect_ctrl, const VecFx32 *pos, u16 yaw);
extern s32              FUN_0204db98(const u8 *desc, s32 category);
extern s32              FUN_0204ddd8(s32 actor_id, s32 cmd_id);
extern void             FUN_0204e994(NetConsumablePkt *out_pkt, s32 slot_id, s32 count);
extern s32              FUN_0204ea84(NetConsumableHead *pkt_head, s32 count);
extern s32              FUN_0204ec80(s32 actor_id, s32 slot_id);
extern s32              FUN_0206d1fc(NetActionDesc *desc);
extern s32              FUN_0206d36c(NetActionDesc *desc, s32 mode);
extern void             FUN_0206eb28(NetPlayerActor *actor, u16 yaw, s32 arg);
extern void             FUN_0206eca0(NetPlayerActor *actor, u16 yaw, s32 arg);
extern void             FUN_0206edc4(NetPlayerActor *actor, u16 yaw, s32 arg);
extern void             FUN_0206f090(NetPlayerActor *actor, u16 yaw);
extern void             FUN_0206f150(NetPlayerActor *actor, s32 mode, s32 param);
extern void             FUN_0206f7b8(NetPlayerActor *actor);
extern void             FUN_0206f7e4(NetPlayerActor *actor);
extern void             FUN_02074c44(s32 group, s32 level, const char *fmt, ...);
extern void             FUN_02076574(void *sub_obj, s32 coll_id, s32 mode);
extern void             FUN_020765f8(void *sub_obj);
extern void            *FUN_02077930(void);
extern s32              FUN_02077d98(void *mgr);
extern void            *FUN_02077f3c(void);
extern void            *FUN_02077fec(void *render_mgr);
extern s32              FUN_02078198(s32 actor_id);
extern void            *FUN_020781fc(QuestExitDesc *desc);
extern void             FUN_02078244(QuestExitDesc *desc);
extern s32              FUN_020782b4(QuestExitDesc *desc);
extern s32              FUN_0207832c(void);
extern HudTrackedActor *FUN_02078d5c(s32 actor_id);
extern void             FUN_0207f40c(QuestCoord *coord, s32 area_type, s32 stage_idx, s32 room_idx);
extern s32              FUN_0207f430(const QuestCoord *a, const QuestCoord *b);
extern s32              FUN_0207f4b4(const QuestCoord *coord);
extern void             FUN_0207f4fc(void *hp_bar);
extern s32              FUN_02084684(s32 owner_actor_id, const u32 *weapon_desc, NpcWeaponStats *out_stats);
extern s32              FUN_02084be8(void *gate_ctx);
extern s32              FUN_02084e9c(s32 actor_id);
extern HudTrackedActor *FUN_0208555c(s32 actor_id);
extern NetPlayerActor  *FUN_020856bc(s32 actor_id);
extern void             FUN_020867c8(s32 *out_dist_sq, s32 actor_a, s32 actor_b);
extern void            *FUN_02086e3c(void);
extern GameSettingsBlock *FUN_020870c4(void *profile);
extern s32              FUN_0208b09c(void *ctx, const u8 *item_data);
extern s32              FUN_0208b514(ItemInfoWin *win);
extern void             FUN_0208b58c(ItemStatBox *box, void *item_arg, u32 *out_payload);
extern s32              FUN_0208b768(ItemStatBox *box, void *item_arg, s32 selector);
extern void             FUN_0208bcc0(void *overlay);
extern void             FUN_0208d594(void *queue, s32 actor_id, const VecFx32 *pos, s32 mode, u32 seq_yaw, u32 speed);
extern void             FUN_0208d638(void *queue, s32 actor_id, const VecFx32 *pos, u32 yaw, s32 move_kind);
extern void             FUN_0208d6d0(void *queue, s32 actor_id, u16 seq_yaw, s32 cmd_id, u32 arg_a, u32 arg_b, u32 arg_c);
extern void             FUN_0208d784(void *queue, s32 actor_id, NetConsumableHead *pkt_head, s32 count);
extern void             FUN_0208d7e4(void *sound_sub, s32 actor_id, s16 damage, s32 arg_a, s32 sync_kind);
extern void             FUN_0208d9b8(void *queue, s32 actor_id, s32 mode);
extern void             FUN_0208dac8(void *queue, s32 actor_id, const VecFx32 *pos, u32 seq_yaw, s32 kind, s32 value);
extern void             FUN_0208db58(void *queue, s32 actor_id, const VecFx32 *pos, s32 action, u32 seq_yaw, void *combo_vals);
extern void             FUN_0208dcec(void *queue, s32 actor_id, s32 stance_val);
extern void             FUN_0208ddcc(void *queue, s32 actor_id, s32 stance_val, u32 yaw);
extern void             FUN_0208ded0(void *sub_obj);
extern s32              FUN_0208eefc(MsgTableEntry **table, u32 key);
extern void            *FUN_0208efa8(void *mgr, s32 slot_id, s32 group_id, s32 entry_id);
extern void             FUN_0208efd4(void *mgr, s32 slot_id);
extern void            *FUN_0208f068(void);
extern void             FUN_0208f398(NetPlayerActor *actor, s32 arg_a, s32 arg_b, s32 arg_c);
extern s32              FUN_02091ff0(CurveMeshBuf *buf, void *index_buf, void *vertex_buf, s32 vertex_count, void *work_state, u32 build_flags);
extern s32              FUN_02093f3c(QuestCoord *coord, s32 is_local);
extern s32              FUN_02094040(s32 rule_id, void *desc, s32 mode, s32 flag, s32 owner_id, void *extra);
extern s32              FUN_02094124(QuestRuleEntry *entry, s32 kind, s32 difficulty, s32 story_flag, s32 stage_idx);
extern s32              FUN_02094270(QuestRuleTable *table);
extern NetPlayerActor  *FUN_02094ab8(NetPlayerActor *actor, u32 arg_a, u32 arg_b, u32 arg_c, u32 arg_d);
extern void             FUN_02094eb8(NetPlayerActor *actor);
extern void             FUN_02094f8c(void *actor, s32 slot_idx);
extern s32              FUN_020958a4(NetPlayerActor *actor);
extern void             FUN_02096598(void *party_state);
extern void             FUN_020965cc(NpcPartyMgr *mgr, s32 member_id);
extern s32              FUN_020967f0(NpcPartyMgr *mgr, s32 slot_idx);
extern s32              FUN_0209680c(NpcPartyMgr *mgr, s32 formation_slot);
extern s32              FUN_02096880(NpcPartyMgr *mgr, s32 actor_id);
extern void             FUN_02096934(NpcPartyMgr *mgr, s32 slot_idx);
extern s32              FUN_02096958(NpcPartyMgr *mgr, s32 *out_ids);
extern void             FUN_02096c84(void *dst_tag, void *src_tag);
extern void             FUN_02097b28(void **out_mgr);
extern void             FUN_02097d5c(void *ai_mgr, NpcPartySlot *slot, s32 release);
extern void             FUN_02097fd0(void *ai_mgr, u32 mode);
extern s32              FUN_02098154(void *ai_mgr, s32 slot_id, void *goal_pos, s32 arg_a, s32 arg_b);
extern void             FUN_02098214(void *ai_mgr, s32 slot_id, s32 action_idx);
extern void             FUN_0209825c(void *ai_mgr, s32 slot_id, s32 action_id, s32 arg);
extern void             FUN_02098414(void *ai_mgr);
extern void             FUN_02098444(void *ai_mgr);
extern void             FUN_02098458(void *ai_mgr);
extern s32              FUN_02098dcc(NpcOwnerRef *owner_ref, s32 check_mode);
extern void             FUN_02098e20(void *sub_state);
extern void             FUN_020993f8(void);
extern void            *FUN_02099444(void);
extern void             FUN_02099a80(void *data_tbl, u32 *out_desc, s32 slot_id, s16 weapon_id);
extern VecFx32         *FUN_02099d8c(void *data_tbl, s32 formation_idx);
extern NpcWeightEntry  *FUN_02099dac(void *data_tbl, s32 slot_id, s16 row, s32 col);
extern void             FUN_02099f10(void *effect_ctrl);
extern void             FUN_02099f1c(void *effect_ctrl);
extern void             FUN_02099f50(void *effect_ctrl);
extern void             FUN_0209a458(void *sub_base);
extern s32              FUN_020b077c(void *profile);
extern s32              FUN_020b07f4(void *profile);
extern s32              FUN_020b086c(void *profile);
extern s32              FUN_020b08e4(void *profile, u8 unit_slot);
extern s32              FUN_020b7c5c(s32 actor_id);
extern void            *FUN_020ba374(const void *res_path, u32 *out_size, u32 align);
extern void             FUN_020ba8b4(void *ptr);
extern void            *FUN_020ba918(u32 byte_len);
extern void             FUN_020ba940(void *ptr);
extern s32              FUN_020bbf94(s32 key_mask);
extern s32              FUN_020bbfa8(s32 key_mask);
extern void             FUN_020bbfbc(VecFx32 *vec, u16 yaw);
extern void            *FUN_020be450(void);
extern void             FUN_020bed1c(void *sound_sys, u32 handle);
extern void             FUN_020c0488(void *voice_state);
extern u32              FUN_020c1814(void);
extern void             FUN_020c193c(s32 bank, s32 sfx_id, s32 arg_a, s32 arg_b, s32 pan);
extern void             FUN_020c32b4(SubHudIconDesc *desc, void *render_queue);
extern void             FUN_020c331c(u16 badge_id, u32 payload_a, u32 payload_b, u32 flags);
extern void            *FUN_020c3564(void *mem);
extern void             FUN_020c35ac(void *label, s32 layer);
extern void             FUN_020c35d4(void *label, ItemLabelConfig *cfg);
extern void             FUN_020c3788(void *label, void *text_ptr, s32 x, s32 y, s32 align);
extern void             FUN_020c38f0(void *label, s32 visible);

static inline void Ui_DrawStatBadge(s32 icon_id, u32 payload_a, u32 payload_b, u32 flags)
{
    SubHudBadge_Draw((u16)icon_id, payload_a, payload_b, flags);
}

static inline void NetPlayer_DispatchDamageSync(void *sound_sub, s32 actor_id, s32 damage, s32 arg_a, s32 sync_kind)
{
    NetSync_SendDamageEvent(sound_sub, actor_id, (s16)damage, arg_a, sync_kind);
}

static inline void SubHudOverlay_DeletePtr(void *overlay)
{
    if (overlay) {
        SubHudOverlay_Dtor(overlay);
        psz_delete(overlay);
    }
}

static inline void StageDestroyable_DeletePtr(StageDestroyable *obj)
{
    if (obj)
        obj->vtable->destroy(obj);
}

static inline void NpcAiSub_DeletePtr(void *sub_state)
{
    if (sub_state) {
        NpcAiSub_Dtor(sub_state);
        psz_delete(sub_state);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PSZ_UI_V4_H */
