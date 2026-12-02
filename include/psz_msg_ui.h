/* Clean-room structs, constants, helpers, and symbol bridges for Phantasy Star Zero
 * message manager, sub-screen HUD, quest/stage tables, curve splines, and player UI
 * state helpers (0x0208f00c..0x02095f6c).
 */
#ifndef PSZ_MSG_UI_H
#define PSZ_MSG_UI_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Sub-screen 2D display hardware MMIO registers */
#define REG_DB_DISPCNT_PTR          ((vu32 *)0x04001000)
#define REG_DB_BG3CNT_PTR           ((vu16 *)0x0400100E)
#define SUB_DISPCNT_LAYER_MASK      0x00001F00u
#define SUB_DISPCNT_LAYER_SHIFT     8
#define SUB_BG3CNT_PRESERVE_MASK    0x0043u
#define SUB_BG3CNT_SIZE_SHIFT       14
#define SUB_BG3CNT_COLOR_SHIFT      7
#define SUB_BG3CNT_SCREEN_SHIFT     8
#define SUB_BG3CNT_CHAR_SHIFT       2

/* Domain constants */
#define MSG_MGR_BANK_COUNT          17
#define MSG_TABLE_SLOT_COUNT        2
#define QUEST_ACTION_TABLE_COUNT    0x2c
#define SUB_HUD_SLOT_COUNT          4
#define SUB_HUD_SLOT_NONE           (-1)
#define SUB_HUD_DEFAULT_MODE        2
#define QUEST_EVENT_TRANSITION_STATE 8
#define QUEST_TABLE_GROUP_COUNT     3
#define QUEST_PROGRESS_TYPE_SPECIAL 3
#define UI_ACTOR_ACTION_LOCK_BIT    0x08000000u
#define UI_ACTOR_SPECIAL_ATTACK_BIT 0x00000080u
#define UI_ACTOR_UI_FLAG_ACTIVE     0x00000004u
#define UI_ACTOR_STATE_EMOTE        9
#define UI_ACTOR_SOUND_HANDLE_NONE  (-1)
#define UI_ACTOR_PA_HIT_SLOTS       8
#define UI_ACTOR_PA_HIT_UNUSED      0xffu
#define UI_ACTOR_UNIT_SLOT_COUNT    4
#define UI_EQUIP_KIND_WEAPON        0
#define UI_EQUIP_KIND_ARMOR         1
#define UI_EQUIP_KIND_UNIT          2
#define UI_EQUIP_SUB_RESTRICT_MIN   8
#define UI_EQUIP_SUB_RESTRICT_MAX   13
#define UI_EQUIP_SUB_RESTRICT_EXEMPT 10
#define UI_MAG_EMPTY_KEY            0xffffffffu
#define UI_ITEM_ICON_SWORD          0x20
#define UI_ITEM_ICON_GUN            0x21
#define UI_ITEM_ICON_ROD            0x22
#define UI_ITEM_ICON_ARMOR          0x23
#define UI_ITEM_ICON_UNIT           0x24
#define UI_ITEM_ICON_MAG_WEAPON     0x25
#define UI_ITEM_ICON_MATE           0x26
#define UI_ITEM_ICON_FLUID          0x27
#define UI_ITEM_ICON_TECH_DISK      0x28
#define UI_ITEM_ICON_INVALID        (-1)
#define UI_TRIGGER_STATE_LOCKED     1
#define UI_TRIGGER_FLAG_A           0x00000001u
#define UI_TRIGGER_FLAG_B           0x00000002u
#define UI_TRIGGER_TIMER_LIMIT      120
#define STAGE_TRIGGER_A_SIZE        324u
#define STAGE_TRIGGER_B_SIZE        416u
#define UI_AREA_FLAG_VISITED        0x02u
#define UI_SINCOS_ANGLE_SHIFT       4
#define UI_MENU_FLAG_COUNT          10

/* Consumable sync item kinds (FUN_020905d4..FUN_020906f4) */
#define CONSUMABLE_ITEM_MONOMATE    3
#define CONSUMABLE_ITEM_DIMATE      0
#define CONSUMABLE_ITEM_TRIMATE     2
#define CONSUMABLE_ITEM_SOL_ATOMIZER 1
#define CONSUMABLE_SYNC_SLOT_0      0
#define CONSUMABLE_SYNC_SLOT_1      1
#define CONSUMABLE_SYNC_SLOT_2      2
#define CONSUMABLE_SYNC_SLOT_3      3

/* Quest packed bitfield masks & shifts (FUN_020944ac, FUN_02094520) */
#define QUEST_PACK_A_MASK_1         0xfe03ffffu
#define QUEST_PACK_A_MASK_2         0xfffc07ffu
#define QUEST_PACK_A_MASK_3         0xfffff80fu
#define QUEST_PACK_B_MASK_1         0xffc07fffu
#define QUEST_PACK_B_MASK_2         0xffff80ffu
#define QUEST_PACK_B_MASK_3         (~0xfe)
#define QUEST_PACK_HI_MASK_4        0x01ffffffu
#define QUEST_PACK_HI_MASK_5        0xfe03ffffu

/* ---- Struct definitions ---- */

typedef struct MsgBankWrapper {
    u8 *buffer;               /* +0x00: allocated message bank payload */
} MsgBankWrapper;

typedef struct MsgMgr {
    MsgBankWrapper *banks[MSG_MGR_BANK_COUNT]; /* +0x00..+0x43 (68 bytes) */
} MsgMgr;

