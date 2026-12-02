/* Clean-room structs, domain constants, helper macros, and symbol bridges for
 * Phantasy Star Zero Batch 14B (ARM9 Thumb 0x02030b68..0x02087d50):
 *   1. Virtual Interface No-Op Hooks (0x02030b68..0x0204f3c4, 55 funcs)
 *   2. Stage Shutdown, Camera, PlayerActor & RenderModel Lifecycle (0x0203196c..0x02041d80, 11 funcs)
 *   3. Effect, Aura & Hazard Controllers (0x02046a78..0x0204fd14, 7 funcs)
 *   4. VRAM Bank & 2D BG Priority Display Presets (0x02051da4..0x020524f0, 13 funcs)
 *   5. Weighted Tables, BGM Sequencer, Damage Popups & Net Sync (0x0206da1c..0x02075ce4, 13 funcs)
 *   6. Field Gimmicks, Traps, RoomGen, Party & Boss Indicators (0x020763cc..0x02087d50, 21 funcs)
 */
#ifndef PSZ_GAME_V6_H
#define PSZ_GAME_V6_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* =========================================================================
 * Codegen-Neutral Helper Macros (keeps .c bodies free of E1/E2/E4/W7/W9)
 * ========================================================================= */
typedef volatile u16 *G6BgCntRegs;

enum G6BoolEnum {
    G6_BOOL_FALSE = 0,
    G6_BOOL_TRUE  = 1
};

#define G6_MAIN_BG_CNT                   ((G6BgCntRegs)0x04000008u)
#define G6_SUB_BG_CNT                    ((G6BgCntRegs)0x04001008u)
#define G6_BG_PRIO_MASK                  3u
#define G6_SET_BG_PRIO(regs, idx, prio)  ((regs)[(idx)] = ((regs)[(idx)] & ~3) | (prio))
#define G6_CLR_BG_PRIO(regs, idx)        ((regs)[(idx)] = ((regs)[(idx)] & ~3))

#define G6_VRAM_MAIN_BG_ADDR             0x06000000u
#define G6_VRAM_MAIN_BG_SIZE             0x00080000u
#define G6_VRAM_SUB_BG_ADDR              0x06200000u
#define G6_VRAM_SUB_BG_SIZE              0x00020000u
#define G6_VRAM_LCDC_ADDR                0x06800000u
#define G6_VRAM_LCDC_SIZE                0x000a4000u
#define G6_PLTT_MAIN_ADDR                0x05000000u
#define G6_PLTT_SUB_ADDR                 0x05000400u
#define G6_PLTT_BG_SIZE                  512u
#define G6_OAM_SHADOW_SIZE               2048u

#define G6_VRAM_CLEAR_FAST(addr, size)   MI_CpuFillFast(0, (u32)(addr), (size))
#define G6_POPUP_DRAW_INIT(req)          vec16_zero((VecFx16 *)(req))

#define G6_SELECT_BOOL(cond)             ((cond) ? 1 : 0)
#define G6_SELECT_NZ(cond)               (((cond) ? 1 : 0) != 0)
#define G6_SELECT_ZERO(cond)             (((cond) ? 1 : 0) == 0)
#define G6_ENUM_BOOL(cond)               ((cond) ? G6_BOOL_TRUE : G6_BOOL_FALSE)
#define G6_ENUM_ZERO(cond)               (G6_ENUM_BOOL(cond) == G6_BOOL_FALSE)
#define G6_IN_RANGE_U32(val, base, span) (((u32)((val) - (base))) <= (u32)(span))

#define G6_FX32_SHIFT                    12
#define G6_FX32_HALF                     2048
#define G6_FX32_ONE                      4096
#define G6_FX32_MUL(a, b)                ((s32)(((s64)(a) * (b) + G6_FX32_HALF) >> G6_FX32_SHIFT))
#define G6_FX32_MUL_TRUNC(a, b)          (((a) * (b)) >> G6_FX32_SHIFT)
#define G6_TRIG_PAIR(ang)                ((((u16)(ang)) >> 4) * 2)
#define G6_TRIG_PAIR_S32(ang)            (((ang) >> 4) * 2)

#define G6_AS_U8(v)                      ((u8)(v))
#define G6_AS_S8(v)                      ((s8)(v))
#define G6_AS_U16(v)                     ((u16)(v))
#define G6_AS_S16(v)                     ((s16)(v))
#define G6_AS_U32(v)                     ((u32)(v))
#define G6_AS_S32(v)                     ((s32)(v))
#define G6_AS_VOID_PTR(v)                ((void *)(v))
#define G6_AS_U8_PTR(v)                  ((u8 *)(v))
#define G6_AS_MTX44_PTR(v)               ((MtxFx44 *)(v))
#define G6_AS_MTX43_PTR(v)               ((MtxFx43 *)(v))
#define G6_AS_VEC3_PTR(v)                ((VecFx32 *)(v))
#define G6_AS_CONST_VEC3_PTR(v)          ((const VecFx32 *)(v))
#define G6_VOL_LOAD_U32(ref)             (*(volatile u32 *)&(ref))
#define G6_VOL_LOAD_S32(ref)             (*(volatile s32 *)&(ref))
#define G6_VOL_LOAD_PTR(ref)             (*(void *volatile *)&(ref))
#define G6_VOL_LOAD_TYPE(ptr)            (((volatile G6DamagePopupEntry *)(ptr))->type)

#define G6_VTABLE_CALL_0(obj, slot)      (((void (*)(void *))(*(void ***)(obj))[(slot)])((obj)))
#define G6_VTABLE_READ_POS(obj, out_v)   (((void (*)(VecFx32 *, void *))(*(void ***)(obj))[7])((out_v), (obj)))

#define G6_AS_PLAYER(p)                  ((G6PlayerActor *)(p))
#define G6_AS_GIMMICK_NODE(p)            ((G6FieldGimmickNode *)(p))
#define G6_AS_AURA_EFFECT(p)             ((G6AuraEffect *)(p))
#define G6_AS_EFFECT_ACTOR(p)            ((G6EffectActor *)(p))
#define G6_AS_EVENT_SAVE_MGR(p)          ((G6EventSaveBuf *)(p))
#define G6_AS_PARTY_PEER_SLOT(mgr, off)  ((G6PartyPeerSlot *)((u8 *)(mgr) + (off)))
#define G6_PARTY_PEER_KEY(mgr, off)      (((u8 *)(mgr) + 144) + (off))
#define G6_AS_WEIGHTED_PTRS(p)           ((G6WeightedEntry **)(p))
#define G6_AS_DROP_SLOT_PTR(p)           ((G6TriggerSlotObj *)(p))
#define G6_AS_EFFECT_POOL_PAYLOAD0(p)    ((G6EffectPoolPayload0 *)(p))
#define G6_AS_EFFECT_POOL_PAYLOAD1(p)    ((G6EffectPoolPayload1 *)(p))

/* =========================================================================
 * Domain Constants
 * ========================================================================= */
#define G6_AURA_EFFECT_SIZE              (71u * 4u)
#define G6_ENTITY_SLOT_COUNT             5
#define G6_ENTITY_TICK_ENABLE_BIT        0x04000000u
#define G6_ENTITY_SLOT_SKIP_BASE_BIT     6
#define G6_PLAYER_SUB_SLOT_COUNT         4
#define G6_RENDER_ANIM_SLOT_COUNT        5
#define G6_MTX43_BYTE_STRIDE             48u
#define G6_MTX33_BYTE_STRIDE             36u
#define G6_MTX_BUF_ALIGN                 16u
#define G6_DAMAGE_POPUP_SLOTS            20
#define G6_DAMAGE_POPUP_MAX_VAL          9999
#define G6_DAMAGE_POPUP_DEFAULT_TIMER    30
#define G6_DAMAGE_POPUP_LONG_TIMER       45
#define G6_DAMAGE_POPUP_Y_CLAMP          (30 << 14)
#define G6_DAMAGE_POPUP_Y_CLAMP_STATIC   0x78000
#define G6_DAMAGE_POPUP_DIGIT_COUNT      4
#define G6_HUD_NUMBER_MAX_DIGITS         10
#define G6_QUEST_SLOT_COUNT              3
#define G6_QUEST_SLOT_STRIDE             44u
#define G6_PARTY_MEMBER_COUNT            4
#define G6_NET_PEER_SLOT_LIMIT           3
#define G6_ROOM_LINK_DIRS                4
#define G6_EFFECT_FLAG_NO_LIFE           0x00800000u
#define G6_EFFECT_FLAG_ATTACHED          0x08000000u
#define G6_HAZARD_SPIKE_RISE_STEPS       5
#define G6_HAZARD_SPIKE_STEP_Y           (-1228)
#define G6_BOSS_MARKER_PEAK_SCALE        1365
#define G6_BOSS_MARKER_HOLD_FRAMES       90
#define G6_BOSS_MARKER_STEP_SPEED        682

/* =========================================================================
 * Shared POD / Block Copy Helper Types
 * ========================================================================= */
typedef struct G6Key4 {
    u8 bytes[4];
} G6Key4;

typedef struct G6U8x4 {
    u8 v[4];
} G6U8x4;

typedef struct G6U16x4 {
    u16 v[4];
} G6U16x4;

typedef struct G6U16x6 {
    u16 v[6];
} G6U16x6;

typedef struct G6U16x8 {
    u16 v[8];
} G6U16x8;

typedef struct G6U16x10 {
    u16 v[10];
} G6U16x10;

typedef struct G6U32x8 {
    u32 v[8];
} G6U32x8;

typedef struct G6ColCircleShape {
    u32 head;
    G6U32x8 body;
} G6ColCircleShape;

typedef struct G6Mat43Raw {
    u32 w[12];
} G6Mat43Raw;

typedef struct G6Mat33Raw {
    u32 w[9];
} G6Mat33Raw;

