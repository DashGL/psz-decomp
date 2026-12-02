/* Clean-room structs, constants, and symbol bridges for Phantasy Star Zero
 * AreaTransition / AreaKey, EnemySpawn / EnemyWaveMgr, SceneRenderObj /
 * FieldTask, LevelDataMgr, and PlayerAction / DamagePopup (0x0206d0b8..0x0206ff8c).
 */
#ifndef PSZ_FIELD_AI_H
#define PSZ_FIELD_AI_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Codegen-neutral boolean/selection helpers (keeps .c bodies E4/W9-free) ---- */
typedef enum FieldBoolEnum {
    FIELD_ENUM_FALSE = 0,
    FIELD_ENUM_TRUE = 1
} FieldBoolEnum;

#define FIELD_BOOL_INT(cond)           ((cond) ? 1 : 0)
#define FIELD_BOOL_NOT(val)            ((!(val)) ? 1 : 0)
#define FIELD_IS_NONZERO(val)          ((val) != 0)
#define FIELD_FLAG_TEST(flags, mask)   ((((flags) & (mask)) ? FIELD_ENUM_TRUE : FIELD_ENUM_FALSE) != 0)
#define FIELD_LT_U32(lhs, rhs)         ((u32)(lhs) < (rhs))
#define FIELD_NARROW_U16(val)          ((u16)(val))
#define FIELD_SAFE_DELETE_VIRTUAL(obj, slot) \
    do {                                     \
        if (obj) {                           \
            if (obj)                         \
                (obj)->vtable->destroy(obj); \
            (slot) = 0;                      \
        }                                    \
    } while (0)
#define FIELD_FN_PTR(fn)               ((void *)(fn))

/* ---- AreaTransition / AreaKey constants ---- */
#define AREA_FIELD_INVALID             (-1)
#define AREA_STAGE_CITY                0
#define AREA_STAGE_COUNT               9
#define AREA_BLOCK_HUB                 1
#define AREA_BLOCK_RETURN              3
#define AREA_BLOCK_COUNT               12
#define AREA_VARIANT_COUNT             7
#define AREA_SUB_COUNT                 5
#define AREA_ROOM_COUNT                10
#define AREA_CITY_VARIANT_INVALID      (-1)
#define AREA_DEMO_PRESET_COUNT         8
#define AREA_DEMO_LOBBY_A              0
#define AREA_DEMO_LOBBY_B              4
#define AREA_KEY_INIT_BIT              1u
#define AREA_SPECIAL_STAGE             8
#define AREA_SPECIAL_BLOCK             11
#define AREA_SPECIAL_VARIANT           4
#define AREA_SPECIAL_SUB               0
#define AREA_SPECIAL_ROOM              1

/* ---- EnemySpawn / EnemyWaveMgr constants ---- */
#define ENEMY_WAVE_SLOTS               8
#define ENEMY_WAVE_DELAY_BASE          4u
#define ENEMY_WAVE_DELAY_SPREAD        4u
#define ENEMY_WAVE_PHASE_CLEARED       1
#define ENEMY_WAVE_FLAG_SIZE           4u

/* ---- FieldTask / LevelDataMgr constants ---- */
#define FIELD_TASK_FLAG_ACTIVE         1u
#define LEVEL_MGR_SLOT_COUNT           4
#define LEVEL_MGR_PARAM_BYTES          8
#define LEVEL_STATS_TECH_COUNT         5
#define LEVEL_STATS_RESIST_COUNT       8
#define LEVEL_STATS_DEFAULT_LEVEL      1

/* ---- PlayerAction / DamagePopup constants ---- */
#define FIELD_PLAYER_STATE_IDLE        0u
#define FIELD_PLAYER_STATE_RUN         1u
#define FIELD_PLAYER_STATE_DASH        2u
#define FIELD_PLAYER_STATE_WALK        3u
#define FIELD_PLAYER_STATE_STRAFE_L    5u
#define FIELD_PLAYER_STATE_STRAFE_R    6u
#define FIELD_PLAYER_STATE_WAIT        8u
#define FIELD_PLAYER_STATE_ATTACK      9u
#define FIELD_PLAYER_STATE_COMBO2      10u
#define FIELD_PLAYER_STATE_SPECIAL     12u
#define FIELD_PLAYER_STATE_TECH        13u
#define FIELD_PLAYER_STATE_GUARD       14u
#define FIELD_PLAYER_STATE_EMOTE       18u