typedef int (*QuestActionPredFn)(int actor_arg, s8 quest_id, int opt_a, int opt_b);
typedef int (*QuestActionExecFn)(int actor_arg, s8 quest_id, int opt_a, int opt_b);

typedef struct UiActionVtable {
    void (*_slots[28])(void *obj); /* +0x00..+0x6f */
    void (*on_trigger)(void *obj); /* +0x70 (slot 28) */
} UiActionVtable;

typedef struct UiActionObj {
    UiActionVtable *vtable;   /* +0x00 */
} UiActionObj;

typedef struct UiAreaKeyBuf {
    s32 words[5];             /* +0x00..+0x13 (20 bytes) */
} UiAreaKeyBuf;

typedef struct UiItemPayload {
    s32 words[4];             /* +0x00..+0x0f (16 bytes) */
} UiItemPayload;

typedef struct SubHudMgr {
    u8 _opaque[0x1c];         /* +0x00..+0x1b (28 bytes) */
} SubHudMgr;

typedef struct SubHudSlotTable {
    s32 slot_ids[SUB_HUD_SLOT_COUNT]; /* +0x00..+0x0f */
} SubHudSlotTable;

typedef struct SubHudSpriteDesc {
    s16 sprite_id;            /* +0x00 */
    s16 palette_id;           /* +0x02 */
    s16 flags;                /* +0x04 */
    s16 _pad06;               /* +0x06 */
    s32 pos_x;                /* +0x08 */
    s32 pos_y;                /* +0x0c */
} SubHudSpriteDesc;

typedef struct UiItemKindDesc {
    u8 category;              /* +0x00 */
    u8 subtype;               /* +0x01 */
} UiItemKindDesc;

typedef struct CurvePairEntry {
    s32 key;                  /* +0x00 */
    s32 value;                /* +0x04 */
} CurvePairEntry;

typedef struct CurveSpline {
    u32 _pad00[3];            /* +0x00..+0x0b */
    VecFx32 *points;          /* +0x0c */
    s32 pair_count;           /* +0x10 */
    s32 param_count;          /* +0x14 */
    s32 knot_count;           /* +0x18 */
    u32 _pad1c[4];            /* +0x1c..+0x2b */
    CurvePairEntry *pairs;    /* +0x2c */
    s32 *knots;               /* +0x30 */
} CurveSpline;

typedef struct CurveSplineSearch {
    u32 _pad00[6];            /* +0x00..+0x17 */
    s32 knot_count;           /* +0x18 */
    u32 _pad1c[5];            /* +0x1c..+0x2f */
    s32 * volatile knots;     /* +0x30 */
} CurveSplineSearch;

typedef struct StageTriggerObj {
    u8 _pad00[0x1c];          /* +0x00..+0x1b */
    VecFx32 position;         /* +0x1c..+0x27 */
    u32 _pad28;               /* +0x28 */
    u16 trigger_id;           /* +0x2c */
    u8 state;                 /* +0x2e */
    u8 _pad2f[0x1d];          /* +0x2f..+0x4b */
    u8 *status_ptr;           /* +0x4c */
    s32 timer_value;          /* +0x50 */
    s32 timer_limit;          /* +0x54 */
    u8 _pad58[0x14];          /* +0x58..+0x6b */
    u32 extra_flags;          /* +0x6c */
    u8 _pad70[0xc0];          /* +0x70..+0x12f */
    u32 state_flags;          /* +0x130 */
    u8 _pad134[0x18];         /* +0x134..+0x14b */
    u8 target_a[0x08];        /* +0x14c..+0x153 */
    u8 target_b[0x10];        /* +0x154..+0x163 */
    u8 target_c[0x08];        /* +0x164..+0x16b */
    u8 target_d[0x2a];        /* +0x16c..+0x195 */
    u16 mode_flag;            /* +0x196 */
    u16 rate_scale;           /* +0x198 */
} StageTriggerObj;

typedef struct StageAreaTrigger {
    u32 _unk00;               /* +0x00 */
    u8 area_key[4];           /* +0x04 */
    s8 mark_mode;             /* +0x08 */
} StageAreaTrigger;

typedef struct UiLcgRng {
    u64 state;                /* +0x00 */
    u64 mult;                 /* +0x08 */
    u64 addend;               /* +0x10 */
} UiLcgRng;

typedef struct MsgTableVtable {
    void (*dtor)(void *obj);         /* +0x00 */
    void (*deleting_dtor)(void *obj); /* +0x04 */
} MsgTableVtable;

typedef struct MsgTable {
    void *vtable;             /* +0x00 */
    u32 bank_id;              /* +0x04 */
} MsgTable;

typedef struct MsgTableMgr {
    MsgTable *slots[MSG_TABLE_SLOT_COUNT]; /* +0x00..+0x07 (8 bytes) */
} MsgTableMgr;

typedef struct UiTextCursor {
    void *source_table;       /* +0x00 */
    u8 _pad04[0x12];          /* +0x04..+0x15 */
    s8 page_id;               /* +0x16 */
} UiTextCursor;

typedef struct StagePortalActor {
    u8 _pad00[0x9c];          /* +0x00..+0x9b */
    VecFx32 pos;              /* +0x9c..+0xa7 */
    u8 _padA8[0x18];          /* +0xa8..+0xbf */
    u16 yaw;                  /* +0xc0 */
} StagePortalActor;

typedef struct StageAreaCoord {
    s8 area_kind;             /* +0x00 */
    s8 area_index;            /* +0x01 */
    u8 _pad02[2];             /* +0x02..+0x03 */
} StageAreaCoord;

