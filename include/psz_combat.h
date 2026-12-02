/* Clean-room structs, constants, and symbol bridges for Phantasy Star Zero
 * Combat AnimTrack, AuraFx/AuraFxMgr, WeaponFx/BattleItem, MagMgr/CallbackObj,
 * and EnemyPoolMgr/CombatMode/BattleKnockback subsystems (0x02046694..0x02052668).
 */
#ifndef PSZ_COMBAT_H
#define PSZ_COMBAT_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ========================================================================= */
/* Constants & Bitmasks                                                      */
/* ========================================================================= */

#define COMBAT_WEAPON_CAT_MELEE         0
#define COMBAT_WEAPON_SUBCAT_SLICER     16
#define COMBAT_WEAPON_SUBCAT_MAG        17
#define COMBAT_WEAPON_SUBCAT_GUNBLADE   12
#define COMBAT_COMBO_TIER_COUNT         5
#define COMBAT_COMBO_FALLBACK_TIER      3
#define COMBAT_INVALID_INDEX            (-1)

#define ANIM_TRACK_FLAG_PAUSED          4u
#define ANIM_TRACK_FLAG_ACTIVE          8u
#define ANIM_TRACK_HEADER_WORDS         7

#define AURAFX_STATE_FINISHED           4
#define AURAFX_STATE_ACTIVE             5
#define AURAFX_FLAG_HIDDEN              1u
#define AURAFX_FLAG_LOOPING             2u
#define AURAFX_FLAG_EXTENDED            0x200000u
#define AURAFX_SLOT_GROUP_SIZE          3
#define AURAFX_COLOR_SELECTOR_COUNT     6
#define AURAFX_MGR_TABLE_SLOTS          10
#define AURAFX_TYPE1_OBJ_BYTES          0x110u
#define AURAFX_TYPE1_KIND               1

#define WEAPON_FX_SLOT_COUNT            2
#define COMBAT_COMBO_MAX_STEP           3
#define BATTLE_PARTY_STATE_ACTIVE       1
#define BATTLE_PARTY_STATE_READY        3
#define BATTLE_PARTY_SLOT_COUNT         4
#define BATTLE_PARTY_LAST_SLOT          3

#define BATTLE_ITEM_CAT_WEAPON          0
#define BATTLE_ITEM_CAT_ARMOR           1
#define BATTLE_ITEM_FLAG_GRIND_LOCKED   0x1000
#define BATTLE_ITEM_ELEM_LVL_CLEAR_MASK 0xfffc1fffu
#define BATTLE_ITEM_ELEM_LVL_SHIFT      13
#define BATTLE_ITEM_GRIND_MASK          0xfe000000u
#define BATTLE_ITEM_GRIND_SHIFT         25
#define BATTLE_ITEM_GRIND_VALUE_MASK    0x7f

#define GENERAL_ITEM_FLAG_DISABLED      0x8000u
#define GENERAL_ITEM_FLAG_HEAL          2048
#define GENERAL_ITEM_FLAG_REVIVE        4096
#define BATTLE_REVIVE_EFFECT_ID         34

#define MAG_RENDER_MODEL_NONE           0xffffu
#define MAG_STAGE_ID_INVALID            255
#define CALLBACK_INIT_WORDS             6

#define ENEMY_POOL_OBJ_BYTES            124u
#define ENEMY_POOL_SUBBLOCK_COUNT       2
#define ENEMY_POOL_PARTY_LOCKED_BIT     1u
#define ENEMY_POOL_WAVE_SLOT_BASE       4

#define COMBAT_MODE_NONE                (-1)
#define COMBAT_MODE_NONE_U32            (~0u)
#define COMBAT_MODE_COUNT               14

#define KNOCKBACK_ANGLE_NONE            0xffff
#define KNOCKBACK_COS_DEFAULT           (-FX32_ONE)
#define KNOCKBACK_MODE_MAX              7

/* ========================================================================= */
/* Helper Macros (keep casts / bit-unpacking / enum-branch helpers out of .c)*/
/* ========================================================================= */