typedef struct G6Mat43S32 {
    s32 w[12];
} G6Mat43S32;

typedef struct G6Mat33S32 {
    s32 w[9];
} G6Mat33S32;

typedef struct G6VtableObj {
    void **vtable;
} G6VtableObj;

/* =========================================================================
 * Subsystem 2: Stage Shutdown, Camera, PlayerActor & RenderModel
 * ========================================================================= */
typedef struct G6StageCameraMgr {
    u8 _pad_00[0x24];
    u32 active_flags;            /* +0x24 */
    u8 _pad_28[0x18];
    G6VtableObj *slots[9];       /* +0x40..+0x63 */
    u32 selected_idx;            /* +0x64 */
} G6StageCameraMgr;

typedef struct G6StageDataMgr {
    u8 _pad_00[0x10];
    u32 stage_key_a;             /* +0x10 */
    u32 stage_key_b;             /* +0x14 */
    u8 _pad_18[0x54];
    u32 switch_state_base;       /* +0x6c */
} G6StageDataMgr;

typedef struct G6StageCamera {
    void *vtable;                /* +0x00 */
    fx32 fovy_sin;               /* +0x04 */
    fx32 fovy_cos;               /* +0x08 */
    fx32 aspect;                 /* +0x0c */
    fx32 near_z;                 /* +0x10 */
    fx32 far_z;                  /* +0x14 */
    VecFx32 eye_pos;             /* +0x18 */
    VecFx32 target_pos;          /* +0x24 */
    VecFx32 up_vec;              /* +0x30 */
} G6StageCamera;

typedef struct G6CameraDirtyState {
    u8 _pad_00[0x7c];
    u32 dirty_flags;             /* +0x7c */
} G6CameraDirtyState;

typedef struct G6EntitySetupObj {
    u32 header[9];               /* +0x00..+0x23 */
    u32 template_slot;           /* +0x24 */
} G6EntitySetupObj;

typedef struct G6ModelHandle {
    u8 _pad_00[0x18];
    u32 render_flags;            /* +0x18 */
} G6ModelHandle;

typedef struct G6PlayerSyncPosRec {
    u32 pos_x;
    u32 pos_z;
    u16 yaw;
    u16 reserved;
} G6PlayerSyncPosRec;

typedef struct G6PlayerActor {
    void *vtable_main;           /* +0x00 */
    u8 _pad_04[0x1c];
    void *vtable_sub;            /* +0x20 */
    u8 net_sub[0x68];            /* +0x24..+0x8b */
    G6ModelHandle *model;        /* +0x8c */
    u8 _pad_90[0x0c];
    VecFx32 world_pos;           /* +0x9c */
    VecFx32 prev_pos;            /* +0xa8 */
    VecFx32 sync_pos;            /* +0xb4 */
    u16 yaw;                     /* +0xc0 */
    u16 target_yaw;              /* +0xc2 */
    u8 _pad_c4[0x2c];
    void *vtable_actor;          /* +0xf0 */
    u32 _unk_f4;                 /* +0xf4 */
    u32 actor_flags;             /* +0xf8 */
    u32 actor_id;                /* +0xfc */
    u8 _pad_100[0x28];
    VecFx32 safe_pos;            /* +0x128 */
    u8 _pad_134[0x0a];
    u16 fallback_yaw;            /* +0x13e */
    u8 _pad_140[0x0e];
    u8 status_block[0x32];       /* +0x14e */
    u8 action_queue_a[0x10];     /* +0x180 */
    u8 action_queue_b[0x20];     /* +0x190 */
    void *mag_primary;           /* +0x1b0 */
    void *mag_secondary;         /* +0x1b4 */
    u8 _pad_1b8[0x88];
    s32 action_state;            /* +0x240 */
    u8 _pad_244[0x08];
    void *vtable_local;          /* +0x24c */
    u8 _pad_250[0x08];
    u16 remote_yaw;              /* +0x258 */
    u8 remote_mode;              /* +0x25a */
    u8 _pad_25b[0x39];
    void *effect_ctrl;           /* +0x294 */
    void *sub_players[4];        /* +0x298 */
    u8 _pad_2a8[0x904];
    s32 col_handle;              /* +0xbac */
} G6PlayerActor;

typedef struct G6PlayerAppearance {
    G6U16x4 group_a;             /* +0x00 */
    G6U16x6 group_b;             /* +0x08 */
    G6U16x6 group_c;             /* +0x14 */
    G6U16x10 group_d;            /* +0x20 */
    G6U16x10 group_e;            /* +0x34 */
    G6U16x6 group_f;             /* +0x48 */
    G6U16x6 group_g;             /* +0x54 */
    u32 flags;                   /* +0x60 */
    G6U8x4 color_a;              /* +0x64 */
    u8 attr_0;                   /* +0x68 */
    u8 attr_1;                   /* +0x69 */
    u8 attr_2;                   /* +0x6a */
    u8 attr_3;                   /* +0x6b */
    G6U8x4 color_b;              /* +0x6c */
    G6U8x4 color_c;              /* +0x70 */
    G6U8x4 color_d;              /* +0x74 */
    G6U8x4 color_e;              /* +0x78 */
    u16 style_a;                 /* +0x7c */
    u8 part_0;                   /* +0x7e */
    u8 part_1;                   /* +0x7f */
    u8 part_2;                   /* +0x80 */
    u8 part_3;                   /* +0x81 */
    u16 style_b;                 /* +0x82 */
} G6PlayerAppearance;

typedef struct G6ModelResHeader {
    u8 _pad_00[0x41];
    u8 node_count;               /* +0x41 */
} G6ModelResHeader;

typedef struct G6RenderModelEx {
    void *vtable;                /* +0x00 */
    u8 _pad_04[0x14];
    u32 render_flags;            /* +0x18 */
    u8 _pad_1c[0x08];
    u8 render_obj[4];            /* +0x24 */
    G6ModelResHeader *model_res; /* +0x28 */
    u8 _pad_2c[0xa0];
    u32 anim_slots[5];           /* +0xcc..+0xdf */
    s32 anim_scale;              /* +0xe0 */
    u8 anim_state;               /* +0xe4 */
    u8 node_count;               /* +0xe5 */
    s16 anim_flags;              /* +0xe6 */
    u32 user_param;              /* +0xe8 */
    s32 state_a;                 /* +0xec */
    s32 state_b;                 /* +0xf0 */
    void *mtx43_buf;             /* +0xf4 */
    void *mtx33_buf;             /* +0xf8 */
    s32 state_c;                 /* +0xfc */
    s32 state_d;                 /* +0x100 */
    s32 state_e;                 /* +0x104 */
    s32 state_f;                 /* +0x108 */
    MtxFx33 basis_mtx;           /* +0x10c */
} G6RenderModelEx;

/* =========================================================================
 * Subsystem 3: Effect, Aura & Hazard Controllers
 * ========================================================================= */
typedef struct G6AnimCtrlSlot {
    u32 _unk_00;                 /* +0x00 */
    u32 flags;                   /* +0x04 */
    u8 _pad_08[0x10];
    u32 saved_val;               /* +0x18 */
    u32 _unk_1c;                 /* +0x1c */
    u32 fallback_val;            /* +0x20 */
} G6AnimCtrlSlot;

typedef struct G6EffectActor {
    u8 _pad_00[0x8c];
    void *model;                 /* +0x8c */
    u8 _pad_90[0x30];
    u16 yaw;                     /* +0xc0 */
} G6EffectActor;

typedef struct G6EffectSpawnReq {
    u16 id_a;                    /* +0x00 */
    u16 id_b;                    /* +0x02 */
    u16 sub_ids[5];              /* +0x04..+0x0d */
    u16 _pad_0e;                 /* +0x0e */
    s32 delay_frames;            /* +0x10 */
    s32 life_frames;             /* +0x14 */
    s32 speed_fx;                /* +0x18 */
    u32 spawn_flags;             /* +0x1c */
    VecFx32 pos;                 /* +0x20 */
    VecFx32 scale;               /* +0x2c */
    u16 rot_x;                   /* +0x38 */
    u16 rot_y;                   /* +0x3a */
    u16 rot_z;                   /* +0x3c */
    u16 rot_pad;                 /* +0x3e */
    s32 attach_kind;             /* +0x40 */
    s32 attach_slot;             /* +0x44 */
    s32 attach_bone;             /* +0x48 */
    s32 attach_extra;            /* +0x4c */
    s32 param_a;                 /* +0x50 */
    s32 effect_kind;             /* +0x54 */
    s32 owner_id;                /* +0x58 */
    s32 param_b;                 /* +0x5c */
    s32 param_c;                 /* +0x60 */
} G6EffectSpawnReq;

typedef struct G6AuraEffect {
    u8 _pad_00[0x04];
    s32 mode;                    /* +0x04 */
    s32 timer;                   /* +0x08 */
    u8 _pad_0c[0x24];
    void *model_actor;           /* +0x30 */
    u8 sub_base[0x10];           /* +0x34..+0x43 */
    s32 delay_fx;                /* +0x44 */
    s32 life_fx;                 /* +0x48 */
    u32 speed_fx;                /* +0x4c */
    VecFx32 scale;               /* +0x50 */
    VecFx32 pos;                 /* +0x5c */
    u16 rot_x;                   /* +0x68 */
    u16 rot_y;                   /* +0x6a */
    u16 rot_z;                   /* +0x6c */
    u16 _pad_6e;                 /* +0x6e */
    G6Mat33S32 orient_mtx;       /* +0x70..+0x93 */
    u8 _pad_94[0x04];
    s32 attach_kind;             /* +0x98 */
    s32 attach_a;                /* +0x9c */
    s32 attach_b;                /* +0xa0 */
    u8 _pad_a4[0x04];
    s32 remain_frames;           /* +0xa8 */
    s32 step_kind;               /* +0xac */
    u8 _pad_b0[0x04];
    s32 aux_timer;               /* +0xb4 */
    u8 _pad_b8[0x18];
    u8 link_sub[0x10];           /* +0xd0 */
    s32 state_flag;              /* +0xe0 */
    u32 ctrl_flags;              /* +0xe4 */
    s32 owner_actor_id;          /* +0xe8 */
    s32 aux_handle;              /* +0xec */
    u8 _pad_f0[0x10];
    u32 delay_val;               /* +0x100 */
    s32 variant_id;              /* +0x104 */
    s32 sub_counter;             /* +0x108 */
    u32 zone_words[13];          /* +0x10c..+0x13f */
    u8 shape_hdr[8];             /* +0x140..+0x147 */
    u32 shape_scale;             /* +0x148 */
    u32 shape_head;              /* +0x14c */
    G6U32x8 shape_body;          /* +0x150..+0x16f */
    u8 _pad_170[0x04];
    u32 shape_sentinel;          /* +0x174 */
} G6AuraEffect;

