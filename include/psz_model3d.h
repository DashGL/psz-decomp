/* Clean-room structs, constants, helpers, and symbol bridges for Phantasy Star
 * Zero 3D Model / AnimSlotCtrl (0x02042154..0x02042710), StageEventMgr
 * (0x02042744..0x020428a0), ModelPartList (0x02043c5c..0x02044024),
 * ColliderList (0x02044258..0x02044820), ColliderShape / Box / Trigger
 * (0x02044858..0x02044d70), and AttachedModel3D (0x02044d98..0x02044ec4).
 */
#ifndef PSZ_MODEL3D_H
#define PSZ_MODEL3D_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* =========================================================================
 * Shared Constants & Codegen-Safe Inline Helpers
 * ========================================================================= */
enum {
    PSZ_M3D_FALSE = 0,
    PSZ_M3D_TRUE  = 1
};

#define PSZ_M3D_BOOL_INT(cond)        ((cond) ? 1 : 0)
#define PSZ_M3D_ENUM_BOOL(cond)       (((cond) ? PSZ_M3D_TRUE : PSZ_M3D_FALSE) != 0)

#define MODEL3D_ANIM_SLOT_COUNT       5
#define MODEL3D_ANIM_SLOT_NONE        (-1)
#define MODEL3D_ANIM_CTRL_BYTES       52

#define MODEL3D_FLAG_VISIBLE          0x0001u

#define MODEL3D_WARP_IDLE             0u
#define MODEL3D_WARP_HIDDEN           1u
#define MODEL3D_WARP_OUT              2u
#define MODEL3D_WARP_IN               3u
#define MODEL3D_WARP_MAX_STEP         8
#define MODEL3D_WARP_IN_SCALE_BASE    9

#define ANIM_SLOT_FLAG_READY          0x0002u
#define ANIM_SLOT_FLAG_PAUSED         0x0004u
#define ANIM_SLOT_FLAG_LOOP           0x0010u
#define ANIM_SLOT_FLAG_BLEND          0x0020u
#define ANIM_SLOT_PHASE_MASK          0x0fffu
#define ANIM_SLOT_BLEND_SHIFT         24
#define ANIM_SLOT_BLEND_MAX           255

#define STAGE_EVENT_SLOT_COUNT        8
#define STAGE_EVENT_MGR_BYTES         36
#define STAGE_EVENT_INDEX_NONE        (-1)

#define MODEL_OWNER_FLAG_PARTS_VIS    0x0001u
#define MODEL_OWNER_FLAG_COLLIDERS_ON 0x0002u
#define MODEL_PART_FLAG_VISIBLE       0x0001
#define MODEL_PART_FLAG_CUSTOM_MTX    0x0004

#define COLLIDER_HANDLE_NONE          (~0u)
#define COLLIDER_HANDLE_INVALID       (-1)
#define COLLIDER_SLOT_FLAG_ENABLED    0x0001
#define COLLIDER_SLOT_FLAG_ACTIVE     0x0002
#define COLLIDER_SLOT_FLAG_GROUP0     0x0004
#define COLLIDER_REC_FLAG_ACTIVE      0x0001u
#define COLLIDER_GROUP_ACTIVE         0u
#define COLLIDER_GROUP_DEFAULT        7u
#define COLLIDER_SHAPE_FLAG_DISABLED  0x0001u
#define COLLIDER_MASK_BIT_COUNT       4
#define COLLIDER_BOX_REG_TYPE         16

/* =========================================================================
 * Model3D & AnimSlotCtrl Structures
 * ========================================================================= */
typedef struct AnimSlotCtrl AnimSlotCtrl;
typedef struct Model3DLink Model3DLink;
typedef struct Model3D Model3D;

typedef struct AnimSlotVtable {
    void (*_slot0)(AnimSlotCtrl *);
    void (*destroy)(AnimSlotCtrl *); /* +0x04 (slot 1) */
} AnimSlotVtable;

