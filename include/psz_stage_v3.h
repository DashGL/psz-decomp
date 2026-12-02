/* Clean-room structs, domain constants, helper macros, and symbol bridges for
 * Phantasy Star Zero Batch 11A: Model Animation & Aura/Tech Effect Nodes,
 * AuraFxMgr Singleton & AuraFxBase Lifecycle, Weapon Actor / Combo Trail /
 * WeaponFxHolder, and Battle Combat FX, Target Queries, Modifiers & MagMgr
 * (ARM9 0x020467e8..0x0204fcd4).
 */
#ifndef PSZ_STAGE_V3_H
#define PSZ_STAGE_V3_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* =========================================================================
 * Helper Macros & Domain Constants
 * ========================================================================= */
#define STAGE_V3_HANDLE_NONE            (-1)
#define STAGE_V3_SENTINEL_NONE          (~0u)

#define STAGE_V3_SAFE_DELETE_VT1(obj, field) \
    do { if (obj) { if (obj) { if (obj) (obj)->vtable[1](obj); (field) = 0; } } } while (0)
#define STAGE_V3_IS_WEAPON_ARCHIVE_OWNER(obj) \
    ((void *)WeaponArchive_GetState() == (void *)(obj))
#define STAGE_V3_ASSIGN_VTABLE(dst, sym) \
    ((dst) = (void *)(sym))
#define BATTLE_MOD_SCALE_PCT(val, pct) \
    FixedMath_DivV3((s32)((u32)(val) * (pct)), 100)
#define STAGE_V3_RELEASE_OPT(node, fn) \
    do { if (node) (fn)(node); } while (0)
#define BATTLE_OBJECT_SLOT_INDEX(eid) \
    ((u32)(eid) - BATTLE_OBJECT_ID_BASE)
#define STAGE_V3_ZERO_BYTES(ptr, sz) \
    crt_clear((u8 *)(ptr), (sz))
#define STAGE_V3_GET_RES_MGR() \
    (*(void **)g_ResMgrV3)

/* Weapon animation classification IDs */
#define WEAPON_ANIM_TYPE_HANDGUN        10
#define WEAPON_ANIM_TYPE_RIFLE          11
#define WEAPON_ANIM_TYPE_SPECIAL_A      45
#define WEAPON_ANIM_TYPE_SPECIAL_B      46
#define WEAPON_ANIM_VARIANT_DEFAULT     0
#define WEAPON_ANIM_VARIANT_HANDGUN     2

/* Aura / Tech effect node sizes & flags */
#define AURA_FX_BASE_SIZE               256u
#define TECH_AURA_BASE_SIZE             0x10cu
#define AURA_FX_TYPE2_SIZE              264u
#define AURA_FX_TYPE3_SIZE              0x10cu
#define AURA_FX_SLOT_SET_SIZE           32u
#define AURA_FX_SLOT_COUNT              3
#define AURA_FX_LAYER_NODE_SIZE         284u
#define AURA_FX_BEAM_NODE_SIZE          384u
#define FX_SOUND_COLOR_NODE_SIZE        0x174u
#define FX_CALLBACK_NODE_SIZE           0x10cu
#define AURA_FX_MGR_SIZE                104u
#define WEAPON_ACTOR_SIZE               0x124u
#define COMBAT_COMBO_TRAIL_SIZE         216u
#define WEAPON_FX_HOLDER_SIZE           32u
#define MAG_MGR_SIZE                    4u
#define MAG_HOLDER_SIZE                 40u
#define MAG_EFFECT_NODE_SIZE            396u

#define AURA_FX_ANIM_SLOT_COUNT         5
#define AURA_FX_ANIM_SLOT_EMPTY         0xffffu
#define AURA_FX_KIND_PRIMARY            1
#define AURA_FX_FLAG_ACTIVE             1u
#define AURA_FX_FLAG_LOCKED             2u
#define AURA_FX_FLAG_RAND_ROT_X         0x2000u
#define AURA_FX_FLAG_RAND_ROT_Y         0x4000u
#define AURA_FX_FLAG_RAND_ROT_Z         0x8000u
#define AURA_FX_FLAG_SPEED_LOCKED       0x800000u
#define AURA_FX_FLAG_LAYER_ACTIVE       0x10000000u
#define AURA_FX_ANGLE_RANGE             0x10000u
#define AURA_FX_TYPE1_PARAM_ID          149u
#define AURA_FX_MAX_ALPHA               31u
#define AURA_FX_LAYER_ALPHA_STEP        8u
#define AURA_FX_BANK_KIND_EFFECT        2u
#define AURA_FX_BANK_SLOT_PRIMARY       7u
#define AURA_FX_BANK_SLOT_SECONDARY     8u
#define AURA_FX_DURATION_PAD_FRAMES     30u
#define FX_CHILD_REQ_KEEP_BIT           2u
#define WEAPON_ACTOR_FLAG_PLAYING       2u
#define WEAPON_ACTOR_FLAG_REVERSED      4u
#define MAG_EFFECT_DEF_WEIGHT           100

/* Battle item, status, modifier & event constants */
#define BATTLE_ITEM_CAT_WEAPON          0
#define BATTLE_ITEM_SUB_MAG             17
#define BATTLE_ITEM_SUB_DUAL_A          3
#define BATTLE_ITEM_SUB_DUAL_B          11
#define BATTLE_ITEM_MAX_ELEM_LEVEL      2u
#define BATTLE_EVENT_REVIVE_ID          29
#define BATTLE_AREA_DEF_RANGE           8192u
#define BATTLE_PARTY_MAX_SLOT           3
#define BATTLE_GRANT_CAT_CONSUMABLE     3u
#define BATTLE_GRANT_SUB_DEFAULT        0u
#define BATTLE_GRANT_SUB_UI             2u
#define BATTLE_MOD_FLAG_EXTENDED        0x8000u
#define BATTLE_MOD_FLAG_OVERRIDE        0x4000u
#define BATTLE_MOD_FLAG_PERCENT         0x2000u
#define BATTLE_MOD_FLAG_SECONDARY       0x1000u
#define BATTLE_MOD_AMOUNT_MASK          0x0fffu
#define BATTLE_EVT_CAT_GROUP_A          10
#define BATTLE_EVT_CAT_GROUP_B          12
#define BATTLE_EVT_CAT_GROUP_C          13
#define BATTLE_AUDIO_SLOT_STRIDE        10u
#define BATTLE_OBJECT_ID_BASE           4u
#define MAG_RENDER_MODE_PRIMARY         0
#define MAG_RENDER_MODE_SECONDARY       1
#define MAG_RENDER_MODE_SPECIAL         2

/* =========================================================================
 * Common Callback & Virtual-Object Types
 * ========================================================================= */
