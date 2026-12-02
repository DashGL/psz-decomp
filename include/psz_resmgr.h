/* Clean-room structs and symbol bridges for the Phantasy Star Zero 3D Resource
 * Manager (ResMgr @ DAT_02108c84), Model/Texture/Animation registries, and the
 * Camera3D / Viewport list (DAT_02108c74).
 */
#ifndef PSZ_RESMGR_H
#define PSZ_RESMGR_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

#define RESMGR_HANDLE_NONE          0xffffu
#define RESMGR_TEX_BIND_BLOCK_CAP   24
#define RESMGR_TEX_BIND_BLOCK_BYTES 104
#define RESMGR_ARRAY_COOKIE_BYTES   8
#define RESMGR_MODEL_TEX_BOUND_BIT  0x0002u
#define RESMGR_MODEL_TEX_ID_MASK    0xfffcu
#define RESMGR_MODEL_TEX_ID_SHIFT   2
#define RESMGR_MODEL_VISIBLE_BIT    0x0001u
#define CAMERA3D_OBJ_BYTES          476
#define CAMERA3D_GUARD_INIT_BIT     1u
#define RESMGR_ANIM_NONE            (-1)

typedef struct ResModelSlot {
    u32 _unk00;                 /* +0x00 */
    void *instance_list;        /* +0x04: active ModelInstance head */
    void *resource_buf;         /* +0x08: raw NSBMD buffer */
    void *nns_res_mdl;          /* +0x0c: parsed NNSG3dResMdl* */
    u32 _unk10;                 /* +0x10 */
    u16 slot_id;                /* +0x14 */
    u8 ref_count;               /* +0x16 */
    u8 kind;                    /* +0x17 */
    u16 tex_bind_word;          /* +0x18: bit 1 = bound, bits 2..15 = tex_id */
    u16 _pad1a;                 /* +0x1a */
} ResModelSlot;                 /* 28 (0x1c) bytes */

typedef struct ResAnimSlot {
    u32 _unk00;                 /* +0x00 */
    u32 _unk04;                 /* +0x04 */
    void *resource_buf;         /* +0x08: raw NSBCA/NSBTA/NSBMA/NSBTP buffer */
    void *nns_res_anm;          /* +0x0c: parsed NNSG3dResAnm* */
    u8 ref_count;               /* +0x10 */
    u8 kind;                    /* +0x11 */
    u8 anim_type;               /* +0x12: Model3D anim slot type */
    u8 _pad13;                  /* +0x13 */
} ResAnimSlot;                  /* 20 (0x14) bytes */

typedef struct ResTexSlot {
    u32 _unk00;                 /* +0x00 */
    void *resource_buf;         /* +0x04: raw NSBTX buffer */
    void *nns_res_tex;          /* +0x08: parsed NNSG3dResTex* */
    u8 ref_count;               /* +0x0c */
    u8 ready_flag;              /* +0x0d: non-zero -> immediate bind, else queue */
    u16 _pad0e;                 /* +0x0e */
} ResTexSlot;                   /* 16 (0x10) bytes */

typedef struct ResTexBindPair {
    u16 tex_id;                 /* +0x00 */
    u16 mdl_id;                 /* +0x02 */
} ResTexBindPair;               /* 4 bytes */

typedef struct ResTexBindBlock {
    struct ResTexBindBlock *next;                 /* +0x00 */
    ResTexBindPair pairs[RESMGR_TEX_BIND_BLOCK_CAP]; /* +0x04..+0x63 */
    s32 count;                                    /* +0x64 */
} ResTexBindBlock;                                /* 104 (0x68) bytes */

typedef struct ResMgr {
    void *vtable;               /* +0x00 (DAT_020f701c) */
    ResModelSlot *model_slots;  /* +0x04 (stride 28) */
    ResAnimSlot *anim_slots;    /* +0x08 (stride 20) */
    ResTexSlot *tex_slots;      /* +0x0c (stride 16) */
    u16 model_cap;              /* +0x10 */
    u16 anim_cap;               /* +0x12 */
    u16 tex_cap;                /* +0x14 */
    u16 _unk16;                 /* +0x16 (0xffff) */
    ResTexBindBlock *bind_head; /* +0x18 */
} ResMgr;                       /* 28 (0x1c) bytes */