struct AnimSlotCtrl {
    AnimSlotVtable *vtable;          /* +0x00 */
    u32 flags;                       /* +0x04 (ANIM_SLOT_FLAG_*) */
    u8 _pad08[0x1c];                 /* +0x08..+0x23 */
    void *resource;                  /* +0x24 */
    u32 blend_word;                  /* +0x28: bits 0..11 phase, bits 24..31 blend */
    u8 _pad2c[0x08];                 /* +0x2c..+0x33 */
};                                   /* 52 (0x34) bytes */

typedef struct AnimSlotCtrlBits {
    AnimSlotVtable *vtable;          /* +0x00 */
    u32 flags;                       /* +0x04 */
    u8 _pad08[0x20];                 /* +0x08..+0x27 */
    u32 phase_bits : 12;             /* +0x28: low 12 bits of blend_word */
} AnimSlotCtrlBits;

typedef struct Model3DLinkVtable {
    void (*_slot0)(Model3DLink *);
    void (*_slot1)(Model3DLink *);
    void (*_slot2)(Model3DLink *);
    void (*update)(Model3DLink *);   /* +0x0c (slot 3) */
} Model3DLinkVtable;

struct Model3DLink {
    Model3DLinkVtable *vtable;       /* +0x00 */
};

struct Model3D {
    void *vtable;                    /* +0x00 */
    Model3DLink *next;               /* +0x04 */
    u8 _pad08[0x10];                 /* +0x08..+0x17 */
    u32 draw_flags;                  /* +0x18 (MODEL3D_FLAG_*) */
    void *res_mdl;                   /* +0x1c */
    void *render_ctx;                /* +0x20 */
    u8 render_obj[0x54];             /* +0x24..+0x77 */
    s32 scale_x;                     /* +0x78 */
    u32 scale_y;                     /* +0x7c */
    s32 scale_z;                     /* +0x80 */
    s32 saved_scale_x;               /* +0x84 */
    u32 saved_scale_y;               /* +0x88 */
    s32 saved_scale_z;               /* +0x8c */
    u8 _pad90[0x3c];                 /* +0x90..+0xcb */
    AnimSlotCtrl *anim_slots[MODEL3D_ANIM_SLOT_COUNT]; /* +0xcc..+0xdf */
    u32 _unk_e0;                     /* +0xe0 */
    u8 anim_blend_byte;              /* +0xe4 */
    u8 joint_mtx_count;              /* +0xe5 */
    u16 _pad_e6;                     /* +0xe6 */
    u32 anim_init_param;             /* +0xe8 */
    u32 warp_mode;                   /* +0xec (MODEL3D_WARP_*) */
    s32 warp_step;                   /* +0xf0 */
    MtxFx43 *joint_mtx43;            /* +0xf4 */
    MtxFx33 *joint_mtx33;            /* +0xf8 */
    u32 _unk_fc;                     /* +0xfc */
    VecFx32 world_pos;               /* +0x100..+0x10b */
    u8 _pad10c[0x24];                /* +0x10c..+0x12f */
    Model3D *parent;                 /* +0x130 (AttachedModel3D) */
    void *attach_node;               /* +0x134 (AttachedModel3D) */
    u32 attach_joint;                /* +0x138 (AttachedModel3D) */
};                                   /* 0x13c (316) bytes */

typedef struct Model3DScaleState {
    u8 _pad00[0x78];                 /* +0x00..+0x77 */
    u32 scale_x;                     /* +0x78 */
    u32 scale_y;                     /* +0x7c */
    vu32 scale_z;                    /* +0x80 */
    u32 saved_scale_x;               /* +0x84 */
    u32 saved_scale_y;               /* +0x88 */
    u32 saved_scale_z;               /* +0x8c */
    u8 _pad90[0x5c];                 /* +0x90..+0xeb */
    s32 warp_mode;                   /* +0xec */
} Model3DScaleState;

/* =========================================================================
 * StageEventMgr Structure
 * ========================================================================= */
typedef struct StageEventMgr {
    u32 tick;                        /* +0x00 */
    void *slots[STAGE_EVENT_SLOT_COUNT]; /* +0x04..+0x23 */
} StageEventMgr;                     /* 36 (0x24) bytes */

/* =========================================================================
 * ModelPartList & ColliderList Structures
 * ========================================================================= */