typedef struct StageTransitionCtx {
    u8 _pad00[0x04];          /* +0x00..+0x03 */
    u16 status_bits;          /* +0x04 */
    u16 _pad06;               /* +0x06 */
    s32 triggered;            /* +0x08 */
    u32 _pad0c;               /* +0x0c */
    StageAreaCoord prev_area; /* +0x10..+0x13 */
    StageAreaCoord curr_area; /* +0x14..+0x17 */
} StageTransitionCtx;

typedef struct StageMenuSelectDesc {
    s8 mode;                  /* +0x00 */
    s8 entry_id;              /* +0x01 */
    s8 type_id;               /* +0x02 */
} StageMenuSelectDesc;

typedef struct QuestRuleRecord {
    s32 result_id;            /* +0x00 */
    u32 match_a;              /* +0x04 */
    u32 match_b;              /* +0x08 */
    s8 tag;                   /* +0x0c */
    s8 secondary_id;          /* +0x0d */
    u8 _pad0e[2];             /* +0x0e..+0x0f */
} QuestRuleRecord;

typedef struct QuestProgressNode {
    s32 node_type;            /* +0x00 */
    s32 node_param;           /* +0x04 */
} QuestProgressNode;

typedef struct QuestProgressDesc {
    u32 _pad00[3];            /* +0x00..+0x0b */
    u8 node_table[0x10];      /* +0x0c..+0x1b: embedded QuestProgressTable */
} QuestProgressDesc;

typedef struct QuestConditionRule {
    s8 required_id;           /* +0x00 */
    s8 mode;                  /* +0x01 */
    s8 next_state;            /* +0x02 */
} QuestConditionRule;

typedef struct QuestTableGroupSlot {
    u8 data[0x0c];            /* +0x00..+0x0b (12 bytes) */
} QuestTableGroupSlot;

typedef struct QuestTableGroupList {
    QuestTableGroupSlot groups[QUEST_TABLE_GROUP_COUNT]; /* +0x00..+0x23 */
} QuestTableGroupList;

typedef struct QuestTableRow {
    u8 _pad00[0x24];          /* +0x00..+0x23 */
    s32 quest_id;             /* +0x24 */
    u8 _pad28[0x10];          /* +0x28..+0x37 */
} QuestTableRow;              /* 0x38 (56) bytes */

typedef struct QuestTableBank {
    QuestTableRow *rows;      /* +0x00 */
    s32 row_count;            /* +0x04 */
} QuestTableBank;             /* 8 bytes */

typedef struct QuestTableSet {
    QuestTableBank banks[QUEST_TABLE_GROUP_COUNT]; /* +0x00..+0x17 */
} QuestTableSet;

typedef struct QuestPackedState {
    s32 header;               /* +0x00 */
    u32 bits_lo;              /* +0x04 */
    u32 bits_hi;              /* +0x08 */
} QuestPackedState;

typedef struct UiEquipSlot {
    u8 kind;                  /* +0x00 */
    u8 sub_kind;              /* +0x01 */
    u8 payload[14];           /* +0x02..+0x0f */
} UiEquipSlot;                /* 0x10 (16) bytes */

typedef struct UiMagKeyBytes {
    u8 b0;                    /* +0x00 */
    u8 b1;                    /* +0x01 */
    u8 b2;                    /* +0x02 */
    u8 b3;                    /* +0x03 */
} UiMagKeyBytes;

typedef struct UiMagSlot {
    UiMagKeyBytes key;        /* +0x00..+0x03 */
    s32 stats[3];             /* +0x04..+0x0f */
} UiMagSlot;                  /* 0x10 (16) bytes */

typedef struct UiActorSoundCtrl {
    u8 _pad00[0x58];          /* +0x00..+0x57 */
    s32 se_handle;            /* +0x58 */
} UiActorSoundCtrl;

typedef struct UiPaAnimEntry {
    u8 _pad00[0x08];          /* +0x00..+0x07 */
    u8 hit_slots[UI_ACTOR_PA_HIT_SLOTS]; /* +0x08..+0x0f */
} UiPaAnimEntry;

typedef struct UiPlayerActor {
    u8 _pad00[0xc0];          /* +0x00..+0xbf */
    u16 yaw;                  /* +0xc0 */
    u8 _padC2[0x0e];          /* +0xc2..+0xcf */
    s32 active_pa_id;         /* +0xd0 */
    s32 anim_set_id;          /* +0xd4 */
    u8 _padD8[0x20];          /* +0xd8..+0xf7 */
    u32 actor_flags;          /* +0xf8 */
    s32 player_id;            /* +0xfc */
    u8 _pad100[0x80];         /* +0x100..+0x17f */
    UiEquipSlot weapon_slot;  /* +0x180..+0x18f */
    u8 _pad190[0x10];         /* +0x190..+0x19f */
    UiMagSlot mag_slot;       /* +0x1a0..+0x1af */
    u8 _pad1b0[0x4d];         /* +0x1b0..+0x1fc */
    s8 equip_dirty_a;         /* +0x1fd */
    s8 equip_dirty_b;         /* +0x1fe */
    u8 _pad1ff[0x02];         /* +0x1ff..+0x200 */
    s8 hit_step_flag;         /* +0x201 */
    u8 _pad202[0x3e];         /* +0x202..+0x23f */
    s32 action_state;         /* +0x240 */
    u8 _pad244[0x0c];         /* +0x244..+0x24f */
    void *optional_sub;       /* +0x250 */
    UiActorSoundCtrl sound_ctrl; /* +0x254..+0x2af */
    u32 _pad2b0;              /* +0x2b0 */
    u32 ui_state_flags;       /* +0x2b4 */
    u32 _pad2b8;              /* +0x2b8 */
    s8 equip_pair[2];         /* +0x2bc..+0x2bd */
    u8 _pad2be[2];            /* +0x2be..+0x2bf */
    UiEquipSlot armor_slot;   /* +0x2c0..+0x2cf */
    UiEquipSlot unit_slots[UI_ACTOR_UNIT_SLOT_COUNT]; /* +0x2d0..+0x30f */
} UiPlayerActor;