#define BATTLE_ITEM_GET_GRIND(entry) \
    (((s32)((entry)->packed_stats & BATTLE_ITEM_GRIND_MASK) >> BATTLE_ITEM_GRIND_SHIFT) & BATTLE_ITEM_GRIND_VALUE_MASK)

#define BATTLE_ITEM_IS_GRIND_LOCKED(entry) \
    ((((s32)(entry)->attr_flags) & BATTLE_ITEM_FLAG_GRIND_LOCKED) >> 12)

#define COMBAT_FX_COS_FROM_ANGLE(ang) \
    (g_FxSinCosTable[(((ang) >> 4) << 1) + 1])

typedef enum CombatBoolEnum {
    COMBAT_BOOL_FALSE = 0,
    COMBAT_BOOL_TRUE = 1
} CombatBoolEnum;

#define COMBAT_TEST_ENUM_BOOL(cond) \
    ((cond) ? COMBAT_BOOL_TRUE : COMBAT_BOOL_FALSE)

#define AURAFX_SAFE_RELEASE(node) \
    if (node) AuraFx_ReleaseNode(node)

#define MAG_RENDER_SAFE_DELETE(render) \
    if (render) (render)->vtable->deleting_dtor(render)

/* ========================================================================= */
/* Subsystem 1: Combat AnimTrack & Weapon Lookup                             */
/* ========================================================================= */

typedef struct BattleItemKey {
    u8 category;                    /* +0x00 */
    u8 sub_category;                /* +0x01 */
    u8 tier;                        /* +0x02 */
    u8 subtype;                     /* +0x03 */
} BattleItemKey;

typedef struct BattleItemEntry {
    BattleItemKey key;              /* +0x00..+0x03 */
    u32 packed_stats;               /* +0x04: grind level in bits 25..31 */
    u32 attr_flags;                 /* +0x08: bit 12 = lock, bits 13..17 = elem lvl */
    u32 extra;                      /* +0x0c */
} BattleItemEntry;

typedef struct AnimClipData {
    u32 _unk00;                     /* +0x00 */
    u16 duration_frames;            /* +0x04: integer frames (shifted << 12 to fx32) */
} AnimClipData;

typedef struct AnimClip {
    u32 clip_id;                    /* +0x00 */
    u32 _unk04;                     /* +0x04 */
    AnimClipData *data;             /* +0x08 */
} AnimClip;

typedef struct AnimTrack {
    u32 _unk00;                     /* +0x00 */
    u32 flags;                      /* +0x04: ANIM_TRACK_FLAG_* */
    u32 _unk08[3];                  /* +0x08..+0x13 */
    AnimClip *clip;                 /* +0x14 */
    u32 _unk18;                     /* +0x18 */
    s32 start_target;               /* +0x1c */
    s32 curr_target;                /* +0x20 */
    s32 param;                      /* +0x24 */
} AnimTrack;

typedef struct CombatFxIndexedReq {
    u16 kind;                       /* +0x00 */
    u16 _pad02;                     /* +0x02 */
    u16 values[6];                  /* +0x04..+0x0f */
} CombatFxIndexedReq;

/* ========================================================================= */
/* Subsystem 2: AuraFx & AuraFxMgr                                           */
/* ========================================================================= */

typedef struct AuraFxRequest {
    u32 _pad00[7];                  /* +0x00..+0x1b */
    u32 flags_init;                 /* +0x1c: input[7] */
    u32 _pad20[13];                 /* +0x20..+0x53 */
    u32 type1_param;                /* +0x54: input[0x15] */
    u32 owner_key;                  /* +0x58: input[0x16] */
    u32 _pad5c;                     /* +0x5c */
    u32 attach_param;               /* +0x60: input[0x18] */
} AuraFxRequest;