typedef struct ResModelObj {
    u32 _unk00[6];              /* +0x00..+0x17 */
    u32 draw_flags;             /* +0x18: bit 0 = visible */
    u32 _unk1c[20];             /* +0x1c..+0x6b */
    VecFx32 pos;                /* +0x6c..+0x77 */
} ResModelObj;

typedef struct ResChildVtable {
    void (*_slot0)(void *);
    void (*_slot1)(void *);
    void (*_slot2)(void *);
    void (*update)(void *);     /* +0x0c (slot 3) */
} ResChildVtable;

typedef struct ResChildHolder {
    ResChildVtable *vtable;     /* +0x00 */
} ResChildHolder;

typedef struct ResModelSlotNode {
    u32 _unk00;                 /* +0x00 */
    ResChildHolder *child;      /* +0x04 */
    void *nns_res_mdl;          /* +0x08 */
} ResModelSlotNode;

typedef struct Camera3DNode {
    void *vtable;               /* +0x00 */
    u8 _pad04[0x18];            /* +0x04..+0x1b */
    u16 camera_id;              /* +0x1c */
    u16 _pad1e;                 /* +0x1e */
    struct Camera3DNode *next;  /* +0x20 */
    u8 _pad24[0x54];            /* +0x24..+0x77 */
    u32 prev_mode;              /* +0x78 */
    u32 curr_mode;              /* +0x7c */
} Camera3DNode;

typedef struct Camera3DRegistry {
    u16 next_id;                /* +0x00 */
    u16 _pad02;                 /* +0x02 */
    u32 _unk04[2];              /* +0x04..+0x0b */
    u32 guard_flags;            /* +0x0c: bit 0 = dummy slot initialized */
    Camera3DNode *head;         /* +0x10 */
} Camera3DRegistry;

typedef struct LandModelHolder {
    ResModelObj *model;         /* +0x00 */
} LandModelHolder;

typedef struct SceneLandIds {
    u8 _pad00[0x10];            /* +0x00..+0x0f */
    u16 land_mdl_id;            /* +0x10 */
    u16 land_ta_id;             /* +0x12 */
} SceneLandIds;

/* ResMgr & Camera3D function bridges */
#define ResModelSlot_DrainChildren     FUN_02033b58
#define ResModelSlot_GetNnsMdl         FUN_02033b68
#define ResModelSlot_UpdateChild       FUN_02033b7c
#define Camera3D_Create                FUN_02033b9c
#define Camera3D_Destroy               FUN_02033be0
#define ResMgr_GetModelSlotOrDummy     FUN_02033c10
#define ResMgr_GetModelSlot            FUN_02033c6c
#define ResMgr_GetTexSlot              FUN_02033c9c
#define ResMgr_GetAnimSlot             FUN_02033cbc
#define ResMgr_CreateModelA            FUN_02033ce0
#define ResMgr_CreateModelEx           FUN_02033d30
#define ResMgr_CreateModelB            FUN_02033d60
#define ResMgr_DestroyModel            FUN_02033db0
#define ResMgr_AttachAnimByHandle      FUN_02033dec
#define ResMgr_AttachBlendAnim         FUN_02033e0c
#define ResMgr_AttachAnimTypeA         FUN_02033e50
#define ResMgr_AttachAnimTypeB         FUN_02033e74
#define Camera3D_UpdateAll             FUN_02033e98
#define ResMgr_BindModelTex            FUN_02033f30
#define ResMgr_BindModelTexImmediate   FUN_02033f70
#define ResMgr_UnbindModelTex          FUN_02033fcc
#define Camera3D_AppendNode            FUN_02033fe0
#define Camera3D_UnlinkNode            FUN_02033ff4
#define Camera3D_SyncAllModes          FUN_0203401c
#define ResAnimSlot_DtorNoOp           FUN_02037a00
#define LandModelHolder_Delete         FUN_02037a04
#define LandModelHolder_Ctor           FUN_02037a10
#define LandModelHolder_Dtor           FUN_02037a18
#define LandModelHolder_SpawnLand      FUN_02037a24
#define LandModelHolder_Release        FUN_02037a84
#define ResMgr_UnregisterAllTex        FUN_02037aa0
#define ResMgr_QueueModelTexLoad       FUN_02037ac0
#define ResMgr_RegisterModel           FUN_02037adc
#define ResModelSlot_IsOccupied        FUN_02037b78
#define ResMgr_UnregisterModel         FUN_02037b88
#define ResMgr_QueueTexLoad            FUN_02037bb4
#define ResMgr_RegisterTex             FUN_02037bd0
#define ResMgr_UnregisterTex           FUN_02037c5c
#define ResMgr_RegisterAnim            FUN_02037c88
#define ResAnimSlot_IsOccupied         FUN_02037d10
#define ResMgr_UnregisterAnim          FUN_02037d20
#define ResMgr_QueueDeferredTexBind    FUN_02037d4c
#define ResMgr_GetOrAllocBindBlock     FUN_02037dd4
#define ResMgr_FreeBindBlocks          FUN_02037e2c
#define ResMgr_Ctor                    FUN_02037e48
#define ResMgr_Dtor                    FUN_02037ec0
#define ResMgr_Delete                  FUN_02037f24