typedef struct UiFieldHudState {
    u8 _pad00[0x4c0];         /* +0x000..+0x4bf */
    u32 active_flag;          /* +0x4c0 */
} UiFieldHudState;

typedef struct PreviewModelObj {
    u8 _pad00[0x90];          /* +0x00..+0x8f */
    MtxFx33 rot_mtx;          /* +0x90..+0xb3 */
    u16 yaw;                  /* +0xb4 */
} PreviewModelObj;

typedef struct PreviewModelMgr {
    PreviewModelObj *model;   /* +0x00 */
} PreviewModelMgr;

typedef struct UiMenuFlagBank {
    u32 flags[UI_MENU_FLAG_COUNT]; /* +0x00..+0x27 */
} UiMenuFlagBank;

/* ---- Function symbol bridges (Batch 6B: 100 readable targets) ---- */

/* 1. MsgMgr singleton & bank lifecycle (4) */
#define MsgMgr_DestroyBanks         FUN_0208f00c
#define MsgMgr_Create               FUN_0208f044
#define MsgMgr_GetInstance          FUN_0208f068
#define MsgMgr_Destroy              FUN_0208f074

/* 2. Quest action dispatch & consumable sync (7) */
#define QuestAction_Dispatch        FUN_0208f2b4
#define UiActionObj_IsValid         FUN_0208f378
#define UiActionObj_TriggerSlot28   FUN_0208f384
#define UiConsumable_UseSlot0       FUN_020905d4
#define UiConsumable_UseSlot1       FUN_02090634
#define UiConsumable_UseSlot2       FUN_02090694
#define UiConsumable_UseSlot3       FUN_020906f4

/* 3. Sub-screen HUD / 2D UI / item icons (15) */
#define SubHudMgr_Create            FUN_020907d4
#define SubHudMgr_Destroy           FUN_020907f8
#define SubHudMgr_GetOrCreate       FUN_0209081c
#define SubHudMgr_Exists            FUN_02090834
#define SubDisplay_EnableBgLayers   FUN_02090848
#define SubDisplay_ConfigBg3        FUN_02090870
#define SubHudSlot_GetId            FUN_02090a18
#define SubHudSpriteDesc_Reset      FUN_02090b44
#define SubHudSlot_SubmitSprite     FUN_02090b54
#define SubHud_GetDefaultMode       FUN_02090b68
#define SubHud_NoOpA                FUN_02090b98
#define SubHud_DeleteSelf           FUN_02090b9c
#define SubHud_GetGlobalContext     FUN_02090c20
#define UiMenuTable_GetEntry        FUN_02091028
#define UiItem_GetIconSpriteId      FUN_02091814

/* 4. Curve spline / keyframe interpolation (4) */
#define CurveSpline_SetPair         FUN_02091ab0
#define CurveSpline_SetKnot         FUN_02091ad4
#define CurveSpline_SampleVec3      FUN_02091c20
#define CurveSpline_FindSegment     FUN_02091d38

/* 5. Stage / quest trigger & area event helpers (15) */
#define StageTrigger_CreateA        FUN_020926b8
#define StageTrigger_TestStateFlag  FUN_020928f4
#define StageTrigger_SetFlagA       FUN_02092a38
#define StageTrigger_GetPositionA   FUN_02092a64
#define StageTrigger_GetIdA         FUN_02092a74
#define StageTrigger_NoOpA          FUN_02092a78
#define StageTrigger_NoOpB          FUN_02092a7c
#define StageTrigger_CreateB        FUN_02092b28
#define StageTrigger_EvalCondition  FUN_02092eb4
#define UiLcgRng_NextBounded        FUN_020938d0
#define StageTrigger_IsTimerExpired FUN_0209399c
#define StageAreaTrigger_MarkFlag   FUN_020939d8
#define StageTrigger_NoOpC          FUN_020939fc
#define StageTrigger_GetPositionB   FUN_02093a00
#define StageTrigger_GetIdB         FUN_02093a10

/* 6. MsgTable / StageMenu / QuestProgress & QuestTable (23) */
#define MsgTable_Dtor               FUN_02093ae8
#define MsgTableMgr_Create          FUN_02093b50
#define MsgTableMgr_Destroy         FUN_02093b74
#define MsgTableMgr_ClearSlots      FUN_02093bdc
#define MsgTableMgr_GetSlot         FUN_02093c00
#define MsgTableMgr_LookupEntry     FUN_02093c1c
#define UiTextCursor_SelectSlot     FUN_02093c38
#define StageAction_SetState        FUN_02093dbc
#define StageTransition_StartEvent  FUN_02093dfc
#define StageTransition_TryAdvance  FUN_02093e60
#define StageMenu_DispatchSelect    FUN_02093f3c
#define QuestRule_MatchEntry        FUN_02094124
#define QuestProgress_ClassifyNode  FUN_020941c0
#define QuestCondition_Eval         FUN_02094224
#define QuestProgress_BuildDesc     FUN_02094258
#define QuestProgress_GetNode       FUN_02094264
#define QuestProgress_GetNodeCount  FUN_02094270
#define QuestProgress_GetNodeClass  FUN_0209427c
#define QuestTable_GetGroupSlot     FUN_020942dc
#define QuestTableBank_FindById     FUN_020942f4
#define QuestTable_FindEntry        FUN_02094320
#define QuestPackedState_SetFieldA  FUN_020944ac
#define QuestPackedState_SetFieldB  FUN_02094520