typedef void (*StageV3Vfn)(void *obj);
typedef void (*AuraFxDestroyCb)(void *arg0, u32 arg1);
typedef void (*BattleEventTimerCb)(int arg0, int arg1);

typedef struct StageV3VtableObj {
    StageV3Vfn *vtable;                 /* +0x00 */
} StageV3VtableObj;

/* =========================================================================
 * Subsystem 1 & 2: Model Animation, Aura/Tech Effect Nodes & AuraFxMgr
 * ========================================================================= */
typedef struct WeaponAnimSpec {
    s32 weapon_type;                    /* +0x00 */
    s32 variant_id;                     /* +0x04 */
} WeaponAnimSpec;

typedef struct ModelAnimCtrlV3 {
    void *vtable;                       /* +0x00 */
    u32 _pad04[3];                      /* +0x04..+0x0f */
    void *render_obj;                   /* +0x10 */
    void *anim_buf;                     /* +0x14 */
} ModelAnimCtrlV3;

typedef struct AuraFxBaseV3 {
    void *vtable;                       /* +0x00 */
    u32 _pad04[3];                      /* +0x04..+0x0f */
    struct AuraFxBaseV3 *next;          /* +0x10 */
    u32 _pad14[7];                      /* +0x14..+0x2f */
    void *model_obj;                    /* +0x30 */
    u32 _pad34;                         /* +0x34 */
    u16 anim_slot_ids[5];               /* +0x38..+0x41 */
    u16 _pad42;                         /* +0x42 */
    u32 _pad44;                         /* +0x44 */
    u32 scaled_lifetime;                /* +0x48 */
    u32 anim_speed;                     /* +0x4c */
    VecFx32 scale;                      /* +0x50..+0x5b */
    VecFx32 pos;                        /* +0x5c..+0x67 */
    u16 rot_x;                          /* +0x68 */
    u16 rot_y;                          /* +0x6a */
    u16 rot_z;                          /* +0x6c */
    u16 _pad6e;                         /* +0x6e */
    u32 _pad70[2];                      /* +0x70..+0x77 */
    VecFx32 cur_tint;                   /* +0x78..+0x83 */
    VecFx32 base_tint;                  /* +0x84..+0x8f */
    u32 _pad90[3];                      /* +0x90..+0x9b */
    VecFx32 offset_vec;                 /* +0x9c..+0xa7 */
    u32 _pada8;                         /* +0xa8 */
    s32 node_kind;                      /* +0xac */
    u32 _padb0[13];                     /* +0xb0..+0xe3 */
    u32 flags;                          /* +0xe4 */
    u32 owner_key;                      /* +0xe8 */
    u32 _padec;                         /* +0xec */
    AuraFxDestroyCb destroy_cb;         /* +0xf0 */
    void *destroy_arg0;                 /* +0xf4 */
    u32 destroy_arg1;                   /* +0xf8 */
    u32 _padfc;                         /* +0xfc */
} AuraFxBaseV3;                         /* 0x100 (256) bytes */

typedef struct FxNodeBaseV3 {
    AuraFxBaseV3 base;                  /* +0x00..+0xff */
    u32 state_flag;                     /* +0x100 */
} FxNodeBaseV3;

typedef struct TechAuraBaseV3 {
    AuraFxBaseV3 base;                  /* +0x00..+0xff */
    u32 _pad100;                        /* +0x100 */
    void *target_obj;                   /* +0x104 */
    u32 param_val;                      /* +0x108 */
} TechAuraBaseV3;                       /* 0x10c bytes */

typedef struct AuraFxType1V3 {
    AuraFxBaseV3 base;                  /* +0x00..+0xff */
    u32 _pad100;                        /* +0x100 */
    u32 param_id;                       /* +0x104 */
    u32 timer_a;                        /* +0x108 */
    u32 timer_b;                        /* +0x10c */
} AuraFxType1V3;

typedef struct AuraFxType2V3 {
    AuraFxBaseV3 base;                  /* +0x00..+0xff */
    u32 _pad100;                        /* +0x100 */
    u32 mode_param;                     /* +0x104 */
} AuraFxType2V3;                        /* 0x108 (264) bytes */

typedef struct AuraFxType3V3 {
    AuraFxBaseV3 base;                  /* +0x00..+0xff */
    u32 _pad100;                        /* +0x100 */
    u32 elapsed;                        /* +0x104 */
    u32 max_alpha;                      /* +0x108 */
} AuraFxType3V3;                        /* 0x10c bytes */

typedef struct AuraFxLayerNodeV3 {
    AuraFxBaseV3 base;                  /* +0x00..+0xff */
    u32 _pad100;                        /* +0x100 */
    fx32 inner_radius;                  /* +0x104 */
    fx32 outer_radius;                  /* +0x108 */
    u32 alpha_step;                     /* +0x10c */
    u32 slot_index;                     /* +0x110 */
    u16 rot_phase;                      /* +0x114 */
    u16 _pad116;                        /* +0x116 */
    u32 single_mode;                    /* +0x118 */
} AuraFxLayerNodeV3;                    /* 0x11c (284) bytes */

typedef struct AuraFxSlotSetV3 {
    void *vtable;                       /* +0x00 */
    s32 single_mode;                    /* +0x04 */
    AuraFxLayerNodeV3 *primary_slots[3];   /* +0x08..+0x13 */
    AuraFxLayerNodeV3 *secondary_slots[3]; /* +0x14..+0x1f */
} AuraFxSlotSetV3;                      /* 0x20 (32) bytes */

typedef struct AuraFxReqBufV3 {
    u32 header[20];                     /* +0x00..+0x4f */
    u32 bank_kind;                      /* +0x50 */
    u32 bank_slot;                      /* +0x54 */
    u32 tail[3];                        /* +0x58..+0x63 */
} AuraFxReqBufV3;                       /* 0x64 (100) bytes */

typedef struct FxChildSourceReqV3 {
    u32 _pad00[7];                      /* +0x00..+0x1b */
    u32 req_flags;                      /* +0x1c */
} FxChildSourceReqV3;

typedef struct FxChildProxyV3 {
    AuraFxBaseV3 base;                  /* +0x00..+0xff */
    u32 _pad100;                        /* +0x100 */
    void *child_node;                   /* +0x104 */
} FxChildProxyV3;

typedef struct TechTripleNodeV3 {
    TechAuraBaseV3 aura;                /* +0x00..+0x10b */
    void *child_nodes[3];               /* +0x10c..+0x117 */
    u32 state_flag;                     /* +0x118 */
} TechTripleNodeV3;

typedef struct FxColliderSourceV3 {
    u32 _pad00[3];                      /* +0x00..+0x0b */
    u32 collider_desc;                  /* +0x0c */
} FxColliderSourceV3;

