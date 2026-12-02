/* Clean-room structs, constants, helpers, and symbol bridges for Phantasy Star Zero
 * technique/spell projectile & effect classes, technique slot tables, and DS 3D GX
 * hardware register helpers (0x0207a030..0x0207eff8).
 */
#ifndef PSZ_MENU_SYS_H
#define PSZ_MENU_SYS_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Nintendo DS 3D Geometry Engine hardware MMIO registers ---- */
#define GX_REG_DISP3DCNT_PTR        ((vu16 *)0x04000060)
#define GX_FIFO_TEXCOORD_PTR        ((vu32 *)0x04000488)
#define GX_FIFO_VTX_16_PTR          ((vu32 *)0x0400048C)
#define GX_FIFO_POLYGON_ATTR_PTR    ((vu32 *)0x040004A4)
#define GX_FIFO_TEXIMAGE_PARAM_PTR  ((vu32 *)0x040004A8)
#define GX_FIFO_DIF_AMB_PTR         ((vu32 *)0x040004C0)
#define GX_FIFO_SPE_EMI_PTR         ((vu32 *)0x040004C4)

#define GX_DISP3DCNT_PRESERVE_MASK  0xffffcfffu
#define GX_DISP3DCNT_ALPHA_CLEAR    0xcff7u
#define GX_DISP3DCNT_ALPHA_BIT      0x0008u

/* ---- Technique / spell system constants ---- */
#define TECH_CAST_FLAG_READY        0x00000004u
#define TECH_MODE_ACTIVE_ID         14u
#define TECH_EFFECT_KIND_MODE14     14
#define TECH_EFFECT_KIND_CHAIN21    21
#define TECH_EFFECT_KIND_TRAIL32    32
#define TECH_EFFECT_FLAG_SYNC       0x08000000u
#define TECH_ACTOR_FLAG_COLLIDE     0x00001000u
#define TECH_EFFECT_NONE            (-1)
#define TECH_HITBOX_NONE            (-1)
#define TECH_HITBOX_NONE_U32        0xffffffffu
#define TECH_TARGET_NONE_U32        (~0u)

#define TECH_FORWARD_DIST_FX        4736
#define TECH_ANGLE_LUT_SHIFT        4
#define TECH_SLOT_BANK_MAX          3
#define TECH_SLOT_ENTRY_COUNT       5
#define TECH_LEVEL_MIN              1
#define TECH_LEVEL_MAX              15
#define TECH_TIER_STRIDE            5

#define TECH_PROJ_DEFAULT_COUNT     5
#define TECH_PROJ_COLLIDER_RADIUS   0x800
#define TECH_PROJ_SCALE_ONE         0x1000
#define TECH_PROJ_WALL_CHECK_DIST   256
#define TECH_HIT_GROUP_TECH         3
#define TECH_HIT_SUB_PROJ18         6
#define TECH_HIT_SUB_PROJ23         16
#define TECH_SFX_GROUP_TECH         3
#define TECH_SFX_ID_PROJ23          15

#define TECH_BOLT_SEG_COUNT         8
#define TECH_BOLT_SEG_I32_BYTES     32
#define TECH_BOLT_SEG_I16_BYTES     16

#define TECH_AURA29_KIND_A          0x1d
#define TECH_AURA29_KIND_B          0x1e
#define TECH_AURA29_MODE_CLAMP_MIN  2u
#define TECH_AURA29_MODE_CLAMP_SPAN 2u
#define TECH_AURA29_ANIM_A0         9
#define TECH_AURA29_ANIM_A1         10
#define TECH_AURA29_ANIM_B0         11
#define TECH_AURA29_ANIM_B1         12

#define TECH_AURA12_KIND_A          0x0c
#define TECH_AURA12_KIND_B          0x0d
#define TECH_AURA12_SCALE_DIV       5

#define TECH_ALPHA_MAX              31
#define TECH_ALPHA_PROJ102          20
#define TECH_BURST_INDEX_COUNT      3
#define TECH_BURST_SCALE_DIV        10
#define TECH_BURST_DURATION_MUL     20
#define TECH_BURST_FADE_STEP        2
#define TECH_BURST_GROW_FRAMES      5
#define TECH_BURST_Y_OFFSET         409
#define TECH_BURST_BLEND_ADD        2

#define TECH_PROJ102_PITCH_BIAS     16384
#define TECH_PROJ102_GRAVITY_STEP   23
#define TECH_CLUSTER_SLOT_COUNT     9

/* ---- Allocation sizes ---- */
#define TECH_PROJ16_ALLOC_SIZE      0x184
#define TECH_PROJ17_ALLOC_SIZE      0x1a4
#define TECH_PROJ18_ALLOC_SIZE      0x184
#define TECH_PROJ19_ALLOC_SIZE      0x190
#define TECH_BOLT20_ALLOC_SIZE      0x1ac
#define TECH_CHAIN21_ALLOC_SIZE     0x158
#define TECH_PROJ22_ALLOC_SIZE      0x188
#define TECH_PROJ23_ALLOC_SIZE      384u
#define TECH_PROJ24_ALLOC_SIZE      0x184
#define TECH_PROJ25_ALLOC_SIZE      384u
#define TECH_AURA29_ALLOC_SIZE      0x110
#define TECH_AURA12_ALLOC_SIZE      0x10c
#define TECH_FX31_ALLOC_SIZE        0x11c
#define TECH_FX32_TRAIL_ALLOC_SIZE  288u
#define TECH_PROJ32_ALLOC_SIZE      396u
#define TECH_FX33_BURST_ALLOC_SIZE  0x110
#define TECH_PROJ102_ALLOC_SIZE     0x184
#define TECH_FX38_CLUSTER_ALLOC_SIZE 0x1a8
#define TECH_FX_RISE_ALLOC_SIZE     264u
#define TECH_FX_EXPAND_ALLOC_SIZE   264u

/* ---- Struct definitions ---- */

typedef struct TechPoint2D {
    fx32 x;                         /* +0x00 */
    fx32 z;                         /* +0x04 */
} TechPoint2D;