/* 7. Player UI / equipment / preview model / menu flags (32) */
#define UiPlayer_SendLookAtSync     FUN_02094a3c
#define UiActorSound_ResetHandle    FUN_02094ab0
#define UiPlayer_ClearActionLock    FUN_02094d84
#define UiPlayer_ResetAndLock       FUN_02094d98
#define UiPlayer_ReleaseSubObjects  FUN_02094eb8
#define UiFieldHud_GetActiveFlag    FUN_0209554c
#define UiPlayer_StartSpecialAnim   FUN_0209569c
#define UiPlayer_StartAttackAnim    FUN_020956f4
#define UiPlayer_GetMagSlot         FUN_0209576c
#define UiPlayer_GetArmorSlot       FUN_020957f0
#define UiPlayer_GetUnitSlot        FUN_02095810
#define UiPlayer_GetWeaponSlot      FUN_02095834
#define UiPlayer_ReturnZero         FUN_02095854
#define UiPlayer_SetEquipPair       FUN_02095880
#define UiPlayer_CanEquipWeapon     FUN_020958a4
#define UiPlayer_SetArmorSlot       FUN_020959d0
#define UiPlayer_SetUnitSlot        FUN_020959e0
#define UiPlayer_SetUiActiveFlag    FUN_02095ad0
#define UiPlayer_ClearUiActiveFlag  FUN_02095ae0
#define UiPlayer_ReturnOne          FUN_02095c90
#define UiPlayer_ReturnThree        FUN_02095c94
#define PreviewModelMgr_Destroy     FUN_02095e44
#define PreviewModelMgr_Release     FUN_02095ecc
#define PreviewModelMgr_SetYaw      FUN_02095ee8
#define UiMenuFlags_ClearSlot8      FUN_02095f18
#define UiMenuFlags_ClearSlot7      FUN_02095f24
#define UiMenuFlags_ClearSlot6      FUN_02095f30
#define UiMenuFlags_ClearSlot5      FUN_02095f3c
#define UiMenuFlags_ClearSlot9      FUN_02095f48
#define UiMenuFlags_ClearSlot3      FUN_02095f54
#define UiMenuFlags_ClearSlot2      FUN_02095f60
#define UiMenuFlags_ClearSlot4      FUN_02095f6c

/* ---- External callee symbol bridges ---- */
#define QuestPortalTarget_IsReady     FUN_02030700
#define AreaFlagTable_GetEntry        FUN_02030a98
#define QuestManager_GetInstance      FUN_02031a74
#define QuestManager_GetSlot1Progress FUN_02031c88
#define AreaCoord_Copy                FUN_02032838
#define QuestEventRecord_Init         FUN_020328d8
#define AreaManager_GetRoomAttr       FUN_02032d2c
#define AreaManager_CopyCurrentKey    FUN_02032dfc
#define ResMgr_DestroyModel           FUN_02033db0
#define PlayerBase_GetPAAnimEntry     FUN_020384a4
#define PlayerActor_SetHitHistory     FUN_02039038
#define PlayerActor_IsInAnimLoadState FUN_020390f4
#define PlayerActor_TryPlayBlendAnim  FUN_02039108
#define PlayerEquipItem_Copy          FUN_02039534
#define UiPlayer_ClearCombatState     FUN_0203b570
#define PlayerActor_PlayActionSound   FUN_0203b8ec
#define LocalPlayer_DestroyOptional   FUN_0203c824
#define UiConsumable_InitItem         FUN_0204e9c8
#define UiConsumable_TryConsume       FUN_0204ea84
#define Model3D_SetRotYFromSinCos     FUN_0205abac
#define AreaKey_GetCityVariant        FUN_0206d36c
#define PlayerAction_EnterSpecial     FUN_0206ea9c
#define PlayerAction_EnterAttack      FUN_0206eef0
#define UiPlayer_CalcYawToPos         FUN_02070870
#define QuestTracker_GetInstance      FUN_02077930
#define QuestTracker_FindActionIdx    FUN_02077cb0
#define QuestEventRecord_SetSpawn     FUN_020781e0
#define StoryFlags_QueueEventB        FUN_02078244
#define AreaCoord_Init                FUN_0207f40c
#define UiTextTable_GetEntryId        FUN_02082f88
#define NetSync_SendConsumableUse     FUN_0208da5c
#define NetSync_SendPlayerActionYaw   FUN_0208ddcc
#define MsgMgr_Ctor                   FUN_0208eeec
#define MsgMgr_UnloadBank             FUN_0208efd4
#define SubHudMgr_Ctor                FUN_02090894
#define SubHudMgr_Dtor                FUN_0209098c
#define CurveVec3_ScaleFx32           FUN_02091cc0
#define StageTrigger_CtorA            FUN_02092744
#define StageTrigger_CtorB            FUN_02092b40
#define MsgTable_LookupPair           FUN_02093b2c
#define MsgTableMgr_Ctor              FUN_02093b9c
#define UiTextCursor_ApplyEntry       FUN_02093c5c
#define StageTransition_RequestStep   FUN_02093cc8
#define StageAction_ApplyCoord        FUN_02093d24
#define StageMenu_ExecuteCategory     FUN_02093fa4
#define QuestProgressTable_BuildDesc  FUN_02094154
#define QuestProgressTable_GetNode    FUN_02094190
#define QuestProgressTable_GetCount   FUN_020941b0
#define UiActorSound_Stop             FUN_02094a64
#define UiPlayer_RefreshEquipModel    FUN_02094ee0
#define UiPlayer_OnPaHitStep          FUN_02094f8c
#define Fx32_DivRatio                 FUN_020bc610
#define UiMenuTable_ResolveResource   FUN_020c1a78
#define SubHudSprite_Submit           FUN_020c32b4