typedef struct AuraFxConfig {
    u32 id_a;                       /* +0x00 */
    u32 id_b;                       /* +0x04 */
    fx32 scale;                     /* +0x08 */
    u32 _zero0c;                    /* +0x0c */
    u32 _zero10;                    /* +0x10 */
    u32 ref_a;                      /* +0x14 */
    u32 ref_b;                      /* +0x18 */
    u32 ref_c;                      /* +0x1c */
    u32 _zero20;                    /* +0x20 */
    u32 _zero24;                    /* +0x24 */
    u32 _zero28;                    /* +0x28 */
    u32 _zero2c;                    /* +0x2c */
    u32 _zero30;                    /* +0x30 */
} AuraFxConfig;

typedef struct AuraFxNode {
    void *vtable;                   /* +0x00 */
    s32 state;                      /* +0x04: AURAFX_STATE_* */
    u32 _unk08;                     /* +0x08 */
    struct AuraFxNode *prev;        /* +0x0c */
    struct AuraFxNode *next;        /* +0x10 */
    u8 _pad14[0x30];                /* +0x14..+0x43 */
    s32 duration;                   /* +0x44: primary countdown */
    s32 sub_duration;               /* +0x48: secondary countdown */
    s32 extra_timer;                /* +0x4c */
    u8 _pad50[0x94];                /* +0x50..+0xe3 */
    u32 flags;                      /* +0xe4: AURAFX_FLAG_* */
    u32 owner_key;                  /* +0xe8 */
    u8 _padec[0x14];                /* +0xec..+0xff */
    u32 attach_param;               /* +0x100 */
    u32 type1_param;                /* +0x104 */
    u32 type1_state;                /* +0x108 */
    u32 type1_arg;                  /* +0x10c */
    u32 _pad110;                    /* +0x110 */
    u16 color_val;                  /* +0x114 */
} AuraFxNode;

typedef struct AuraFxSlotSet {
    void *vtable;                   /* +0x00 */
    s32 _unk04;                     /* +0x04 */
    AuraFxNode *primary[3];         /* +0x08..+0x13 */
    AuraFxNode *secondary[3];       /* +0x14..+0x1f */
} AuraFxSlotSet;

typedef struct AuraFxOwner {
    u32 _unk00;                     /* +0x00 */
    u32 _unk04;                     /* +0x04 */
    AuraFxNode *child;              /* +0x08 */
} AuraFxOwner;

typedef struct AuraFxMgr {
    void *vtable;                   /* +0x00 */
    AuraFxNode *head;               /* +0x04 */
    u16 view_a0;                    /* +0x08 */
    u16 view_a1;                    /* +0x0a */
    u16 view_b0;                    /* +0x0c */
    u16 view_b1;                    /* +0x0e */
    s32 slot_a[10];                 /* +0x10..+0x37 */
    s32 slot_b[10];                 /* +0x38..+0x5f */
    u32 active_flag;                /* +0x60 */
    u32 _unk64;                     /* +0x64 */
} AuraFxMgr;

/* ========================================================================= */
/* Subsystem 3: WeaponFx & Battle Item / Party Combat                        */
/* ========================================================================= */

typedef struct WeaponFxReqTail {
    u16 tail[5];                    /* +0x00..+0x09 */
} WeaponFxReqTail;

typedef struct WeaponFxReq {
    u16 kind;                       /* +0x00 */
    u16 sub_id;                     /* +0x02 */
    WeaponFxReqTail extra;          /* +0x04..+0x0d */
} WeaponFxReq;

struct WeaponActor;

typedef struct WeaponFxHolder {
    void *vtable;                   /* +0x00 */
    struct WeaponActor *owner;      /* +0x04 */
    AuraFxNode *slots[2];           /* +0x08..+0x0f */
    WeaponFxReq req;                /* +0x10..+0x1d */
} WeaponFxHolder;

typedef struct WeaponActor {
    u8 _pad00[0x108];               /* +0x00..+0x107 */
    BattleItemEntry equip_item;     /* +0x108..+0x117 */
    u32 active_word;                /* +0x118 */
    WeaponFxHolder *fx_holder;      /* +0x11c */
} WeaponActor;