typedef struct TechCastState {
    u8 _pad00[0x38];                /* +0x00..+0x37 */
    u32 status_flags;               /* +0x38 */
} TechCastState;

typedef struct TechGlobalContext {
    u8 _pad00[0x16];                /* +0x00..+0x15 */
    s8 active_slot;                 /* +0x16 */
    u8 _pad17[0x59];                /* +0x17..+0x6f */
    u16 stage_tag;                  /* +0x70 */
} TechGlobalContext;

typedef struct TechModeState {
    u8 _pad00[0x08];                /* +0x00..+0x07 */
    u32 active_mode;                /* +0x08 */
} TechModeState;

typedef struct TechSyncPacket {
    u32 header_word;                /* +0x00 */
    u32 payload_words[2];           /* +0x04..+0x0b */
    u16 stage_tag;                  /* +0x0c */
    u16 _pad0e;                     /* +0x0e */
} TechSyncPacket;

typedef struct TechSlotBank {
    u32 slots[TECH_SLOT_ENTRY_COUNT]; /* +0x00..+0x13 */
} TechSlotBank;

typedef struct TechParamSlice {
    u8 bytes[6];                    /* +0x00..+0x05 */
} TechParamSlice;

typedef struct TechParamRecord {
    TechParamSlice primary;         /* +0x00..+0x05 */
    TechParamSlice alternate;       /* +0x06..+0x0b */
    u8 _tail[2];                    /* +0x0c..+0x0d */
} TechParamRecord;                  /* 0x0e (14) bytes */

typedef struct TechParamWorkBuf {
    TechParamSlice raw;             /* +0x00..+0x05 */
    u8 val_a;                       /* +0x06 */
    u8 val_b;                       /* +0x07 */
    u8 scale_param;                 /* +0x08 */
    u8 _pad09[3];                   /* +0x09..+0x0b */
} TechParamWorkBuf;

typedef struct TechEffectRequest {
    u32 _pad00[7];                  /* +0x00..+0x1b */
    u32 flags;                      /* +0x1c */
    VecFx32 pos;                    /* +0x20..+0x2b */
    u32 _pad2c[5];                  /* +0x2c..+0x3f */
    s32 option_id;                  /* +0x40 */
    s32 param_a;                    /* +0x44 */
    s32 param_b;                    /* +0x48 */
    s32 param_c;                    /* +0x4c */
    s32 _pad50;                     /* +0x50 */
    s32 effect_kind;                /* +0x54 */
    s32 owner_id;                   /* +0x58 */
    s32 move_speed;                 /* +0x5c */
    u32 extra;                      /* +0x60 */
} TechEffectRequest;                /* 0x64 (100) bytes */

typedef struct TechHitDesc {
    s32 owner_id;                   /* +0x00 */
    s32 hitbox_id;                  /* +0x04 */
    fx32 pos_y;                     /* +0x08 */
    s32 power;                      /* +0x0c */
    s32 actor_flags;                /* +0x10 */
    s32 hit_group;                  /* +0x14 */
    s32 hit_sub;                    /* +0x18 */
    s32 _pad1c[6];                  /* +0x1c..+0x33 */
} TechHitDesc;                      /* 0x34 (52) bytes */

typedef struct TechCollider {
    u8 _pos_data[12];               /* +0x00..+0x0b */
    s32 radius;                     /* +0x0c */
    u8 _tail[20];                   /* +0x10..+0x23 */
} TechCollider;                     /* 0x24 (36) bytes */

typedef struct TechModelObj {
    u8 _pad00[0x90];                /* +0x00..+0x8f */
    MtxFx33 rot_mtx;                /* +0x90..+0xb3 */
} TechModelObj;

typedef struct TechCameraNode {
    u8 _pad00[0x80];                /* +0x00..+0x7f */
    u16 rot_x;                      /* +0x80 */
    u16 rot_y;                      /* +0x82 */
} TechCameraNode;

typedef struct TechCameraMgr {
    u8 _pad00[0x40];                /* +0x00..+0x3f */
    TechCameraNode *cameras[9];     /* +0x40..+0x63 */
    s32 active_index;               /* +0x64 */
} TechCameraMgr;

typedef struct TechLcgState {
    u64 seed;                       /* +0x00 */
    u64 mult;                       /* +0x08 */
    u64 addend;                     /* +0x10 */
} TechLcgState;

/* Base technique / field effect object (0x104 bytes, base ctor FUN_0204734c / FUN_02047624) */
typedef struct TechEffectBase {
    const void *vtable;             /* +0x00 */
    u8 _pad04[0x2c];                /* +0x04..+0x2f */
    TechModelObj *model_obj;        /* +0x30 */
    u8 _pad34[0x14];                /* +0x34..+0x47 */
    s32 duration;                   /* +0x48 */
    s32 frame_step;                 /* +0x4c */
    VecFx32 scale;                  /* +0x50..+0x5b */
    VecFx32 pos;                    /* +0x5c..+0x67 */
    u16 rot_x;                      /* +0x68 */
    u16 rot_y;                      /* +0x6a */
    u32 _pad6c;                     /* +0x6c */
    MtxFx33 rot_mtx;                /* +0x70..+0x93 */
    s32 elapsed;                    /* +0x94 */
    u32 _pad98;                     /* +0x98 */
    u32 effect_flag;                /* +0x9c */
    s32 anim_code;                  /* +0xa0 */
    u32 anim_param;                 /* +0xa4 */
    s32 alpha;                      /* +0xa8 */
    s32 blend_mode;                 /* +0xac */
    u8 _padb0[0x34];                /* +0xb0..+0xe3 */
    u32 actor_flags;                /* +0xe4 */
    s32 owner_id;                   /* +0xe8 */
    u8 _padec[0x14];                /* +0xec..+0xff */
    s32 power;                      /* +0x100 */
} TechEffectBase;                   /* 0x104 (260) bytes */