typedef struct FxSoundColorNodeV3 {
    AuraFxBaseV3 base;                  /* +0x00..+0xff */
    u32 _pad100[4];                     /* +0x100..+0x10f */
    u32 col_proxy[22];                  /* +0x110..+0x167 */
    s32 col_handle;                     /* +0x168 */
    u32 trigger_done;                   /* +0x16c */
    u16 elem_color;                     /* +0x170 */
    u16 _pad172;                        /* +0x172 */
} FxSoundColorNodeV3;                   /* 0x174 bytes */

typedef struct FxColliderNodeV3 {
    AuraFxBaseV3 base;                  /* +0x00..+0xff */
    u32 _pad100[36];                    /* +0x100..+0x18f */
    s32 col_handle;                     /* +0x190 */
} FxColliderNodeV3;

typedef struct AuraFxDurationNodeV3 {
    AuraFxBaseV3 base;                  /* +0x00..+0xff */
    u32 _pad100[10];                    /* +0x100..+0x127 */
    u32 duration_frames;                /* +0x128 */
} AuraFxDurationNodeV3;

typedef struct FxScaleNodeV3 {
    AuraFxBaseV3 base;                  /* +0x00..+0xff */
    u32 _pad100;                        /* +0x100 */
    u32 target_id;                      /* +0x104 */
    u32 param_a;                        /* +0x108 */
    u32 param_b;                        /* +0x10c */
    VecFx32 init_scale;                 /* +0x110..+0x11b */
} FxScaleNodeV3;

typedef struct FxCallbackNodeV3 {
    AuraFxBaseV3 base;                  /* +0x00..+0xff */
    u32 _pad100;                        /* +0x100 */
    u32 fired;                          /* +0x104 */
    u16 tag_id;                         /* +0x108 */
    u16 _pad10a;                        /* +0x10a */
} FxCallbackNodeV3;                     /* 0x10c bytes */

typedef struct AuraFxMgrV3 {
    StageV3Vfn *vtable;                 /* +0x00 */
    AuraFxBaseV3 *head;                 /* +0x04 */
    u32 _pad08[22];                     /* +0x08..+0x5f */
    u32 audio_enabled;                  /* +0x60 */
    u32 _pad64;                         /* +0x64 */
} AuraFxMgrV3;                          /* 0x68 (104) bytes */

typedef struct SpatialAudioPairV3 {
    s16 volume;                         /* +0x00 */
    s16 pan;                            /* +0x02 */
} SpatialAudioPairV3;

typedef struct TechHitReqV3 {
    u32 owner_id;                       /* +0x00 */
    u32 tech_id;                        /* +0x04 */
    u32 target_pos;                     /* +0x08 */
    u32 power;                          /* +0x0c */
    u32 body[9];                        /* +0x10..+0x33 */
} TechHitReqV3;                         /* 0x34 (52) bytes */

typedef struct StageAreaKeyBufV3 {
    u32 words[5];                       /* +0x00..+0x13 */
} StageAreaKeyBufV3;

/* =========================================================================
 * Subsystem 3: Weapon Actor, Combo Trail, WeaponFxHolder & Battle Items
 * ========================================================================= */
typedef struct WeaponActorV3 {
    AuraFxBaseV3 base;                  /* +0x00..+0xff */
    u32 weapon_flags;                   /* +0x100 */
    u32 state_word;                     /* +0x104 */
    u32 item_entry[4];                  /* +0x108..+0x117 */
    void *combo_trail;                  /* +0x118 */
    void *fx_holder;                    /* +0x11c */
    s32 anim_state;                     /* +0x120 */
} WeaponActorV3;                        /* 0x124 bytes */

typedef struct CombatComboTrailV3 {
    void *vtable;                       /* +0x00 */
    u32 _pad04[47];                     /* +0x04..+0xbf */
    s32 col_handle;                     /* +0xc0 */
    u32 _padc4[5];                      /* +0xc4..+0xd7 */
} CombatComboTrailV3;                   /* 0xd8 (216) bytes */

typedef struct WeaponFxHolderV3 {
    void *vtable;                       /* +0x00 */
    AuraFxBaseV3 *owner;                /* +0x04 */
    s32 slot_handles[2];                /* +0x08..+0x0f */
    u32 req_head;                       /* +0x10 */
    u16 blend_anim_id;                  /* +0x14 */
    u16 _pad16;                         /* +0x16 */
    u16 base_anim_id;                   /* +0x18 */
    u16 _pad1a;                         /* +0x1a */
    u32 _pad1c;                         /* +0x1c */
} WeaponFxHolderV3;                     /* 0x20 (32) bytes */

typedef struct BattleItemKeyV3 {
    u8 category;                        /* +0x00 */
    u8 subtype;                         /* +0x01 */
    u8 item_id;                         /* +0x02 */
    u8 elem_level;                      /* +0x03 */
} BattleItemKeyV3;

/* =========================================================================
 * Subsystem 4: Battle Combat FX, Target Queries, Modifiers & MagMgr
 * ========================================================================= */
typedef struct BattleStatusRecV3 {
    u16 status_id;                      /* +0x00 */
    u16 duration;                       /* +0x02 */
    u16 power;                          /* +0x04 */
    s16 source_id;                      /* +0x06 */
} BattleStatusRecV3;

typedef struct BattlePartyActorV3 {
    u32 _pad00[39];                     /* +0x00..+0x9b */
    VecFx32 world_pos;                  /* +0x9c..+0xa7 */
} BattlePartyActorV3;

typedef struct BattleObjectActorV3 {
    u32 _pad00[14];                     /* +0x00..+0x37 */
    VecFx32 root_pos;                   /* +0x38..+0x43 */
} BattleObjectActorV3;

typedef struct BattleItemGrantV3 {
    u8 category;                        /* +0x00 */
    u8 subtype;                         /* +0x01 */
    u8 item_id;                         /* +0x02 */
    u8 flags;                           /* +0x03 */
    u32 param_a;                        /* +0x04 */
    u32 param_b;                        /* +0x08 */
    u32 param_c;                        /* +0x0c */
} BattleItemGrantV3;

typedef struct EquipBagV3 {
    u32 _pad00[4];                      /* +0x00..+0x0f */
    u32 inventory;                      /* +0x10 */
} EquipBagV3;

typedef struct BattleModEntryV3 {
    u16 id;                             /* +0x00 */
    u16 flags;                          /* +0x02 */
} BattleModEntryV3;

typedef struct MagStageInfoV3 {
    u8 _pad00[12];                      /* +0x00..+0x0b */
    u8 selector;                        /* +0x0c */
} MagStageInfoV3;

typedef struct MagStageEntryRecV3 {
    u32 header;                         /* +0x00 */
    u32 item_data[4];                   /* +0x04..+0x13 */
} MagStageEntryRecV3;