typedef struct CombatComboState {
    u8 _pad00[0x10];                /* +0x00..+0x0f */
    s32 step;                       /* +0x10 */
    s32 active;                     /* +0x14 */
    VecFx32 cur_pos;                /* +0x18..+0x23 */
    VecFx32 target_pos;             /* +0x24..+0x2f */
    s32 lock_target;                /* +0x30 */
    s32 step_timer;                 /* +0x34 */
    s32 hand_toggle;                /* +0x38 */
    u8 _pad3c[0x88];                /* +0x3c..+0xc3 */
    s32 hit_count;                  /* +0xc4 */
    u32 action_param;               /* +0xc8 */
} CombatComboState;

typedef struct WeaponGrindRec {
    u8 _pad00[4];                   /* +0x00..+0x03 */
    s8 max_grind;                   /* +0x04 */
} WeaponGrindRec;

typedef struct ArmorGrindRec {
    u8 _pad00[9];                   /* +0x00..+0x08 */
    s8 max_grind;                   /* +0x09 */
} ArmorGrindRec;

typedef struct GeneralItemParam {
    u16 id;                         /* +0x00 */
    u16 use_flags;                  /* +0x02 */
} GeneralItemParam;

/* ========================================================================= */
/* Subsystem 4: MagMgr & CallbackObj                                         */
/* ========================================================================= */

typedef struct MagRenderVtbl {
    void (*dtor)(void *self);           /* slot 0 */
    void (*deleting_dtor)(void *self);  /* slot 1 */
} MagRenderVtbl;

typedef struct MagRender {
    MagRenderVtbl *vtable;          /* +0x00 */
    u8 _pad04[0x30];                /* +0x04..+0x33 */
    u16 model_id;                   /* +0x34 */
} MagRender;

typedef struct MagHolder {
    u8 _pad00[0x14];                /* +0x00..+0x13 */
    MagRender *primary;             /* +0x14 */
    MagRender *secondary;           /* +0x18 */
} MagHolder;

typedef struct MagStageInfo {
    u8 _pad00[0x0c];                /* +0x00..+0x0b */
    u8 stage_id;                    /* +0x0c */
} MagStageInfo;

typedef struct CallbackObj {
    void *vtable;                   /* +0x00 */
    u8 _pad04[0xfc];                /* +0x04..+0xff */
    s32 countdown;                  /* +0x100 */
    void (*on_destroy)(u32 arg0, u32 arg1); /* +0x104 */
    u32 cb_arg0;                    /* +0x108 */
    u32 cb_arg1;                    /* +0x10c */
    u32 suppressed;                 /* +0x110 */
} CallbackObj;

typedef struct CallbackInitData {
    s32 words[CALLBACK_INIT_WORDS]; /* +0x00..+0x17 */
} CallbackInitData;

/* ========================================================================= */
/* Subsystem 5: EnemyPoolMgr, CombatMode & BattleKnockback                   */
/* ========================================================================= */

typedef struct BattlePartyActorVtbl {
    void *_slots[45];               /* +0x00..+0xb3 */
    void (*lock_actor)(void *self);   /* slot 45 (+0xb4) */
    void (*unlock_actor)(void *self); /* slot 46 (+0xb8) */
} BattlePartyActorVtbl;

typedef struct BattlePartyActor {
    BattlePartyActorVtbl *vtable;   /* +0x00 */
} BattlePartyActor;

typedef struct EnemyBlockEntry {
    s16 wave_base_idx;              /* +0x00 */
    u16 _pad02[2];                  /* +0x02..+0x05 */
    s8 clear_flags;                 /* +0x06 */
    u8 _pad07;                      /* +0x07 */
} EnemyBlockEntry;

typedef struct EnemyWaveRec {
    u8 _unk00;                      /* +0x00 */
    s8 enemy_count;                 /* +0x01 */
    s16 base_slot;                  /* +0x02 */
    u8 _unk04[8];                   /* +0x04..+0x0b */
} EnemyWaveRec;

typedef struct EnemyWaveHead8 {
    u16 words[4];                   /* +0x00..+0x07 */
} EnemyWaveHead8;