typedef struct ModelSubPart {
    Model3D *model;                  /* +0x00 */
    u8 _pad04[0x0c];                 /* +0x04..+0x0f */
    VecFx32 offset;                  /* +0x10..+0x1b */
    MtxFx33 rot_mtx;                 /* +0x1c..+0x3f */
    u16 rot_x;                       /* +0x40 */
    u16 rot_y;                       /* +0x42 */
    u16 rot_z;                       /* +0x44 */
    s16 flags;                       /* +0x46 (MODEL_PART_FLAG_*) */
    u8 _pad48[0x28];                 /* +0x48..+0x6f */
} ModelSubPart;                      /* 112 (0x70) bytes */

typedef struct ColliderSlot {
    s32 handle;                      /* +0x00 (COLLIDER_HANDLE_INVALID when empty) */
    u8 _pad04[0x10];                 /* +0x04..+0x13 */
    u32 extent_a;                    /* +0x14 */
    u32 extent_b;                    /* +0x18 */
    u32 _unk1c;                      /* +0x1c */
    s16 flags;                       /* +0x20 (COLLIDER_SLOT_FLAG_*) */
    u16 _pad22;                      /* +0x22 */
    u32 override_active;             /* +0x24 */
    u32 override_a;                  /* +0x28 */
    u32 override_b;                  /* +0x2c */
    u16 override_val;                /* +0x30 */
    u16 _pad32;                      /* +0x32 */
} ColliderSlot;                      /* 52 (0x34) bytes */

typedef struct ModelPartOwner {
    u8 _pad00[0x6c];                 /* +0x00..+0x6b */
    VecFx32 anchor_pos;              /* +0x6c..+0x77 */
    u8 _pad78[0x1c];                 /* +0x78..+0x93 */
    u32 vis_flags;                   /* +0x94 (MODEL_OWNER_FLAG_*) */
    ModelSubPart *parts;             /* +0x98 */
    s32 part_count;                  /* +0x9c */
    ColliderSlot *colliders;         /* +0xa0 */
    s32 collider_count;              /* +0xa4 */
} ModelPartOwner;

/* =========================================================================
 * ColliderShape / ColliderBox / ColliderTrigger Structures
 * ========================================================================= */
typedef struct ColliderShapeDesc {
    u32 shape_type;                  /* +0x00 (COLLIDER_HANDLE_NONE when unset) */
    u32 dim_a;                       /* +0x04 */
    u32 dim_b;                       /* +0x08 */
} ColliderShapeDesc;                 /* 12 (0x0c) bytes */

typedef struct ColliderShape {
    u32 handle;                      /* +0x00 (COLLIDER_HANDLE_NONE when unbound) */
    ColliderShapeDesc desc;          /* +0x04..+0x0f */
    VecFx32 pos;                     /* +0x10..+0x1b */
    u16 rot_y;                       /* +0x1c */
    u16 flags;                       /* +0x1e (COLLIDER_SHAPE_FLAG_*) */
    u16 trigger_flags;               /* +0x20 (ColliderTrigger) */
    u8 trigger_state;                /* +0x22 (ColliderTrigger) */
    s8 mask_bits;                    /* +0x23 (ColliderTrigger) */
} ColliderShape;                     /* 36 (0x24) bytes */

typedef struct ColliderRecord {
    u32 header;                      /* +0x00 */
    u32 flags;                       /* +0x04 */
    u32 _unk08;                      /* +0x08 */
    u32 body[10];                    /* +0x0c..+0x33 */
} ColliderRecord;                    /* 52 (0x34) bytes */

typedef struct ColliderGroupInfo {
    u32 param_a;                     /* +0x00 */
    u32 param_b;                     /* +0x04 */
    u32 group;                       /* +0x08 */
} ColliderGroupInfo;                 /* 12 (0x0c) bytes */

typedef struct ColliderShapeBuild {
    u32 words[9];                    /* 36 bytes */
} ColliderShapeBuild;

typedef struct ColliderBoxRegData {
    u32 tag_zero;                    /* +0x00 */
    u32 user_arg;                    /* +0x04 */
} ColliderBoxRegData;                /* 8 bytes */

/* =========================================================================
 * Helper Macros (Keep Bodies Cast-Free, Offset-Free, Volatile-Free)
 * ========================================================================= */