#define FIELD_PLAYER_ANIM_WALK         2
#define FIELD_PLAYER_ANIM_RUN          4
#define FIELD_PLAYER_ANIM_STRAFE_L     5
#define FIELD_PLAYER_ANIM_STRAFE_R     6
#define FIELD_PLAYER_ANIM_GUARD_IN     10
#define FIELD_PLAYER_ANIM_GUARD_OUT    11
#define FIELD_PLAYER_ANIM_ATTACK       12
#define FIELD_PLAYER_ANIM_HEAVY        14
#define FIELD_PLAYER_ANIM_SPECIAL      17
#define FIELD_PLAYER_ANIM_TECH         18
#define FIELD_PLAYER_ANIM_EMOTE        20

#define FIELD_PLAYER_FLAG_GUARD_A      0x00000001u
#define FIELD_PLAYER_FLAG_GUARD_B      0x00000004u
#define FIELD_PLAYER_FLAG_EMOTE        0x00000020u
#define FIELD_PLAYER_FLAG_BOOST        0x00000080u
#define FIELD_PLAYER_FLAG_ACTION_LOCK  0x00000100u
#define FIELD_PLAYER_FLAG_SLOW_WALK    0x00004000u

#define FIELD_PLAYER_BOOST_BLEND       9
#define FIELD_PLAYER_BOOST_SFX_ID      123
#define FIELD_PLAYER_BLEND_STD         4
#define FIELD_PLAYER_STRAFE_LEFT       1
#define FIELD_PLAYER_STRAFE_RIGHT      2
#define FIELD_PLAYER_EMOTE_MIN         1u
#define FIELD_PLAYER_EMOTE_LIMIT       5u
#define FIELD_PLAYER_WAIT_TRIGGER      1
#define FIELD_PLAYER_SUBSTATE_NONE     (-1)

#define DAMAGE_POPUP_KIND_NONE         (~0u)
#define DAMAGE_POPUP_KIND_MISS         5u
#define DAMAGE_POPUP_DEFAULT_DURATION  30u
#define DAMAGE_POPUP_MISS_DURATION     10u
#define DAMAGE_POPUP_DEFAULT_RISE      25u
#define DAMAGE_POPUP_HEIGHT_FX         4096

/* ---- AreaTransition / AreaKey structs ---- */
typedef struct AreaTransition {
    s32 stage_id;                      /* +0x00 (0..8 or -1) */
    s32 block_id;                      /* +0x04 (0..11 or -1) */
} AreaTransition;                      /* 8 bytes */

typedef struct AreaKey {
    s32 stage_id;                      /* +0x00 (0..8) */
    s32 block_id;                      /* +0x04 (0..11) */
    s32 variant_id;                    /* +0x08 (0..6) */
    s32 sub_id;                        /* +0x0c (0..4) */
    s32 room_id;                       /* +0x10 (0..9) */
} AreaKey;                             /* 20 (0x14) bytes */

typedef struct AreaBlockCharTable {
    s8 chars[AREA_BLOCK_COUNT];
} AreaBlockCharTable;                  /* 12 bytes */

typedef struct AreaVariantCharTable {
    s8 chars[AREA_VARIANT_COUNT];
} AreaVariantCharTable;                /* 7 bytes */

typedef struct AreaSubCharTable {
    s8 chars[AREA_SUB_COUNT];
} AreaSubCharTable;                    /* 5 bytes */

/* ---- EnemySpawn / EnemyWaveMgr structs ---- */
typedef struct EnemySpawnSpan {
    u32 _unk00[3];                     /* +0x00..+0x0b */
    u32 min_val;                       /* +0x0c */
    u32 max_val;                       /* +0x10 */
} EnemySpawnSpan;

typedef struct EnemyWaveSlotTable {
    u32 _unk00;                        /* +0x00 */
    void *entries[ENEMY_WAVE_SLOTS];   /* +0x04..+0x23 */
    u16 spawn_delays[ENEMY_WAVE_SLOTS];/* +0x24..+0x33 */
} EnemyWaveSlotTable;

typedef struct EnemyWaveMgr {
    u8 _pad00[0x60];                   /* +0x00..+0x5f */
    u32 *active_flag;                  /* +0x60 */
    EnemyWaveSlotTable *slots;         /* +0x64 */
} EnemyWaveMgr;