typedef struct G6AuraInitView {
    u8 _pad_00[0x50];
    VecFx32 scale;               /* +0x50 */
    VecFx32 pos;                 /* +0x5c */
    u8 _pad_68[0x40];
    s32 remain_frames;           /* +0xa8 */
    s32 step_kind;               /* +0xac */
    u8 _pad_b0[0x04];
    s32 aux_timer;               /* +0xb4 */
    u8 _pad_b8[0x30];
    s32 owner_actor_id;          /* +0xe8 */
    u8 _pad_ec[0x18];
    s32 variant_id;              /* +0x104 */
    s32 sub_counter;             /* +0x108 */
    u8 _pad_10c[0x04];
    VecFx32 saved_scale;         /* +0x110 */
} G6AuraInitView;

typedef struct G6EntityTickObj {
    u8 _pad_00[0x30];
    void *slot_base;             /* +0x30 */
    u8 _pad_34[0x78];
    u32 tick_mode;               /* +0xac */
    u8 _pad_b0[0x34];
    u32 tick_flags;              /* +0xe4 */
} G6EntityTickObj;

typedef struct G6HazardEffect {
    u8 _pad_00[0x30];
    void *actor_node;            /* +0x30 */
    u8 _pad_34[0x1c];
    VecFx32 velocity_pos;        /* +0x50 */
    VecFx32 world_pos;           /* +0x5c */
    u8 _pad_68[0x08];
    G6Mat33S32 orient_mtx;       /* +0x70 */
    u8 _pad_94[0x14];
    s32 remain_frames;           /* +0xa8 */
    u8 _pad_ac[0x38];
    u32 hazard_flags;            /* +0xe4 */
    u8 _pad_e8[0x1c];
    VecFx32 base_pos;            /* +0x104 */
    s32 step_or_init;            /* +0x110 */
    s32 rise_idx_or_flag;        /* +0x114 */
    s32 phase_or_init;           /* +0x118 */
    u16 cb_enabled;              /* +0x11c */
} G6HazardEffect;

typedef struct G6HazardAnimEffect {
    u8 _pad_00[0x30];
    void *actor_node;            /* +0x30 */
    u8 _pad_34[0x1c];
    VecFx32 scale;               /* +0x50 */
    u8 _pad_5c[0xa8];
    VecFx32 step_delta;          /* +0x104 */
    s32 initialized;             /* +0x110 */
    u16 has_callback;            /* +0x114 */
    u16 _pad_116;
    s32 phase_base;              /* +0x118 */
} G6HazardAnimEffect;

/* =========================================================================
 * Subsystem 5: Weighted Tables, BGM Sequencer, Damage Popups & Net Sync
 * ========================================================================= */
typedef struct G6WeightedEntry {
    u32 id;
    u32 weight;
    s8 mode;
    u8 _pad[3];
} G6WeightedEntry;

typedef struct G6WeightedTable {
    u32 header_val;
    G6WeightedEntry *entries;
    s32 count;
} G6WeightedTable;

typedef struct G6BgmTrackCfg {
    u32 _unk_00;                 /* +0x00 */
    s32 normal_base_id;          /* +0x04 */
    s32 battle_base_id;          /* +0x08 */
    u8 _pad_0c[0x08];
    s32 boss_base_id;            /* +0x14 */
    u8 _pad_18[0x08];
    s32 normal_loop_len;         /* +0x20 */
    u8 _pad_24[0x04];
    s32 boss_loop_len;           /* +0x28 */
    u8 _pad_2c[0x04];
    s32 **measure_tables;        /* +0x30 */
} G6BgmTrackCfg;

typedef struct G6BgmSequencer {
    u32 _unk_00;                 /* +0x00 */
    s32 current_seq_id;          /* +0x04 */
    s32 normal_step;             /* +0x08 */
    s32 trans_step;              /* +0x0c */
    s32 boss_step;               /* +0x10 */
    s32 mode;                    /* +0x14 */
    u32 _unk_18;                 /* +0x18 */
    G6BgmTrackCfg *cfg;          /* +0x1c */
    s32 measure_limit;           /* +0x20 */
    u32 _unk_24;                 /* +0x24 */
    s32 boss_active;             /* +0x28 */
    s32 measure_tick;            /* +0x2c */
} G6BgmSequencer;

typedef struct G6DamagePopupEntry {
    s32 type;                    /* +0x00 */
    VecFx32 pos;                 /* +0x04 */
    s32 value;                   /* +0x10 */
    s32 timer;                   /* +0x14 */
    s16 offset_x;                /* +0x18 */
    s16 offset_y;                /* +0x1a */
    s16 style;                   /* +0x1c */
    s16 _pad_1e;                 /* +0x1e */
} G6DamagePopupEntry;

typedef struct G6PopupDrawReq {
    u16 glyph_id;                /* +0x00 */
    u16 palette;                 /* +0x02 */
    u16 alpha;                   /* +0x04 */
    u16 flags;                   /* +0x06 */
    fx32 pos_x;                  /* +0x08 */
    fx32 pos_y;                  /* +0x0c */
} G6PopupDrawReq;

typedef struct G6PopupDrawReqStatic {
    u16 glyph_id;                /* +0x00 */
    u16 palette;                 /* +0x02 */
    s32 alpha_flags;             /* +0x04 */
    fx32 pos_x;                  /* +0x08 */
    fx32 pos_y;                  /* +0x0c */
} G6PopupDrawReqStatic;

typedef struct G6DamagePopupMgr {
    u8 _pad_00[0x280];
    s32 draw_layer;              /* +0x280 */
} G6DamagePopupMgr;

typedef struct G6EffectPoolPayload0 {
    s32 value_a;                 /* +0x00 */
} G6EffectPoolPayload0;

typedef struct G6EffectPoolPayload1 {
    u16 param_h;                 /* +0x00 */
    u16 _pad_02;
    s32 value_a;                 /* +0x04 */
    s32 value_b;                 /* +0x08 */
} G6EffectPoolPayload1;

typedef struct G6EffectPoolDesc {
    s8 kind;                     /* +0x00 */
    s8 bone_idx;                 /* +0x01 */
    u8 _pad_02[2];
    void *payload;               /* +0x04 */
} G6EffectPoolDesc;

typedef struct G6EffectPoolRes {
    u8 _pad_00[0x18];
    G6EffectPoolDesc *descs;     /* +0x18 */
} G6EffectPoolRes;

typedef struct G6EffectPoolBone {
    u8 _pad_00[0x08];
    s16 bone_id;                 /* +0x08 */
} G6EffectPoolBone;

typedef struct G6EffectPoolSlot {
    u32 _unk_00;                 /* +0x00 */
    s32 mode_flags;              /* +0x04 */
    u8 _pad_08[0x0a];
    s8 state_bits;               /* +0x12 */
    u8 _pad_13;
    u8 desc_index;               /* +0x14 */
    u8 _pad_15;
    s16 bone_id;                 /* +0x16 */
    u8 _pad_18[0x0c];
    s32 payload_kind;            /* +0x24 */
    s32 param_a;                 /* +0x28 */
    s32 param_b;                 /* +0x2c */
    s16 param_h;                 /* +0x30 */
    u16 _pad_32;                 /* +0x32 */
} G6EffectPoolSlot;              /* 52 bytes */

typedef struct G6EffectPoolMgr {
    u8 _pad_00[0x14];
    G6EffectPoolRes *resource;   /* +0x14 */
    u8 _pad_18[0x4c];
    u8 state_sub[0x44];          /* +0x64..+0xa7 */
    G6EffectPoolSlot *slots;     /* +0xa8 */
    s32 slot_count;              /* +0xac */
} G6EffectPoolMgr;

typedef struct G6NetPeerStatusPkt {
    s8 msg_type;                 /* +0x00 */
    s8 sender_slot;              /* +0x01 */
    u8 _pad_02[2];
    s32 peer_slot;               /* +0x04 */
    s8 peer_states[4];           /* +0x08 */
} G6NetPeerStatusPkt;

typedef struct G6NetSessionCtrl {
    u8 _pad_00[0x168];
    s8 peer_status[4];           /* +0x168 */
    s32 peer_limit;              /* +0x16c */
} G6NetSessionCtrl;

typedef struct G6NetPlayerStats {
    s32 field_a;                 /* +0x00 */
    u16 h04;                     /* +0x04 */
    u16 h06;                     /* +0x06 */
    s32 field_b;                 /* +0x08 */
    u16 h0c;                     /* +0x0c */
    u16 h0e;                     /* +0x0e */
    u16 h10;                     /* +0x10 */
    u16 h12;                     /* +0x12 */
    u16 h14;                     /* +0x14 */
    u16 h16;                     /* +0x16 */
    u16 h18;                     /* +0x18 */
    G6U16x4 blk_a;               /* +0x1a (8 bytes) */
    G6U16x8 blk_b;               /* +0x22 (16 bytes) */
    u16 h32;                     /* +0x32 */
    u16 h34;                     /* +0x34 */
    u16 h36;                     /* +0x36 */
    G6U16x4 blk_c;               /* +0x38 (8 bytes) */
} G6NetPlayerStats;