typedef struct MagHolderV3 {
    void *vtable;                       /* +0x00 */
    u32 item_entry[4];                  /* +0x04..+0x13 */
    AuraFxBaseV3 *primary_render;       /* +0x14 */
    AuraFxBaseV3 *secondary_render;     /* +0x18 */
    u32 owner_id;                       /* +0x1c */
    u32 audio_started;                  /* +0x20 */
    s32 audio_handle;                   /* +0x24 */
} MagHolderV3;                          /* 0x28 (40) bytes */

typedef struct MagEffectNodeV3 {
    AuraFxBaseV3 base;                  /* +0x00..+0xff */
    s32 state_a;                        /* +0x100 */
    s32 state_b;                        /* +0x104 */
    s32 state_c;                        /* +0x108 */
    u32 fx_config[26];                  /* +0x10c..+0x173 */
    s32 col_handle;                     /* +0x174 */
    s32 slot_a;                         /* +0x178 */
    s32 slot_b;                         /* +0x17c */
    s32 slot_c;                         /* +0x180 */
    s32 weight;                         /* +0x184 */
    s32 active_flag;                    /* +0x188 */
} MagEffectNodeV3;                      /* 0x18c (396) bytes */

/* =========================================================================
 * Exact Global Data & Vtable Symbol Bridges
 * ========================================================================= */
#define g_WeaponFxReqDefaultV3          DAT_020f8e5c
#define g_ModelAnimCtrlVtableV3         DAT_020f8f94
#define g_AuraFxSlotSetVtableV3         DAT_020f8fa4
#define g_FxCallbackNodeVtableV3        DAT_020f8fb4
#define g_FxSoundNodeVtableV3           DAT_020f8fd4
#define g_TechAuraBaseVtableV3          DAT_020f8ff4
#define g_FxSoundColorNodeVtableV3      DAT_020f9014
#define g_FxColliderNodeVtableV3        DAT_020f9034
#define g_TechTripleNodeVtableV3        DAT_020f9074
#define g_FxChildProxyVtableV3          DAT_020f9094
#define g_FxScaleNodeVtableV3           DAT_020f90b4
#define g_FxSimpleNodeVtableV3          DAT_020f90d4
#define g_FxNodeBaseVtableV3            DAT_020f90f4
#define g_AuraFxLayerNodeVtableV3       DAT_020f9134
#define g_AuraFxType3VtableV3           DAT_020f9154
#define g_AuraFxType2VtableV3           DAT_020f9174
#define g_AuraFxType1VtableV3           DAT_020f9194
#define g_WeaponFxHolderVtableV3        DAT_020f91b8
#define g_CombatComboTrailVtableV3      DAT_020f91c8
#define g_AuraFxMgrVtableV3             DAT_020f91d8
#define g_WeaponActorVtableV3           DAT_020f91e8
#define g_AuraFxBaseVtableV3            DAT_020f9208
#define g_MagHolderVtableV3             DAT_020f927c
#define g_MagMgrVtableV3                DAT_020f928c
#define g_MagEffectNodeVtableV3         DAT_020f92bc
#define g_CombatAreaMgrV3               DAT_02108c64
#define g_ResMgrV3                      DAT_02108c84
#define g_PartyActorMgrV3               DAT_02108cf4
#define g_AuraFxMgrV3                   DAT_0210e234
#define g_MagMgrV3                      DAT_0210e23c

extern u8 DAT_020f8e5c[];
extern u8 DAT_020f8f94[];
extern u8 DAT_020f8fa4[];
extern u8 DAT_020f8fb4[];
extern u8 DAT_020f8fd4[];
extern u8 DAT_020f8ff4[];
extern u8 DAT_020f9014[];
extern u8 DAT_020f9034[];
extern u8 DAT_020f9074[];
extern u8 DAT_020f9094[];
extern u8 DAT_020f90b4[];
extern u8 DAT_020f90d4[];
extern u8 DAT_020f90f4[];
extern u8 DAT_020f9134[];
extern u8 DAT_020f9154[];
extern u8 DAT_020f9174[];
extern u8 DAT_020f9194[];
extern u8 DAT_020f91b8[];
extern u8 DAT_020f91c8[];
extern u8 DAT_020f91d8[];
extern u8 DAT_020f91e8[];
extern u8 DAT_020f9208[];
extern u8 DAT_020f927c[];
extern u8 DAT_020f928c[];
extern u8 DAT_020f92bc[];
extern void *DAT_02108c64;
extern u8 DAT_02108c84[];
extern void *DAT_02108cf4;
extern AuraFxMgrV3 *DAT_0210e234;
extern StageV3VtableObj *DAT_0210e23c;

/* =========================================================================
 * External Callee Symbol Bridges (outside Batch 11A)
 * ========================================================================= */