/* Base technique projectile (0x17c bytes, vtable DAT_020fa420) */
typedef struct TechProj {
    TechEffectBase base;            /* +0x000..+0x103 */
    s32 init_param_a;               /* +0x104 */
    s32 init_param_b;               /* +0x108 */
    s32 spawned_sub;                /* +0x10c */
    s32 move_speed;                 /* +0x110 */
    s32 tech_level;                 /* +0x114 */
    s32 tech_tier;                  /* +0x118 */
    u16 initial_rot_x;              /* +0x11c */
    u16 initial_rot_y;              /* +0x11e */
    TechCollider collider;          /* +0x120..+0x143 */
    u8 motion_state[8];             /* +0x144..+0x14b */
    fx32 scale_factor;              /* +0x14c */
    u8 hit_proxy[0x28];             /* +0x150..+0x177 */
    s32 hitbox_id;                  /* +0x178 */
} TechProj;                         /* 0x17c (380) bytes */

/* 2-word extended technique projectile (kinds 16, 18, 24, 102; 0x184 bytes) */
typedef struct TechProjExt2 {
    TechProj proj;                  /* +0x000..+0x17b */
    s32 sub_counter;                /* +0x17c */
    s32 sub_limit;                  /* +0x180 */
} TechProjExt2;                     /* 0x184 (388) bytes */

/* Kind 17 technique projectile (0x1a4 bytes, vtable DAT_020fa3e0) */
typedef struct TechProj17 {
    TechProj proj;                  /* +0x000..+0x17b */
    u16 angle_acc;                  /* +0x17c */
    u16 _pad17e;                    /* +0x17e */
    VecFx32 vel;                    /* +0x180..+0x18b */
    s32 state_a;                    /* +0x18c */
    s32 state_b;                    /* +0x190 */
    s32 state_c;                    /* +0x194 */
    s32 state_d;                    /* +0x198 */
    s32 state_e;                    /* +0x19c */
    s32 state_f;                    /* +0x1a0 */
} TechProj17;                       /* 0x1a4 (420) bytes */

/* Kind 19 technique projectile (0x190 bytes, vtable DAT_020fa640) */
typedef struct TechProj19 {
    TechProj proj;                  /* +0x000..+0x17b */
    s32 state_a;                    /* +0x17c */
    s32 state_b;                    /* +0x180 */
    s32 state_c;                    /* +0x184 */
    s32 state_d;                    /* +0x188 */
    s32 state_e;                    /* +0x18c */
} TechProj19;                       /* 0x190 (400) bytes */

/* Kind 20/140 multi-segment bolt effect (0x1ac bytes, vtable DAT_020fa620) */
typedef struct TechBolt20 {
    TechEffectBase base;            /* +0x000..+0x103 */
    s32 phase_a;                    /* +0x104 */
    s32 phase_b;                    /* +0x108 */
    s32 phase_c;                    /* +0x10c */
    s32 phase_d;                    /* +0x110 */
    s32 phase_e;                    /* +0x114 */
    s16 angle_a;                    /* +0x118 */
    s16 angle_b;                    /* +0x11a */
    s32 timer_a;                    /* +0x11c */
    s32 timer_b;                    /* +0x120 */
    s32 seg_x[TECH_BOLT_SEG_COUNT]; /* +0x124..+0x143 */
    s32 seg_count;                  /* +0x144 */
    s16 seg_rot[TECH_BOLT_SEG_COUNT]; /* +0x148..+0x157 */
    s32 seg_y[TECH_BOLT_SEG_COUNT]; /* +0x158..+0x177 */
    s32 seg_z[TECH_BOLT_SEG_COUNT]; /* +0x178..+0x197 */
    s32 tail_a;                     /* +0x198 */
    s32 tail_b;                     /* +0x19c */
    s32 tail_c;                     /* +0x1a0 */
    s32 target_id;                  /* +0x1a4 */
    s32 tail_e;                     /* +0x1a8 */
} TechBolt20;                       /* 0x1ac (428) bytes */

/* Kind 21 chain technique effect (0x158 bytes, vtable DAT_020fa600) */
typedef struct TechChain21 {
    TechEffectBase base;            /* +0x000..+0x103 */
    VecFx32 origin;                 /* +0x104..+0x10f */
    s32 step_a;                     /* +0x110 */
    s32 step_b;                     /* +0x114 */
    s32 state_a;                    /* +0x118 */
    s32 state_b;                    /* +0x11c */
    s32 state_c;                    /* +0x120 */
    s16 yaw_a;                      /* +0x124 */
    s16 yaw_b;                      /* +0x126 */
    s32 val_a;                      /* +0x128 */
    s32 val_b;                      /* +0x12c */
    s32 val_c;                      /* +0x130 */
    s32 max_hops;                   /* +0x134 */
    s32 hop_count;                  /* +0x138 */
    s16 sub_angle;                  /* +0x13c */
    s16 _pad13e;                    /* +0x13e */
    s32 tech_level;                 /* +0x140 */
    s32 val_e;                      /* +0x144 */
    s32 finished;                   /* +0x148 */
    s32 val_f;                      /* +0x14c */
    s32 target_id;                  /* +0x150 */
    s32 val_g;                      /* +0x154 */
} TechChain21;                      /* 0x158 (344) bytes */

/* Kind 22 homing projectile (0x188 bytes, vtable DAT_020fa5e0) */
typedef struct TechProj22 {
    TechProj proj;                  /* +0x000..+0x17b */
    s32 state_a;                    /* +0x17c */
    u32 target_id;                  /* +0x180 */
    s32 state_c;                    /* +0x184 */
} TechProj22;                       /* 0x188 (392) bytes */

/* 1-word extended technique projectile (kinds 23, 25; 0x180 bytes) */
typedef struct TechProjExt1 {
    TechProj proj;                  /* +0x000..+0x17b */
    s32 triggered;                  /* +0x17c */
} TechProjExt1;                     /* 0x180 (384) bytes */