typedef struct G6NetEquipData {
    s16 h[5];
    s8 b0[5];
    u8 u[4];
    s8 b1[5];
} G6NetEquipData;

typedef struct G6NetEquipExtra {
    s32 a;
    s32 b;
    s8 c[4];
} G6NetEquipExtra;

typedef struct G6NetEquipPacket {
    u8 type;
    u8 flags;
    u8 group;
    u8 subtype;
    s32 actor_id;
    G6NetEquipData data;
    G6NetEquipExtra extra;
} G6NetEquipPacket;

/* =========================================================================
 * Subsystem 6: Field Gimmicks, Traps, RoomGen, Party & Boss Indicators
 * ========================================================================= */
typedef struct G6FieldPropSource {
    s8 spawn_kind;               /* +0x00 */
    s8 model_id;                 /* +0x01 */
    u8 _pad_02[0x16];
    s32 scale_fx;                /* +0x18 */
} G6FieldPropSource;

typedef struct G6FieldPropDesc {
    u8 _pad_00[0x0c];
    G6FieldPropSource *source;   /* +0x0c */
} G6FieldPropDesc;

typedef struct G6FieldPropOut {
    s32 reserved;                /* +0x00 */
    s32 handle_id;               /* +0x04 */
    void *effect_ptr;            /* +0x08 */
} G6FieldPropOut;

typedef struct G6FieldPropActor {
    u8 _pad_00[0x50];
    VecFx32 scale;               /* +0x50 */
} G6FieldPropActor;

typedef struct G6GimmickParamBlock {
    s8 param_type;               /* +0x00 */
    s8 active_flag;              /* +0x01 */
    u8 _pad_02[2];
    s32 model_param;             /* +0x04 */
    u8 slot_c[8];                /* +0x08 */
    u8 slot_a[8];                /* +0x10 */
    u8 slot_b[8];                /* +0x18 */
    u8 slot_d[8];                /* +0x20 */
} G6GimmickParamBlock;

typedef struct G6GimmickSwitchParam {
    u8 trigger_cfg[8];           /* +0x00 */
    s16 linked_id;               /* +0x08 */
} G6GimmickSwitchParam;

typedef struct G6GimmickBoxParam {
    u8 trigger_cfg[8];           /* +0x00 */
    s8 link_mode;                /* +0x08 */
} G6GimmickBoxParam;

typedef struct G6GimmickWarpParam {
    s16 marker_id;               /* +0x00 */
} G6GimmickWarpParam;

typedef struct G6GimmickSourceWrap {
    void *param_ptr;             /* +0x00 */
    u8 _pad_04[0x0c];
    u16 warp_angle;              /* +0x10 */
    s8 init_mode;                /* +0x12 */
} G6GimmickSourceWrap;

typedef struct G6FieldDoorObj {
    void *vtable_main;           /* +0x00 */
    G6GimmickSourceWrap *source; /* +0x04 */
    u8 _pad_08[0x28];
    void *vtable_sub;            /* +0x30 */
    u8 _pad_34[0x0c];
    s16 state_a;                 /* +0x40 */
    s16 state_mode;              /* +0x42 */
    G6GimmickParamBlock *params; /* +0x44 */
    void *owner_link;            /* +0x48 */
    u8 area_flag;                /* +0x4c */
    s8 active_flag;              /* +0x4d */
    u8 _pad_4e[2];
    s32 door_flags;              /* +0x50 */
    u8 cond_a[8];                /* +0x54 */
    u8 cond_b[8];                /* +0x5c */
    u8 cond_c[8];                /* +0x64 */
    u8 cond_d[8];                /* +0x6c */
    s32 sub_handle;              /* +0x74 */
} G6FieldDoorObj;

typedef struct G6FieldWarpObj {
    void *vtable_main;           /* +0x00 */
    G6GimmickSourceWrap *source; /* +0x04 */
    u8 _pad_08[0x28];
    G6GimmickWarpParam *params;  /* +0x30 */
} G6FieldWarpObj;

typedef struct G6FieldSwitchObj {
    void *vtable_main;           /* +0x00 */
    G6GimmickSourceWrap *source; /* +0x04 */
    u8 _pad_08[0x28];
    void *vtable_sub;            /* +0x30 */
    u8 _pad_34[0x0c];
    s16 state_a;                 /* +0x40 */
    s16 state_mode;              /* +0x42 */
    G6GimmickSwitchParam *params;/* +0x44 */
    void *link_cond;             /* +0x48 */
    s16 link_ids[4];             /* +0x4c..+0x53 */
    s32 switch_state;            /* +0x54 */
    u8 base_cond[8];             /* +0x58 */
} G6FieldSwitchObj;

typedef struct G6FieldBoxObj {
    void *vtable_main;           /* +0x00 */
    G6GimmickSourceWrap *source; /* +0x04 */
    u8 _pad_08[0x28];
    G6GimmickBoxParam *params;   /* +0x30 */
    s32 owner_handle;            /* +0x34 */
    s32 box_state;               /* +0x38 */
    void *link_cond;             /* +0x3c */
    s32 aux_id;                  /* +0x40 */
    s32 box_flags;               /* +0x44 */
} G6FieldBoxObj;

typedef struct G6QuestSlotEntry {
    u32 state_a;                 /* +0x00 */
    u32 state_b;                 /* +0x04 */
    u32 bit_flags;               /* +0x08 */
    s32 id_a;                    /* +0x0c */
    s32 id_b;                    /* +0x10 */
    u32 values[2];               /* +0x14..+0x1b */
    u8 sub_obj[16];              /* +0x1c..+0x2b */
} G6QuestSlotEntry;              /* 44 bytes */

typedef struct G6QuestSlotList {
    G6QuestSlotEntry slots[3];   /* +0x00..+0x83 (132 bytes) */
    u32 active_count;            /* +0x84 */
} G6QuestSlotList;

typedef struct G6EventSceneState {
    u16 scene_flags;             /* +0x00 */
    u8 _pad_02[0x12];
    s32 event_id;                /* +0x14 */
    s8 notify_party;             /* +0x18 */
} G6EventSceneState;

typedef struct G6EventSaveBuf {
    u8 _pad_00[0xd28];
    u8 event_log_slot[4];        /* +0xd28 (3368) */
} G6EventSaveBuf;

typedef struct G6ParticipantObj {
    void *vtable_main;           /* +0x00 */
    u8 _pad_04[0x1c];
    void *vtable_sub;            /* +0x20 */
    u8 _pad_24[0x68];
    G6ModelHandle *model;        /* +0x8c */
    u8 _pad_90[0x0c];
    VecFx32 cur_pos;             /* +0x9c */
    u8 _pad_a8[0x0c];
    VecFx32 prev_pos;            /* +0xb4 */
    u8 _pad_c0[0x30];
    s32 active_flag;             /* +0xf0 */
    s32 state_a;                 /* +0xf4 */
    s32 state_b;                 /* +0xf8 */
    u16 slot_ids[2];             /* +0xfc */
} G6ParticipantObj;

typedef struct G6SwitchSyncPacket {
    s8 msg_type;                 /* +0x00 */
    s8 sender_id;                /* +0x01 */
    u8 _pad_02[2];
    u8 obj_key[4];               /* +0x04 */
    u16 item_code;               /* +0x08 */
    s8 target_id;                /* +0x0a */
    s8 sync_mode;                /* +0x0b */
} G6SwitchSyncPacket;

typedef struct G6SwitchReplyPacket {
    u8 header[8];                /* +0x00 */
    u16 item_code;               /* +0x08 */
    u8 sender_id;                /* +0x0a */
    u8 reserved;                 /* +0x0b */
} G6SwitchReplyPacket;

typedef struct G6RoomCell {
    u8 flags;                    /* +0x00 */
    s8 room_id;                  /* +0x01 */
    u8 exit_count;               /* +0x02 */
    s8 depth;                    /* +0x03 */
    u8 _pad_04[4];
    s32 entry_dir;               /* +0x08 */
    s8 grid_x;                   /* +0x0c */
    s8 grid_y;                   /* +0x0d */
    u8 _pad_0e[2];
    s8 links[4];                 /* +0x10 */
} G6RoomCell;

typedef struct G6RoomGenerator {
    u8 _pad_00[0x0c];
    u8 open_list[0x54];          /* +0x0c */
    u8 all_list[0x54];           /* +0x60 */
    u8 grid_data[0x7c4];         /* +0xb4..+0x877 */
    s32 next_room_id;            /* +0x878 (2168) */
    u8 _pad_87c[0x14];
    s32 min_x;                   /* +0x890 (2192) */
    s32 max_x;                   /* +0x894 (2196) */
    s32 min_y;                   /* +0x898 (2200) */
    s32 max_y;                   /* +0x89c (2204) */
} G6RoomGenerator;

typedef struct G6PartyAreaSyncPkt {
    u32 header;                  /* +0x00 */
    s32 member_id;               /* +0x04 */
    u8 area_key[4];              /* +0x08 */
} G6PartyAreaSyncPkt;

typedef struct G6PartyPeerSlot {
    u8 _pad_00[0x88];
    s32 member_id;               /* +0x88 (136) */
    G6PlayerActor *actor;        /* +0x8c (140) */
    u8 area_key[4];              /* +0x90 (144) */
} G6PartyPeerSlot;

typedef struct G6PartyStateMgr {
    u8 _pad_00[0x254];
    s32 local_member_id;         /* +0x254 (596) */
    s32 sync_flags;              /* +0x258 (600) */
} G6PartyStateMgr;