#define MODEL3D_ANIM_SLOT_AT(m, idx)       (*(AnimSlotCtrl **)((u8 *)(m) + ((idx) << 2) + 0xcc))
#define MODEL3D_ANIM_SLOT_PTR(m, idx)      ((AnimSlotCtrl **)((u8 *)(m) + 0xcc + (u32)(idx) * 4))
#define MODEL3D_DELETE_ANIM_CTRL(ctrl)     do { if (ctrl) (ctrl)->vtable->destroy(ctrl); } while (0)
#define ANIM_SLOT_PACK_BLEND(val)          ((u32)(val) << ANIM_SLOT_BLEND_SHIFT)
#define MODEL3D_BLEND_BYTE_VOL(m)          (*(vu8 *)&(m)->anim_blend_byte)
#define MODEL3D_SCALE_VEC_PTR(m)           ((VecFx32 *)&(m)->scale_x)
#define MODEL3D_SAVED_SCALE_VEC_PTR(m)     ((VecFx32 *)&(m)->saved_scale_x)
#define MODEL3D_AS_BITS_CTRL(c)            ((AnimSlotCtrlBits *)(c))
#define MODEL3D_AS_ANIM_CTRL(c)            ((AnimSlotCtrl *)(c))
#define MODEL3D_CLEAR_VTABLE_PTR(sym)      ((void *)(sym))
#define COLLIDER_DESC_COPY_PARAMS(dst, src) \
    (*(u64 *)&(dst)->dim_a = *(const u64 *)&(src)->dim_a)
#define COLLIDER_MASK_BIT(idx)             ((s8)(1u << (idx)))
#define COLLIDER_MASK_SET_AT(shape, bit) \
    (*(s8 *)((u8 *)(shape) + 0x23) = *(s8 *)((u8 *)(shape) + 0x23) | (s32)(bit))
#define COLLIDER_REG_DEFAULT_VEC(sym)      (*(VecFx32 *)(sym))
#define COLLIDER_ZERO_REG_DATA(d)          crt_clear((u8 *)&(d), (s32)sizeof(d))
#define STAGE_EVENT_DELTA(idx, start)      ((s32)((u32)(idx) - (u32)(start)))
#define PSZ_M3D_SAFE_DELETE(ptr)           do { if (ptr) psz_delete(ptr); } while (0)

/* =========================================================================
 * Global Symbol Bridges (Exact Twin Relocation Names)
 * ========================================================================= */
#define g_ColliderDefaultVec    DAT_020ed564
#define g_AttachedModel3DVtable DAT_020f8e40
#define g_ZeroVec3              DAT_020fc958
#define g_ResMgr                DAT_02108c84
#define g_StageSubMgr           DAT_02108d5c
#define g_StageEventMgr         DAT_02108d68
#define g_EnemyPoolMgr          DAT_0210e24c

extern u8 DAT_020ed564[];
extern u8 DAT_020f8e40[];
extern VecFx32 DAT_020fc958;
extern void *DAT_02108c84;
extern void *DAT_02108d5c;
extern StageEventMgr *DAT_02108d68;
extern void *DAT_0210e24c;

/* =========================================================================
 * External Callee Bridges
 * ========================================================================= */