/* Kind 29/30 aura effect (0x110 bytes, vtable DAT_020fa560) */
typedef struct TechAura29 {
    TechEffectBase base;            /* +0x000..+0x103 */
    u32 _pad104[2];                 /* +0x104..+0x10b */
    s32 callback_bound;             /* +0x10c */
} TechAura29;                       /* 0x110 (272) bytes */

/* Kind 12/13 support aura effect (0x10c bytes, vtable DAT_020fa540) */
typedef struct TechAura12 {
    TechEffectBase base;            /* +0x000..+0x103 */
    u32 _pad104[2];                 /* +0x104..+0x10b */
} TechAura12;                       /* 0x10c (268) bytes */

/* Kind 31 field effect (0x11c bytes, vtable DAT_020fa520) */
typedef struct TechFx31 {
    TechEffectBase base;            /* +0x000..+0x103 */
    VecFx32 offset_vec;             /* +0x104..+0x10f */
    u32 timer;                      /* +0x110 */
    u16 angle;                      /* +0x114 */
    u16 _pad116;                    /* +0x116 */
    u32 state;                      /* +0x118 */
} TechFx31;                         /* 0x11c (284) bytes */

/* Kind 32a trail effect (0x120 bytes, vtable DAT_020fa500) */
typedef struct TechFx32Trail {
    TechEffectBase base;            /* +0x000..+0x103 */
    VecFx32 vel;                    /* +0x104..+0x10f */
    s32 fade_alpha;                 /* +0x110 */
    s32 phase;                      /* +0x114 */
    s32 timer;                      /* +0x118 */
    u16 color_id;                   /* +0x11c */
    u16 _pad11e;                    /* +0x11e */
} TechFx32Trail;                    /* 0x120 (288) bytes */

/* Kind 32b projectile (0x18c bytes, vtable DAT_020fa4e0) */
typedef struct TechProj32 {
    TechProj proj;                  /* +0x000..+0x17b */
    u32 fade_alpha;                 /* +0x17c */
    u32 phase;                      /* +0x180 */
    u32 timer;                      /* +0x184 */
    u16 color_id;                   /* +0x188 */
    u16 _pad18a;                    /* +0x18a */
} TechProj32;                       /* 0x18c (396) bytes */

/* Kind 33 billboard burst effect (0x110 bytes, vtable DAT_020fa4c0) */
typedef struct TechFx33Burst {
    TechEffectBase base;            /* +0x000..+0x103 */
    s32 fade_step;                  /* +0x104 */
    s32 grow_frame;                 /* +0x108 */
    s32 target_scale;               /* +0x10c */
} TechFx33Burst;                    /* 0x110 (272) bytes */

/* Kind 38 multi-slot cluster effect (0x1a8 bytes, vtable UNK_020fa480) */
typedef struct TechFx38Cluster {
    TechEffectBase base;            /* +0x000..+0x103 */
    TechEffectRequest sub_req;      /* +0x104..+0x167 */
    s32 active_count;               /* +0x168 */
    s32 slots[TECH_CLUSTER_SLOT_COUNT]; /* +0x16c..+0x18f */
    s32 state_a;                    /* +0x190 */
    s32 state_b;                    /* +0x194 */
    s32 state_c;                    /* +0x198 */
    s32 state_d;                    /* +0x19c */
    s32 state_e;                    /* +0x1a0 */
    s32 state_f;                    /* +0x1a4 */
} TechFx38Cluster;                  /* 0x1a8 (424) bytes */

/* Rising vertical sub-effect (0x108 bytes, vtable DAT_020fa460) */
typedef struct TechFxRise {
    TechEffectBase base;            /* +0x000..+0x103 */
    s16 rise_speed;                 /* +0x104 */
    u16 _pad106;                    /* +0x106 */
} TechFxRise;                       /* 0x108 (264) bytes */

/* Kind 34 expanding sphere effect (0x108 bytes, vtable DAT_020fa440) */
typedef struct TechFxExpand {
    TechEffectBase base;            /* +0x000..+0x103 */
    s32 scale_step;                 /* +0x104 */
} TechFxExpand;                     /* 0x108 (264) bytes */

/* ---- Global symbol bridges (exact twin symbol names preserved) ---- */
#define g_TechTrigLut               DAT_020ed83c
#define g_BurstScaleBaseTable       UNK_020f2b98
#define g_BurstScaleRangeTable      UNK_020f2ba4
#define g_TechZeroVec               DAT_020fc958
#define g_TechGlobalCtx             DAT_02108c64
#define g_TechCameraMgr             UNK_02108c84
#define g_TechActorTable            DAT_02108cf4
#define g_TechActorTableRef         D_02108cf4
#define g_TechStageSlotMgr          DAT_0210e24c
#define g_TechIdBanks               DAT_0211a448
#define g_TechLevelBanks            DAT_0211a498
#define g_TechPlayerStatus          DAT_0211a51c
#define g_TechBurstLcg              UNK_0211c844

#define g_TechProjVtable            DAT_020fa420
#define g_TechProjVtableInit        UNK_020fa420
#define g_TechProj16Vtable          DAT_020fa400
#define g_TechProj17Vtable          DAT_020fa3e0
#define g_TechProj18Vtable          DAT_020fa660
#define g_TechProj19Vtable          DAT_020fa640
#define g_TechBolt20Vtable          DAT_020fa620
#define g_TechChain21Vtable         DAT_020fa600
#define g_TechChain21VtableInit     UNK_020fa600
#define g_TechChain21VtableRef      D_020fa600
#define g_TechProj22Vtable          DAT_020fa5e0
#define g_TechProj23Vtable          DAT_020fa5c0
#define g_TechProj24Vtable          DAT_020fa5a0
#define g_TechProj25Vtable          DAT_020fa580
#define g_TechAura29Vtable          DAT_020fa560
#define g_TechAura12Vtable          DAT_020fa540
#define g_TechFx31Vtable            DAT_020fa520
#define g_TechFx32TrailVtable       DAT_020fa500
#define g_TechProj32Vtable          DAT_020fa4e0
#define g_TechFx33BurstVtable       DAT_020fa4c0
#define g_TechProj102Vtable         DAT_020fa4a0
#define g_TechFx38ClusterVtable     UNK_020fa480
#define g_TechFxRiseVtable          DAT_020fa460
#define g_TechFxExpandVtable        DAT_020fa440