#define FixedMath_DivV3                 FUN_0200a3a0
#define ModelRender_UnbindAnimV3        FUN_02018cec
#define AreaMgr_GetAreaKeyV3            FUN_02032dfc
#define FieldActor_GetPosByIdV3         FUN_02033594
#define ResMgr_AttachAnimByHandleV3     FUN_02033dec
#define ResMgr_AttachBlendAnimV3        FUN_02033e0c
#define PartyActorMgr_GetSlotV3         FUN_020352a4
#define PartyActorMgr_ResolveObjV3      FUN_020352c0
#define FieldRand_ModV3                 FUN_02035b60
#define BattleItemEntry_CopyV3          FUN_02039534
#define BattleItemEntry_ClearV3         FUN_0203955c
#define BattlePartyActor_IsDeadV3       FUN_0203ae60
#define CombatFxReq_InitV3              FUN_02041510
#define Model3D_GetAnimSlotV3           FUN_0204225c
#define PlayerEvent_SendV3              FUN_020437d8
#define ColliderList_GetSlotCenterV3    FUN_020447d4
#define WeaponIdDB_LoadV3               FUN_02044ef8
#define EffectIdDB_LoadV3               FUN_020450cc
#define MagParamDB_LoadV3               FUN_02045164
#define EffectBank_LoadGlobalV3         FUN_020451d4
#define EffectBank_UnloadGlobalV3       FUN_020452ec
#define EffectBank_LoadMiddleV3         FUN_02045378
#define EffectBank_LoadFieldV3          FUN_0204551c
#define EffectBank_GetHandlesV3         FUN_020456bc
#define ElementColor_GetByIndexV3       FUN_02046390
#define WeaponArchive_ReleaseV3         FUN_02046474
#define CombatWeapon_LookupComboFxV3    FUN_02046694
#define WeaponAnim_LookupTableV3        FUN_02046724
#define ModelAnimCtrl_DetachBlendV3     FUN_02046b20
#define AnimSlotCtrl_SetFrameV3         FUN_02046b94
#define AnimTrack_GetClipDurationFxV3   FUN_02046bc8
#define AnimSlotCtrl_SetSpeedV3         FUN_02046bdc
#define AnimTrack_EnablePauseFlagV3     FUN_02046be0
#define AnimTrack_ClearPauseFlagV3      FUN_02046bec
#define TechReq_InitFromSrcV3           FUN_02046d00
#define FxNodeBase_CreateV3             FUN_02047314
#define FxNodeBase_CtorV3               FUN_0204734c
#define AuraFx_InitFromRequestV3        FUN_020473e8
#define FxSoundNode_CtorV3              FUN_0204772c
#define TechHitProxy_BindColliderV3     FUN_02047798
#define FxSoundNode_InitFromParentV3    FUN_020477f0
#define FxSoundNode_StopHandleV3        FUN_02047930
#define AuraFxConfig_ResetV3            FUN_02047ae8
#define AuraFx_SetVisibleV3             FUN_020480b8
#define AuraFxType3_InitV3              FUN_02048234
#define AuraFxSlotSet_VirtualDeleteV3   FUN_02048330
#define AuraFxLayerNode_RefreshV3       FUN_020487d8
#define AuraFx_SetColorSelectorV3       FUN_02048854
#define AuraFxBeamNode_CtorV3           FUN_020488a4
#define AuraFxBeamNode_InitV3           FUN_02048950
#define AuraFxMgr_InitV3                FUN_0204a520
#define AuraFxMgr_GetInstanceV3         FUN_0204a580
#define AuraFxMgr_RemoveNodeV3          FUN_0204a5d0
#define FxEmitter_ForwardCreateV3       FUN_0204a618
#define AuraFxMgr_CtorV3                FUN_0204a704
#define AuraFxMgr_TickV3                FUN_0204a794
#define TechHit_SubmitV3                FUN_0204a9cc
#define AuraFx_ReleaseNodeV3            FUN_0204adbc
#define FxNode_InitBaseV3               FUN_0204add0
#define AuraFxBase_CtorV3               FUN_0204af10
#define FxReq_CopyPrefixStructV3        FUN_0204b050
#define AuraFxBase_InitV3               FUN_0204b18c
#define AuraFxBase_CleanupSubV3         FUN_0204b4ec
#define AuraFx_UpdateRotMtxV3           FUN_0204bf88
#define WeaponActor_InitV3              FUN_0204c36c
#define CombatComboTrail_DeleteV3       FUN_0204cdf4
#define CombatComboTrail_CtorV3         FUN_0204ce08
#define CombatComboTrail_InitV3         FUN_0204ced4
#define WeaponFxHolder_VirtualDeleteV3  FUN_0204d6b4
#define WeaponFxHolder_SetOwnerAndReqV3 FUN_0204d764
#define WeaponFxHolder_RefreshEquipV3   FUN_0204d7e4
#define BattleItemKey_HasCategoryV3     FUN_0204db98
#define BattleItemKey_HasSubCategoryV3  FUN_0204dbc4
#define BattlePkt_SendStatusTimerV3     FUN_0204e6c8
#define BattleParty_IsInRangeV3         FUN_0204e738
#define Inventory_FindLastMatchingV3    FUN_0204ea00
#define BattleEvent_OnTimerV3           FUN_0204f094
#define MagMgr_GetInstanceV3            FUN_0204f3b8
#define MagMgr_IsStageActiveV3          FUN_0204f464
#define MagEffectNode_InitV3            FUN_0204fd14
#define EventTimer_ScheduleV3           FUN_02050018
#define AreaKey_GetCityVariantV3        FUN_0206d36c
#define SceneRenderObj_SetPreDrawCbV3   FUN_0206e728
#define SceneRenderObj_SetPreDrawArgV3  FUN_0206e738
#define EntityId_IsPartyV3              FUN_02078188
#define EntityId_IsObjectV3             FUN_02078198
#define EntityId_IsFieldActorV3         FUN_020781b0
#define ActorFxTable_ForwardDestroyV3   FUN_02080874
#define ActorFxTable_UpdateAllV3        FUN_02080988
#define ItemParamDB_ReleasePlayerEqV3   FUN_0208447c
#define SaveItem_GetStackCountV3        FUN_020849d4
#define BattleItemGrant_FinishV3        FUN_02084a1c
#define PartyMgr_GetMemberActorV3       FUN_0208555c
#define EquipBag_GetInstanceV3          FUN_02086e3c
#define SaveBufMgr_InitV3               FUN_02087658
#define SaveBufMgr_DestroyV3            FUN_02087698
#define SaveBufMgr_ShutdownV3           FUN_020876c0
#define SaveBufMgr_GetObjectV3          FUN_0208772c
#define SubHud_GetGlobalContextV3       FUN_02090c20
#define SubHud_CalcSpatialAudioV3       FUN_02090f74
#define MinimapGrid_CleanupV3           FUN_0209a8d4
#define MinimapGrid_UpdateV3            FUN_0209a8dc
#define PlaySession_TickCounterV3       FUN_020a0cfc
#define SpawnTimerMgr_CreateV3          FUN_020a8fb8
#define SpawnTimerMgr_DestroyV3         FUN_020a8fdc
#define SpawnTimerMgr_StopAllV3         FUN_020a9000
#define SpawnTimerMgr_ResetAllV3        FUN_020a9004
#define SpawnTimerMgr_GetInstanceV3     FUN_020a9040
#define SpawnTimerMgr_UpdateAllV3       FUN_020a909c
#define Inventory_GetSlotV3             FUN_020b00ac
#define Inventory_SetSlotCountV3        FUN_020b0450
#define MagStage_GetInfoV3              FUN_020b3d04
#define ZoneMgr_CreateV3                FUN_020b3d10
#define ZoneMgr_DestroyV3               FUN_020b3d34
#define ZoneMgr_UnloadV3                FUN_020b3e10
#define ZoneMgr_FlushPendingV3          FUN_020b3e5c
#define ZoneMgr_UpdateV3                FUN_020b3e84
#define MagStage_DispatchOpV3           FUN_020b403c
#define MagStage_ApplySelectorV3        FUN_020b40a4
#define ZoneTable_FindActiveV3          FUN_020b4324
#define ZoneTable_FindByCoordAndKindV3  FUN_020b435c
#define ZoneMgr_ClearActiveSlotV3       FUN_020b45d4
#define ZoneMgr_ReleaseActiveSlotV3     FUN_020b45e0
#define ZoneMgr_UnloadActiveSlotV3      FUN_020b46c0
#define ZoneMgr_ResetActiveSlotV3       FUN_020b46f4
#define ZoneMgr_TickActiveSlotV3        FUN_020b4708
#define ActorObj_ClearVisibilityFlagV3  FUN_020b5aec
#define ColliderMgr_GetInstanceV3       FUN_020be450
#define ColliderMgr_SetLayerV3          FUN_020be4f8
#define ColliderMgr_AllocHandleV3       FUN_020beccc
#define ColliderMgr_ReleaseHandleV3     FUN_020bed1c
#define AudioMgr_AllocTrackV3           FUN_020c186c
#define AudioMgr_StartTrackV3           FUN_020c1884
#define AudioMgr_StopTrackV3            FUN_020c189c
#define StageAudio_PlayCueV3            FUN_020c193c
#define AudioMgr_SetTrackParamV3        FUN_020c1a78