/* ---- Global symbol bridges (exact twin symbol names) ---- */
#define g_MsgMgr                      DAT_0211a574
#define g_SubHudMgr                   DAT_0211a598
#define g_SubHudGlobalCtx             DAT_0211a59c
#define g_MsgTableMgr                 DAT_0211a5c0
#define g_NetPlayerSyncBuf            DAT_0211a5c4
#define g_PreviewModelMgr             DAT_0211a5d4
#define g_UiMenuFlagBank              G_0211A5D8
#define g_MsgTableVtable              DAT_020fb040
#define g_QuestTableFallbackSlot      DAT_020f4498
#define g_AreaFlagTable               DAT_02108c54
#define g_AreaManager                 UNK_02108c64
#define g_ResMgr                      DAT_02108c84
#define g_StagePortalActor            DAT_02108d04
#define g_UiFieldHudState             DAT_02108d08
#define g_PendingStageEventParam      DAT_0211a3c0
#define g_NetConsumableSyncBuf        UNK_0211a578
#define g_QuestActionPredTable        D_020f4290
#define g_QuestActionExecTable        D_020f4340
#define g_UiSinCosTable               G_020ED83C
#define g_UiMenuResourceIds           G_020F4410

extern MsgMgr *DAT_0211a574;
extern SubHudMgr *DAT_0211a598;
extern void *DAT_0211a59c;
extern MsgTableMgr *DAT_0211a5c0;
extern u8 DAT_0211a5c4[];
extern PreviewModelMgr *DAT_0211a5d4;
extern UiMenuFlagBank G_0211A5D8;
extern u8 DAT_020fb040[];
extern QuestTableGroupSlot DAT_020f4498[];
extern void *DAT_02108c54;
extern void *UNK_02108c64;
extern void *DAT_02108c84;
extern StagePortalActor *DAT_02108d04;
extern UiFieldHudState *DAT_02108d08;
extern s32 DAT_0211a3c0;
extern u8 UNK_0211a578[];
extern QuestActionPredFn D_020f4290[];
extern QuestActionExecFn D_020f4340[];
extern s16 G_020ED83C[];
extern u32 G_020F4410[];