extern const s16 DAT_020ed83c[];
extern const s32 UNK_020f2b98[];
extern const s32 UNK_020f2ba4[];
extern const VecFx32 DAT_020fc958;
extern TechGlobalContext *DAT_02108c64;
extern TechCameraMgr *UNK_02108c84;
extern void *DAT_02108cf4;
extern void *D_02108cf4;
extern void *DAT_0210e24c;
extern TechSlotBank DAT_0211a448[4];
extern TechSlotBank DAT_0211a498[4];
extern u8 DAT_0211a51c[];
extern TechLcgState UNK_0211c844;

extern u8 DAT_020fa420[];
extern u8 UNK_020fa420[];
extern u8 DAT_020fa400[];
extern u8 DAT_020fa3e0[];
extern u8 DAT_020fa660[];
extern u8 DAT_020fa640[];
extern u8 DAT_020fa620[];
extern u8 DAT_020fa600[];
extern u8 UNK_020fa600[];
extern const void *D_020fa600;
extern u8 DAT_020fa5e0[];
extern u8 DAT_020fa5c0[];
extern u8 DAT_020fa5a0[];
extern u8 DAT_020fa580[];
extern u8 DAT_020fa560[];
extern u8 DAT_020fa540[];
extern u8 DAT_020fa520[];
extern u8 DAT_020fa500[];
extern u8 DAT_020fa4e0[];
extern u8 DAT_020fa4c0[];
extern u8 DAT_020fa4a0[];
extern u8 UNK_020fa480[];
extern u8 DAT_020fa460[];
extern u8 DAT_020fa440[];

/* ---- Readable function bridges (Batch 8C: 120 functions, 0x0207a030..0x0207eff8) ---- */

/* Technique helpers & slot/parameter tables */
#define TechCastState_RefreshFlag     FUN_0207a030
#define TechStage_LookupActiveSlot    FUN_0207a050
#define TechStage_BroadcastSyncPacket FUN_0207a070
#define TechCast_IsMode14Active       FUN_0207a0a0
#define TechEffect_SpawnMode14        FUN_0207a0c4
#define TechPos_ProjectForward        FUN_0207a1ec
#define TechSlotTable_SetPrimary      FUN_0207a358
#define TechSlotTable_CopyBank        FUN_0207a378
#define TechSlotTable_GetTechId       FUN_0207a3ac
#define TechSlotTable_GetTechLevel    FUN_0207a3d0
#define TechParam_GetTierEntry        FUN_0207a3f4

/* Base technique projectile */
#define TechProj_Ctor                 FUN_0207a44c
#define TechProj_Dtor                 FUN_0207a4d8
#define TechProj_DeletingDtor         FUN_0207a4f4
#define TechProj_Init                 FUN_0207a514
#define TechProj_ReleaseHitbox        FUN_0207a5b4
#define TechProj_Update               FUN_0207a5dc

/* Kind 16..19 projectiles */
#define TechProj16_Create             FUN_0207a670
#define TechProj16_Ctor               FUN_0207a69c
#define TechProj16_Dtor               FUN_0207a6bc
#define TechProj16_DeletingDtor       FUN_0207a6d8
#define TechProj17_Create             FUN_0207a954
#define TechProj17_Ctor               FUN_0207a984
#define TechProj17_Dtor               FUN_0207a9dc
#define TechProj17_DeletingDtor       FUN_0207aa2c
#define TechProj18_Create             FUN_0207ae64
#define TechProj18_Ctor               FUN_0207ae90
#define TechProj18_Dtor               FUN_0207aeb0
#define TechProj18_DeletingDtor       FUN_0207aecc
#define TechProj18_Update             FUN_0207b070
#define TechProj19_Create             FUN_0207b168
#define TechProj19_Ctor               FUN_0207b194
#define TechProj19_Dtor               FUN_0207b1c4
#define TechProj19_DeletingDtor       FUN_0207b214

/* Kind 20 bolt & LCG */
#define TechBolt20_Create             FUN_0207b484
#define TechBolt20_Ctor               FUN_0207b4b4
#define TechBolt20_Dtor               FUN_0207b578
#define TechBolt20_DeletingDtor       FUN_0207b584
#define TechLcg_NextRange             FUN_0207b860

/* Nintendo DS 3D GX hardware register helpers */
#define GxReg_SetDiffuseAmbient       FUN_0207be00
#define GxReg_SetSpecularEmission     FUN_0207be20
#define GxReg_SetTexImageParam        FUN_0207be40
#define GxReg_SetPolygonAttr          FUN_0207be7c
#define GxReg_SetDisp3dAlphaBlend     FUN_0207bea0
#define GxReg_SetTexCoord             FUN_0207becc
#define GxReg_SendVtx16               FUN_0207beec

/* Kind 21..25 technique effects */
#define TechChain21_Create            FUN_0207bf08
#define TechChain21_Ctor              FUN_0207bf38
#define TechChain21_Dtor              FUN_0207bfd0
#define TechChain21_DeletingDtor      FUN_0207c024
#define TechChain21_SpawnStep         FUN_0207c6f0
#define TechProj22_Create             FUN_0207c764
#define TechProj22_Ctor               FUN_0207c790
#define TechProj22_Dtor               FUN_0207c7b8
#define TechProj22_DeletingDtor       FUN_0207c7d4
#define TechProj23_Create             FUN_0207cbf4
#define TechProj23_Ctor               FUN_0207cc20
#define TechProj23_Dtor               FUN_0207cc3c
#define TechProj23_DeletingDtor       FUN_0207cc8c
#define TechProj23_Update             FUN_0207ce74
#define TechProj24_Create             FUN_0207cf24
#define TechProj24_Ctor               FUN_0207cf50
#define TechProj24_Dtor               FUN_0207cf70
#define TechProj24_DeletingDtor       FUN_0207cf8c
#define TechProj25_Create             FUN_0207d2ac
#define TechProj25_Ctor               FUN_0207d2d8
#define TechProj25_Dtor               FUN_0207d2f4
#define TechProj25_DeletingDtor       FUN_0207d344