extern s32 FUN_0200a3a0(s32 numer, s32 denom);
extern void FUN_02018cec(void *render_obj, void *anim_buf);
extern void FUN_02032dfc(StageAreaKeyBufV3 *out_key, void *area_mgr);
extern s32 FUN_02033594(VecFx32 *out_pos, s32 actor_id);
extern void FUN_02033dec(void *res_mgr, void *model_obj, u32 anim_id);
extern void FUN_02033e0c(void *res_mgr, void *model_obj, u32 anim_id, u32 blend_id);
extern void *FUN_020352a4(void *actor_mgr, s32 entity_id);
extern BattleObjectActorV3 *FUN_020352c0(void *slot);
extern u32 FUN_02035b60(u32 limit);
extern void FUN_02039534(void *dst, const void *src);
extern void FUN_0203955c(void *entry);
extern s32 FUN_0203ae60(BattlePartyActorV3 *actor);
extern void FUN_02041510(void *req);
extern void *FUN_0204225c(void *model_obj, s32 slot_idx);
extern void FUN_020437d8(s32 member_id, s32 event_id, void *payload, s32 subtype, s32 flags);
extern s32 FUN_020447d4(BattleObjectActorV3 *obj, s32 slot_idx, VecFx32 *out_pos);
extern void FUN_02044ef8(void);
extern void FUN_020450cc(void);
extern void FUN_02045164(void);
extern void FUN_020451d4(void);
extern void FUN_020452ec(void);
extern void FUN_02045378(void);
extern void FUN_0204551c(void);
extern void FUN_020456bc(AuraFxReqBufV3 *req, s32 bank_slot);
extern void FUN_02046390(u16 *out_color, u32 color_idx);
extern void FUN_02046474(void);
extern s32 FUN_02046694(u32 owner_id, void *item_entry);
extern s32 FUN_02046724(WeaponAnimSpec *spec, void *src_a, void *src_b, s32 mode);
extern void FUN_02046b20(ModelAnimCtrlV3 *ctrl);
extern void FUN_02046b94(void *anim_slot, u32 frame);
extern u32 FUN_02046bc8(void *anim_slot);
extern void FUN_02046bdc(void *anim_slot, u32 speed);
extern void FUN_02046be0(void *anim_slot);
extern void FUN_02046bec(void *anim_slot);
extern void FUN_02046d00(AuraFxReqBufV3 *dst_req, const void *src_req);
extern void *FUN_02047314(FxChildSourceReqV3 *source, s32 mode);
extern void FUN_0204734c(void *node);
extern void FUN_020473e8(void *node, void *req, s32 mode);
extern void FUN_0204772c(void *node);
extern void FUN_02047798(void *col_proxy, void *col_desc);
extern void FUN_020477f0(void *node, void *parent);
extern void FUN_02047930(void *node);
extern void FUN_02047ae8(void *cfg);
extern void FUN_020480b8(void *node, s32 visible);
extern void FUN_02048234(AuraFxType3V3 *node, void *req, void *target);
extern void FUN_02048330(AuraFxSlotSetV3 *slot_set);
extern void FUN_020487d8(AuraFxLayerNodeV3 *node);
extern void FUN_02048854(AuraFxLayerNodeV3 *node, s32 color_sel);
extern void *FUN_020488a4(void *node);
extern void FUN_02048950(void *node, void *a, void *b, void *c, void *d);
extern void FUN_0204a520(AuraFxMgrV3 *mgr);
extern AuraFxMgrV3 *FUN_0204a580(void);
extern void FUN_0204a5d0(AuraFxMgrV3 *mgr, AuraFxBaseV3 *node);
extern AuraFxBaseV3 *FUN_0204a618(AuraFxMgrV3 *mgr, u32 owner_id, const void *item_entry, s32 mode);
extern AuraFxMgrV3 *FUN_0204a704(AuraFxMgrV3 *mgr);
extern void FUN_0204a794(AuraFxMgrV3 *mgr);
extern void FUN_0204a9cc(TechHitReqV3 *req);
extern void FUN_0204adbc(void *node);
extern void FUN_0204add0(void *node);
extern AuraFxBaseV3 *FUN_0204af10(AuraFxBaseV3 *node);
extern void FUN_0204b050(void *dst, const void *src);
extern void FUN_0204b18c(AuraFxBaseV3 *node, void *req, void *owner);
extern void FUN_0204b4ec(AuraFxBaseV3 *node);
extern void FUN_0204bf88(AuraFxBaseV3 *node);
extern void FUN_0204c36c(WeaponActorV3 *actor, void *req, void *owner, void *item);
extern void FUN_0204cdf4(void *trail);
extern CombatComboTrailV3 *FUN_0204ce08(CombatComboTrailV3 *trail);
extern void FUN_0204ced4(CombatComboTrailV3 *trail, void *a, void *b, void *c, void *d, void *e, void *f);
extern void FUN_0204d6b4(void *holder);
extern void FUN_0204d764(WeaponFxHolderV3 *holder, void *owner, void *req);
extern void FUN_0204d7e4(void *holder, void *equip_arg);
extern s32 FUN_0204db98(const void *item_key, s32 category);
extern s32 FUN_0204dbc4(const void *item_key, s32 subcategory);
extern void FUN_0204e6c8(s32 member_id, u32 duration);
extern s32 FUN_0204e738(s32 source_id, s32 target_id, u32 range);
extern s32 FUN_0204ea00(void *item_desc);
extern void FUN_0204f094(int arg0, int arg1);
extern void *FUN_0204f3b8(void);
extern s32 FUN_0204f464(void);
extern void FUN_0204fd14(MagEffectNodeV3 *node, void *a, void *b, void *c, void *d);
extern void *FUN_02050018(void *context, BattleEventTimerCb cb, void *owner, s32 category);
extern s32 FUN_0206d36c(const StageAreaKeyBufV3 *key, s32 mode);
extern void FUN_0206e728(void *model_obj, s32 cb);
extern void FUN_0206e738(void *model_obj, s32 arg);
extern s32 FUN_02078188(s32 entity_id);
extern s32 FUN_02078198(s32 entity_id);
extern s32 FUN_020781b0(s32 entity_id);
extern void FUN_02080874(void);
extern void FUN_02080988(void);
extern void FUN_0208447c(void);
extern s32 FUN_020849d4(void *item_slot);
extern void FUN_02084a1c(BattleItemGrantV3 *grant, void *extra);
extern BattlePartyActorV3 *FUN_0208555c(s32 member_id);
extern EquipBagV3 *FUN_02086e3c(void);
extern void FUN_02087658(void);
extern void FUN_02087698(void);
extern void FUN_020876c0(void);
extern void *FUN_0208772c(void);
extern void *FUN_02090c20(void);
extern void FUN_02090f74(SpatialAudioPairV3 *out_pair, void *sub_hud, u32 sound_pos, s32 mode);
extern void FUN_0209a8d4(void);
extern void FUN_0209a8dc(void);
extern void FUN_020a0cfc(void);
extern void FUN_020a8fb8(void);
extern void FUN_020a8fdc(void);
extern void FUN_020a9000(void *spawn_mgr);
extern void FUN_020a9004(void *spawn_mgr);
extern void *FUN_020a9040(void);
extern void FUN_020a909c(void *spawn_mgr);
extern void *FUN_020b00ac(void *inventory, s32 slot_idx);
extern void FUN_020b0450(void *inventory, s32 slot_idx, s32 new_count);
extern MagStageInfoV3 *FUN_020b3d04(void);
extern void FUN_020b3d10(void);
extern void FUN_020b3d34(void);
extern void FUN_020b3e10(MagStageInfoV3 *stage_info);
extern void FUN_020b3e5c(MagStageInfoV3 *stage_info);
extern void FUN_020b3e84(MagStageInfoV3 *stage_info);
extern u32 FUN_020b403c(MagStageInfoV3 *stage_info, void *arg_a, u32 arg_b, u32 arg_c, u32 arg_d);
extern void FUN_020b40a4(MagStageInfoV3 *stage_info, u32 selector);
extern MagStageEntryRecV3 *FUN_020b4324(MagStageInfoV3 *stage_info);
extern void *FUN_020b435c(MagStageInfoV3 *stage_info, void *desc, s32 category);
extern void FUN_020b45d4(void);
extern void FUN_020b45e0(void);
extern void FUN_020b46c0(void);
extern void FUN_020b46f4(void);
extern void FUN_020b4708(void);
extern void FUN_020b5aec(void *mag_mgr, u32 owner_key, void *node);
extern void *FUN_020be450(void);
extern void FUN_020be4f8(void *col_mgr, s32 handle, s32 layer);
extern s32 FUN_020beccc(void *col_mgr, void *src_desc, s32 kind, void *arg_b, void *arg_c);
extern void FUN_020bed1c(void *col_mgr, s32 handle);
extern s32 FUN_020c186c(u32 owner_id);
extern void FUN_020c1884(u32 owner_id);
extern void FUN_020c189c(s32 audio_handle, u32 owner_id);
extern void FUN_020c193c(void *cue_a, void *cue_b, s32 vol, s32 pan, s32 loop_count);
extern void FUN_020c1a78(s32 combo_id, u32 owner_id);