#define psz_delete_buf                 FUN_020ba8b4
#define ResMgr_DestroyModel            FUN_02033db0
#define VecFx32_Assign                 FUN_02034680
#define StageSubMgr_Create             FUN_0203f878
#define StageSubMgr_Destroy            FUN_0203f894
#define StageSubMgr_Reset              FUN_0204022c
#define StageSubMgr_Shutdown           FUN_02040284
#define Model3D_Ctor                   FUN_02041ca0
#define Model3D_Dtor                   FUN_02041ed4
#define AnimSlotCtrl_Init              FUN_0204683c
#define AnimSlotCtrl_Update            FUN_02046920
#define AnimSlotCtrl_SwitchResource    FUN_020469dc
#define AnimSlotCtrl_AttachBlend       FUN_02046a78
#define AnimSlotCtrl_AttachA           FUN_02046aa4
#define AnimSlotCtrl_AttachB           FUN_02046ab8
#define AnimSlotCtrl_IsFinished        FUN_02046b54
#define AnimSlotCtrl_GetFrame          FUN_02046b7c
#define AnimSlotCtrl_SetFrame          FUN_02046b94
#define AnimSlotCtrl_GetLength         FUN_02046bb8
#define AnimSlotCtrl_GetSpeed          FUN_02046bc8
#define AnimSlotCtrl_SetSpeed          FUN_02046bdc
#define AnimSlotCtrl_Pause             FUN_02046be0
#define AnimSlotCtrl_Resume            FUN_02046bec
#define EnemyPoolMgr_Create            FUN_02050e14
#define EnemyPoolMgr_Destroy           FUN_02050e30
#define EnemyPoolMgr_Reset             FUN_02051000
#define EnemyPoolMgr_Shutdown          FUN_02051038
#define EnemyPoolMgr_GetBaseIndex      FUN_02051bd4
#define Model3D_LinkToParent           FUN_0206e6d8
#define Model3D_UnlinkFromParent       FUN_0206e6f4
#define ColliderMgr_GetInstance        FUN_020be450
#define ColliderMgr_EnableHandle       FUN_020be490
#define ColliderMgr_DisableHandle      FUN_020be4b4
#define ColliderMgr_SetLayer           FUN_020be4f8
#define ColliderMgr_GetGroupInfo       FUN_020be520
#define ColliderMgr_SetGroupInfo       FUN_020be534
#define ColliderMgr_GetRecord          FUN_020be584
#define ColliderMgr_SetRecord          FUN_020be58c
#define ColliderMgr_UpdateShape        FUN_020be5d4
#define ColliderMgr_GetPushbackXZ      FUN_020be610
#define ColliderMgr_AllocHandle        FUN_020beccc
#define ColliderMgr_ReleaseHandle      FUN_020bed1c
#define ColliderShape_ExtractCenterXZ  FUN_020bf818
#define ColliderBoxBuf_SetType         FUN_020c0484
#define ColliderBoxBuf_Init            FUN_020c0488
#define ColliderShape_BuildTemp        FUN_02044c84

extern void FUN_020ba8b4(void *ptr);
extern void FUN_02033db0(void *res_mgr, Model3D *model);
extern void FUN_02034680(VecFx32 *dst, const VecFx32 *src);
extern void FUN_0203f878(void);
extern void FUN_0203f894(void);
extern void FUN_0204022c(void *sub_mgr);
extern void FUN_02040284(void *sub_mgr);
extern void FUN_02041ca0(Model3D *model, void *arg1, void *arg2, void *arg3, u16 arg4, void *arg5);
extern void FUN_02041ed4(Model3D *model);
extern AnimSlotCtrl *FUN_0204683c(AnimSlotCtrl *ctrl, void *res_mdl, void *render_ctx, void *render_obj, void *resource, u32 init_param, s32 slot_idx);
extern void FUN_02046920(AnimSlotCtrl *ctrl);
extern s32 FUN_020469dc(AnimSlotCtrl *ctrl, void *resource);
extern u32 FUN_02046a78(AnimSlotCtrl *ctrl, u32 arg1, u32 arg2);
extern u32 FUN_02046aa4(AnimSlotCtrl *ctrl, u32 arg);
extern u32 FUN_02046ab8(AnimSlotCtrl *ctrl, u32 arg);
extern u32 FUN_02046b54(AnimSlotCtrl *ctrl);
extern u32 FUN_02046b7c(AnimSlotCtrl *ctrl);
extern u32 FUN_02046b94(AnimSlotCtrl *ctrl, u32 frame);
extern u32 FUN_02046bb8(AnimSlotCtrl *ctrl);
extern u32 FUN_02046bc8(AnimSlotCtrl *ctrl);
extern u32 FUN_02046bdc(AnimSlotCtrl *ctrl, u32 speed);
extern void FUN_02046be0(AnimSlotCtrl *ctrl);
extern void FUN_02046bec(AnimSlotCtrl *ctrl);
extern void FUN_02050e14(void);
extern void FUN_02050e30(void);
extern void FUN_02051000(void *pool_mgr);
extern void FUN_02051038(void *pool_mgr);
extern s32 FUN_02051bd4(void *pool_mgr, s32 kind);
extern void FUN_0206e6d8(Model3D *parent, Model3D *child);
extern void FUN_0206e6f4(Model3D *child);
extern void *FUN_020be450(void);
extern void FUN_020be490(void *col_mgr, s32 handle);
extern void FUN_020be4b4(void *col_mgr, s32 handle);
extern void FUN_020be4f8(void *col_mgr, u32 handle, s32 layer);
extern ColliderGroupInfo *FUN_020be520(void *col_mgr, s32 handle);
extern void FUN_020be534(void *col_mgr, s32 handle, ColliderGroupInfo *info);
extern ColliderRecord *FUN_020be584(void *col_mgr, s32 handle, s32 sub_idx);
extern void FUN_020be58c(void *col_mgr, s32 handle, s32 sub_idx, ColliderRecord *rec);
extern void FUN_020be5d4(void *col_mgr, u32 handle, s32 sub_idx, ColliderShapeBuild *build);
extern s32 FUN_020be610(void *col_mgr, s32 handle, u32 *out_xz);
extern u32 FUN_020beccc(void *col_mgr, void *box_buf, s32 mode, void *default_vec, void *user_data);
extern void FUN_020bed1c(void *col_mgr, u32 handle);
extern void FUN_020bf818(u32 *shape_body, s32 *out_xz);
extern void FUN_020c0484(ColliderRecord *box_buf, s32 box_type);
extern void FUN_020c0488(ColliderRecord *box_buf);
extern s32 FUN_02044c84(void *out_shape, ColliderShapeDesc *desc, VecFx32 *pos, u32 rot_y);