typedef struct G6EnemyActorPos {
    u8 _pad_00[0x38];
    VecFx32 pos;                 /* +0x38 (56) */
} G6EnemyActorPos;

typedef struct G6TriggerSlotObj {
    u8 _pad_00[0x140];
    s32 active_flag;             /* +0x140 */
} G6TriggerSlotObj;

typedef struct G6BossMarkerCtrl {
    u8 _pad_00[0x110];
    s32 phase;                   /* +0x110 (272) */
    s32 scale_fx;                /* +0x114 (276) */
    s32 scale_step;              /* +0x118 (280) */
    s32 pulse_val;               /* +0x11c (284) */
    s32 pulse_amp;               /* +0x120 (288) */
    s32 pulse_angle;             /* +0x124 (292) */
    s32 pulse_speed;             /* +0x128 (296) */
    s32 cur_x;                   /* +0x12c (300) */
    s32 cur_y;                   /* +0x130 (304) */
    u8 _pad_134[4];
    s32 state_timer;             /* +0x138 (312) */
    s32 fade_duration;           /* +0x13c (316) */
    u8 _pad_140[0x40];
    s32 target_x;                /* +0x180 (384) */
    s32 target_y;                /* +0x184 (388) */
} G6BossMarkerCtrl;

/* =========================================================================
 * Symbol Bridges: Batch 14B Authored Functions (120 functions)
 * ========================================================================= */

/* Subsystem 1: Virtual Interface No-Op Hooks (55) */
#define NetMesh_NoOpHookA                FUN_02030b68
#define StageObj_NoOpHookA               FUN_02030d58
#define StageObj_NoOpHookB               FUN_02030d84
#define StageObj_NoOpHookC               FUN_02030d94
#define StageObj_NoOpHookD               FUN_02030f4c
#define StageObj_NoOpHookE               FUN_02030f50
#define StageMgr_NoOpHook                FUN_0203155c
#define StageCamera_NoOpHookA            FUN_020346e4
#define StageCamera_NoOpHookB            FUN_020346f4
#define ActorAnim_NoOpHookA              FUN_0203595c
#define ActorAnim_NoOpHookB              FUN_02035b98
#define ActorAi_NoOpHook                 FUN_020362ac
#define StageCol_NoOpHookA               FUN_02037664
#define StageDrop_NoOpHookA              FUN_02037734
#define StageDrop_NoOpHookB              FUN_02037738
#define StageDrop_NoOpHookC              FUN_02037740
#define StageDrop_NoOpHookD              FUN_02037744
#define StageDrop_NoOpHookE              FUN_02037748
#define StageDrop_NoOpHookF              FUN_0203774c
#define StageDrop_NoOpHookG              FUN_020378a0
#define StageDrop_NoOpHookH              FUN_020378c4
#define StageDrop_NoOpHookI              FUN_02037908
#define StageDrop_NoOpHookJ              FUN_0203790c
#define StageDrop_NoOpHookK              FUN_0203795c
#define StageDrop_NoOpHookL              FUN_02037964
#define LocalPlayer_VariadicNoOp         FUN_0203caa0
#define PlayerActor_NoOpHookA            FUN_0203cfd4
#define PlayerActor_NoOpHookB            FUN_0203cfd8
#define PlayerActor_NoOpHookC            FUN_0203cfdc
#define PlayerAction_NoOpHook            FUN_0203da90
#define PlayerCombo_NoOpHook             FUN_0203df78
#define PlayerState_NoOpHookA            FUN_0203e524
#define PlayerState_NoOpApplyAngle       FUN_0203e528
#define PlayerState_NoOpHookB            FUN_0203e52c
#define StageSubMgr_NoOpHookA            FUN_02040224
#define StageSubMgr_NoOpHookB            FUN_02040228
#define StageSubMgr_NoOpHookC            FUN_020403cc
#define AreaCamNode_NoOpHookA            FUN_02040a40
#define AreaCamNode_NoOpHookB            FUN_02040a44
#define AreaCamNode_NoOpHookC            FUN_02040a48
#define AreaCamNode_NoOpHookD            FUN_02040a4c
#define AreaCamNode_NoOpSetHeading       FUN_02040a50
#define AreaCamNode_NoOpHookE            FUN_02040a54
#define AreaCamNode_NoOpSetResource      FUN_02040a58
#define AreaCamNode_NoOpSetMode          FUN_02040a5c
#define AreaCamNode_NoOpHookF            FUN_02040a60
#define AreaCamNode_NoOpHookG            FUN_02040a64
#define AreaCamNode_NoOpHookH            FUN_02040a68
#define StageReset_NoOpHookA             FUN_02042854
#define StageReset_NoOpHookB             FUN_02042858
#define CombatIf_NoOpOnAttack            FUN_020437d0
#define CombatIf_NoOpOnDefense           FUN_020437d4
#define CombatIf_NoOpOnDamage            FUN_020439a8
#define AuraEffect_NoOpHook              FUN_0204a494
#define ZoneEvent_NoOpHook               FUN_0204f3c4

/* Subsystem 2: Stage Shutdown, Camera, PlayerActor & RenderModel (11) */
#define StageMgr_ShutdownSubsystems      FUN_0203196c
#define StageCamera_ApplyProjection      FUN_02034600
#define EntityObj_ResetAndSeedTemplate   FUN_020381d0
#define PlayerActor_DtorBaseA            FUN_02039578
#define PlayerActor_DtorDelete           FUN_02039640
#define PlayerActor_DtorBaseB            FUN_0203970c
#define PlayerAppearance_Copy            FUN_0203c5e8
#define LocalPlayer_DtorBase             FUN_0203c76c
#define LocalPlayer_DtorDelete           FUN_0203c834
#define RenderModelEx_CtorA              FUN_02041ca0
#define RenderModelEx_CtorB              FUN_02041d80

/* Subsystem 3: Effect, Aura & Hazard Controllers (7) */
#define AnimCtrlSlot_ApplyWithFallback   FUN_02046a78
#define AuraEffect_CreateAndInit         FUN_0204a000
#define AuraEffect_Configure             FUN_0204a084
#define EffectNode_SpawnMode2            FUN_0204b18c
#define EffectNode_SpawnMode3            FUN_0204b29c
#define EntitySlots_TickCounters         FUN_0204bb2c
#define EffectZone_InitShape             FUN_0204fd14

/* Subsystem 4: VRAM & 2D BG Priority Display Presets (13) */
#define VramPreset_SetupModeA            FUN_02051da4
#define VramPreset_SetupModeB            FUN_02051e58
#define VramPreset_SetupModeC            FUN_02051ef8
#define VramPreset_SetupModeD            FUN_02051f94
#define VramPreset_SetupModeE            FUN_0205202c
#define VramPreset_SetupModeF            FUN_020520c4
#define VramPreset_SetupModeG            FUN_0205214c
#define VramPreset_SetupModeH            FUN_020521e8
#define VramPreset_SetupModeI            FUN_0205227c
#define VramPreset_SetupModeJ            FUN_02052310
#define VramPreset_SetupModeK            FUN_020523c4
#define VramPreset_SetupModeL            FUN_02052458
#define VramPreset_SetupModeM            FUN_020524f0

/* Subsystem 5: Weighted Tables, BGM Sequencer, Damage Popups & Net Sync (13) */
#define WeightedTable_DrawResource       FUN_0206da1c
#define ActorAction_QueueOrTransition    FUN_02070768
#define ActorAction_QueryTargetYaw       FUN_0207088c
#define BgmSequencer_AdvanceMeasure      FUN_02070c58
#define DamagePopup_AllocateSlot         FUN_020719d8
#define DamagePopup_DrawAnimatedDigits   FUN_02071d68
#define DamagePopup_DrawStaticDigits     FUN_02071e18
#define EffectPool_AllocSlot             FUN_02072650
#define NetSession_HandlePeerStatus      FUN_02074854
#define NetPlayerStats_Copy              FUN_02074aec
#define RemoteActor_ApplyLocomotion      FUN_02075134
#define NetPlayer_SendEquipSync          FUN_02075910
#define ActorWorld_SyncGroundPosition    FUN_02075ce4

/* Subsystem 6: Field Gimmicks, Traps, RoomGen, Party & Boss Indicators (21) */
#define FieldProp_SpawnAndScale          FUN_020763cc
#define FieldDoor_Ctor                   FUN_02076650
#define FieldWarp_Ctor                   FUN_02076e78
#define FieldSwitch_Ctor                 FUN_02076fe8
#define QuestSlotList_Ctor               FUN_02077794
#define EventScene_TriggerAndNotify      FUN_02078408
#define FieldParticipant_Ctor            FUN_02078e00
#define HudNumber_DrawCounter            FUN_02079160
#define QuestCamera_ResetAndRefresh      FUN_020794d4
#define FieldBox_Ctor                    FUN_020799dc
#define FieldSwitchNet_HandlePacket      FUN_02079f74
#define FieldEffect_SpawnForActor        FUN_0207a120
#define HazardAnim_Update                FUN_0207dc7c
#define HazardSpike_Update               FUN_0207df7c
#define RoomGen_ExpandCell               FUN_0208209c
#define RoomGen_ClassifyCellShape        FUN_020826ec
#define AreaCamNode_RefreshAndUpdate     FUN_020842c8
#define PartyState_HandleAreaSync        FUN_0208601c
#define ActorSpatial_GetWorldPosition    FUN_020866b4
#define EffectTrigger_SpawnPreset        FUN_02087748
#define BossMarker_Update                FUN_02087d50

/* =========================================================================
 * Symbol Bridges: Exact External Global Data Symbols
 * ========================================================================= */