typedef struct EnemyWaveTail4 {
    u8 bytes[4];                    /* +0x08..+0x0b */
} EnemyWaveTail4;

typedef struct EnemyWaveRawRec {
    EnemyWaveHead8 head;            /* +0x00..+0x07 */
    EnemyWaveTail4 tail;            /* +0x08..+0x0b */
} EnemyWaveRawRec;

typedef struct EnemyPoolMgr {
    EnemyBlockEntry *blocks;        /* +0x00 */
    s32 *block_count;               /* +0x04 */
    EnemyWaveRec *waves;            /* +0x08 */
    u8 _pad0c[0x40];                /* +0x0c..+0x4b */
    s32 active_block;               /* +0x4c */
    s32 active_wave;                /* +0x50 */
    u8 _pad54[0x10];                /* +0x54..+0x63 */
    s32 locked;                     /* +0x64 */
    u32 party_lock_flags;           /* +0x68 */
    s32 pending_audio_slot;         /* +0x6c */
    s32 pending_audio_id;           /* +0x70 */
    u8 _pad74[8];                   /* +0x74..+0x7b */
} EnemyPoolMgr;

typedef void (*CombatModeCallback)(void);

typedef struct CombatModeTable {
    CombatModeCallback entries[COMBAT_MODE_COUNT];
} CombatModeTable;

typedef struct BattleKnockbackState {
    u8 _pad00[0x10];                /* +0x00..+0x0f */
    s32 power;                      /* +0x10 */
    s32 scaled_power;               /* +0x14 */
    u16 _pad18;                     /* +0x18 */
    u16 angle;                      /* +0x1a */
    fx32 cos_dir;                   /* +0x1c */
    u8 _pad20[0xef];                /* +0x20..+0x10e */
    s8 mode;                        /* +0x10f */
} BattleKnockbackState;

/* ========================================================================= */
/* Global Symbol Bridges (exact twin relocation names preserved)             */
/* ========================================================================= */

#define g_WeaponComboEffectTable        DAT_02109854
#define g_AuraFxSlotSetVtbl             DAT_020f8fa4
#define g_AuraFxColorTable              D_020ed630
#define g_AuraFxMgrVtbl                 DAT_020f91d8
#define g_AuraFxMgr                     DAT_0210e234
#define g_WeaponFxHolderVtbl            DAT_020f91b8
#define g_MagMgr                        DAT_0210e23c
#define g_CallbackObjVtbl               DAT_020f929c
#define g_EnemyPoolSlots                data_0210e248
#define g_EnemyPoolSlotsEvtA            D_0210e248
#define g_EnemyPoolSlotsEvtC            G_0210E248
#define g_CombatAreaManager             DAT_02108c64
#define g_CurrentCombatMode             DAT_020f93d4
#define g_CombatModeTable               DAT_020ed740
#define g_FxSinCosTable                 DAT_020ed83c

extern s32 DAT_02109854[][COMBAT_COMBO_TIER_COUNT];
extern void *DAT_020f8fa4[];
extern u16 D_020ed630[];
extern void *DAT_020f91d8[];
extern AuraFxMgr *DAT_0210e234;
extern void *DAT_020f91b8[];
extern void *DAT_0210e23c;
extern void *DAT_020f929c[];
extern EnemyPoolMgr *data_0210e248[];
extern EnemyPoolMgr *D_0210e248[];
extern EnemyPoolMgr *G_0210E248[];
extern void *DAT_02108c64;
extern s32 DAT_020f93d4;
extern CombatModeTable DAT_020ed740;
extern const s16 DAT_020ed83c[];

/* ========================================================================= */
/* Function Bridges: Batch 5B Targets (80 functions)                         */
/* ========================================================================= */

/* Subsystem 1: Combat AnimTrack & Weapon Lookup (10) */
#define CombatWeapon_LookupComboEffect  FUN_02046694
#define AnimClip_GetDurationFx          FUN_020469d4
#define AnimTrack_StartWithTarget       FUN_02046aa4
#define AnimTrack_SetCurrentTarget      FUN_02046ab8
#define AnimTrack_IsPlaying             FUN_02046b7c
#define AnimTrack_GetClipId             FUN_02046bb8
#define AnimTrack_GetClipDurationFx     FUN_02046bc8
#define AnimTrack_EnablePauseFlag       FUN_02046be0
#define AnimTrack_ClearPauseFlag        FUN_02046bec
#define CombatFx_DispatchIndexedParam   FUN_02046c70