/* Aura & field effect classes (kinds 12/13, 29/30, 31..34, 38, 102) */
#define TechAura29_Create             FUN_0207d76c
#define TechAura29_Ctor               FUN_0207d798
#define TechAura29_Dtor               FUN_0207d7b4
#define TechAura29_DeletingDtor       FUN_0207d7c0
#define TechAura29_Init               FUN_0207d7d4
#define TechAura29_Update             FUN_0207d844
#define TechAura12_Create             FUN_0207d8dc
#define TechAura12_Ctor               FUN_0207d90c
#define TechAura12_Dtor               FUN_0207d920
#define TechAura12_DeletingDtor       FUN_0207d92c
#define TechAura12_Init               FUN_0207d940
#define TechAura12_Update             FUN_0207d9e8
#define TechFx31_Create               FUN_0207da00
#define TechFx31_Ctor                 FUN_0207da30
#define TechFx31_Dtor                 FUN_0207da6c
#define TechFx31_DeletingDtor         FUN_0207da78
#define TechFx32Trail_Create          FUN_0207dd58
#define TechFx32Trail_Ctor            FUN_0207dd84
#define TechFx32Trail_Dtor            FUN_0207ddcc
#define TechFx32Trail_DeletingDtor    FUN_0207ddd8
#define TechFx32Trail_ApplyColor      FUN_0207e06c
#define TechProj32_Create             FUN_0207e084
#define TechProj32_Ctor               FUN_0207e0b0
#define TechProj32_Dtor               FUN_0207e0dc
#define TechProj32_DeletingDtor       FUN_0207e0f8
#define TechFx33Burst_Create          FUN_0207e444
#define TechFx33Burst_Ctor            FUN_0207e470
#define TechFx33Burst_Dtor            FUN_0207e498
#define TechFx33Burst_DeletingDtor    FUN_0207e4a4
#define TechFx33Burst_Init            FUN_0207e4b8
#define TechFx33Burst_Update          FUN_0207e568
#define TechProj102_Create            FUN_0207e61c
#define TechProj102_Ctor              FUN_0207e648
#define TechProj102_Dtor              FUN_0207e668
#define TechProj102_DeletingDtor      FUN_0207e684
#define TechProj102_Update            FUN_0207e7d0
#define TechFx38Cluster_Create        FUN_0207e858
#define TechFx38Cluster_Ctor          FUN_0207e888
#define TechFx38Cluster_Dtor          FUN_0207e8e4
#define TechFx38Cluster_DeletingDtor  FUN_0207e8f0
#define TechFxRise_Create             FUN_0207ec24
#define TechFxRise_Ctor               FUN_0207ec5c
#define TechFxRise_Dtor               FUN_0207ec78
#define TechFxRise_DeletingDtor       FUN_0207ec84
#define TechFxRise_Update             FUN_0207ed7c
#define TechFxExpand_Create           FUN_0207edbc
#define TechFxExpand_ScaleRatio       FUN_0207edf4
#define TechFxExpand_Ctor             FUN_0207ee38
#define TechFxExpand_Dtor             FUN_0207ee54
#define TechFxExpand_DeletingDtor     FUN_0207ee60
#define TechVec3_NotEqual             FUN_0207efd8
#define TechFxExpand_Update           FUN_0207eff8

/* ---- External engine callee bridges ---- */
#define TechMath_DivInt               FUN_0200a3a0
#define TechMem_ZeroArm(dst, len)     crt_clear((u8 *)(dst), (len))
#define TechNet_InitHeader            FUN_02030da8
#define TechStage_CheckWallBounds     FUN_02034b8c
#define TechActor_FindById            FUN_020352a4
#define TechParam_CopySlice           FUN_02035b9c
#define TechRequest_Reset             FUN_0203666c
#define TechActor_GetCastHandle       FUN_02039200
#define TechActor_ReleaseCastHandle   FUN_0203c17c
#define TechRequest_SetupResource     FUN_020456bc
#define TechEffect_Dispatch           FUN_02046d94
#define TechRequest_SetupParams       FUN_020472cc
#define TechEffectBase_Ctor           FUN_0204734c
#define TechEffectBase_InitFromReq    FUN_020473e8
#define TechEffectBase_Dtor           FUN_02047434
#define TechEffectBase_Update         FUN_02047440
#define TechEffect_SpawnBase          FUN_020475ec
#define TechAuraBase_Ctor             FUN_02047624
#define TechAuraBase_Dtor             FUN_02047684
#define TechAuraBase_Init             FUN_02047690
#define TechAuraBase_Update           FUN_020476ac
#define TechEffectBase_IsActive       FUN_0204770c
#define TechEffectBase_IsReady        FUN_0204771c
#define TechHitProxy_BindCollider     FUN_02047798
#define TechHitDesc_Init              FUN_02047ae8
#define TechModel_SetColor            FUN_020487c8
#define TechSfx_PlayAtPos             FUN_0204a8c4
#define TechHit_Submit                FUN_0204a9cc
#define TechEffectBase_UpdateRotMtx   FUN_0204bf88
#define TechStage_QuerySlot           FUN_0205136c
#define TechModel_SetCallback         FUN_0206e728
#define TechModel_SetUserData         FUN_0206e738
#define TechMode_GetState             FUN_02072af0
#define TechActor_IsValidId           FUN_02078188
#define TechNet_FillSyncPayload       FUN_02079c14
#define TechProj_SpawnInitialSubFx    FUN_0207a120
#define TechProj16_Init               FUN_0207a6f8
#define TechProj17_Init               FUN_0207aa84
#define TechProj18_Init               FUN_0207aeec
#define TechProj19_Init               FUN_0207b26c
#define TechBolt20_Init               FUN_0207b598
#define TechChain21_Init              FUN_0207c080
#define TechProj22_Init               FUN_0207c7f4
#define TechProj23_Init               FUN_0207cce4
#define TechProj24_Init               FUN_0207cfac
#define TechProj25_Init               FUN_0207d39c
#define TechAura29_OnDrawCallback     FUN_0207d884
#define TechFx31_Init                 FUN_0207da8c
#define TechFx32Trail_Init            FUN_0207ddec
#define TechProj32_Init               FUN_0207e118
#define TechProj102_Init              FUN_0207e6a4
#define TechFx38Cluster_Init          FUN_0207e904
#define TechFxRise_Init               FUN_0207ec98
#define TechFxExpand_Init             FUN_0207ee74
#define TechParam_LookupRecord        FUN_02084778
#define TechPlayer_HasCastFlag        FUN_02084bf8
#define TechNet_SendPacket            FUN_020bce3c
#define TechCollision_GetMgr          FUN_020be450
#define TechCollision_UpdateHitbox    FUN_020be5d4
#define TechCollision_ReleaseHitbox   FUN_020bed1c
#define TechCollider_SetCircle        FUN_020bf680
#define TechMotion_Init               FUN_020c0488
#define TechNet_IsSessionActive       FUN_0212bde0
#define TechNet_IsHostReady           FUN_0212c108