/* =========================================================================
 * Batch 11A Function Symbol Bridges (120 functions)
 * ========================================================================= */

/* Subsystem 1: Model Anim, Aura/Tech Effect Nodes & 3-Slot SlotSet (39 functions) */
#define WeaponAnim_ClassifyType         FUN_020467e8
#define ModelAnimCtrl_Delete            FUN_020468f4
#define FieldFxNode_Unregister          FUN_02046c94
#define AuraFxSlotSet_ReleaseOpt        FUN_02046d88
#define ActorFxNode_Unregister          FUN_020472bc
#define FxNodeBase_CtorAlt              FUN_02047368
#define AuraFx_RandomizeAngles          FUN_02047384
#define TechAuraBase_Create             FUN_020475ec
#define TechAuraBase_Ctor               FUN_02047624
#define TechAuraBase_CtorAlt            FUN_02047644
#define TechAuraBase_Init               FUN_02047690
#define FxSoundNode_BindCollider        FUN_020478ec
#define AuraFxType1_Ctor                FUN_02047b3c
#define AuraFxType1_Dtor                FUN_02047b64
#define AuraFxType1_Delete              FUN_02047b8c
#define AuraFxType2_Create              FUN_02048008
#define AuraFxType2_Ctor                FUN_02048048
#define AuraFxType2_Dtor                FUN_02048064
#define AuraFxType2_Delete              FUN_0204808c
#define AuraFxType3_Create              FUN_02048190
#define AuraFxType3_Ctor                FUN_020481bc
#define AuraFxType3_Dtor                FUN_020481e0
#define AuraFxType3_Delete              FUN_02048208
#define AuraFxSlotSet_Create            FUN_02048304
#define AuraFxSlotSet_Ctor              FUN_02048344
#define AuraFxSlotSet_Init              FUN_020483f4
#define AuraFxSlotSet_SetPosition       FUN_02048540
#define AuraFxSlotSet_SetVisible        FUN_02048578
#define AuraFxSlotSet_SetScale          FUN_020485e8
#define AuraFxLayerNode_Create          FUN_02048620
#define AuraFxLayerNode_Ctor            FUN_02048658
#define AuraFxLayerNode_Init            FUN_020486b4
#define AuraFxBeamNode_Create           FUN_0204886c
#define FxChildProxy_Ctor               FUN_02048e58
#define FxChildProxy_Dtor               FUN_02048e74
#define FxChildProxy_Delete             FUN_02048ea0
#define FxChildProxy_Init               FUN_02048ed4
#define TechTripleNode_Ctor             FUN_02048fb4
#define TechTripleNode_Dtor             FUN_02048fe0

/* Subsystem 2: Effect Subclasses, AuraFxMgr Singleton & AuraFxBase (31 functions) */
#define TechTripleNode_Delete           FUN_02049038
#define AuraFxNode_SetAnimSpeed         FUN_020492e8
#define FxColliderNode_Dtor             FUN_020496b4
#define FxColliderNode_Delete           FUN_020496ec
#define AuraFxNode_SetDuration          FUN_02049944
#define FxSoundColorNode_Create         FUN_02049f0c
#define FxSoundColorNode_Ctor           FUN_02049f40
#define FxSoundNode_DtorAlt             FUN_02049f60
#define FxSoundNode_DeleteAlt           FUN_02049f7c
#define FxScaleNode_Ctor                FUN_0204a028
#define FxSimpleNode_Ctor               FUN_0204a318
#define FxCallbackNode_Create           FUN_0204a3c4
#define FxCallbackNode_Ctor             FUN_0204a3f8
#define AuraFxMgr_Startup               FUN_0204a498
#define AuraFxMgr_Shutdown              FUN_0204a4cc
#define AuraFxMgr_LoadStageBanks        FUN_0204a4f0
#define AuraFxMgr_RemoveAndRelease      FUN_0204a628
#define AuraFxMgr_ReleaseByOwnerKey     FUN_0204a670
#define AuraFxMgr_Dtor                  FUN_0204a738
#define AuraFxMgr_Delete                FUN_0204a764
#define AuraFxMgr_PlayAudioCue          FUN_0204a88c
#define TechSfx_PlayAtPos               FUN_0204a8c4
#define TechHit_SubmitParams            FUN_0204ac24
#define AuraFxBase_Create               FUN_0204ad84
#define AuraFxBase_DtorMain             FUN_0204b070
#define AuraFxBase_Delete               FUN_0204b0cc
#define AuraFxBase_Dtor                 FUN_0204b130
#define AuraFxBase_SetOffsetVec         FUN_0204b288
#define AuraFxBase_SetDestroyCb         FUN_0204b3ac
#define AuraFxBase_SetAllAnimFrames     FUN_0204b49c
#define AuraFxBase_SetTintColor         FUN_0204bb08