/* Subsystem 2: AuraFx & AuraFxMgr (21) */
#define AuraFx_InitFromRequest          FUN_020473e8
#define AuraFx_IsStateFinished          FUN_0204770c
#define AuraFx_IsTimerExpired           FUN_0204771c
#define AuraFxConfig_Reset              FUN_02047ae8
#define AuraFxType1_Create              FUN_02047b10
#define AuraFxType1_Init                FUN_02047bb8
#define AuraFx_SetVisible               FUN_020480b8
#define AuraFxSlotSet_Dtor              FUN_02048364
#define AuraFxSlotSet_DeletingDtor      FUN_020483a8
#define AuraFxOwner_IsChildVisible      FUN_020485b0
#define AuraFxSlotSet_ApplyPalette      FUN_020485c8
#define AuraFx_SetColorSelector         FUN_02048854
#define AuraFxMgr_GetInstance           FUN_0204a580
#define AuraFxMgr_PrependChain          FUN_0204a58c
#define AuraFxMgr_RemoveNode            FUN_0204a5d0
#define AuraFxMgr_StopByKeyAndFlag      FUN_0204a63c
#define AuraFxMgr_ExtendDurationByKey   FUN_0204a6ac
#define AuraFxMgr_Ctor                  FUN_0204a704
#define AuraFxMgr_ResetSlotTables       FUN_0204ac48
#define AuraFx_RegisterActive           FUN_0204b398
#define AuraFx_Destroy                  FUN_0204b4d4

/* Subsystem 3: WeaponFx & Battle Item / Party Combat (21) */
#define WeaponActor_IsSlicerActive      FUN_0204c5ec
#define WeaponActor_QueryFxHolder       FUN_0204c684
#define WeaponActor_UpdateFxHolder      FUN_0204c6b0
#define BattleItemKey_MatchesSubtype    FUN_0204ca4c
#define CombatCombo_AdvanceStep         FUN_0204cf68
#define WeaponFxHolder_Dtor             FUN_0204d708
#define WeaponFxHolder_DeletingDtor     FUN_0204d734
#define WeaponFxHolder_SetOwnerAndReq   FUN_0204d764
#define WeaponFxHolder_RefreshEquip     FUN_0204d7e4
#define BattleParty_GetMember           FUN_0204daa8
#define BattleParty_IsMemberActive      FUN_0204dab0
#define BattleParty_IsMemberReady       FUN_0204dac4
#define BattleItem_IsGrindAtLimit       FUN_0204daec
#define BattleItem_CanSpecialGrind      FUN_0204db60
#define BattleItemKey_HasCategory       FUN_0204db98
#define BattleItemKey_HasSubCategory    FUN_0204dbc4
#define BattleItem_SetElementLevel      FUN_0204dd2c
#define CombatMath_IsWithinRadiusXZ     FUN_0204e88c
#define GeneralItemParam_HasUseFlag     FUN_0204edc8
#define BattleItem_TryApplyHeal         FUN_0204ef9c
#define BattleItem_TryApplyRevive       FUN_0204eff0

/* Subsystem 4: MagMgr & CallbackObj (10) */
#define AuraFxMgr_ClearActiveFlag       FUN_0204f34c
#define MagMgr_GetInstance              FUN_0204f3b8
#define MagMgr_ReleaseRender            FUN_0204f458
#define MagMgr_IsStageActive            FUN_0204f464
#define MagRender_VirtualDelete         FUN_0204fa5c
#define MagHolder_HasPrimaryRender      FUN_0204fbb4
#define MagHolder_HasSecondaryRender    FUN_0204fbd0
#define CallbackObj_Dtor                FUN_02050080
#define CallbackObj_TickCountdown       FUN_02050114
#define CallbackObj_ClearInitData       FUN_0205012c