/* Callee helpers */
#define ResModelSlot_Init              FUN_02033860
#define ResModelSlot_Release           FUN_0203388c
#define ResModelSlot_Ctor              FUN_02033904
#define ResModelSlot_Dtor              FUN_02033948
#define ResModelSlot_AllocInstanceA    FUN_02033a60
#define ResModelSlot_AllocInstanceEx   FUN_02033abc
#define ResModelSlot_AllocInstanceB    FUN_02033afc
#define Camera3D_UpdateNode            FUN_02033eb4
#define Camera3D_SyncNodeMode          FUN_02034040
#define Camera3D_Ctor                  FUN_0203415c
#define ResMgr_RegisterInstance        FUN_020344d8
#define ResAnimSlot_Init               FUN_02037974
#define ResAnimSlot_Release            FUN_020379b4
#define ResTexSlot_Init                FUN_02050b9c
#define ResTexSlot_Release             FUN_02050bc4
#define ResTexSlot_Dtor                FUN_02050c40
#define NnsMdl_BindTex                 FUN_020194ec
#define NnsMdl_ReleaseTex              FUN_0201959c
#define NnsResMdl_GetFirst             FUN_0201d764
#define NnsResMdl_HasEmbeddedTex       FUN_0201d774
#define Model3D_AttachAnim             FUN_020422fc
#define Model3D_AttachBlendAnim        FUN_020423a0
#define Model3D_AttachAnimA            FUN_020423c8
#define Model3D_AttachAnimB            FUN_020423f0
#define ModelInstance_DrainChain       FUN_0206e6a4
#define crt_new_array                  FUN_0200c2dc
#define crt_delete_array               FUN_0200c530
#define crt_register_atexit_dtor       FUN_0200c594

extern void FUN_02033b58(ResModelSlotNode *slot);
extern void *FUN_02033b68(ResModelSlot *slot);
extern void FUN_02033b7c(ResModelSlotNode *slot);
extern Camera3DNode *FUN_02033b9c(void *init_arg);
extern ResModelSlot *FUN_02033c10(ResMgr *mgr, u32 slot_id);
extern ResModelSlot *FUN_02033c6c(ResMgr *mgr, u32 slot_id);
extern ResTexSlot *FUN_02033c9c(ResMgr *mgr, u32 slot_id);
extern ResAnimSlot *FUN_02033cbc(ResMgr *mgr, u32 slot_id);
extern ResModelObj *FUN_02033ce0(ResMgr *mgr, u32 mdl_id, int mode, u32 anim_id);
extern ResModelObj *FUN_02033d30(ResMgr *mgr, u32 mdl_id, void *arg_a, void *arg_b, int mode);
extern ResModelObj *FUN_02033d60(ResMgr *mgr, u32 mdl_id, int mode, u32 anim_id);
extern void FUN_02033dec(ResMgr *mgr, ResModelObj *model, u32 anim_id);
extern void FUN_02033e0c(ResMgr *mgr, ResModelObj *model, u32 anim_id_a, u32 anim_id_b);
extern void FUN_02033e50(ResMgr *mgr, ResModelObj *model, u32 anim_id);
extern void FUN_02033e74(ResMgr *mgr, ResModelObj *model, u32 anim_id);
extern void FUN_02033e98(void);
extern void FUN_02033f30(ResMgr *mgr, u32 mdl_id, u32 tex_id);
extern void FUN_02033f70(ResMgr *mgr, u32 mdl_id, u32 tex_id);
extern void FUN_02033fcc(ResMgr *mgr, u32 mdl_id);
extern void FUN_02033fe0(Camera3DNode *node, Camera3DNode *child);
extern void FUN_02033ff4(Camera3DNode *node, Camera3DNode *target);
extern void FUN_0203401c(void);
extern void FUN_02037a00(void);
extern LandModelHolder *FUN_02037a04(LandModelHolder *holder);
extern LandModelHolder *FUN_02037a10(LandModelHolder *holder);
extern LandModelHolder *FUN_02037a18(LandModelHolder *holder);
extern void FUN_02037a24(LandModelHolder *holder);
extern void FUN_02037a84(LandModelHolder *holder);
extern int FUN_02037aa0(ResMgr *mgr);
extern void FUN_02037ac0(ResMgr *mgr, u16 mdl_id);
extern u16 FUN_02037adc(ResMgr *mgr, void *res_buf, u32 kind);
extern int FUN_02037b78(ResModelSlot *slot);
extern u32 FUN_02037b88(ResMgr *mgr, u32 slot_id);
extern void FUN_02037bb4(ResMgr *mgr, u16 tex_id);
extern u16 FUN_02037bd0(ResMgr *mgr, void *res_buf);
extern int FUN_02037c5c(ResMgr *mgr, u16 slot_id);
extern u16 FUN_02037c88(ResMgr *mgr, void *res_buf, u32 arg, u32 kind);
extern int FUN_02037d10(ResAnimSlot *slot);
extern u32 FUN_02037d20(ResMgr *mgr, u32 slot_id);
extern int FUN_02037d4c(ResMgr *mgr, u32 mdl_id, u32 tex_id);
extern ResTexBindBlock *FUN_02037dd4(ResMgr *mgr);
extern void FUN_02037e2c(ResMgr *mgr);
extern ResMgr *FUN_02037e48(ResMgr *mgr, u32 model_cap, u32 anim_cap, u32 tex_cap);
extern ResMgr *FUN_02037ec0(ResMgr *mgr);
extern ResMgr *FUN_02037f24(ResMgr *mgr);