/* ---- Prototypes for Batch 6B functions ---- */
extern void FUN_0208f00c(MsgMgr *mgr);
extern void FUN_0208f044(void);
extern MsgMgr *FUN_0208f068(void);
extern void FUN_0208f074(void);
extern int FUN_0208f2b4(int actor_arg, int quest_id);
extern int FUN_0208f378(void *action_obj);
extern int FUN_0208f384(UiActionObj *action_obj);
extern int FUN_020905d4(UiPlayerActor *actor);
extern int FUN_02090634(UiPlayerActor *actor);
extern int FUN_02090694(UiPlayerActor *actor);
extern int FUN_020906f4(UiPlayerActor *actor);
extern void FUN_020907d4(void);
extern void FUN_020907f8(void);
extern SubHudMgr *FUN_0209081c(void);
extern int FUN_02090834(void);
extern void FUN_02090848(u32 layer_mask);
extern void FUN_02090870(u32 bg_size, u32 color_mode, u32 screen_base, u32 char_base);
extern int FUN_02090a18(SubHudSlotTable *table, int slot_idx);
extern void FUN_02090b44(SubHudSpriteDesc *desc);
extern void FUN_02090b54(SubHudSlotTable *table, SubHudSpriteDesc *desc, int slot_idx);
extern int FUN_02090b68(void);
extern void FUN_02090b98(void);
extern void *FUN_02090b9c(void *hud_obj);
extern void *FUN_02090c20(void);
extern void *FUN_02091028(void *unused_ctx, u32 entry_idx);
extern int FUN_02091814(const UiItemKindDesc *item_desc);
extern void FUN_02091ab0(CurveSpline *spline, int pair_idx, int key_val, const int *value_ptr);
extern void FUN_02091ad4(CurveSpline *spline, int knot_idx, const u32 *param_ptr);
extern int FUN_02091c20(CurveSpline *spline, VecFx32 *out_vec, int *sample_pos);
extern int FUN_02091d38(CurveSplineSearch *spline, int *out_seg, int *sample_key);
extern StageTriggerObj *FUN_020926b8(void *init_arg);
extern int FUN_020928f4(StageTriggerObj *trigger, int flag_selector);
extern void FUN_02092a38(StageTriggerObj *trigger);
extern void FUN_02092a64(VecFx32 *out_pos, StageTriggerObj *trigger);
extern int FUN_02092a74(StageTriggerObj *trigger);
extern void FUN_02092a78(void);
extern void FUN_02092a7c(void);
extern StageTriggerObj *FUN_02092b28(void *init_arg);
extern int FUN_02092eb4(StageTriggerObj *trigger, int cond_kind);
extern u32 FUN_020938d0(UiLcgRng *rng, u32 upper_bound);
extern int FUN_0209399c(StageTriggerObj *trigger);
extern void FUN_020939d8(StageAreaTrigger *area_trigger);
extern void FUN_020939fc(void);
extern void FUN_02093a00(VecFx32 *out_pos, StageTriggerObj *trigger);
extern int FUN_02093a10(StageTriggerObj *trigger);
extern MsgTable *FUN_02093ae8(MsgTable *table);
extern void FUN_02093b50(void);
extern void FUN_02093b74(void);
extern MsgTableMgr *FUN_02093bdc(MsgTableMgr *mgr);
extern MsgTable *FUN_02093c00(int slot_idx);
extern u32 FUN_02093c1c(int slot_idx, u32 group_id, u32 entry_id);
extern int FUN_02093c38(UiTextCursor *cursor, int slot_idx);
extern void FUN_02093dbc(void *stage_obj, int coord_mode, int option_arg);
extern void FUN_02093dfc(StageTransitionCtx *ctx, s32 event_param);
extern void FUN_02093e60(StageTransitionCtx *ctx);
extern int FUN_02093f3c(StageMenuSelectDesc *select_desc, int extra_arg);
extern int FUN_02094124(QuestRuleRecord *rule, int expected_tag, u32 key_a, u32 key_b, int secondary_id);
extern int FUN_020941c0(void *progress_table, int node_idx);
extern int FUN_02094224(QuestConditionRule *cond_rule, int candidate_id, int flag_a, int flag_b);
extern void FUN_02094258(void *out_desc, QuestProgressDesc *progress, int node_idx);
extern QuestProgressNode *FUN_02094264(QuestProgressDesc *progress, int node_idx);
extern int FUN_02094270(QuestProgressDesc *progress);
extern int FUN_0209427c(QuestProgressDesc *progress, int node_idx);
extern QuestTableGroupSlot *FUN_020942dc(QuestTableGroupList *group_list, int group_idx);
extern QuestTableRow *FUN_020942f4(QuestTableBank *bank, int quest_id);
extern QuestTableRow *FUN_02094320(QuestTableSet *table_set, int quest_id, int bank_idx);
extern void FUN_020944ac(QuestPackedState *packed_state, u32 field_idx, int field_val);
extern void FUN_02094520(QuestPackedState *packed_state, u32 field_idx, int field_val);
extern void FUN_02094a3c(UiPlayerActor *actor, VecFx32 target_pos);
extern void FUN_02094ab0(UiActorSoundCtrl *sound_ctrl);
extern void FUN_02094d84(UiPlayerActor *actor);
extern void FUN_02094d98(UiPlayerActor *actor);
extern void FUN_02094eb8(UiPlayerActor *actor);
extern u32 FUN_0209554c(void);
extern void FUN_0209569c(UiPlayerActor *actor, int skill_id, int action_arg);
extern void FUN_020956f4(UiPlayerActor *actor, u16 attack_yaw, int attack_arg);
extern int FUN_0209576c(UiPlayerActor *actor, UiMagSlot *out_mag);
extern int FUN_020957f0(UiPlayerActor *actor, UiEquipSlot *out_armor);
extern int FUN_02095810(UiPlayerActor *actor, UiEquipSlot *out_unit, u32 unit_idx);
extern int FUN_02095834(UiPlayerActor *actor, UiEquipSlot *out_weapon);
extern int FUN_02095854(void);
extern void FUN_02095880(UiPlayerActor *actor, const s8 *pair_ids);
extern int FUN_020958a4(const UiPlayerActor *actor);
extern UiEquipSlot *FUN_020959d0(UiPlayerActor *actor, const UiEquipSlot *src_armor);
extern void FUN_020959e0(UiPlayerActor *actor, const UiEquipSlot *src_unit, u32 unit_idx);
extern void FUN_02095ad0(UiPlayerActor *actor);
extern void FUN_02095ae0(UiPlayerActor *actor);
extern int FUN_02095c90(void);
extern int FUN_02095c94(void);
extern void FUN_02095e44(void);
extern void FUN_02095ecc(PreviewModelMgr *mgr);
extern void FUN_02095ee8(PreviewModelMgr *mgr, u32 raw_yaw);
extern void FUN_02095f18(void);
extern void FUN_02095f24(void);
extern void FUN_02095f30(void);
extern void FUN_02095f3c(void);
extern void FUN_02095f48(void);
extern void FUN_02095f54(void);
extern void FUN_02095f60(void);
extern void FUN_02095f6c(void);