/* =========================================================================
 * Batch 5A Domain Function Bridges
 * ========================================================================= */

/* Model3D & AnimSlotCtrl (0x02042154..0x02042710) */
#define Model3D_Update                 FUN_02042154
#define Model3D_GetAnimSlot            FUN_0204225c
#define Model3D_CreateAnimSlot         FUN_02042278
#define AnimSlotCtrl_SetBlendParam     FUN_020422e0
#define Model3D_AttachAnim             FUN_020422fc
#define Model3D_DetachAnim             FUN_02042358
#define Model3D_DetachAllAnims         FUN_02042388
#define Model3D_AttachBlendAnim        FUN_020423a0
#define Model3D_AttachAnimA            FUN_020423c8
#define Model3D_AttachAnimB            FUN_020423f0
#define Model3D_IsAnimFinished         FUN_02042418
#define Model3D_GetAnimFrame           FUN_0204243c
#define Model3D_IsAnimLooping          FUN_02042460
#define Model3D_SetAnimFrame           FUN_0204248c
#define Model3D_GetAnimLength          FUN_020424b4
#define Model3D_GetAnimSpeed           FUN_020424d8
#define Model3D_SetAnimSpeed           FUN_020424fc
#define Model3D_GetAnimResource        FUN_02042520
#define Model3D_PauseAnim              FUN_02042540
#define Model3D_ResumeAnim             FUN_02042560
#define Model3D_IsAnimActive           FUN_02042580
#define Model3D_SetBlendByte           FUN_020425a8
#define Model3D_ClearBlendByte         FUN_020425d8
#define Model3D_BindAnimSlot           FUN_020425f4
#define Model3D_GetJointMatrices       FUN_0204260c
#define Model3D_GetWorldPos            FUN_02042668
#define Model3D_BeginWarpIn            FUN_0204267c
#define Model3D_BeginWarpOut           FUN_020426b8
#define Model3D_SetScaleVec            FUN_020426d8
#define Model3D_SetScaleXYZ            FUN_02042710

/* StageEventMgr (0x02042744..0x020428a0) */
#define StageEventMgr_Create           FUN_02042744
#define StageEventMgr_Destroy          FUN_0204276c
#define StageEventMgr_ClearSlots       FUN_02042790
#define StageEventMgr_Reset            FUN_0204285c
#define StageEventMgr_ShutdownSubs     FUN_02042884
#define StageEventMgr_GetSlotByIndex   FUN_020428a0