/* ---- SceneRenderObj / ModelChainNode / FieldTask structs ---- */
struct SceneRenderObj;
typedef void (*SceneRenderObjFn)(struct SceneRenderObj *);

typedef struct SceneRenderObjVtable {
    SceneRenderObjFn dtor;             /* +0x00 (slot 0) */
    SceneRenderObjFn destroy;          /* +0x04 (slot 1) */
    SceneRenderObjFn update;           /* +0x08 (slot 2) */
    SceneRenderObjFn dispatch;         /* +0x0c (slot 3) */
} SceneRenderObjVtable;

typedef struct SceneRenderObj {
    SceneRenderObjVtable *vtable;      /* +0x00 */
    struct SceneRenderObj *primary_next;   /* +0x04 */
    struct SceneRenderObj *primary_prev;   /* +0x08 */
    struct SceneRenderObj *secondary_next; /* +0x0c */
    struct SceneRenderObj *secondary_prev; /* +0x10 */
    u16 slot_id;                       /* +0x14 */
    u16 _pad16;                        /* +0x16 */
    u8 _pad18[0xa0];                   /* +0x18..+0xb7 */
    u32 pre_draw_cb;                   /* +0xb8 */
    u32 post_draw_cb;                  /* +0xbc */
    u32 pre_draw_arg;                  /* +0xc0 */
    u32 post_draw_arg;                 /* +0xc4 */
    s32 layer_id;                      /* +0xc8 */
    u32 ex_param_a;                    /* +0xcc */
    u32 ex_param_b;                    /* +0xd0 */
} SceneRenderObj;                      /* 0xd4 (212) bytes */

typedef struct ResMgrModelSlot {
    u32 _unk00;                        /* +0x00 */
    SceneRenderObj *primary_head;      /* +0x04 */
} ResMgrModelSlot;

struct ModelChainNode;
typedef void (*ModelChainFn)(struct ModelChainNode *);

typedef struct ModelChainVtable {
    ModelChainFn _slot0;               /* +0x00 */
    ModelChainFn destroy;              /* +0x04 */
} ModelChainVtable;

typedef struct ModelChainNode {
    ModelChainVtable *vtable;          /* +0x00 */
    struct ModelChainNode *child;      /* +0x04 */
} ModelChainNode;

typedef struct FieldTask {
    void *vtable;                      /* +0x00 */
    u32 flags;                         /* +0x04: bit 0 = active */
} FieldTask;

/* ---- LevelDataMgr structs ---- */
typedef struct LevelTableBuf {
    void *data;                        /* +0x00 */
    u32 entry_ptr;                     /* +0x04 */
} LevelTableBuf;                       /* 8 bytes */

typedef struct LevelClassSlot {
    u8 str_a[16];                      /* +0x00..+0x0f */
    u8 str_b[16];                      /* +0x10..+0x1f */
    u8 _pad20[0x44];                   /* +0x20..+0x63 */
} LevelClassSlot;                      /* 0x64 (100) bytes */

struct LevelDataMgr;
typedef void (*LevelDataMgrFn)(struct LevelDataMgr *);

typedef struct LevelDataMgrVtable {
    LevelDataMgrFn _slot0;             /* +0x00 */
    LevelDataMgrFn destroy;            /* +0x04 */
} LevelDataMgrVtable;

typedef struct LevelDataMgr {
    LevelDataMgrVtable *vtable;        /* +0x00 */
    LevelClassSlot slots[LEVEL_MGR_SLOT_COUNT]; /* +0x04..+0x193 */
    LevelTableBuf table;               /* +0x194..+0x19b */
    s8 param_bytes[LEVEL_MGR_PARAM_BYTES];      /* +0x19c..+0x1a3 */
} LevelDataMgr;                        /* 0x1a4 (420) bytes */

typedef struct LevelStatsOut {
    u32 header_a;                      /* +0x00 */
    u32 exp_next;                      /* +0x04 */
    u32 header_b;                      /* +0x08 */
    u8 _stat_bytes[0x11];              /* +0x0c..+0x1c */
    u8 tech_slots[LEVEL_STATS_TECH_COUNT];     /* +0x1d..+0x21 */
    u8 resist_slots[LEVEL_STATS_RESIST_COUNT]; /* +0x22..+0x29 */
    u8 initialized;                    /* +0x2a */
} LevelStatsOut;