/* ---- Prototypes ---- */
extern s32 FUN_0200a3a0(s32 numer, s32 denom);
#pragma thumb off
extern u8 *FUN_0200c938(u8 *dst, int n);
#pragma thumb reset

extern void FUN_02030da8(void *out_pkt, void *src_obj);
extern int FUN_02034b8c(VecFx32 *pos, s32 radius);
extern void *FUN_020352a4(void *actor_table, s32 actor_id);
extern void FUN_02035b9c(void *dst_slice, void *src_slice);
extern void FUN_0203666c(TechEffectRequest *req);
extern void *FUN_02039200(void *actor);
extern void FUN_0203c17c(void *cast_handle);
extern void FUN_020456bc(TechEffectRequest *req, s32 effect_kind);
extern void *FUN_02046d94(TechEffectRequest *req, s32 param_a, s32 param_b);
extern void FUN_020472cc(TechEffectRequest *req, s32 effect_kind);
extern void FUN_0204734c(void *effect);
extern void FUN_020473e8(void *effect, void *req, s32 kind);
extern void FUN_02047434(void *effect);
extern int FUN_02047440(void *effect);
extern void *FUN_020475ec(TechEffectRequest *req, s32 variant);
extern void FUN_02047624(void *aura);
extern void FUN_02047684(void *aura);
extern void FUN_02047690(void *aura, void *req, u32 mode);
extern int FUN_020476ac(void *aura);
extern int FUN_0204770c(void *effect);
extern int FUN_0204771c(void *effect);
extern void FUN_02047798(void *hit_proxy, TechCollider *collider);
extern void FUN_02047ae8(TechHitDesc *desc);
extern void FUN_020487c8(TechModelObj *model, u32 color_id);
extern void FUN_0204a8c4(s32 sfx_group, s32 sfx_id, VecFx32 *pos, s32 param);
extern void FUN_0204a9cc(TechHitDesc *desc);
extern void FUN_0204bf88(void *effect);
extern void *FUN_0205136c(void *slot_mgr, s32 slot_idx, s32 sub_idx);
extern void FUN_0206e728(TechModelObj *model, void (*callback)(void *));
extern void FUN_0206e738(TechModelObj *model, void *user_data);
extern TechModeState *FUN_02072af0(void);
extern int FUN_02078188(s32 actor_id);
extern void FUN_02079c14(void *payload, void *header, s32 packet_kind);
extern void FUN_0207a120(s32 owner_id, VecFx32 *pos, u16 rot_y, s32 param_a, s32 param_b);

extern void FUN_0207a3f4(TechParamSlice *out_slice, s32 tech_type, s32 level, s32 use_alt);
extern TechProj *FUN_0207a44c(TechProj *proj);
extern void FUN_0207a5b4(TechProj *proj);
extern int FUN_0207a5dc(TechProj *proj);
extern TechProjExt2 *FUN_0207a69c(TechProjExt2 *proj);
extern int FUN_0207a6f8(TechProjExt2 *proj, s32 req, s32 level);
extern TechProj17 *FUN_0207a984(TechProj17 *proj);
extern int FUN_0207aa84(TechProj17 *proj, s32 req, s32 level, s32 extra);
extern TechProjExt2 *FUN_0207ae90(TechProjExt2 *proj);
extern int FUN_0207aeec(TechProjExt2 *proj, s32 req, s32 level);
extern TechProj19 *FUN_0207b194(TechProj19 *proj);
extern int FUN_0207b26c(TechProj19 *proj, s32 req, s32 level);
extern TechBolt20 *FUN_0207b4b4(TechBolt20 *bolt);
extern int FUN_0207b598(TechBolt20 *bolt, s32 req, s32 level, s32 variant);
extern u32 FUN_0207b860(TechLcgState *lcg, u32 bound);
extern TechChain21 *FUN_0207bf38(TechChain21 *chain);
extern int FUN_0207c080(TechChain21 *chain, s32 req, s32 level, s32 extra);
extern int FUN_0207c6f0(TechChain21 *chain);
extern TechProj22 *FUN_0207c790(TechProj22 *proj);
extern int FUN_0207c7f4(TechProj22 *proj, s32 req, s32 level);
extern TechProjExt1 *FUN_0207cc20(TechProjExt1 *proj);
extern void FUN_0207cce4(TechProjExt1 *proj, void *req, u32 level);
extern TechProjExt2 *FUN_0207cf50(TechProjExt2 *proj);
extern int FUN_0207cfac(TechProjExt2 *proj, s32 req, s32 level);
extern TechProjExt1 *FUN_0207d2d8(TechProjExt1 *proj);
extern void FUN_0207d39c(TechProjExt1 *proj, void *req, u32 level);
extern TechAura29 *FUN_0207d798(TechAura29 *aura);
extern void FUN_0207d7d4(TechAura29 *aura, TechEffectRequest *req, u32 mode);
extern void FUN_0207d884(void *user_data);
extern TechAura12 *FUN_0207d90c(TechAura12 *aura);
extern void FUN_0207d940(TechAura12 *aura, TechEffectRequest *req, s32 level, s32 mode);
extern TechFx31 *FUN_0207da30(TechFx31 *fx);
extern int FUN_0207da8c(TechFx31 *fx, s32 req, s32 level, s32 extra);
extern TechFx32Trail *FUN_0207dd84(TechFx32Trail *trail);
extern void FUN_0207ddec(TechFx32Trail *trail, void *req, u32 level);
extern TechProj32 *FUN_0207e0b0(TechProj32 *proj);
extern void FUN_0207e118(TechProj32 *proj, void *req, u32 level);
extern TechFx33Burst *FUN_0207e470(TechFx33Burst *burst);
extern void FUN_0207e4b8(TechFx33Burst *burst, void *req, s32 index);
extern TechProjExt2 *FUN_0207e648(TechProjExt2 *proj);
extern int FUN_0207e6a4(TechProjExt2 *proj, s32 req, s32 level);
extern TechFx38Cluster *FUN_0207e888(TechFx38Cluster *cluster);
extern int FUN_0207e904(TechFx38Cluster *cluster, s32 req, s32 level, s32 extra);
extern TechFxRise *FUN_0207ec5c(TechFxRise *fx);
extern void FUN_0207ec98(TechFxRise *fx, void *req, s32 val_a, s32 val_b, s32 val_c);
extern TechFxExpand *FUN_0207ee38(TechFxExpand *fx);
extern void FUN_0207ee74(TechFxExpand *fx, void *req, s32 val_a, s32 val_b, s32 val_c);