/* ModelPartList (0x02043c5c..0x02044024) */
#define ModelPartList_ReleaseAll       FUN_02043c5c
#define ModelOwner_SetAnchorPos        FUN_02043e94
#define ModelPartList_SetPartVisible   FUN_02043ea4
#define ModelPartList_SetPartTransform FUN_02043ef0
#define ModelPartList_SetPartOffset    FUN_02043f30
#define ModelPartList_SetPartRotMtx    FUN_02043f48
#define ModelPartList_SetPartRotX      FUN_02043f74
#define ModelPartList_SetPartRotY      FUN_02043f94
#define ModelPartList_SetPartRotZ      FUN_02043fb4
#define ModelPartList_ShowAll          FUN_02043fd4
#define ModelPartList_HideAll          FUN_02044024

/* ColliderList (0x02044258..0x02044820) */
#define ColliderList_ReleaseAll        FUN_02044258
#define ColliderList_SetSlotEnabled    FUN_02044570
#define ColliderList_SetSlotActive     FUN_020445a8
#define ColliderList_SetSlotGroup      FUN_02044630
#define ColliderList_EnableAll         FUN_020446a8
#define ColliderList_DisableAll        FUN_020446b8
#define ColliderList_AccumPushback     FUN_020446f8
#define ColliderList_GetSlot           FUN_0204475c
#define ColliderList_SetSlotParams     FUN_0204477c
#define ColliderList_SetSlotOverride   FUN_020447a4
#define ColliderList_GetSlotCenter     FUN_020447d4
#define ColliderList_FindByHandle      FUN_02044820

/* ColliderShape / Box / Trigger (0x02044858..0x02044d70) */
#define ColliderBox_Ctor               FUN_02044858
#define ColliderBox_Dtor               FUN_02044864
#define ColliderBox_Register           FUN_02044870
#define ColliderBox_SetActive          FUN_020448d4
#define ColliderTrigger_Ctor           FUN_02044904
#define ColliderTrigger_Dtor           FUN_02044920
#define ColliderTrigger_SetMaskBit     FUN_02044b48
#define ColliderTrigger_HasMaskBit     FUN_02044b60
#define ColliderShape_Init             FUN_02044b80
#define ColliderShapeDesc_Init         FUN_02044bac
#define ColliderShape_Release          FUN_02044bbc
#define ColliderShape_Alloc            FUN_02044bd4
#define ColliderShape_SetDesc          FUN_02044c08
#define ColliderShape_SetPose          FUN_02044c34
#define ColliderShape_Sync             FUN_02044c50
#define ColliderShape_Disable          FUN_02044d70

/* AttachedModel3D (0x02044d98..0x02044ec4) */
#define AttachedModel3D_Ctor           FUN_02044d98
#define AttachedModel3D_Dtor           FUN_02044dcc
#define AttachedModel3D_Delete         FUN_02044dd8
#define AttachedModel3D_SetAttachTarget FUN_02044eb0
#define AttachedModel3D_AttachToParent FUN_02044ec4

/* Prototypes for inter-function calls within Batch 5A */
extern AnimSlotCtrl *FUN_0204225c(Model3D *model, s32 slot_idx);
extern AnimSlotCtrl *FUN_02042278(Model3D *model, void *resource, s32 slot_idx);
extern AnimSlotCtrl *FUN_020422e0(AnimSlotCtrl *ctrl, u32 blend_val);
extern s32 FUN_02042358(Model3D *model, s32 slot_idx);
extern void FUN_020425f4(Model3D *model, AnimSlotCtrl *ctrl, s32 slot_idx);
extern void FUN_02042790(StageEventMgr *mgr);
extern ColliderShape *FUN_02044b80(ColliderShape *shape, const VecFx32 *pos, u32 rot_y);
extern ColliderShapeDesc *FUN_02044bac(ColliderShapeDesc *desc);
extern ColliderShape *FUN_02044bbc(ColliderShape *shape);
extern s32 FUN_02044bd4(ColliderShape *shape, void *box_buf, void *default_vec, void *user_data);
extern void FUN_02044c50(ColliderShape *shape);
extern s32 FUN_02044eb0(Model3D *model, void *attach_node, u32 attach_joint);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_MODEL3D_H */