/* ---- PlayerAction / DamagePopup / Appearance structs ---- */
typedef struct FieldPlayerActor {
    u8 _pad00[0x9c];                   /* +0x00..+0x9b */
    VecFx32 pos;                       /* +0x9c..+0xa7 */
    u8 _pad_a8[0x18];                  /* +0xa8..+0xbf */
    u16 yaw;                           /* +0xc0 */
    u16 move_yaw;                      /* +0xc2 */
    u8 _pad_c4[0x10];                  /* +0xc4..+0xd3 */
    u32 anim_speed;                    /* +0xd4 */
    u32 run_anim_speed;                /* +0xd8 */
    u8 _pad_dc[0x1c];                  /* +0xdc..+0xf7 */
    u32 actor_flags;                   /* +0xf8 */
    s32 player_id;                     /* +0xfc */
    s32 move_speed;                    /* +0x100 */
    u8 _pad_104[0x3c];                 /* +0x104..+0x13f */
    u8 tech_param_a;                   /* +0x140 */
    u8 action_sub_arg;                 /* +0x141 */
    u8 tech_param_d;                   /* +0x142 */
    u8 _pad143;                        /* +0x143 */
    u32 tech_param_c;                  /* +0x144 */
    u16 _pad148;                       /* +0x148 */
    u8 emote_trigger;                  /* +0x14a */
    u8 _pad_14b[0xb4];                 /* +0x14b..+0x1fe */
    s8 walk_sub_state;                 /* +0x1ff */
    s8 emote_timer;                    /* +0x200 */
    u8 _pad_201[0x3f];                 /* +0x201..+0x23f */
    u32 state;                         /* +0x240 */
    u8 _pad244;                        /* +0x244 */
    u8 walk_flag_a;                    /* +0x245 */
    u8 walk_flag_b;                    /* +0x246 */
} FieldPlayerActor;

typedef struct DamagePopupRequest {
    u32 kind;                          /* +0x00 (~0u unset, 5 = miss) */
    VecFx32 pos;                       /* +0x04..+0x0f */
    u32 amount;                        /* +0x10 */
    u32 duration;                      /* +0x14 */
    u16 scale_a;                       /* +0x18 */
    u16 scale_b;                       /* +0x1a */
    u16 rise_speed;                    /* +0x1c */
    u16 _pad1e;                        /* +0x1e */
} DamagePopupRequest;                  /* 32 (0x20) bytes */

typedef struct FieldAppearanceColors {
    u8 bytes[8];
} FieldAppearanceColors;

typedef struct FieldAppearanceTail {
    u32 words[14];
} FieldAppearanceTail;

typedef struct FieldPlayerAppearance {
    u8 name_str[16];                   /* +0x00..+0x0f */
    u8 sub_str[16];                    /* +0x10..+0x1f */
    s8 race_flag;                      /* +0x20 */
    s8 gender;                         /* +0x21 */
    s8 body_type;                      /* +0x22 */
    s8 voice_type;                     /* +0x23 */
    FieldAppearanceColors colors;      /* +0x24..+0x2b */
    FieldAppearanceTail tail;          /* +0x2c..+0x63 */
} FieldPlayerAppearance;               /* 100 (0x64) bytes */

/* ---- Global data symbol bridges (exact twin relocation names) ---- */
#define g_AreaSubCharTable             DAT_020f24a8
#define g_AreaVariantCharTable         DAT_020f24ad
#define g_AreaBlockCharTable           DAT_020f24b4
#define g_SpecialRoomKey               DAT_020f975c
#define g_SpecialRoomKeyInit           D_0211a1ec
#define g_SceneRenderObjExVtable       DAT_020f9800
#define g_SceneRenderObjVtable         DAT_020f9818
#define g_FieldTaskBaseVtable          DAT_020f9830
#define g_FieldTaskVtable              DAT_020f9840
#define g_LevelDataMgrVtable           DAT_020f9860
#define g_ResMgrInstance               DAT_02108c84
#define g_LevelDataMgr                 DAT_0211a1f4
#define g_SpecialAttackCallback        DAT_0206eae5
#define g_TechCastCallback             DAT_0206f2a9