extern TechParamRecord *FUN_02084778(s32 tech_type, s32 level);
extern int FUN_02084bf8(void *player_status);
extern void FUN_020bce3c(void *payload);
extern void *FUN_020be450(void);
extern void FUN_020be5d4(void *col_mgr, s32 hitbox_id, s32 slot, TechCollider *collider);
extern void FUN_020bed1c(void *col_mgr, u32 hitbox_id);
extern void FUN_020bf680(TechCollider *collider, TechPoint2D *center, s32 radius);
extern void FUN_020c0488(void *motion_state);
extern int FUN_0212bde0(void);
extern int FUN_0212c108(void);

/* ---- Codegen-preserving inline/macro helpers (zero casts / E4 / W7 in bodies) ---- */
enum {
    TECH_BOOL_FALSE = 0,
    TECH_BOOL_TRUE  = 1
};

#define Tech_BoolEnum(cond) \
    ((cond) ? TECH_BOOL_TRUE : TECH_BOOL_FALSE)

#define Tech_BoolInt(cond) \
    ((cond) ? 1 : 0)

#define Tech_LcgMulHigh(seed64, bound) \
    (((seed64) >> 32) * (u64)(bound))

#define Tech_LcgHigh32(val64) \
    ((u32)((val64) >> 32))

#define Tech_ReadModelVolatile(aura_ptr) \
    (*(TechModelObj * volatile *)&(aura_ptr)->base.model_obj)

#define Tech_CopyParamSliceUnpacked(work_buf) \
    (*(TechParamSlice *)&(work_buf).val_a = (work_buf).raw)

#define Tech_PitchToLift(pitch_u16) \
    (((s32)(pitch_u16) - TECH_PROJ102_PITCH_BIAS) >> 4)

#define GxReg_WriteDifAmb(diffuse, ambient, set_vtx_color) \
    (*GX_FIFO_DIF_AMB_PTR = ((diffuse) | ((ambient) << 16)) | ((u32)((set_vtx_color) != 0) << 15))

#define GxReg_WriteSpeEmi(specular, emission, use_shininess) \
    (*GX_FIFO_SPE_EMI_PTR = ((specular) | ((emission) << 16)) | ((u32)((use_shininess) != 0) << 15))

#define GxReg_WriteTexImageParam(fmt, tex_gen, s_size, t_size, repeat, flip, color0, vram_off) \
    (*GX_FIFO_TEXIMAGE_PARAM_PTR = ((color0) << 29) | (((tex_gen) << 30) | (((vram_off) >> 3) | ((fmt) << 26)) | ((s_size) << 20) | ((t_size) << 23) | ((repeat) << 16) | ((flip) << 18)))

#define GxReg_WritePolygonAttr(light_mask, poly_mode, cull_mode, poly_id, alpha, misc_flags) \
    (*GX_FIFO_POLYGON_ATTR_PTR = ((alpha) << 16) | ((light_mask) | ((poly_mode) << 4) | ((cull_mode) << 6) | (misc_flags) | ((poly_id) << 24)))

#define GxReg_ToggleDisp3dAlpha(enabled) \
    do { \
        vu16 *_disp3d = GX_REG_DISP3DCNT_PTR; \
        if (enabled) \
            *_disp3d = (*_disp3d & GX_DISP3DCNT_PRESERVE_MASK) | GX_DISP3DCNT_ALPHA_BIT; \
        else \
            *_disp3d = *_disp3d & GX_DISP3DCNT_ALPHA_CLEAR; \
    } while (0)

#define GxReg_WriteTexCoord(s_coord, t_coord) \
    do { \
        u16 _sx = (u16)((s32)((s_coord) << 8) >> 16); \
        u16 _ty = (u16)((s32)((t_coord) << 8) >> 16); \
        *GX_FIFO_TEXCOORD_PTR = _sx | ((u32)_ty << 16); \
    } while (0)

#define GxReg_WriteVtx16(vx, vy, vz) \
    do { \
        *GX_FIFO_VTX_16_PTR = (u16)(vx) | ((u32)(u16)(vy) << 16); \
        *GX_FIFO_VTX_16_PTR = (u16)(vz); \
    } while (0)

#ifdef __cplusplus
}
#endif

#endif /* PSZ_MENU_SYS_H */