/* Subsystem 3: Weapon Actor, Combo Trail, WeaponFxHolder & Battle Items (16 functions) */
#define WeaponActor_Create              FUN_0204c274
#define WeaponActor_Ctor                FUN_0204c2a4
#define WeaponActor_Dtor                FUN_0204c2e0
#define WeaponActor_Delete              FUN_0204c324
#define WeaponActor_RefreshFxHolder     FUN_0204c69c
#define WeaponActor_PlayReverseAnim     FUN_0204c75c
#define WeaponActor_SnapAnimToEnd       FUN_0204c7ac
#define CombatComboTrail_Create         FUN_0204cdb8
#define CombatComboTrail_Dtor           FUN_0204cea4
#define CombatComboTrail_Delete         FUN_0204ceb8
#define CombatComboTrail_ReleaseCol     FUN_0204d668
#define WeaponFxHolder_Create           FUN_0204d68c
#define WeaponFxHolder_Ctor             FUN_0204d6c4
#define WeaponFxHolder_Update           FUN_0204d83c
#define BattleItem_MeetsStackCount      FUN_0204dad8
#define BattleItem_CanSetElementLevel   FUN_0204dd04

/* Subsystem 4: Battle Combat FX, Target Queries, Modifiers & MagMgr (34 functions) */
#define BattleParty_TriggerReviveEvent  FUN_0204e410
#define BattleStatusRec_Copy            FUN_0204e5f4
#define BattleParty_ApplyAreaStatus     FUN_0204e700
#define BattleEntity_GetTargetPos       FUN_0204e8bc
#define BattleParty_GetMemberPos        FUN_0204e90c
#define BattleObject_GetSlotPos         FUN_0204e944
#define ItemDesc_BuildGrant             FUN_0204e994
#define UiConsumable_InitItem           FUN_0204e9c8
#define UiConsumable_TryConsume         FUN_0204ea84
#define BattleMod_EvalPrimary           FUN_0204ef14
#define BattleMod_CalcScaledValue       FUN_0204ef4c
#define BattleMod_EvalSecondary         FUN_0204ef7c
#define BattleEvent_ScheduleByKind      FUN_0204f044
#define BattleEntity_GetAudioSlotOffset FUN_0204f24c
#define MagMgr_Startup                  FUN_0204f298
#define MagMgr_Shutdown                 FUN_0204f2d4
#define MagMgr_UnloadStage              FUN_0204f358
#define MagMgr_ResetStage               FUN_0204f38c
#define MagMgr_UpdateStage              FUN_0204f3d4
#define MagMgr_CopyActiveEntry          FUN_0204f478
#define MagMgr_DispatchStageOp          FUN_0204f4a0
#define MagMgr_FindEntry                FUN_0204f4c0
#define MagMgr_SyncSelector             FUN_0204f4d4
#define MagHolder_Create                FUN_0204fa34
#define MagHolder_Ctor                  FUN_0204fa6c
#define MagHolder_Dtor                  FUN_0204fa84
#define MagHolder_Delete                FUN_0204fabc
#define MagHolder_TriggerComboAudio     FUN_0204faf8
#define MagHolder_Init                  FUN_0204fb2c
#define MagHolder_SetVisible            FUN_0204fbec
#define MagEffectNode_Create            FUN_0204fc0c
#define MagEffectNode_Ctor              FUN_0204fc44
#define MagEffectNode_Dtor              FUN_0204fc9c
#define MagEffectNode_Delete            FUN_0204fcd4

/* =========================================================================
 * Cross-references among Batch 11A functions
 * ========================================================================= */
extern TechAuraBaseV3 *FUN_02047624(TechAuraBaseV3 *node);
extern TechAuraBaseV3 *FUN_02047644(TechAuraBaseV3 *node);
extern AuraFxType2V3 *FUN_02048048(AuraFxType2V3 *node);
extern AuraFxType3V3 *FUN_020481bc(AuraFxType3V3 *node);
extern AuraFxSlotSetV3 *FUN_02048344(AuraFxSlotSetV3 *slot_set);
extern void FUN_020483f4(AuraFxSlotSetV3 *slot_set, void *src_req, s32 color_sel, s32 single_mode);
extern AuraFxLayerNodeV3 *FUN_02048620(AuraFxReqBufV3 *req, s32 color_sel, u32 slot_idx, u32 single_mode);
extern AuraFxLayerNodeV3 *FUN_02048658(AuraFxLayerNodeV3 *node);
extern void FUN_020486b4(AuraFxLayerNodeV3 *node, AuraFxReqBufV3 *req, s32 color_sel, u32 slot_idx, u32 single_mode);
extern FxSoundColorNodeV3 *FUN_02049f40(FxSoundColorNodeV3 *node);
extern FxCallbackNodeV3 *FUN_0204a3f8(FxCallbackNodeV3 *node);
extern void FUN_0204a498(void);
extern void FUN_0204a4cc(void);
extern void FUN_0204a628(AuraFxMgrV3 *mgr, AuraFxBaseV3 *node);
extern void FUN_0204a88c(void *cue_a, void *cue_b, s32 loop_count, s32 vol, s32 pan);
extern AuraFxBaseV3 *FUN_0204b130(AuraFxBaseV3 *node);
extern WeaponActorV3 *FUN_0204c2a4(WeaponActorV3 *actor);
extern void FUN_0204d668(CombatComboTrailV3 *trail);
extern WeaponFxHolderV3 *FUN_0204d6c4(WeaponFxHolderV3 *holder);
extern s32 FUN_0204e90c(VecFx32 *out_pos, s32 member_id);
extern s32 FUN_0204e944(VecFx32 *out_pos, s32 entity_id, s32 slot_idx);
extern s32 FUN_0204ef4c(const BattleModEntryV3 *entry, s32 base_value);
extern MagHolderV3 *FUN_0204fa6c(MagHolderV3 *holder);
extern void FUN_0204fb2c(MagHolderV3 *holder, u32 owner_id, const void *item_entry);
extern MagEffectNodeV3 *FUN_0204fc44(MagEffectNodeV3 *node);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_STAGE_V3_H */