/* ---- Batch 5C target function bridges (80 functions) ---- */
/* AreaTransition & AreaKey (22) */
#define AreaTrans_Ctor                 FUN_0206d0b8
#define AreaTrans_Set                  FUN_0206d0c4
#define AreaTrans_Reset                FUN_0206d0cc
#define AreaTrans_IsInBounds           FUN_0206d0d8
#define AreaKey_IsEmpty                FUN_0206d0f8
#define AreaTrans_IsValid              FUN_0206d124
#define AreaTrans_IsReturn             FUN_0206d158
#define AreaKey_Ctor                   FUN_0206d178
#define AreaKey_Construct              FUN_0206d188
#define AreaKey_Reset                  FUN_0206d198
#define AreaKey_Equals                 FUN_0206d1a8
#define AreaKey_Init                   FUN_0206d1ec
#define AreaKey_IsValid                FUN_0206d1fc
#define AreaKey_GetBlockChar           FUN_0206d248
#define AreaKey_GetVariantChar         FUN_0206d27c
#define AreaKey_GetSubChar             FUN_0206d2b0
#define AreaKey_GetCityVariant         FUN_0206d36c
#define AreaKey_GetDemoCutscene        FUN_0206d3dc
#define AreaKey_IsField                FUN_0206d428
#define AreaKey_IsReturn               FUN_0206d45c
#define AreaKey_IsSpecialRoom          FUN_0206d47c
#define AreaKey_IsLobbyDemo            FUN_0206d5e8

/* EnemySpawn & EnemyWaveMgr (5) */
#define EnemySpawn_RandRange           FUN_0206d9f4
#define EnemySpawn_RandInSpan          FUN_0206da04
#define EnemyWaveMgr_InitFlagSlot      FUN_0206dae0
#define EnemyWaveMgr_TickWave          FUN_0206e19c
#define EnemyWaveMgr_AssignSpawnDelays FUN_0206e1c8

/* SceneRenderObj & FieldTask (21) */
#define SceneRenderObj_CreateEx        FUN_0206e40c
#define SceneRenderObj_DestroyEx       FUN_0206e434
#define SceneRenderObj_DeleteEx        FUN_0206e440
#define SceneRenderObj_Dtor            FUN_0206e580
#define SceneRenderObj_Delete          FUN_0206e59c
#define SceneRenderObj_BaseDtor        FUN_0206e5bc
#define SceneRenderObj_DispatchNext    FUN_0206e648
#define SceneRenderObj_AppendPrimary   FUN_0206e658
#define SceneRenderObj_UnlinkPrimary   FUN_0206e670
#define ModelInstance_DrainChain       FUN_0206e6a4
#define SceneRenderObj_AppendSecondary FUN_0206e6c0
#define SceneRenderObj_InsertSecondary FUN_0206e6d8
#define SceneRenderObj_UnlinkSecondary FUN_0206e6f4
#define SceneRenderObj_SetPreDrawCb    FUN_0206e728
#define SceneRenderObj_SetPostDrawCb   FUN_0206e730
#define SceneRenderObj_SetPreDrawArg   FUN_0206e738
#define SceneRenderObj_SetPostDrawArg  FUN_0206e740
#define FieldTask_ValidateActive       FUN_0206e748
#define FieldTask_Ctor                 FUN_0206e760
#define FieldTask_DeleteA              FUN_0206e780
#define FieldTask_DeleteB              FUN_0206e790

/* LevelDataMgr (10) */
#define LevelTableBuf_Release          FUN_0206e874
#define LevelParam_Copy8               FUN_0206e88c
#define LevelDataMgr_ReleaseTable      FUN_0206e8c0
#define LevelDataMgr_InitLevel1Stats   FUN_0206e8e8
#define LevelDataMgr_CopyParam8        FUN_0206e98c
#define LevelDataMgr_GetOrCreate       FUN_0206e9ac
#define LevelDataMgr_Destroy           FUN_0206e9dc
#define LevelDataMgr_Ctor              FUN_0206e9fc
#define LevelDataMgr_Dtor              FUN_0206ea34
#define LevelDataMgr_Delete            FUN_0206ea54