/* Subsystem 5: EnemyPoolMgr, CombatMode & BattleKnockback (18) */
#define EnemyPoolMgr_CreateSingleton    FUN_02050e14
#define EnemyPoolMgr_LockPartyActors    FUN_020510f4
#define EnemyPoolMgr_UnlockPartyActors  FUN_02051128
#define EnemyPoolMgr_ReleasePendingAudio FUN_020511a0
#define EnemyPoolMgr_ChangeState        FUN_02051358
#define EnemyPool_IsBlockCleared        FUN_0205136c
#define EnemyPoolMgr_AreAllSubBlocksCleared FUN_020513b4
#define EnemyPoolMgr_IsLocked           FUN_020513dc
#define EnemyPoolMgr_DispatchEventA     FUN_020514c4
#define EnemyPoolMgr_DispatchEventB     FUN_02051784
#define EnemyWaveRec_Copy               FUN_0205191c
#define EnemyPoolMgr_DispatchEventC     FUN_02051978
#define EnemyPoolMgr_GetWaveEnemySlot   FUN_02051bd4
#define EnemyPoolMgr_GetWaveEnemyCount  FUN_02051c10
#define CombatMode_ResetCurrent         FUN_02051c60
#define CombatMode_SelectByKind         FUN_02051ca8
#define CombatMode_InvokeCallback       FUN_02051d60
#define BattleKnockback_Apply           FUN_02052668

/* ========================================================================= */
/* Callee Function Bridges & Extern Prototypes                               */
/* ========================================================================= */

#define CombatAudio_GetMgr              FUN_02031a74
#define CombatAudio_StopSlot            FUN_02031f88
#define CombatArea_CanReleaseAudio      FUN_020330c4
#define CombatVec3_Assign               FUN_02034680
#define BattleItemEntry_Copy            FUN_02039534
#define BattleItemEntry_Clear           FUN_0203955c
#define CombatItem_HasSubCategory       FUN_0203a1a8
#define CombatItem_HasCategory          FUN_0203a820
#define BattlePartyActor_IsDead         FUN_0203ae60
#define CombatFxReq_Init                FUN_02041510
#define CombatFx_SubmitReq              FUN_02046bf8
#define AuraFx_SetupVisual              FUN_02047384
#define AuraFxType1_Ctor                FUN_02047b3c
#define AuraFx_ReleaseNode              FUN_0204adbc
#define AuraFxBase_Dtor                 FUN_0204b130
#define AuraFxBase_InitFromRequest      FUN_0204b29c
#define CombatCombo_ApplyMotion         FUN_0204d204
#define CombatCombo_SyncVisual          FUN_0204d5cc
#define WeaponFxHolder_Query            FUN_0204d784
#define WeaponFxHolder_Update           FUN_0204d83c
#define WeaponFxHolder_ApplyEquip       FUN_0204d870
#define BattleItem_CanSetElementLevel   FUN_0204dd04
#define BattleParty_ApplyHealEffect     FUN_0204e438
#define BattleParty_ApplyReviveEffect   FUN_0204e608
#define EnemyPoolMgr_Ctor               FUN_02050e5c
#define EnemyPoolMgr_EnterState         FUN_020512d8
#define EnemyPoolMgr_ExitState          FUN_02051314
#define EnemyPoolMgr_HandleEventA       FUN_020514dc
#define EnemyPoolMgr_HandleEventB       FUN_0205179c
#define EnemyPoolMgr_HandleEventC       FUN_02051990
#define CombatItem_GetComboTier         FUN_020844e4
#define CombatItemDB_GetWeaponGrindRec  FUN_02084568
#define CombatItemDB_GetArmorGrindRec   FUN_020845a8
#define CombatItemDB_GetGeneralParam    FUN_02084638
#define PartyMgr_GetMemberActor         FUN_0208555c
#define PartyMgr_GetMemberState         FUN_020855bc
#define MagStage_GetInfo                FUN_020b3d04
#define BattleKnockback_ScaleValue      FUN_020bc628