extern int FUN_02033860(ResModelSlot *slot, void *res_buf, u16 slot_id, u32 kind);
extern u32 FUN_0203388c(ResModelSlot *slot);
extern void FUN_02033904(void *slot);
extern void FUN_02033948(void *slot);
extern ResModelObj *FUN_02033a60(ResModelSlot *slot, int anim_type, int mode, void *nns_anm);
extern ResModelObj *FUN_02033abc(ResModelSlot *slot, void *arg_a, void *arg_b, int mode);
extern ResModelObj *FUN_02033afc(ResModelSlot *slot, int anim_type, int mode, void *nns_anm);
extern void FUN_02033eb4(Camera3DNode *node);
extern void FUN_02034040(Camera3DNode *node);
extern Camera3DNode *FUN_0203415c(void *mem, void *init_arg);
extern void FUN_020344d8(ResMgr *mgr, ResModelObj *model, int mode);
extern void FUN_02037974(ResAnimSlot *slot, void *res_buf, u16 slot_id, u32 arg, u32 kind);
extern u32 FUN_020379b4(ResAnimSlot *slot);
extern int FUN_02050b9c(ResTexSlot *slot, void *res_buf, u16 slot_id);
extern void FUN_02050bc4(ResTexSlot *slot);
extern void FUN_02050c40(void);
extern int FUN_020194ec(void *nns_mdl, void *nns_tex);
extern void FUN_0201959c(void *nns_mdl);
extern void *FUN_0201d764(void *nns_res_mdl);
extern int FUN_0201d774(void *res_buf);
extern void FUN_020422fc(ResModelObj *model, u32 anim_type, void *nns_anm);
extern void FUN_020423a0(ResModelObj *model, u32 anim_type, void *nns_anm_a, void *nns_anm_b);
extern void FUN_020423c8(ResModelObj *model, int anim_type, void *nns_anm);
extern void FUN_020423f0(ResModelObj *model, int anim_type, void *nns_anm);
extern void FUN_0206e6a4(void *child);
extern void *FUN_0200c2dc(u32 count, u32 elem_size, u32 cookie_size, void *ctor, void *dtor);
extern void FUN_0200c530(void *arr, u32 elem_size, u32 cookie_size, void *dtor);

#pragma thumb off
extern void FUN_0200c594(void *obj, void (*dtor)(void *), void *chain_slot);
#pragma thumb on