/* PlayerAction & DamagePopup (22) */
#define PlayerAction_TryEnterSpecial   FUN_0206ea78
#define PlayerAction_EnterSpecial      FUN_0206ea9c
#define PlayerAction_TryEnterCombo1    FUN_0206eb04
#define PlayerAction_TryEnterCombo2    FUN_0206ec74
#define PlayerAction_TryEnterCombo3    FUN_0206ed98
#define PlayerAction_TryEnterAttack    FUN_0206eebc
#define PlayerAction_EnterAttack       FUN_0206eef0
#define PlayerAction_EnterHeavyAttack  FUN_0206eff0
#define PlayerAction_EnterWalk         FUN_0206f0dc
#define PlayerAction_EnterStrafe       FUN_0206f150
#define PlayerAction_EnterTechCast     FUN_0206f250
#define DamagePopupReq_Init            FUN_0206f558
#define PlayerAction_TrySpawnHitFxA    FUN_0206f5e4
#define PlayerAction_TrySpawnHitFxB    FUN_0206f664
#define PlayerAction_SpawnMissPopup    FUN_0206f670
#define PlayerAppearance_Copy          FUN_0206f750
#define PlayerAction_EnterRun          FUN_0206f7b8
#define PlayerAction_EnterDash         FUN_0206f7e4
#define PlayerAction_EnterGuard        FUN_0206fd10
#define PlayerAction_ExitGuard         FUN_0206fd64
#define PlayerAction_TryEnterEmote     FUN_0206fdc0
#define PlayerAction_EnterSpecialWait  FUN_0206ff8c

/* ---- External callee bridges ---- */
#define ResMgr_GetModelSlotOrDummy     FUN_02033c10
#define ResMgr_RemoveSecondaryNode     FUN_02034504
#define VecFx32_Assign                 FUN_02034680
#define FieldRand_Mod                  FUN_02035b60
#define PlayerActor_SetAttackCallback  FUN_02039050
#define PlayerActor_IsInAnimLoadState  FUN_020390f4
#define PlayerActor_TryPlayBlendAnim   FUN_02039108
#define PlayerActor_TryPlayBankAnim    FUN_02039140
#define PlayerActor_TrySetAnimSpeed    FUN_020391a0
#define PlayerActor_TrySetAnimLoop     FUN_020391cc
#define PlayerActor_IsBusyCombatState  FUN_0203b41c
#define PlayerActor_PlayActionSound    FUN_0203b8ec
#define EnemyWaveMgr_SetPhase          FUN_02051358
#define AreaKey_BuildPreset            FUN_0206d4bc
#define EnemyWaveMgr_ActivateDueSpawns FUN_0206e248
#define EnemyWaveMgr_UpdateSpawns      FUN_0206e2a4
#define EnemyWaveMgr_CountRemaining    FUN_0206e344
#define SceneRenderObj_Ctor            FUN_0206e4d0
#define LevelDataMgr_GetLevelStats     FUN_0206e930
#define PlayerAction_EnterCombo1       FUN_0206eb28
#define PlayerAction_EnterCombo2       FUN_0206eca0
#define PlayerAction_EnterCombo3       FUN_0206edc4
#define PlayerAction_AttackCallback    FUN_0206ef60
#define PlayerAction_SpawnHitEffectA   FUN_0206f570
#define PlayerAction_SpawnHitEffectB   FUN_0206f5f0
#define DamagePopupMgr_GetInstance     FUN_020718e0
#define DamagePopupMgr_Submit          FUN_020719d8
#define FieldRng_GetInstance           FUN_020780f4
#define FieldRng_NextBounded           FUN_0207816c
#define PartyMgr_GetSlotByPlayerId     FUN_02085880
#define PSZ_Str16_Init                 FUN_020c4434
#define PSZ_Str16_Copy                 FUN_020c4450