/* Prototypes for Batch 5B functions called internally */
extern fx32 FUN_020469d4(AnimClip *clip);
extern void FUN_020473e8(AuraFxNode *node, AuraFxRequest *req, s32 kind);
extern void FUN_02047bb8(AuraFxNode *node, AuraFxRequest *req, u32 arg);
extern void FUN_02048854(AuraFxNode *node, s32 selector);
extern AuraFxMgr *FUN_0204a580(void);
extern int FUN_0204a58c(AuraFxMgr *mgr, AuraFxNode *node);
extern int FUN_0204daec(BattleItemEntry *item);
extern int FUN_0204db98(const BattleItemKey *item_key, u32 category);
extern int FUN_0204dbc4(const BattleItemKey *item_key, u32 sub_category);
extern int FUN_0204edc8(const GeneralItemParam *param, u32 mask);
extern void FUN_0204fa5c(MagRender *render);
extern int FUN_0205136c(EnemyPoolMgr *mgr, s32 block_idx, u32 bit_shift);
extern void FUN_02051d60(s32 mode_id);

/* Prototypes for external callees */
extern void *FUN_02031a74(void);
extern void FUN_02031f88(void *audio_mgr, s32 slot, s32 audio_id, s32 fade, s32 flag);
extern int FUN_020330c4(void *area_mgr);
extern void FUN_02034680(VecFx32 *dst, const VecFx32 *src);
extern void FUN_02039534(BattleItemEntry *dst, const BattleItemEntry *src);
extern void FUN_0203955c(BattleItemEntry *dst);
extern int FUN_0203a1a8(const BattleItemKey *key, s32 sub_category);
extern int FUN_0203a820(const BattleItemKey *key, s32 category);
extern int FUN_0203ae60(const BattlePartyActor *actor);
extern void FUN_02041510(CombatFxIndexedReq *req);
extern void *FUN_02046bf8(CombatFxIndexedReq *req);
extern void FUN_02047384(AuraFxNode *node);
extern AuraFxNode *FUN_02047b3c(AuraFxNode *node);
extern void FUN_0204adbc(AuraFxNode *node);
extern void FUN_0204b130(void *node);
extern void FUN_0204b29c(AuraFxNode *node, AuraFxRequest *req, s32 kind);
extern void FUN_0204d204(CombatComboState *combo, void *target);
extern void FUN_0204d5cc(CombatComboState *combo);
extern int FUN_0204d784(WeaponFxHolder *holder, void *arg);
extern void FUN_0204d83c(WeaponFxHolder *holder);
extern void FUN_0204d870(WeaponFxHolder *holder, const BattleItemEntry *item);
extern int FUN_0204dd04(const BattleItemEntry *item);
extern void FUN_0204e438(s32 src_slot, s32 dst_slot, s32 count);
extern void FUN_0204e608(s32 src_slot, s32 dst_slot, s32 count, s32 effect_id);
extern EnemyPoolMgr *FUN_02050e5c(EnemyPoolMgr *mgr);
extern void FUN_020512d8(void *mgr, s32 next_state);
extern void FUN_02051314(void *mgr);
extern void FUN_020514dc(EnemyPoolMgr *mgr, void *arg);
extern void FUN_0205179c(EnemyPoolMgr *mgr, void *arg);
extern void FUN_02051990(EnemyPoolMgr *mgr, void *arg);
extern s32 FUN_020844e4(const BattleItemKey *key);
extern WeaponGrindRec *FUN_02084568(const BattleItemKey *key);
extern ArmorGrindRec *FUN_020845a8(const BattleItemKey *key);
extern GeneralItemParam *FUN_02084638(const BattleItemKey *key);
extern BattlePartyActor *FUN_0208555c(s32 slot_idx);
extern s32 FUN_020855bc(s32 slot_idx);
extern MagStageInfo *FUN_020b3d04(void);
extern void FUN_020bc628(s32 *out_unused, s32 *in_out_val);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_COMBAT_H */