#define g_LocalPlayerVtblMain            DAT_020f70d0
#define g_LocalPlayerVtblSub             DAT_020f70ec
#define g_LocalPlayerVtblActor           DAT_020f71c0
#define g_LocalPlayerVtblLocal           DAT_020f71e4
#define g_RenderModelExVtbl              DAT_020f8e08
#define g_PlayerActorVtblMain            DAT_020f988c
#define g_PlayerActorVtblSub             DAT_020f98a8
#define g_PlayerActorVtblActor           DAT_020f997c
#define g_CameraProjMtx                  DAT_02105724
#define g_CameraViewMtx                  DAT_02105768
#define g_CameraDirtyState               DAT_0210579c
#define g_CameraEyeVec                   DAT_0210595c
#define g_CameraUpVec                    DAT_02105968
#define g_CameraTargetVec                DAT_02105974
#define g_StageMapMgr                    DAT_02108c58
#define g_StageDataMgr                   DAT_02108c64
#define g_StageCameraMgr                 DAT_02108c84
#define g_StageZoneMgr                   DAT_02108cf0
#define g_PlayerActorRegistry            DAT_02108cf4
#define g_StageResourceMgr               DAT_02108d5c
#define g_StageFieldMgr                  DAT_02108d64
#define g_StageBattleMgr                 DAT_02108d68
#define g_LocalPlayerHudLink             DAT_0211a1f4
#define g_TriggerSlotTable               DAT_0211a540
#define g_HazardRngState                 DAT_0211c844

#define g_SinCosTable                    UNK_020ed83c
#define g_FieldDoorVtblMain              UNK_020fa0c8
#define g_FieldDoorVtblSub               UNK_020fa0f0
#define g_FieldWarpVtblMain              UNK_020fa168
#define g_FieldSwitchVtblMain            UNK_020fa1a0
#define g_FieldSwitchVtblSub             UNK_020fa1c4
#define g_ParticipantVtblMain            UNK_020fa294
#define g_ParticipantVtblSub             UNK_020fa2b0
#define g_FieldBoxVtblMain               UNK_020fa3b4
#define g_BossMarkerSnapDist             UNK_020fa988
#define g_DefaultSpawnPos                UNK_020fc958
#define g_FieldSwitchFlagsMgr            UNK_02108c54
#define g_FieldMapMgr                    UNK_02108c58
#define g_FieldDataMgr                   UNK_02108c64
#define g_FieldEventFlagsMgr             UNK_02108c68
#define g_FieldCameraMgr                 UNK_02108c84
#define g_ActorRegistry                  UNK_02108cf4
#define g_BgmBattleStateMgr              UNK_0210e24c
#define g_EventSceneState                UNK_0211a3b8
#define g_EventSceneLogRec               UNK_0211a3c4
#define g_EventPartyFlags                UNK_0211a3d4
#define g_LocalPlayerNetState            UNK_0211a51c
#define g_PartyStateMgr                  UNK_0211a52c

extern u8 DAT_020f70d0[];
extern u8 DAT_020f70ec[];
extern u8 DAT_020f71c0[];
extern u8 DAT_020f71e4[];
extern u8 DAT_020f8e08[];
extern u8 DAT_020f988c[];
extern u8 DAT_020f98a8[];
extern u8 DAT_020f997c[];
extern u8 DAT_02105724[];
extern u8 DAT_02105768[];
extern G6CameraDirtyState DAT_0210579c;
extern u8 DAT_0210595c[];
extern u8 DAT_02105968[];
extern u8 DAT_02105974[];
extern void *DAT_02108c58;
extern G6StageDataMgr *DAT_02108c64;
extern G6StageCameraMgr *DAT_02108c84;
extern void *DAT_02108cf0;
extern void *DAT_02108cf4;
extern void *DAT_02108d5c;
extern void *DAT_02108d64;
extern void *DAT_02108d68;
extern void *DAT_0211a1f4;
extern s32 DAT_0211a540[];
extern u8 DAT_0211c844[];

extern s16 UNK_020ed83c[];
extern u8 UNK_020fa0c8[];
extern u8 UNK_020fa0f0[];
extern u8 UNK_020fa168[];
extern u8 UNK_020fa1a0[];
extern u8 UNK_020fa1c4[];
extern u8 UNK_020fa294[];
extern u8 UNK_020fa2b0[];
extern u8 UNK_020fa3b4[];
extern s32 UNK_020fa988;
extern VecFx32 UNK_020fc958;
extern void *UNK_02108c54;
extern void *UNK_02108c58;
extern G6StageDataMgr *UNK_02108c64;
extern void *UNK_02108c68;
extern void *UNK_02108c84;
extern void *UNK_02108cf4;
extern void *UNK_0210e24c;
extern G6EventSceneState UNK_0211a3b8;
extern u8 UNK_0211a3c4[];
extern s32 UNK_0211a3d4[];
extern u8 UNK_0211a51c[];
extern G6PartyStateMgr *UNK_0211a52c;

/* =========================================================================
 * Symbol Bridges: External Callees
 * ========================================================================= */