/* ---- External prototypes ---- */
extern void FUN_0206d0b8(AreaTransition *trans);
extern void FUN_0206d0c4(AreaTransition *trans, u32 stage_id, u32 block_id);
extern void FUN_0206d0cc(AreaTransition *trans);
extern int FUN_0206d0d8(const AreaTransition *trans);
extern int FUN_0206d0f8(const AreaTransition *trans);
extern int FUN_0206d124(const AreaTransition *trans);
extern int FUN_0206d158(const AreaTransition *trans);
extern void FUN_0206d178(AreaKey *key);
extern AreaKey *FUN_0206d188(AreaKey *key, u32 stage_id, u32 block_id, u32 variant_id, u32 sub_id, u32 room_id);
extern void FUN_0206d198(AreaKey *key);
extern int FUN_0206d1a8(const AreaKey *lhs, const AreaKey *rhs);
extern AreaKey *FUN_0206d1ec(AreaKey *key, u32 stage_id, u32 block_id, u32 variant_id, u32 sub_id, u32 room_id);
extern int FUN_0206d1fc(const AreaKey *key);
extern int FUN_0206d248(s8 *out_char, s32 block_idx);
extern int FUN_0206d27c(s8 *out_char, s32 variant_idx);
extern int FUN_0206d2b0(s8 *out_char, s32 sub_idx);
extern int FUN_0206d36c(const AreaKey *key, s32 *out_variant);
extern int FUN_0206d3dc(const AreaKey *key, s32 *out_preset);
extern int FUN_0206d428(const AreaKey *key);
extern int FUN_0206d45c(const AreaKey *key);
extern int FUN_0206d47c(const AreaKey *key);
extern void FUN_0206d4bc(AreaKey *out_key, u32 preset_idx, s32 stage_id, s32 block_id);
extern int FUN_0206d5e8(const AreaKey *key);

extern u32 FUN_0206d9f4(void *context, u32 bound);
extern u32 FUN_0206da04(void *context, const EnemySpawnSpan *span);
extern void FUN_0206dae0(EnemyWaveMgr *wave_mgr);
extern void FUN_0206e19c(EnemyWaveMgr *wave_mgr);
extern void FUN_0206e1c8(EnemyWaveMgr *wave_mgr);
extern void FUN_0206e248(EnemyWaveMgr *wave_mgr);
extern void FUN_0206e2a4(EnemyWaveMgr *wave_mgr);
extern int FUN_0206e344(EnemyWaveMgr *wave_mgr);
extern void FUN_02051358(EnemyWaveMgr *wave_mgr, int phase);

extern SceneRenderObj *FUN_0206e40c(SceneRenderObj *obj, u32 resource, u32 arg_b, u32 slot_id, u32 layer_id, u32 param_a, u32 param_b);
extern SceneRenderObj *FUN_0206e434(SceneRenderObj *obj);
extern SceneRenderObj *FUN_0206e440(SceneRenderObj *obj);
extern SceneRenderObj *FUN_0206e4d0(SceneRenderObj *obj, u32 resource, u32 arg_b, u32 slot_id, u32 layer_id);
extern SceneRenderObj *FUN_0206e580(SceneRenderObj *obj);
extern SceneRenderObj *FUN_0206e59c(SceneRenderObj *obj);
extern SceneRenderObj *FUN_0206e5bc(SceneRenderObj *obj);
extern void FUN_0206e648(SceneRenderObj *obj);
extern void FUN_0206e658(SceneRenderObj *head, SceneRenderObj *entry);
extern void FUN_0206e670(SceneRenderObj *obj);
extern void FUN_0206e6a4(ModelChainNode *node);
extern void FUN_0206e6c0(SceneRenderObj *head, SceneRenderObj *entry);
extern void FUN_0206e6d8(SceneRenderObj *parent, SceneRenderObj *entry);
extern void FUN_0206e6f4(SceneRenderObj *obj);
extern void FUN_0206e728(SceneRenderObj *obj, u32 callback);
extern void FUN_0206e730(SceneRenderObj *obj, u32 callback);
extern void FUN_0206e738(SceneRenderObj *obj, u32 user_arg);
extern void FUN_0206e740(SceneRenderObj *obj, u32 user_arg);
extern FieldTask *FUN_0206e748(FieldTask *task);
extern FieldTask *FUN_0206e760(FieldTask *task);
extern FieldTask *FUN_0206e780(FieldTask *task);
extern FieldTask *FUN_0206e790(FieldTask *task);

extern u32 FUN_0206e874(LevelTableBuf *buf);
extern void FUN_0206e88c(s8 *dst, const s8 *src);
extern int FUN_0206e8c0(void);
extern int FUN_0206e8e8(void *table_ctx, LevelStatsOut *stats_out);
extern int FUN_0206e930(void *table_ctx, int level, LevelStatsOut *stats_out);
extern int FUN_0206e98c(s8 *out_params);
extern LevelDataMgr *FUN_0206e9ac(void);
extern void FUN_0206e9dc(void);
extern LevelDataMgr *FUN_0206e9fc(LevelDataMgr *mgr);
extern LevelDataMgr *FUN_0206ea34(LevelDataMgr *mgr);
extern LevelDataMgr *FUN_0206ea54(LevelDataMgr *mgr);