/* Global symbol bridges */
#define g_ResMgr                  DAT_02108c84
#define g_SceneLandIds            DAT_02108d64
#define g_Camera3DState           DAT_02108c74
#define g_Camera3DStateAlias      D_02108c74
#define g_DummyModelSlot          DAT_02108cd0
#define g_DummyModelSlotDtorChain DAT_02108ca0
#define g_DefaultLandModelPos     DAT_020fc958
#define g_ResMgrVtable            DAT_020f701c
#define g_ResModelSlotCtorThumb   DAT_02033905
#define g_ResModelSlotDtorThumb   DAT_02033949
#define g_ResAnimSlotCtorThumb    DAT_020379dd
#define g_ResAnimSlotDtorThumb    DAT_02037a01
#define g_ResTexSlotCtorThumb     DAT_02050c25
#define g_ResTexSlotDtorThumb     DAT_02050c41

/* Codegen-preserving inline/macro helpers for clean zero-cast bodies */
enum { RES_BOOL_FALSE = 0, RES_BOOL_TRUE = 1 };

#define ResTexSlot_HasBufBool(slot) \
    (((slot)->resource_buf != 0) ? RES_BOOL_TRUE : RES_BOOL_FALSE)

#define ResTexSlot_MatchesBufBool(slot, buf) \
    (((slot)->resource_buf == (buf)) ? RES_BOOL_TRUE : RES_BOOL_FALSE)

#define ResTexBind_ValIsNoneBool(pair) \
    (((pair).mdl_id == RESMGR_HANDLE_NONE) ? RES_BOOL_TRUE : RES_BOOL_FALSE)

#define ResTexBind_ValMatchesBool(pair, val) \
    (((val) == (pair).mdl_id) ? RES_BOOL_TRUE : RES_BOOL_FALSE)

#define ResTexBindBlock_IsFullBool(blk) \
    (((blk)->count >= RESMGR_TEX_BIND_BLOCK_CAP) ? RES_BOOL_TRUE : RES_BOOL_FALSE)

#define ResTexBindBlock_FindTexIdx(blk, key, out_idx) do { \
    int used_cnt = (blk)->count; \
    for ((out_idx) = 0; (out_idx) < used_cnt; (out_idx)++) { \
        if ((key) == (blk)->pairs[(out_idx)].tex_id) goto _res_tex_found; \
    } \
    (out_idx) = -1; \
_res_tex_found:; \
} while (0)

#define ResModelSlot_SetTexBind(slot, tex_id) \
    ((slot)->tex_bind_word = ((slot)->tex_bind_word & ~RESMGR_MODEL_TEX_ID_MASK) | \
                             (((tex_id) << RESMGR_MODEL_TEX_ID_SHIFT) & 0xffffu))

#define ResTexBindBlock_ResetPairs(blk) do { \
    u16 *pair_cur = &(blk)->pairs[0].tex_id; \
    do { \
        pair_cur[0] = RESMGR_HANDLE_NONE; \
        pair_cur[1] = RESMGR_HANDLE_NONE; \
        pair_cur += 2; \
    } while (pair_cur < (u16 *)&(blk)->count); \
    (blk)->count = 0; \
    (blk)->next = 0; \
} while (0)

#define ResMgr_DeleteModelSlots(mgr) \
    crt_delete_array((mgr)->model_slots, sizeof(ResModelSlot), RESMGR_ARRAY_COOKIE_BYTES, (void *)((u32)ResModelSlot_Dtor))

#define ResMgr_DeleteAnimSlots(mgr) \
    crt_delete_array((mgr)->anim_slots, sizeof(ResAnimSlot), RESMGR_ARRAY_COOKIE_BYTES, (void *)((u32)ResAnimSlot_DtorNoOp))

#define ResMgr_DeleteTexSlots(mgr) \
    crt_delete_array((mgr)->tex_slots, sizeof(ResTexSlot), RESMGR_ARRAY_COOKIE_BYTES, (void *)((u32)ResTexSlot_Dtor))

#define ResModelSlot_IsOccupiedC(slot) (((slot)->nns_res_mdl != 0) ? 1 : 0)

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
struct Camera3DCpp {
    virtual void v0();
    virtual void destroy();
    u8 _pad04[0x1c];
    Camera3DCpp *next;          /* +0x20 */
};

struct ResModelInstanceCpp {
    virtual ~ResModelInstanceCpp();
    ResModelInstanceCpp *next;  /* +0x04 */
    u32 ref_count;              /* +0x08 */
};

struct Camera3DRegistryCpp {
    u32 _unk00[4];
    Camera3DCpp *head;          /* +0x10 */
};
#endif

#endif /* PSZ_RESMGR_H */