#define HudDraw_Begin                    FUN_020144f0
#define HudDraw_End                      FUN_02014714
#define ModelRes_TryInitBounds           FUN_0201cb44
#define FieldObj_BaseCtor                FUN_0203020c
#define FieldObj_GetWorldPos             FUN_020302e8
#define FieldObj_SetDisabled             FUN_020304d8
#define FieldObj_SetInitialOpen          FUN_020304e8
#define FieldObj_GetOwnerId              FUN_0203068c
#define FieldCond_Init                   FUN_020306e4
#define FieldSwitch_GetFlagPtr           FUN_02030a98
#define FieldObj_GetLinkHandle           FUN_02030dd0
#define StageMap_Shutdown                FUN_02030f7c
#define StageMap_RegisterMarker          FUN_02031220
#define StageMap_RegisterWarp            FUN_02031230
#define StageMap_GetDefaultSpawn         FUN_02031254
#define StageKey_Read                    FUN_020316e8
#define PartyAreaKey_Copy                FUN_02032838
#define StageData_Shutdown               FUN_02032a64
#define StageData_CheckMarkerFlag        FUN_02032c3c
#define StageData_IsEventActive          FUN_0203306c
#define StageData_IsEventBlocked         FUN_020330dc
#define StageData_MarkSwitchCollected    FUN_02033144
#define StageData_RecordSwitchItem       FUN_02033158
#define StageEvent_CheckFlag             FUN_02033488
#define StageMisc_Shutdown               FUN_0203352c
#define StageData_GetAreaFlag            FUN_02033644
#define StageCameraMgr_Shutdown          FUN_02034540
#define VecFx32_CopyTo                   FUN_02034680
#define StageWorld_IsGroundValid         FUN_02034b8c
#define StageZone_Shutdown               FUN_02034cdc
#define ActorReg_Unregister              FUN_0203528c
#define ActorReg_FindSlot                FUN_020352a4
#define ActorReg_GetEnemy                FUN_020352c0
#define NetEquipData_Init                FUN_020360cc
#define EffectSpawnReq_Init              FUN_0203666c
#define EffectPool_FindBone              FUN_02036888
#define Participant_SetScaleZero         FUN_02038000
#define Participant_SetState             FUN_02038084
#define EntityObj_Unhook                 FUN_02038154
#define EntityObj_Release                FUN_0203819c
#define EntityObj_SeedTemplate           FUN_020381f4
#define EntityObj_Register               FUN_02038238
#define Actor_IsActionBlocked            FUN_02038790
#define Participant_BaseCtor             FUN_020387bc
#define PlayerActor_ReleaseBase          FUN_02038e00
#define Actor_IsLockedOut                FUN_020390f4
#define Actor_SetIdleMode                FUN_020391cc
#define ActorReg_GetPlayer               FUN_02039200
#define ActionQueue_PushArg              FUN_02039534
#define ActionQueue_Reset                FUN_0203955c
#define Actor_CanMoveNow                 FUN_0203b41c
#define PlayerActor_IsActive             FUN_0203bf3c
#define PlayerActor_ReleaseCombat        FUN_0203bfb4
#define LocalPlayer_DestroyChild         FUN_0203c824
#define StageRes_LookupById              FUN_02040204
#define AreaCam_BaseUpdate               FUN_02040744
#define StageField_Shutdown              FUN_020415f8
#define EntitySlot_Resolve               FUN_0204225c
#define Model_HasAnimLayer               FUN_0204243c
#define Model_GetAnimFrame               FUN_020424b4
#define Model_GetBoneTransform           FUN_0204260c
#define StageBattle_Shutdown             FUN_02042884
#define EffectSpawnReq_LoadSpec          FUN_020456bc
#define AnimCtrlSlot_ApplyPrimary        FUN_020469dc
#define AnimCtrlSlot_ApplySecondary      FUN_02046aa4
#define EntitySlot_SetCounter            FUN_02046b94
#define EntitySlot_GetDelay              FUN_02046bb8
#define EntitySlot_GetCounter            FUN_02046bc8
#define EntitySlot_StartAnim             FUN_02046bec
#define EffectSpawnReq_Copy              FUN_02046d00
#define EffectMgr_SpawnSimple            FUN_02046d94
#define LocalPlayer_DestroyEffectCtrl    FUN_020472bc
#define EffectSpawnReq_BindKind          FUN_020472cc
#define EffectBase_ApplySpawnReq         FUN_020473e8
#define EffectBase_Update                FUN_02047440
#define EffectMgr_SpawnWithOption        FUN_020475ec
#define EffectBase_IsActive              FUN_0204770c
#define AuraEffect_Ctor                  FUN_0204a028
#define AuraMgr_GetInstance              FUN_0204a580
#define AuraMgr_RegisterEffect           FUN_0204a58c
#define AuraMgr_ReleaseByOwner           FUN_0204a670
#define Math_TransformOffsetVec          FUN_0204a954
#define EffectNode_CopyHeader            FUN_0204b268
#define EffectNode_SetColorParams        FUN_0204b288
#define EffectZone_BaseReset             FUN_0204b398
#define EffectNode_RefreshTransform      FUN_0204bf88
#define EffectNode_FinalizeSpawn         FUN_0204c11c
#define ActorPool_GetById                FUN_0204daa8
#define ActorPool_IsValidId              FUN_0204dab0
#define MagMgr_Shutdown                  FUN_0204f358
#define MagMgr_GetInstance               FUN_0204f3b8
#define MagMgr_ReleaseHandle             FUN_0204f458
#define TaskQueue_DeferCallback          FUN_02050018
#define BgmBattle_QueryState             FUN_020513ec
#define Display_ResetVramCommon          FUN_02051c70
#define Gx_Atan2Idx                      FUN_0205c9e4
#define Gx_SetBankForBG                  FUN_0205d094
#define Gx_SetBankForOBJ                 FUN_0205d324
#define Gx_SetBankForOBJExtPltt          FUN_0205d474
#define Gx_SetBankForTex                 FUN_0205d620
#define Gx_SetBankForTexPltt             FUN_0205d7f8
#define Gx_SetBankForLCDC                FUN_0205dac0
#define Gx_SetBankForSubBG               FUN_0205dae0
#define Gx_SetBankForSubOBJ              FUN_0205db88
#define Gx_SetBankForSubBGExtPltt        FUN_0205dbf8
#define Gx_ResetBankForLCDC              FUN_0205dfa0
#define Display_GetOamShadowBuf          FUN_0205e0c4
#define RenderModel_BaseCtor             FUN_0206e4d0
#define HazardActor_SetCallback          FUN_0206e728
#define HazardActor_SetUserData          FUN_0206e738
#define LocalPlayerHud_ClearLink         FUN_0206e8c0
#define Actor_StartMoveWithYaw           FUN_0206f090
#define Actor_EnterWalkState             FUN_0206f7b8
#define Actor_EnterRunState              FUN_0206f7e4
#define ActorAction_DeferredExec         FUN_020707fc
#define ActorAction_ComputeYawFromPos    FUN_02070810
#define BgmSequencer_PickTransition      FUN_02070e6c
#define BgmSequencer_RollTransitionStep  FUN_02070f94
#define StageHud_GetInstance             FUN_020718e0
#define StageHud_Shutdown                FUN_020719c0
#define DamagePopup_CopySlot             FUN_02071ab8
#define DamagePopup_SplitDigits          FUN_02071be4
#define DamagePopup_GetDigitGlyph        FUN_02071c64
#define NetSession_GetLocalSlot          FUN_02073fd8
#define NetSession_IsConnected           FUN_020748ec
#define FieldPropMgr_SpawnActor          FUN_02074e9c
#define FieldPropMgr_GetActor            FUN_02075040
#define FieldProp_FinalizeSpawn          FUN_02076444
#define FieldSwitchSub_Ctor              FUN_02076574
#define FieldDoorSub_Ctor                FUN_02076f0c
#define GlobalRng_GetInstance            FUN_020780f4
#define GlobalRng_NextRange              FUN_0207816c
#define ActorId_IsPlayer                 FUN_02078188
#define ActorId_IsEnemy                  FUN_02078198
#define ActorId_IsObject                 FUN_020781b0
#define EventSave_AppendLog              FUN_020783c0
#define EventScene_StartMode             FUN_02078ae0
#define Participant_InitIndex            FUN_02078d74
#define HudNumber_SplitDigits            FUN_02079238
#define HudNumber_GetGlyph               FUN_020792a4
#define HudNumber_GetDefaultLayer        FUN_020792ec
#define QuestCamera_CopyAngles           FUN_020794c4
#define StageData_RegisterBoxPos         FUN_020799c4
#define SwitchPacket_InitHeader          FUN_02079c14
#define FieldBox_RefreshState            FUN_0207a030
#define HazardRng_NextRange              FUN_0207b860
#define HazardAnim_OnTrigger             FUN_0207dd40
#define HazardSpike_OnTrigger            FUN_0207e06c
#define PartyAreaKey_Equals              FUN_0207f45c
#define EffectPool_QueryStateMode        FUN_0207f770
#define PartyActor_NotifyLeave           FUN_02080ae0
#define RoomGen_RandRange                FUN_020832b4
#define RoomCell_SetLink                 FUN_020832f8
#define RoomGrid_GetCell                 FUN_02083350
#define RoomDir_GetOffset                FUN_02083484
#define RoomDir_Opposite                 FUN_020834c0
#define RoomList_PushCell                FUN_02083504
#define LocalPlayer_UnregisterNetSlot    FUN_02085158
#define StageDrop_Shutdown               FUN_020852c8
#define StageSave_GetActiveSlot          FUN_0208546c
#define PartyMember_GetStatus            FUN_020855fc
#define StageSave_CommitStageKey         FUN_02085fe0
#define PlayerStatus_SaveSlot            FUN_02086500
#define PlayerPos_SaveSlot               FUN_0208657c
#define SaveMgr_GetInstance              FUN_02086e3c
#define SaveMgr_GetActiveRecord          FUN_020870c4
#define EffectTrigger_SpawnDesc          FUN_020877fc
#define BossMarker_RefreshVisual         FUN_020883c0
#define LocalPlayer_ReleaseSubObj        FUN_0208ded0
#define StageUiA_GetInstance             FUN_02096488
#define StageUiA_Shutdown                FUN_02096a8c
#define ActorReg_GetObject               FUN_0209a4b4
#define FieldObj_BindModelParam          FUN_0209af64
#define StageUiB_GetInstance             FUN_0209f170
#define StageUiB_Shutdown                FUN_0209f1dc
#define LocalPlayer_ReleaseInput         FUN_020ab750
#define WorldPos_ProjectToScreen         FUN_020b8118
#define psz_new_array                    FUN_020ba8a0
#define psz_delete_buf                   FUN_020ba8b4
#define psz_alloc_align                  FUN_020ba8bc
#define psz_free_obj                     FUN_020ba940
#define NetMgr_SendPacket                FUN_020bce3c
#define ColMgr_GetInstance               FUN_020be450
#define ColMgr_ReleaseHandle             FUN_020bed1c
#define ColShape_BuildCircle             FUN_020bf680
#define ColShape_Reset                   FUN_020c0488
#define NetPeer_ApplyStatusList          FUN_020c0948
#define Sound_PlayBgmSeq                 FUN_020c18d8
#define Sound_ReadSeqVar                 FUN_020c1e90
#define Sound_WriteSeqVar                FUN_020c1ec4
#define Sprite2D_SubmitDrawReq           FUN_020c32b4
#define QuestSubObj_Ctor                 FUN_020c4434
#define QuestSubObj_Reset                FUN_020c4560
#define LocalNetState_GetPlayerId        FUN_02084c70