extern void FUN_0206ea78(FieldPlayerActor *actor, u32 target_yaw, u32 sub_arg);
extern void FUN_0206ea9c(FieldPlayerActor *actor, u32 target_yaw, u32 sub_arg);
extern void FUN_0206eb04(FieldPlayerActor *actor, u32 target_yaw, u32 sub_arg);
extern void FUN_0206eb28(FieldPlayerActor *actor, u32 target_yaw, u32 sub_arg);
extern void FUN_0206ec74(FieldPlayerActor *actor, u32 target_yaw, u32 sub_arg);
extern void FUN_0206eca0(FieldPlayerActor *actor, u32 target_yaw, u32 sub_arg);
extern void FUN_0206ed98(FieldPlayerActor *actor, u32 target_yaw, u32 sub_arg);
extern void FUN_0206edc4(FieldPlayerActor *actor, u32 target_yaw, u32 sub_arg);
extern void FUN_0206eebc(FieldPlayerActor *actor, u32 target_yaw, u32 sub_arg);
extern void FUN_0206eef0(FieldPlayerActor *actor, u32 target_yaw, u32 sub_arg);
extern void FUN_0206ef60(void);
extern void FUN_0206eff0(FieldPlayerActor *actor, u32 target_yaw, u32 sub_arg);
extern void FUN_0206f0dc(FieldPlayerActor *actor, u32 move_yaw, s32 move_speed);
extern void FUN_0206f150(FieldPlayerActor *actor, s32 strafe_dir, s32 move_speed);
extern void FUN_0206f250(FieldPlayerActor *actor, u32 move_yaw, u32 param_a, u32 sub_arg, u32 param_c, u32 param_d);
extern DamagePopupRequest *FUN_0206f558(DamagePopupRequest *req);
extern void FUN_0206f570(FieldPlayerActor *actor);
extern void FUN_0206f5e4(FieldPlayerActor *actor);
extern void FUN_0206f5f0(FieldPlayerActor *actor);
extern void FUN_0206f664(FieldPlayerActor *actor);
extern void FUN_0206f670(FieldPlayerActor *actor);
extern FieldPlayerAppearance *FUN_0206f750(FieldPlayerAppearance *dst, const FieldPlayerAppearance *src);
extern void FUN_0206f7b8(FieldPlayerActor *actor);
extern void FUN_0206f7e4(FieldPlayerActor *actor);
extern void FUN_0206fd10(FieldPlayerActor *actor);
extern void FUN_0206fd64(FieldPlayerActor *actor);
extern int FUN_0206fdc0(FieldPlayerActor *actor, u32 reserved_a, u32 reserved_b, u32 emote_id);
extern void FUN_0206ff8c(FieldPlayerActor *actor, u32 reserved_a, u32 reserved_b, s32 trigger_id);

extern ResMgrModelSlot *FUN_02033c10(void *res_mgr, u32 slot_id);
extern void FUN_02034504(void *res_mgr, SceneRenderObj *obj, s32 layer_id);
extern void FUN_02034680(VecFx32 *dst, const VecFx32 *src);
extern u32 FUN_02035b60(u32 modulo);
extern void FUN_02039050(FieldPlayerActor *actor, void *callback);
extern int FUN_020390f4(FieldPlayerActor *actor);
extern int FUN_02039108(FieldPlayerActor *actor, int anim_id, u32 speed, int blend);
extern int FUN_02039140(FieldPlayerActor *actor, int anim_id, u32 speed, int blend);
extern int FUN_020391a0(FieldPlayerActor *actor, int speed);
extern int FUN_020391cc(FieldPlayerActor *actor, int loop_flag);
extern int FUN_0203b41c(FieldPlayerActor *actor);
extern int FUN_0203b8ec(FieldPlayerActor *actor, int sfx_id, int arg);
extern void *FUN_020718e0(void);
extern int FUN_020719d8(void *popup_mgr, DamagePopupRequest *req);
extern void *FUN_020780f4(void);
extern u32 FUN_0207816c(void *rng, u32 bound);
extern int FUN_02085880(s32 player_id);
extern void FUN_020c4434(void *str16);
extern void *FUN_020c4450(void *dst, const void *src);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_FIELD_AI_H */