/* ---- Prototypes for external callees ---- */
extern int FUN_02030700(void *target);
extern u8 *FUN_02030a98(void *flag_table, void *area_key);
extern void *FUN_02031a74(void);
extern QuestProgressDesc *FUN_02031c88(void *quest_mgr);
extern void FUN_02032838(void *dst_coord, const void *src_coord);
extern void FUN_020328d8(void *event_rec);
extern int FUN_02032d2c(void *area_mgr, int type_id);
extern void FUN_02032dfc(UiAreaKeyBuf *out_key, void *area_mgr);
extern void FUN_02033db0(void *res_mgr, PreviewModelObj *model);
extern UiPaAnimEntry *FUN_020384a4(UiPlayerActor *actor, s32 pa_id);
extern void FUN_02039038(UiPlayerActor *actor, u32 slot_idx, void (*callback)(void));
extern int FUN_020390f4(UiPlayerActor *actor);
extern void FUN_02039108(UiPlayerActor *actor, int blend_type, s32 anim_set, int mode);
extern UiEquipSlot *FUN_02039534(void *dst_item, const void *src_item);
extern void FUN_0203b570(UiPlayerActor *actor);
extern void FUN_0203b8ec(UiPlayerActor *actor, int se_id, int param);
extern void FUN_0203c824(void *optional_sub);
extern void FUN_0204e9c8(UiItemPayload *out_item, int item_kind, int count);
extern int FUN_0204ea84(UiItemPayload *item_copy, int allow_consume);
extern void FUN_0205abac(MtxFx33 *rot_mtx, int sin_val, int cos_val);
extern int FUN_0206d36c(UiAreaKeyBuf *area_key, int variant_arg);
extern void FUN_0206ea9c(UiPlayerActor *actor, int skill_id, int action_arg);
extern void FUN_0206eef0(UiPlayerActor *actor, u16 attack_yaw, int attack_arg);
extern u32 FUN_02070870(UiPlayerActor *actor, VecFx32 *target_pos);
extern int FUN_02077930(void);
extern int FUN_02077cb0(int quest_tracker, int quest_id);
extern void FUN_020781e0(void *event_rec, VecFx32 *spawn_pos, u16 spawn_yaw);
extern void FUN_02078244(void *event_rec);
extern void FUN_0207f40c(StageAreaCoord *out_coord, int arg_a, int arg_b, int coord_mode);
extern int FUN_02082f88(void *source_table, int page_id, int slot_idx);
extern void FUN_0208da5c(void *sync_buf, s32 player_id, int slot_kind);
extern void FUN_0208ddcc(void *sync_buf, s32 player_id, int action_kind, u32 yaw);
extern MsgMgr *FUN_0208eeec(MsgMgr *mgr);
extern void FUN_0208efd4(MsgMgr *mgr, u32 bank_id);
extern SubHudMgr *FUN_02090894(SubHudMgr *mgr);
extern void FUN_0209098c(SubHudMgr *mgr);
extern void *FUN_02091cc0(VecFx32 *out_vec, VecFx32 *src_vec, int *scale_ptr);
extern StageTriggerObj *FUN_02092744(StageTriggerObj *trigger, void *init_arg);
extern StageTriggerObj *FUN_02092b40(StageTriggerObj *trigger, void *init_arg);
extern u32 FUN_02093b2c(MsgTable *table, u32 group_id, u32 entry_id);
extern MsgTableMgr *FUN_02093b9c(MsgTableMgr *mgr);
extern int FUN_02093c5c(UiTextCursor *cursor, int entry_id);
extern int FUN_02093cc8(StageTransitionCtx *ctx, int next_area_idx, int force_flag);
extern void FUN_02093d24(void *stage_obj, StageAreaCoord *coord, int option_arg);
extern int FUN_02093fa4(int category, int entry_id, StageMenuSelectDesc *desc, int extra_arg, int mode);
extern void FUN_02094154(void *out_desc, void *progress_table, int node_idx);
extern QuestProgressNode *FUN_02094190(void *progress_table, int node_idx);
extern int FUN_020941b0(void *progress_table);
extern void FUN_02094a64(UiActorSoundCtrl *sound_ctrl);
extern void FUN_02094ee0(UiPlayerActor *actor);
extern void FUN_02094f8c(void);
extern void FUN_020bc610(int *out_ratio, int *numer_ptr, int *denom_ptr);
extern void *FUN_020c1a78(u32 res_id, int fallback_arg);
extern void FUN_020c32b4(SubHudSpriteDesc *desc, u32 slot_id);

/* ---- Codegen-preserving inline/macro helpers (zero casts / E4 / W7 in bodies) ---- */
enum {
    MSG_UI_FALSE = 0,
    MSG_UI_TRUE  = 1
};

#define MsgUi_BoolEnum(cond) \
    ((cond) ? MSG_UI_TRUE : MSG_UI_FALSE)

#define QuestAction_ExecSigned(exec_fn, actor_arg, quest_id, opt_a, opt_b) \
    ((exec_fn)((actor_arg), (s8)(quest_id), (opt_a), (opt_b)))

#define SubDisplay_ReadDispCnt() \
    (*REG_DB_DISPCNT_PTR)

#define SubDisplay_WriteDispCnt(val) \
    (*REG_DB_DISPCNT_PTR = (val))

#define SubDisplay_ReadBg3Cnt() \
    (*REG_DB_BG3CNT_PTR)

#define SubDisplay_WriteBg3Cnt(val) \
    (*REG_DB_BG3CNT_PTR = (val))

#define MsgTable_BindVtable(table) \
    ((table)->vtable = (void *)(u32)g_MsgTableVtable)

#define MsgTable_VirtualDelete(table) \
    ((*(MsgTableVtable **)(table))->deleting_dtor(table))

#define UiLcgRng_High32(val64) \
    ((u32)((val64) >> 32))

#define UiLcgRng_MulHigh(val64, bound) \
    (((val64) >> 32) * (u64)(bound))

#define UiMag_PackKeyBe32(mag_key) \
    (((u32)(mag_key).b0 << 24) | ((u32)(mag_key).b1 << 16) | \
     ((u32)(mag_key).b2 << 8)  | (u32)(mag_key).b3)

#define CurveSpline_SearchSegment(spline_ptr, out_seg_ptr, key_ptr) \
    CurveSpline_FindSegment((CurveSplineSearch *)(spline_ptr), (out_seg_ptr), (key_ptr))

#ifdef __cplusplus
}
#endif

#endif /* PSZ_MSG_UI_H */