extern void FUN_020144f0(void);
extern void FUN_02014714(void);
extern s32 FUN_0201cb44(void *render_obj, G6Mat43Raw *m43, G6Mat33Raw *m33, u32 idx);
extern void FUN_0203020c(void *obj, void *source, s32 kind);
extern void FUN_020302e8(void *out_pos, void *obj);
extern void FUN_020304d8(void *obj);
extern void FUN_020304e8(void *obj);
extern s32 FUN_0203068c(void *obj);
extern void *FUN_020306e4(void *cond, void *cfg, s32 mode_a, s32 mode_b);
extern u8 *FUN_02030a98(void *mgr, void *key);
extern void *FUN_02030dd0(void *obj);
extern void FUN_02030f7c(void *mgr);
extern void FUN_02031220(void *mgr, void *pos, u16 angle);
extern void FUN_02031230(void *mgr, void *pos, u16 angle);
extern void FUN_02031254(void *mgr, VecFx32 *out_pos, u16 *out_angle);
extern void FUN_020316e8(void *dst, void *src);
extern void FUN_02032838(void *dst, void *src);
extern void FUN_02032a64(void *mgr);
extern s32 FUN_02032c3c(void *mgr, s32 marker_id);
extern s32 FUN_0203306c(void *mgr);
extern s32 FUN_020330dc(void *mgr);
extern void FUN_02033144(void *mgr, void *key);
extern void FUN_02033158(void *state_base, u16 item_code, s32 sender_id);
extern s32 FUN_02033488(void *mgr, s32 flag_id);
extern void FUN_0203352c(void);
extern s32 FUN_02033644(s32 flag_id);
extern void FUN_02034540(void *mgr);
extern void FUN_02034680(void *dst, void *src);
extern s32 FUN_02034b8c(VecFx32 *pos, s32 radius);
extern void FUN_02034cdc(void *mgr);
extern void FUN_0203528c(void *reg, u32 actor_id);
extern void *FUN_020352a4(void *reg, s32 actor_id);
extern void *FUN_020352c0(void *slot);
extern void FUN_020360cc(void *data);
extern void FUN_0203666c(void *req);
extern G6EffectPoolBone *FUN_02036888(void *mgr, s32 bone_idx);
extern void FUN_02038000(void *obj, s32 x, s32 y, s32 z);
extern void FUN_02038084(void *obj, s32 state);
extern void FUN_02038154(void *obj);
extern void FUN_0203819c(void *obj);
extern void FUN_020381f4(void *dst, void *tmpl);
extern void FUN_02038238(void *obj, u32 flag);
extern s32 FUN_02038790(void *actor);
extern void FUN_020387bc(void *obj, void *src, s32 a, s32 b, s32 c, s32 d, s32 mode);
extern void FUN_02038e00(void *actor);
extern s32 FUN_020390f4(void *actor);
extern void FUN_020391cc(void *actor, s32 mode);
extern void *FUN_02039200(void *slot);
extern void FUN_02039534(void *queue, void *arg);
extern void FUN_0203955c(void *queue);
extern void *FUN_0203970c(G6PlayerActor *actor);
extern s32 FUN_0203b41c(void *actor);
extern s32 FUN_0203bf3c(void *actor);
extern void FUN_0203bfb4(void *actor);
extern void FUN_0203c824(void *child);
extern void *FUN_02040204(void *mgr, u32 id, u32 bank);
extern void FUN_02040744(void *cam);
extern void FUN_020415f8(void *mgr);
extern void *FUN_0204225c(void *base, s32 idx);
extern s32 FUN_0204243c(void *model, s32 layer);
extern s32 FUN_020424b4(void *model, s32 layer);
extern s32 FUN_0204260c(void *model, u32 bone_idx, void *out_m43, void *out_m33);
extern void FUN_02042884(void *mgr);
extern void FUN_020456bc(void *req, s32 kind);
extern u32 FUN_020469dc(void *slot, u32 arg);
extern void FUN_02046aa4(void *slot, u32 arg);
extern void FUN_02046b94(void *slot, s32 val);
extern s32 FUN_02046bb8(void *slot);
extern s32 FUN_02046bc8(void *slot);
extern void FUN_02046bec(void *slot);
extern void *FUN_02046d00(void *dst, const void *src);
extern void *FUN_02046d94(void *req, s32 a, s32 b);
extern void FUN_020472bc(void *ctrl);
extern void FUN_020472cc(void *req, s32 kind);
extern void FUN_020473e8(void *effect, void *req, s32 arg);
extern s32 FUN_02047440(void *effect);
extern void *FUN_020475ec(void *req, s32 option);
extern s32 FUN_0204770c(void *effect);
extern void *FUN_0204a028(void *mem);
extern void FUN_0204a084(G6AuraInitView *aura, u32 *input);
extern void *FUN_0204a580(void);
extern void FUN_0204a58c(void *mgr, void *effect);
extern void FUN_0204a670(void *mgr, u32 owner_id);
extern void FUN_0204a954(VecFx32 *out, VecFx32 *base, G6Mat33S32 *mtx, VecFx32 *offset);
extern void FUN_0204b268(void *dst, void *req);
extern void FUN_0204b288(void *effect, u32 c0, u32 c1, u32 c2);
extern void FUN_0204b398(void *effect);
extern void FUN_0204bf88(void *effect);
extern void FUN_0204c11c(void *effect);
extern void *FUN_0204daa8(s32 actor_id);
extern s32 FUN_0204dab0(s32 actor_id);
extern void FUN_0204f358(void);
extern void *FUN_0204f3b8(void);
extern void FUN_0204f458(void *mgr, void *handle);
extern void FUN_02050018(s32 delay, void (*cb)(void *), void *arg, s32 flags);
extern s32 FUN_020513ec(void *mgr, s32 *out_kind);
extern void FUN_02051c70(void);
extern void FUN_0205aa80(void *mtx);
extern u16 FUN_0205c9e4(s32 dy, s32 dx);
extern void FUN_0205d094(u32 banks);
extern void FUN_0205d324(u32 banks);
extern void FUN_0205d474(u32 banks);
extern void FUN_0205d620(u32 banks);
extern void FUN_0205d7f8(u32 banks);
extern void FUN_0205dac0(u32 banks);
extern void FUN_0205dae0(u32 banks);
extern void FUN_0205db88(u32 banks);
extern void FUN_0205dbf8(u32 banks);
extern void FUN_0205dfa0(void);
extern void *FUN_0205e0c4(void);
extern void *FUN_0206e4d0(void *obj, void *res, u32 a, u32 id, u32 b);
extern void FUN_0206e728(void *actor, void (*cb)(void *));
extern void FUN_0206e738(void *actor, void *user_data);
extern void FUN_0206e8c0(void);
extern void FUN_0206f090(void *actor, s32 yaw);
extern void FUN_0206f7b8(void *actor);
extern void FUN_0206f7e4(void *actor);
extern void FUN_020707fc(void *actor);
extern s32 FUN_02070810(void *actor, VecFx32 *target_pos);
extern void FUN_02070e6c(void *seq);
extern s32 FUN_02070f94(void *seq);
extern void *FUN_020718e0(void);
extern void FUN_020719c0(void *hud);
extern void FUN_02071ab8(G6DamagePopupEntry *dst, G6DamagePopupEntry *src);
extern void FUN_02071be4(void *mgr, s16 *out_digits, s32 value);
extern u16 FUN_02071c64(void *mgr, void *entry, s16 digit);
extern s32 FUN_02073fd8(void *sess);
extern s32 FUN_020748ec(void *sess);
extern s32 FUN_02074e9c(void *mgr, s32 model_id, s32 a, s32 b);
extern G6FieldPropActor *FUN_02075040(void *mgr, s32 handle_id);
extern void FUN_02076444(void *mgr, void *desc, void *out);
extern void FUN_02076574(void *sub, s32 owner_id, s32 kind);
extern void FUN_02076f0c(void *sub, s32 owner_id, s32 kind);
extern void *FUN_020780f4(void);
extern u32 FUN_0207816c(void *rng, u32 limit);
extern s32 FUN_02078188(s32 id);
extern s32 FUN_02078198(s32 id);
extern s32 FUN_020781b0(s32 id);
extern void FUN_020783c0(void *dst, void *src);
extern void FUN_02078ae0(s32 mode);
extern void FUN_02078d74(void *obj, s32 idx);
extern void FUN_02079238(s32 ctx, s16 *out_digits, s32 value, s32 flags);
extern u16 FUN_020792a4(s32 ctx, s32 digit, s32 style);
extern s32 FUN_020792ec(s32 ctx, s32 style);
extern void FUN_020794c4(void *dst, void *src);
extern void FUN_020799c4(void *mgr, void *pos);
extern void FUN_02079c14(void *pkt, void *key, s32 mode);
extern void FUN_0207a030(void *obj);
extern s32 FUN_0207b860(void *rng, s32 limit);
extern void FUN_0207dd40(void *obj);
extern void FUN_0207e06c(void *obj);
extern s32 FUN_0207f45c(void *a, void *b);
extern s32 FUN_0207f770(void *sub);
extern void FUN_02080ae0(u32 actor_id, s32 mode);
extern s32 FUN_020832b4(s32 limit);
extern void FUN_020832f8(G6RoomCell *cell, s32 dir, s32 target_id);
extern G6RoomCell *FUN_02083350(void *grid, s32 x, s32 y);
extern s32 FUN_02083484(s32 *dx, s32 *dy, s32 dir);
extern s32 FUN_020834c0(s32 dir);
extern void FUN_02083504(void *list, G6RoomCell *cell);
extern s32 FUN_02084c70(void *state);
extern void FUN_02085158(u32 actor_id, void *net_sub);
extern void FUN_020852c8(void);
extern u32 FUN_0208546c(void);
extern s32 FUN_020855fc(s32 member_idx);
extern void FUN_02085fe0(u32 slot, void *key);
extern void FUN_02086500(void *status_blk, u32 actor_id);
extern void FUN_0208657c(void *pos_rec, u32 actor_id);
extern void *FUN_02086e3c(void);
extern void *FUN_020870c4(void *mgr);
extern void FUN_020877fc(void *req, s32 param_a, s32 param_b);
extern void FUN_020883c0(void *ctrl);
extern void FUN_0208ded0(void *sub);
extern void *FUN_02096488(void);
extern void FUN_02096a8c(void *ui);
extern void *FUN_0209a4b4(void *slot);
extern void FUN_0209af64(s32 owner_id, s32 model_param);
extern void *FUN_0209f170(void);
extern void FUN_0209f1dc(void *ui);
extern void FUN_020ab750(void *player);
extern s32 FUN_020b8118(VecFx32 *world_pos, s32 *out_x, s32 *out_y);
extern void *FUN_020ba8a0(u32 size);
extern void FUN_020ba8b4(void *ptr);
extern void *FUN_020ba8bc(u32 size, u32 align);
extern void FUN_020ba940(void *ptr);
extern void FUN_020bce3c(void *pkt);
extern void *FUN_020be450(void);
extern void FUN_020bed1c(void *mgr, s32 handle);
extern void FUN_020bf680(void *out_shape, void *xz_pair, u32 scale);
extern void FUN_020c0488(void *shape_hdr);
extern void FUN_020c0948(s8 *states, s32 count);
extern void FUN_020c18d8(s32 seq_id, s32 fade);
extern void FUN_020c1e90(s32 var_id, s16 *out_val);
extern void FUN_020c1ec4(s32 var_id, s32 val);
extern void FUN_020c32b4(void *req, s32 layer);
extern void FUN_020c4434(void *obj);
extern void FUN_020c4560(void *obj);

#ifdef __cplusplus
}

/* =========================================================================
 * C++ Virtual Interface Views (for //cpp twins in Batch 14B)
 * ========================================================================= */
struct G6ActorActionVObj {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40();
    virtual void onActionTransition(u16 yaw, s32 mode);
};

struct G6ActorYawQueryVObj {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28();
    virtual s32 queryTargetPos(VecFx32 *out_pos, u32 arg);
};

struct G6RefreshSlot30VObj {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29();
    virtual void refresh(void);
};

typedef struct G6QuestCameraView {
    u8 _pad_00[0x7c];
    u32 saved_state;             /* +0x7c (124) */
    u16 cur_angles[4];           /* +0x80 (128) */
    u32 reset_a;                 /* +0x88 (136) */
    u32 reset_b;                 /* +0x8c (140) */
    u16 base_angles[4];          /* +0x90 (144) */
    u32 base_state;              /* +0x98 (152) */
} G6QuestCameraView;

#define G6_AS_ACTION_VOBJ(p)             ((G6ActorActionVObj *)(p))
#define G6_AS_YAW_QUERY_VOBJ(p)          ((G6ActorYawQueryVObj *)(p))
#define G6_AS_QUEST_CAM_VIEW(p)          ((G6QuestCameraView *)(p))
#endif

#endif /* PSZ_GAME_V6_H */
