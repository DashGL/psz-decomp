/* Clean-room structs, constants, helper macros, and symbol bridges for
 * Phantasy Star Zero Batch 19A ARM-mode SDK/runtime subsystems
 * (0x02000000..0x0201ffff): MSL_C / CodeWarrior ARM9 runtime, NNS_Snd,
 * NNS_Fnd, NNS_G2d, and NNS_G3d.
 */
#ifndef PSZ_SDK_ARM_V4_H
#define PSZ_SDK_ARM_V4_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================================
 * Codegen-neutral cast, pointer-step, & hardware MMIO helpers
 * ========================================================================== */

#define SDK_V4_U8(v)                    ((u8)(v))
#define SDK_V4_S8(v)                    ((s8)(v))
#define SDK_V4_U16(v)                   ((u16)(v))
#define SDK_V4_S16(v)                   ((s16)(v))
#define SDK_V4_U32(v)                   ((u32)(v))
#define SDK_V4_S32(v)                   ((s32)(v))
#define SDK_V4_U64(v)                   ((u64)(v))
#define SDK_V4_S64(v)                   ((s64)(v))
#define SDK_V4_INT(v)                   ((int)(v))
#define SDK_V4_PTR(v)                   ((void *)(v))
#define SDK_V4_CHAR_PTR(v)              ((char *)(v))
#define SDK_V4_CCHAR_PTR(v)             ((const char *)(v))
#define SDK_V4_U8_PTR(v)                ((u8 *)(v))
#define SDK_V4_U16_PTR(v)               ((u16 *)(v))
#define SDK_V4_U32_PTR(v)               ((u32 *)(v))
#define SDK_V4_ADD_BYTES(p, off)        ((void *)((u8 *)(p) + (off)))
#define SDK_V4_SUB_BYTES(p, off)        ((void *)((u8 *)(p) - (off)))
#define SDK_V4_VOL_U8(lval)             (*(volatile u8 *)&(lval))
#define SDK_V4_VOL_U16(lval)            (*(volatile u16 *)&(lval))
#define SDK_V4_VOL_U32(lval)            (*(volatile u32 *)&(lval))
#define SDK_V4_S8_PTR(v)                ((s8 *)(v))
#define SDK_V4_CU8_PTR(v)               ((const u8 *)(v))
#define SDK_V4_CU32_PTR(v)              ((const u32 *)(v))

/* ARM9 Geometry Engine & Display MMIO registers */
#define G3_REG_GXFIFO                   (*(volatile u32 *)0x04000400)
#define G3_REG_GXFIFO_ADDR              ((void *)0x04000400)
#define G3_REG_MTX_MODE                 (*(volatile u32 *)0x04000440)
#define G3_REG_MTX_PUSH                 (*(volatile u32 *)0x04000444)
#define G3_REG_MTX_POP                  (*(volatile u32 *)0x04000448)
#define G3_REG_MTX_IDENTITY             (*(volatile u32 *)0x04000454)
#define G3_REG_MTX_TRANS                (*(volatile s32 *)0x04000470)
#define GX_REG_DISPCNT                  (*(volatile u32 *)0x04000000)

static inline void G3_V4_SetMtxTrans(s32 x, s32 y, s32 z)
{
    G3_REG_MTX_TRANS = x;
    G3_REG_MTX_TRANS = y;
    G3_REG_MTX_TRANS = z;
}

#define GX_VRAM_BG_MAIN_BASE            0x06000000u
#define GX_VRAM_BG_SUB_BASE             0x06200000u
#define GX_DISPCNT_CHAR_BASE_MASK       0x07000000u
#define GX_DISPCNT_CHAR_BASE_SHIFT      24
#define GX_BGCNT_CHAR_BASE_MASK         60
#define GX_BGCNT_CHAR_BASE_SHIFT        2

#define G3_MTXMODE_PROJECTION           0u
#define G3_MTXMODE_POSITION             1u
#define G3_MTXMODE_POSITION_VECTOR      2u
#define G3_MTXMODE_TEXTURE              3u

/* MI_CpuFill16 / MI_CpuCopy16 / MI_CpuFill32 / MI_CpuCopy32 / MI_CpuFillFast ABI wrappers */
#define NNS_V4_MI_FILL16(val, dst, sz) \
    (((void (*)(u32, void *, u32))FUN_020654b4)((val), (dst), (sz)))
#define NNS_V4_MI_FILL16_RET(val, dst, sz) \
    (((u32 (*)(u32, void *, u32))FUN_020654b4)((val), (dst), (sz)))
#define NNS_V4_MI_COPY16(src, dst, sz) \
    (((void (*)(u32, u32, u32))FUN_020654dc)((src), (dst), (sz)))
#define NNS_V4_MI_FILL32(val, dst, sz) \
    (((void (*)(u32, u32, u32))FUN_02065510)((val), (dst), (sz)))
#define NNS_V4_MI_COPY32(src, dst, sz) \
    (((void (*)(const void *, void *, u32))FUN_0206552c)((src), (dst), (sz)))
#define NNS_V4_MI_FILL_FAST(val, dst, sz) \
    (((void (*)(s32, void *, s32))FUN_0206557c)((val), (dst), (sz)))
#define NNS_V4_MI_FILL_FAST_U32(val, dst, sz) \
    (((void (*)(u32, void *, u32))FUN_0206557c)((val), (dst), (sz)))
#define NNS_V4_MI_COPY_FAST(src, dst, sz) \
    (((void (*)(const void *, void *, u32))FUN_020655d8)((src), (dst), (sz)))
#define NNS_V4_MI_SEND32(src, dst, sz) \
    (((void (*)(const void *, void *, u32))FUN_02065554)((src), (dst), (sz)))

/* IEEE-754 little-endian binary64 high/low 32-bit word accessors */
#define MSL_V4_DBL_HI(x)                (*((s32 *)&(x) + 1))
#define MSL_V4_DBL_LO(x)                (*(s32 *)&(x))

/* Varargs helper matching MWCC ARM9 AAPCS stack layout */
typedef char *MslV4VaList;
#define MSL_V4_VA_START(parm)           ((MslV4VaList)(((u32)&(parm) & ~3u) + 4u))

/* ============================================================================
 * MSL_C / CodeWarrior ARM9 Runtime Types & Constants
 * ========================================================================== */

#define MSL_V4_ERANGE                   0x22
#define MSL_V4_INT_MAX                  0x7fffffff
#define MSL_V4_INT_MIN_U32              0x80000000u
#define MSL_V4_DEC_MAX_DIGITS           32
#define MSL_V4_ASCII_ZERO               '0'

#define MSL_V4_FP_INF_OR_NAN_MAX        2
#define MSL_V4_DBL_EXP_MASK             0x7ff00000
#define MSL_V4_DBL_ABS_MASK             0x7fffffff
#define MSL_V4_DBL_EXP_CLEAR_MASK       0x800fffff
#define MSL_V4_DBL_EXP_SHIFT            20
#define MSL_V4_DBL_EXP_INF              0x7ff
#define MSL_V4_DBL_EXP_MAX_NORM         0x7fe
#define MSL_V4_DBL_TWO54                18014398509481984.0
#define MSL_V4_DBL_TWOM54               5.55111512312578270212e-17
#define MSL_V4_DBL_HUGE                 1.0e+300
#define MSL_V4_DBL_TINY                 1.0e-300
#define MSL_V4_SCALBN_EXP_LIMIT         50000
#define MSL_V4_SUBNORM_SHIFT            54

#define MSL_V4_STDOUT_LOCK_SLOT         3
#define MSL_V4_THREAD_ID_OFFSET         108
#define MSL_V4_CUR_THREAD_ID()          (*(u32 *)(UNK_021181a0[1] + MSL_V4_THREAD_ID_OFFSET))

typedef struct MslV4StrScanState {
    const char *str;                    /* +0x00 */
    s32 count;                          /* +0x04 */
} MslV4StrScanState;

typedef struct MslV4Decimal {
    s16 sign;                           /* +0x00 */
    s16 exp;                            /* +0x02 */
    u8 length;                          /* +0x04 */
    u8 digits[MSL_V4_DEC_MAX_DIGITS];   /* +0x05..+0x24 */
} MslV4Decimal;

/* ============================================================================
 * NNS_Snd Types & Constants
 * ========================================================================== */

typedef struct NnsV4SndDriverState {
    s8 master_volume;                   /* +0x00 */
    u8 pad01[3];                        /* +0x01..+0x03 */
    s32 initialized_flag;               /* +0x04 */
    s32 reserved08;                     /* +0x08 */
    s32 is_init;                        /* +0x0c */
    void *sleep_callback;               /* +0x10 */
    s32 sleep_arg;                      /* +0x14 */
    s32 sleep_next;                     /* +0x18 */
    void *wake_callback;                /* +0x1c */
    s32 wake_arg;                       /* +0x20 */
} NnsV4SndDriverState;

typedef struct NnsV4SndSeqOwner {
    u8 pad00[0x1c];                     /* +0x00..+0x1b */
    u32 allocatable_channel;            /* +0x1c */
    u8 volume;                          /* +0x20 */
} NnsV4SndSeqOwner;

typedef struct NnsV4SndSeqPlayer {
    void *handle;                       /* +0x00 */
    NnsV4SndSeqOwner *player;           /* +0x04 */
    u8 pad08[0x14];                     /* +0x08..+0x1b */
    s32 fader[4];                       /* +0x1c..+0x2b */
    u8 active_flag;                     /* +0x2c */
    u8 started_flag;                    /* +0x2d */
    u8 pad2e;                           /* +0x2e */
    u8 start_flag;                      /* +0x2f */
    u32 command_tag;                    /* +0x30 */
    u8 pad34[0x08];                     /* +0x34..+0x3b */
    u8 player_no;                       /* +0x3c */
    u8 prio;                            /* +0x3d */
    s16 cur_volume;                     /* +0x3e */
    u8 ext_volume;                      /* +0x40 */
    u8 init_volume;                     /* +0x41 */
} NnsV4SndSeqPlayer;

#define NNS_V4_SND_ALL_TRACKS           0xffffu

/* ============================================================================
 * NNS_Fnd Types & Constants
 * ========================================================================== */

typedef struct NnsV4FndLink {
    void *prev_object;                  /* +0x00 */
    void *next_object;                  /* +0x04 */
} NnsV4FndLink;

typedef struct NnsV4FndList {
    void *head_object;                  /* +0x00 */
    void *tail_object;                  /* +0x04 */
    u16 num_objects;                    /* +0x08 */
    u16 offset;                         /* +0x0a */
} NnsV4FndList;

#define NNS_V4_FND_OBJ_TO_LINK(list, obj) \
    ((NnsV4FndLink *)(((u32)(obj)) + (list)->offset))

#define NNS_V4_FRM_HEAP_HEAD_OFFSET     0x24
#define NNS_V4_FRM_HEAP_TO_HEAD(heap)   ((u32 *)((u8 *)(heap) + NNS_V4_FRM_HEAP_HEAD_OFFSET))

/* ============================================================================
 * NNS_G2d Types & Constants
 * ========================================================================== */

typedef struct NnsV4G2dMtxScratch {
    u16 tag;                            /* +0x00 */
    u16 pad02;                          /* +0x02 */
    s32 pad04;                          /* +0x04 */
    s32 mtx[4];                         /* +0x08..+0x17 */
    s32 tx;                             /* +0x18 */
    s32 ty;                             /* +0x1c */
} NnsV4G2dMtxScratch;

typedef struct NnsV4G2dMtxFlagEntry {
    u16 pad00;                          /* +0x00 */
    u16 affine_id;                      /* +0x02 */
    u16 state;                          /* +0x04 */
    u16 pad06;                          /* +0x06 */
} NnsV4G2dMtxFlagEntry;

typedef struct NnsV4G2dMtx23 {
    s32 m00, m01, m10, m11, tx, ty;
} NnsV4G2dMtx23;

typedef struct NnsV4G2dRndState {
    u16 cur_mtx_idx;                    /* +0x00 */
    u16 cur_flip_flags;                 /* +0x02 */
    s32 reserved04;                     /* +0x04 */
    s32 cur_renderer;                   /* +0x08 */
    s32 cur_surface;                    /* +0x0c */
    u8 pad10[0x80];                     /* +0x10..+0x8f */
    u8 oam_work_buf[0x100];             /* +0x90..+0x18f */
} NnsV4G2dRndState;

typedef struct NnsV4G2dMtxCacheEntry {
    u8 pad00[0x10];                     /* +0x00..+0x0f */
    u8 affine_data[0x10];               /* +0x10..+0x1f */
} NnsV4G2dMtxCacheEntry;

#define NNS_V4_G2D_RND_CACHE_INVALID    0xfffeu
#define NNS_V4_G2D_MTX_ENTRY_COUNT      32
#define NNS_V4_G2D_MTX_ENTRY_STRIDE     0x20
#define NNS_V4_G2D_MTX_AFFINE_OFF       0x10
#define NNS_V4_G2D_MTX_AFFINE_SIZE      0x10
#define NNS_V4_G2D_OAM_BUF_SIZE         0x100

typedef struct NnsV4G2dOamAttr {
    u16 attr0;                          /* +0x00 */
    u16 attr1;                          /* +0x02 */
    u16 attr2;                          /* +0x04 */
} NnsV4G2dOamAttr;

typedef struct NnsV4G2dCellData {
    u16 num_oam_attrs;                  /* +0x00 */
    u16 cell_attr;                      /* +0x02 */
    NnsV4G2dOamAttr *oam_attrs;         /* +0x04 */
} NnsV4G2dCellData;

typedef struct NnsV4G2dRndCoreSurface {
    s32 view_x;                         /* +0x00 */
    s32 view_y;                         /* +0x04 */
    s32 view_w;                         /* +0x08 */
    s32 view_h;                         /* +0x0c */
    s32 is_active;                      /* +0x10 */
    s32 surface_type;                   /* +0x14 */
    void (*before_cell_cb)(void *, void *);     /* +0x18 */
    void (*after_cell_cb)(void *, void *);      /* +0x1c */
    void (*before_oam_cb)(void *, void *, s32); /* +0x20 */
    void (*after_oam_cb)(void *, void *, s32);  /* +0x24 */
} NnsV4G2dRndCoreSurface;

typedef struct NnsV4G2dRndCoreInstance {
    NnsV4G2dRndCoreSurface *surface;    /* +0x00 */
    u32 pad04;                          /* +0x04 */
    s32 *img_proxy;                     /* +0x08 */
    void *pltt_proxy;                   /* +0x0c */
    u32 base_tex_addr;                  /* +0x10 */
    s32 base_2d_char_ofs;               /* +0x14 */
    s32 base_2d_pltt_ofs;               /* +0x18 */
    u8 pad1c[0x14];                     /* +0x1c..+0x2f */
    s32 draw_enable;                    /* +0x30 */
    s32 pad34;                          /* +0x34 */
    NnsV4G2dOamAttr cur_oam;            /* +0x38..+0x3d */
} NnsV4G2dRndCoreInstance;

typedef struct NnsV4G2dFont {
    u32 resource;                       /* +0x00 */
    s32 (*get_char)(const void **);     /* +0x04 */
} NnsV4G2dFont;

typedef struct NnsV4G2dTextCanvas {
    void *char_canvas;                  /* +0x00 */
    NnsV4G2dFont *font;                 /* +0x04 */
    s32 h_space;                        /* +0x08 */
    s32 v_space;                        /* +0x0c */
} NnsV4G2dTextCanvas;

typedef struct NnsV4G2dTextDir {
    s8 dx;                              /* +0x00 */
    s8 dy;                              /* +0x01 */
} NnsV4G2dTextDir;

#define NNS_V4_G2D_TEXT_NEWLINE         0x0a
#define NNS_V4_G2D_TEXT_ALIGN_CENTER    0x80u
#define NNS_V4_G2D_TEXT_ALIGN_RIGHT     0x100u

/* ============================================================================
 * NNS_G3d Types, Helpers & Constants
 * ========================================================================== */

typedef struct NnsV4G3dGlb {
    u32 cmd_mtx_mode_proj;              /* +0x00 */
    u32 proj_mtx_mode;                  /* +0x04 */
    u8 proj_mtx[0x40];                  /* +0x08..+0x47 */
    u32 cam_mtx_mode;                   /* +0x48 */
    u8 cam_mtx[0x30];                   /* +0x4c..+0x7b */
    u32 cmd_light_vec;                  /* +0x7c */
    u32 light_vec[4];                   /* +0x80..+0x8f */
    u32 cmd_mat_color;                  /* +0x90 */
    u32 mat_color0;                     /* +0x94 */
    u32 mat_color1;                     /* +0x98 */
    u32 poly_attr;                      /* +0x9c */
    u32 viewport;                       /* +0xa0 */
    u32 cmd_light_color;                /* +0xa4 */
    u32 light_color[4];                 /* +0xa8..+0xb7 */
    u32 cmd_base_srt;                   /* +0xb8 */
    u8 base_rot[0x24];                  /* +0xbc..+0xdf */
    u32 base_trans[3];                  /* +0xe0..+0xeb */
    u32 base_scale[3];                  /* +0xec..+0xf7 */
    u32 reserved_f8;                    /* +0xf8 */
    u32 flags;                          /* +0xfc */
    u8 pad100[0x140];                   /* +0x100..+0x23f */
    u32 cam_pos[3];                     /* +0x240..+0x24b */
    u32 cam_up[3];                      /* +0x24c..+0x257 */
    u32 cam_target[3];                  /* +0x258..+0x263 */
} NnsV4G3dGlb;

#define NNS_V4_G3D_GLB_OP_PROJ_LOAD     0x1610u
#define NNS_V4_G3D_GLB_OP_CAM_MULT      25u
#define NNS_V4_G3D_GLB_OP_MTX_MODE      16u
#define NNS_V4_G3D_GLB_OP_LIGHT_ENV     21u
#define NNS_V4_G3D_GLB_OP_MTX_RESTORE   0x14u
#define NNS_V4_G3D_GLB_PROJ_WORDS       17u
#define NNS_V4_G3D_GLB_CAM_WORDS        12u
#define NNS_V4_G3D_GLB_LIGHT_WORDS      32u

typedef struct NnsV4G3dDictHeader {
    u8 revision;                        /* +0x00 */
    u8 num_entry;                       /* +0x01 */
    u16 size_dict_blk;                  /* +0x02 */
    u16 pad04;                          /* +0x04 */
    u16 ofs_entry;                      /* +0x06 */
} NnsV4G3dDictHeader;

typedef struct NnsV4G3dDictEntryBlock {
    u16 size_unit;                      /* +0x00 */
    u16 ofs_name;                       /* +0x02 */
    u8 data[4];                         /* +0x04 */
} NnsV4G3dDictEntryBlock;

typedef struct NnsV4G3dResMdlSet {
    u8 blk_hdr[8];                      /* +0x00..+0x07 */
    NnsV4G3dDictHeader dict;            /* +0x08..+0x0f */
} NnsV4G3dResMdlSet;

typedef struct NnsV4G3dResMdlHeader {
    u8 pad00[0x18];                     /* +0x00..+0x17 */
    u8 num_mat;                         /* +0x18 */
} NnsV4G3dResMdlHeader;

static inline void *NNSi_V4G3dGetDictDataByIdx(NnsV4G3dDictHeader *dict, u32 idx)
{
    if (dict && idx < dict->num_entry) {
        NnsV4G3dDictEntryBlock *entry =
            (NnsV4G3dDictEntryBlock *)((u8 *)dict + dict->ofs_entry);
        return entry->data + entry->size_unit * idx;
    }
    return 0;
}

static inline u8 *NNSi_V4G3dGetDictTargetByIdx(NnsV4G3dDictHeader *dict, u32 idx)
{
    if (dict) {
        u32 *ofs = (u32 *)NNSi_V4G3dGetDictDataByIdx(dict, idx);
        if (ofs)
            return (u8 *)dict + *ofs;
    }
    return 0;
}

static inline void *NNSi_V4G3dGetMdlByIdx(NnsV4G3dResMdlSet *mdl_set, u32 idx)
{
    if (mdl_set) {
        u32 *ofs = (u32 *)NNSi_V4G3dGetDictDataByIdx(&mdl_set->dict, idx);
        if (ofs)
            return (u8 *)mdl_set + *ofs;
    }
    return 0;
}

static inline void *NNSi_V4G3dGetDictDataConst(const NnsV4G3dDictHeader *dict, u32 idx)
{
    if (dict && idx < dict->num_entry) {
        u16 entry_size = *(const u16 *)((const u8 *)dict + dict->ofs_entry);
        return (void *)((const u8 *)dict + dict->ofs_entry + 4 + entry_size * idx);
    }
    return 0;
}

static inline void *NNSi_V4G3dGetMdlByIdxConst(const NnsV4G3dResMdlSet *mdl_set, u32 idx)
{
    if (mdl_set) {
        u32 *ofs = (u32 *)NNSi_V4G3dGetDictDataConst(&mdl_set->dict, idx);
        if (ofs)
            return (void *)((const u8 *)mdl_set + *ofs);
    }
    return 0;
}

#define NNS_V4_G3D_RS_FLAG_NODE_VISIBLE     0x0001u
#define NNS_V4_G3D_RS_FLAG_OPT_NO_SHP       0x0002u
#define NNS_V4_G3D_RS_FLAG_CURRENT_MAT_SET  0x0008u
#define NNS_V4_G3D_RS_FLAG_SKIP             0x0040u
#define NNS_V4_G3D_RS_FLAG_OPT_NOGECMD      0x0100u
#define NNS_V4_G3D_RS_FLAG_OPT_SKIP_SBCDRAW 0x0200u
#define NNS_V4_G3D_SBC_TIMING_A             1
#define NNS_V4_G3D_SBC_TIMING_B             2
#define NNS_V4_G3D_SBC_TIMING_C             3

#define NNS_V4_G3D_SRT_FLAG_TRANS_ZERO      0x0001u
#define NNS_V4_G3D_SRT_FLAG_ROT_ZERO        0x0002u
#define NNS_V4_G3D_SRT_FLAG_PIVOT_EXIST     0x0008u

#define NNS_V4_G3D_NODE_MTX_MASK            0xf800u
#define NNS_V4_G3D_NODE_MTX_SHIFT           11
#define NNS_V4_G3D_NODE_MTX_NONE            0x1fu

#define NNS_V4_G3D_FOURCC_BMD0              0x30444d42u
#define NNS_V4_G3D_FOURCC_BTX0              0x30585442u
#define NNS_V4_G3D_FOURCC_BCA0              0x30414342u
#define NNS_V4_G3D_FOURCC_BMA0              0x30414d42u
#define NNS_V4_G3D_FOURCC_BTA0              0x30415442u
#define NNS_V4_G3D_FOURCC_BVA0              0x30415642u
#define NNS_V4_G3D_FOURCC_BTP0              0x30505442u

#define NNS_V4_G3D_TEX_FMT_MASK             0x1c000000u
#define NNS_V4_G3D_TEX_FMT_COMP4X4          0x14000000u
#define NNS_V4_G3D_TEX_PARAM_KEEP_MASK      0xc00f0000u
#define NNS_V4_G3D_TEX_DIM_MASK             0x7ffu
#define NNS_V4_G3D_TEX_HEIGHT_SHIFT         11
#define NNS_V4_G3D_FX32_ONE                 0x1000
#define NNS_V4_G3D_FX32_SHIFT               12
#define NNS_V4_G3D_MAT_COLOR_BIT15          0x8000u
#define NNS_V4_G3D_MAT_ALPHA_MASK           0x1f0000u

typedef struct NnsV4G3dRenderObjVis {
    u8 pad00[0x18];                     /* +0x00..+0x17 */
    void *anm_vis;                      /* +0x18 */
    s32 (*func_blend_vis)(u32 *, void *, u8); /* +0x1c */
    u8 pad20[0x24];                     /* +0x20..+0x43 */
    u32 rec_jnt_anm_bits[8];            /* +0x44..+0x63 */
} NnsV4G3dRenderObjVis;

typedef struct NnsV4G3dRS {
    u8 *cmd_ptr;                        /* +0x00 */
    NnsV4G3dRenderObjVis *render_obj;   /* +0x04 */
    u32 flags;                          /* +0x08 */
    u32 cb_vec_func;                    /* +0x0c */
    u32 reserved10;                     /* +0x10 */
    void (*cb_node)(struct NnsV4G3dRS *);/* +0x14 */
    void (*cb_mtx)(struct NnsV4G3dRS *);/* +0x18 */
    void (*cb_mat)(struct NnsV4G3dRS *);/* +0x1c */
    void (*cb_shp)(struct NnsV4G3dRS *);/* +0x20 */
    u8 pad24[0x6a];                     /* +0x24..+0x8d */
    u8 cb_node_timing;                  /* +0x8e */
    u8 cb_mtx_timing;                   /* +0x8f */
    u8 cb_mat_timing;                   /* +0x90 */
    u8 cb_shp_timing;                   /* +0x91 */
    u8 pad92[0x1a];                     /* +0x92..+0xab */
    u8 cur_node_id;                     /* +0xac */
    u8 cur_mat_id;                      /* +0xad */
    u8 padae[0x0a];                     /* +0xae..+0xb7 */
    u32 *vis_res_ptr;                   /* +0xb8 */
    u8 padbc[0x0c];                     /* +0xbc..+0xc7 */
    NnsV4G3dDictHeader *node_data;      /* +0xc8 */
    u8 *mat_data;                       /* +0xcc */
    NnsV4G3dDictHeader *shp_data;       /* +0xd0 */
    u32 pad_d4[2];                      /* +0xd4..+0xdb */
    void (*func_jnt_srt)(u8 *, u8 *, u8 *, u32); /* +0xdc */
    u8 pade0[0x98];                     /* +0xe0..+0x177 */
    u32 vis_res_buf;                    /* +0x178 */
} NnsV4G3dRS;

typedef struct NnsV4G3dShpData {
    u16 item_tag;                       /* +0x00 */
    u16 size;                           /* +0x02 */
    u32 flags;                          /* +0x04 */
    s32 ofs_dl;                         /* +0x08 */
    s32 size_dl;                        /* +0x0c */
} NnsV4G3dShpData;

typedef struct NnsV4G3dAnmObj {
    u32 frame;                          /* +0x00 */
    s32 ratio;                          /* +0x04 */
    const u8 *res_anm;                  /* +0x08 */
    void *func_anm;                     /* +0x0c */
    struct NnsV4G3dAnmObj *next;        /* +0x10 */
    void *res_tex;                      /* +0x14 */
    u8 priority;                        /* +0x18 */
    u8 num_map_data;                    /* +0x19 */
} NnsV4G3dAnmObj;

typedef struct NnsV4G3dAnmInitEntry {
    u8 category0;                       /* +0x00 */
    u8 pad01;                           /* +0x01 */
    u16 category1;                      /* +0x02 */
    void (*init_func)(NnsV4G3dAnmObj *, const u8 *, s32); /* +0x04 */
} NnsV4G3dAnmInitEntry;

typedef struct NnsV4G3dRenderObj {
    u32 flag;                           /* +0x00 */
    u8 *res_mdl;                        /* +0x04 */
} NnsV4G3dRenderObj;

typedef struct NnsV4G3dResFileHeader {
    u32 signature;                      /* +0x00 */
    u16 byte_order;                     /* +0x04 */
    u16 version;                        /* +0x06 */
    u32 file_size;                      /* +0x08 */
    u16 header_size;                    /* +0x0c */
    u16 data_blocks;                    /* +0x0e */
} NnsV4G3dResFileHeader;

typedef struct NnsV4G3dMatAnmResult {
    u32 flag;                           /* +0x00 */
    u32 prm_mat_color0;                 /* +0x04 */
    u32 prm_mat_color1;                 /* +0x08 */
    u32 prm_polygon_attr;               /* +0x0c */
    u32 prm_tex_image;                  /* +0x10 */
    u32 prm_tex_pltt;                   /* +0x14 */
    u32 pad18[5];                       /* +0x18..+0x2b */
    u16 orig_width;                     /* +0x2c */
    u16 orig_height;                    /* +0x2e */
    s32 mag_w;                          /* +0x30 */
    s32 mag_h;                          /* +0x34 */
} NnsV4G3dMatAnmResult;

typedef struct NnsV4G3dResTexData {
    u32 tex_image_param;                /* +0x00 */
    u32 extra_param;                    /* +0x04 */
} NnsV4G3dResTexData;

typedef struct NnsV4G3dResTexHeader {
    u32 pad00[2];                       /* +0x00..+0x07 */
    u32 tex_vram_key_word;              /* +0x08 (low u16 = vram addr) */
    u32 pad0c[3];                       /* +0x0c..+0x17 */
    u32 tex4x4_vram_key_word;           /* +0x18 (low u16 = vram addr) */
    u8 pad1c[0x20];                     /* +0x1c..+0x3b */
    NnsV4G3dDictHeader dict_tex;        /* +0x3c */
} NnsV4G3dResTexHeader;

static inline u8 *NNSi_V4G3dGetMatByIdx(u8 *mat_block, u32 idx)
{
    if (mat_block) {
        u32 *ofs = (u32 *)NNSi_V4G3dGetDictDataByIdx((NnsV4G3dDictHeader *)(mat_block + 4), idx);
        if (ofs)
            return mat_block + *ofs;
    }
    return 0;
}

static inline u8 *NNSi_V4G3dGetMatByIdxRaw(u8 *mat_block, u32 idx)
{
    if (mat_block) {
        u32 *ofs = (u32 *)NNSi_V4G3dGetDictDataConst((const NnsV4G3dDictHeader *)(mat_block + 4), idx);
        if (ofs)
            return mat_block + *ofs;
    }
    return 0;
}

/* Additional NNS_Snd / NNS_Fnd / NNS_G2d structs for Group 2 */
typedef struct NnsV4SndArcFatEntry {
    u32 file_offset;                    /* +0x00 */
    u32 file_size;                      /* +0x04 */
    u32 mem_ptr;                        /* +0x08 */
    u32 reserved0c;                     /* +0x0c */
} NnsV4SndArcFatEntry;

typedef struct NnsV4SndArcFatBlock {
    u32 signature;                      /* +0x00 */
    u32 size;                           /* +0x04 */
    u32 count;                          /* +0x08 */
    NnsV4SndArcFatEntry files[1];       /* +0x0c */
} NnsV4SndArcFatBlock;

typedef struct NnsV4SndArc {
    u8 header[16];                      /* +0x00..+0x0f */
    u32 symb_offset;                    /* +0x10 */
    u32 symb_size;                      /* +0x14 */
    u32 info_offset;                    /* +0x18 */
    u32 info_size;                      /* +0x1c */
    u32 fat_offset;                     /* +0x20 */
    u32 fat_size;                       /* +0x24 */
    u32 file_offset;                    /* +0x28 */
    u32 file_size;                      /* +0x2c */
    u32 file_open_flag;                 /* +0x30 */
    u8 pad34[0x50];                     /* +0x34..+0x83 */
    NnsV4SndArcFatBlock *fat;           /* +0x84 */
    u32 symb;                           /* +0x88 */
    u32 info;                           /* +0x8c */
    u32 load_block_size;                /* +0x90 */
} NnsV4SndArc;

#define NNS_V4_SND_ARC_HEADER_SIZE      48u
#define NNS_V4_SND_SEQ_PLAYER_PRIO_OFF  61
#define NNS_V4_SND_LOAD_BANK_FLAG       6
#define NNS_V4_SND_LOAD_SEQ_FLAG        1

typedef struct NnsV4SndSeqArcEntryInfo {
    u32 seq_offset;                     /* +0x00 */
    u16 bank_no;                        /* +0x04 */
    u8 volume;                          /* +0x06 */
    u8 channel_prio;                    /* +0x07 */
} NnsV4SndSeqArcEntryInfo;

typedef struct NnsV4SndSeqDataHeader {
    u8 pad00[0x18];                     /* +0x00..+0x17 */
    u32 data_offset;                    /* +0x18 */
} NnsV4SndSeqDataHeader;

typedef NnsV4SndSeqPlayer NnsV4SndSeqPlayerNode;

typedef struct NnsV4FndExpHeapRegion {
    u32 start;                          /* +0x00 */
    u32 end;                            /* +0x04 */
} NnsV4FndExpHeapRegion;

typedef struct NnsV4FndExpHeapMBlock {
    u32 signature_attr;                 /* +0x00 */
    u32 block_size;                     /* +0x04 */
    struct NnsV4FndExpHeapMBlock *prev; /* +0x08 */
    struct NnsV4FndExpHeapMBlock *next; /* +0x0c */
} NnsV4FndExpHeapMBlock;

typedef struct NnsV4FndExpHeapMBlockList {
    NnsV4FndExpHeapMBlock *head;        /* +0x00 */
    NnsV4FndExpHeapMBlock *tail;        /* +0x04 */
} NnsV4FndExpHeapMBlockList;

#define NNS_V4_FND_EXP_FREE_SIG         0x4652u
#define NNS_V4_FND_EXP_MIN_BLOCK_SIZE   16u

typedef struct NnsV4G2dBinaryFileHeader {
    u32 signature;                      /* +0x00 */
    u16 byte_order;                     /* +0x04 */
    u16 version;                        /* +0x06 */
    u32 file_size;                      /* +0x08 */
    u16 header_size;                    /* +0x0c */
    u16 data_blocks;                    /* +0x0e */
} NnsV4G2dBinaryFileHeader;

typedef struct NnsV4G2dBinaryBlockHeader {
    s32 kind;                           /* +0x00 */
    s32 size;                           /* +0x04 */
} NnsV4G2dBinaryBlockHeader;

typedef struct NnsV4G2dRndSurfaceInit {
    u8 pad00[0x10];                     /* +0x00..+0x0f */
    u32 active;                         /* +0x10 */
    u32 surface_type;                   /* +0x14 */
    u32 cb_before_cell;                 /* +0x18 */
    u32 cb_after_cell;                  /* +0x1c */
    u32 cb_before_oam;                  /* +0x20 */
    u32 cb_after_oam;                   /* +0x24 */
} NnsV4G2dRndSurfaceInit;

#define NNS_V4_G2D_RND_SURFACE_SIZE     72u
#define NNS_V4_G2D_SURFACE_TYPE_NONE    3u

/* ============================================================================
 * Globals
 * ========================================================================== */

#define g_MslV4StdoutFile               UNK_020f614c
#define g_MslV4FileMutex                UNK_02101a20
#define g_MslV4LockOwner                UNK_02101990
#define g_MslV4LockDepth                UNK_021019b4
#define g_MslV4Errno                    DAT_02101db0
#define g_NnsV4SndDriver                DAT_02101dfc
#define g_NnsV4SndSleepCallbackNode     DAT_02101e0c
#define g_NnsV4SndWakeCallbackNode      DAT_02101e18
#define g_NnsV4SndFreeSeqList           DAT_02101e30
#define g_NnsV4SndPrioSeqList           DAT_02101e3c
#define g_NnsV4SndCurArc                DAT_02102874
#define g_NnsV4G2dRndState              DAT_02104754
#define g_NnsV4G2dMtxScratch            DAT_020f66d4
#define g_NnsV4G2dMtxCacheTag           (DAT_020f66d4.tag)
#define g_NnsV4G2dOamWorkBuf            DAT_021047e4
#define g_NnsV4G2dMtxCacheBuf           DAT_02104ee4
#define g_NnsV4G2dCurRndCore            DAT_02105718
#define g_NnsV4G2dDefaultCb0            DAT_020139f4
#define g_NnsV4G2dDefaultCb1            DAT_02013b08
#define g_NnsV4G2dDefaultCb2            DAT_02013b8c
#define g_NnsV4G2dDefaultCb3            DAT_02013d78
#define g_NnsV4G3dAnmInitTableCount     DAT_020f66f8
#define g_NnsV4G3dAnmInitTable          DAT_020f671c
#define g_NnsV4G3dFuncSbcMatTable       DAT_020f67a4
#define g_NnsV4G3dFuncSbcShpTable       DAT_020f67b4
#define g_NnsV4G3dFreeTexVramCb         DAT_020f6938
#define g_NnsV4G3dFreePlttVramCb        DAT_020f6940
#define g_NnsV4G3dGlb                   DAT_0210571c
#define g_NnsV4G3dGlbProjCmd            DAT_02105720
#define g_NnsV4G3dGlbCamCmd             DAT_02105768
#define g_NnsV4G3dGlbLightCmd           DAT_02105798
#define g_NnsV4G3dCurRS                 DAT_02105980

extern char UNK_020f614c[];
extern char UNK_02101a20[];
extern u32 UNK_02101990[];
extern u32 UNK_021019b4[];
extern char *UNK_021181a0[];
extern s32 DAT_02101db0;
extern NnsV4SndDriverState DAT_02101dfc;
extern char DAT_02101e0c[];
extern char DAT_02101e18[];
extern u8 DAT_02101e30[];
extern u8 DAT_02101e3c[];
extern NnsV4SndArc *DAT_02102874;
extern NnsV4G2dRndState DAT_02104754;
extern NnsV4G2dMtxScratch DAT_020f66d4;
extern NnsV4G2dMtxFlagEntry DAT_021047e4[];
extern NnsV4G2dMtxCacheEntry DAT_02104ee4[NNS_V4_G2D_MTX_ENTRY_COUNT];
extern NnsV4G2dRndCoreInstance *DAT_02105718;
extern u8 DAT_020139f4[];
extern u8 DAT_02013b08[];
extern u8 DAT_02013b8c[];
extern u8 DAT_02013d78[];
extern u32 DAT_020f66f8;
extern NnsV4G3dAnmInitEntry DAT_020f671c[];
extern void (*DAT_020f67a4[])(void *, s32, void *, u32);
extern void (*DAT_020f67b4[])(void *, s32, void *, u32);
extern void (*DAT_020f6938)(void *);
extern void (*DAT_020f6940)(void *);
extern NnsV4G3dGlb DAT_0210571c;
extern u8 DAT_02105720[];
extern u8 DAT_02105768[];
extern u8 DAT_02105798[];
extern NnsV4G3dRS *DAT_02105980;

/* ============================================================================
 * External Callee Bridges
 * ========================================================================== */

#define MSL_V4_PFormatter               FUN_02002ed8
#define MSL_V4_FileWrite                FUN_020036fc
#define MSL_V4_StringReadChar           FUN_02003abc
#define MSL_V4_ScanUInt                 FUN_02005350
#define MSL_V4_Fwide                    FUN_020058ac
#define MSL_V4_CopySign                 FUN_02006ac4
#define MSL_V4_DecimalRoundDigits       FUN_02006edc
#define MSL_V4_DoubleToDecimal(dec, lo, hi) \
    (((void (*)(MslV4Decimal *, s32, s32))FUN_020079f0)((dec), (lo), (hi)))
#define MSL_V4_FpClassifyDouble         FUN_020082e4

#define NNS_V4_SndStopSoundAll          FUN_0200d524
#define NNS_V4_SndWakeStub              FUN_0200d55c
#define NNS_V4_SndInitResourceMgr       FUN_0200d664
#define NNS_V4_SndPlayerSetVolume       FUN_0200d7ec
#define NNS_V4_SndPlayerSetChannelPrio  FUN_0200d82c
#define NNS_V4_SndPlayerSetSeqNo        FUN_0200d88c
#define NNS_V4_SndPlayerSetSeqArcNo     FUN_0200d8b0
#define NNS_V4_SndPlayerInitAll         FUN_0200d978
#define NNS_V4_SndPlayerAllocSeq        FUN_0200db90
#define NNS_V4_SndPlayerFreeSeq         FUN_0200dc28
#define NNS_V4_SndPlayerCreateHeap      FUN_0200dcf8
#define NNS_V4_SndPlayerUpdateChannel   FUN_0200dd4c
#define NNS_V4_SndPlayerInsertPrioList  FUN_0200dde4
#define NNS_V4_SndPlayerForceStopSeq    FUN_0200de38
#define NNS_V4_SndCaptureInit           FUN_0200e5d8
#define NNS_V4_SndArcLoadSeqFile        FUN_0200f534
#define NNS_V4_SndArcLoadBankFile       FUN_0200f618

#define NNS_V4_FndAppendListObject      FUN_020119b8
#define NNS_V4_FndPrependListObject     FUN_02011a0c
#define NNS_V4_FndRemoveListObject      FUN_02011ac0
#define NNS_V4_FndGetNextListObject     FUN_02011b20
#define NNS_V4_FndExpRemoveMBlock       FUN_02011c9c
#define NNS_V4_FndExpInsertMBlock       FUN_02011cc4
#define NNS_V4_FndExpInitMBlock         FUN_02011cf4
#define NNS_V4_FndAllocFromFrmHeapHead  FUN_0201231c
#define NNS_V4_FndAllocFromFrmHeapTail  FUN_02012378

#define NNS_V4_G2dRndResetMtxCache      FUN_02013810
#define NNS_V4_G2dRndCoreDrawCell3D     FUN_020160bc
#define NNS_V4_G2dRndCoreAppendOam      FUN_020164d8
#define NNS_V4_G2dFontCalcStringWidth   FUN_02016e2c
#define NNS_V4_G2dCharCanvasDrawGlyph(c, f, x, y, col, ch) \
    (((s32 (*)(void *, NnsV4G2dFont *, s32, s32, s32, s32))FUN_02017bf0)((c), (f), (x), (y), (col), (ch)))
#define NNS_V4_G2dTextCanvasDrawTagged  FUN_020182dc

#define NNS_V4_G3dTexReleaseTexKey      FUN_02018e34
#define NNS_V4_G3dTexReleasePlttKey     FUN_02018eec
#define NNS_V4_G3dBindMdlTex            FUN_020190f4
#define NNS_V4_G3dReleaseMdlTex         FUN_020191f4
#define NNS_V4_G3dBindMdlPltt           FUN_02019360
#define NNS_V4_G3dReleaseMdlPltt        FUN_02019468
#define NNS_V4_G3dGeFlushBuffer         FUN_0201c8a0
#define NNS_V4_G3dGeSendDL              FUN_0201c920
#define NNS_V4_G3dGeBufferOP_N          FUN_0201c9d4
#define NNS_V4_G3dMdlSetMdlDiff         FUN_0201d120
#define NNS_V4_G3dMdlSetMdlPolygonID    FUN_0201d218
#define NNS_V4_G3dMdlSetMdlFogEnable    FUN_0201d290
#define NNS_V4_G3dGetDictDataByName     FUN_0201d43c
#define NNS_V4_G3dGetTex                FUN_0201d774
#define NNS_V4_G3dAnmCalcMatColor       FUN_0201ef1c
#define NNS_V4_G3dAnmCalcMatAlpha       FUN_0201f084

#define NITRO_V4_MtxCopy44              FUN_0205bb34
#define NITRO_V4_FXDiv                  FUN_0205c520
#define NITRO_V4_G3XGetClipMtx          FUN_0205e8c4
#define NITRO_V4_G3XGetVectorMtx        FUN_0205e8f4
#define NITRO_V4_OsLockMutex            FUN_0206719c
#define NITRO_V4_OsUnlockMutex          FUN_02067220
#define NITRO_V4_OsTryLockMutex         FUN_020672b8
#define NITRO_V4_SndStartSeq            FUN_02069510
#define NITRO_V4_SndSetTrackAllocChan   FUN_02069628
#define NITRO_V4_SndInitDriver          FUN_0206992c
#define NITRO_V4_SndGetCurrentCmdTag    FUN_02069e58
#define NITRO_V4_PmAppendPreSleepCb     FUN_0206beb8
#define NITRO_V4_PmAppendPostSleepCb    FUN_0206bed0

extern s32 FUN_02002ed8(void *(*write_fn)(void *, const void *, u32), void *file, const char *fmt, MslV4VaList args);
extern void *FUN_020036fc(void *file, const void *buf, u32 count);
extern void FUN_02003abc(void);
extern u32 FUN_02005350(s32 base, u32 max_val, void (*get_fn)(void), MslV4StrScanState *st, s32 *chars_read, s32 *neg, s32 *overflow);
extern s32 FUN_020058ac(void *file, s32 mode);
extern double FUN_02006ac4(double x, double y);
extern void FUN_02006edc(MslV4Decimal *dec, s32 digits);
extern void FUN_020079f0(void *dec, double val);
extern s32 FUN_020082e4(double x);

extern void FUN_0200d524(void);
extern void FUN_0200d55c(void);
extern void FUN_0200d664(void);
extern void FUN_0200d7ec(void *handle, u8 volume);
extern void FUN_0200d82c(void *handle, u8 prio);
extern void FUN_0200d88c(void *handle, u32 seq_no);
extern void FUN_0200d8b0(void *handle, u32 seq_arc_no, u32 index);
extern void FUN_0200d978(void);
extern NnsV4SndSeqPlayer *FUN_0200db90(void *handle, u32 player_no, s32 prio);
extern void FUN_0200dc28(NnsV4SndSeqPlayer *seq_player);
extern u32 FUN_0200dcf8(u32 player_no, NnsV4SndSeqPlayer *seq_player);
extern u32 FUN_0200dd4c(NnsV4SndSeqPlayer *seq_player);
extern u32 FUN_0200dde4(NnsV4SndSeqPlayerNode *node);
extern u32 FUN_0200de38(NnsV4SndSeqPlayerNode *node);
extern void FUN_0200e5d8(void);
extern s32 FUN_0200f534(u32 seq_no, u32 flags, u32 heap, u32 cache, NnsV4SndSeqDataHeader **out_data);
extern u32 FUN_0200f618(u32 bank_no, u32 flags, u32 heap, u32 cache, void **out_bank);

extern void FUN_020119b8(void *list, void *object);
extern void FUN_02011a0c(NnsV4FndList *list, void *object);
extern u32 FUN_02011ac0(void *list, void *object);
extern void *FUN_02011b20(void *list, void *object);
extern NnsV4FndExpHeapMBlock *FUN_02011c9c(NnsV4FndExpHeapMBlockList *list, NnsV4FndExpHeapMBlock *block);
extern u32 FUN_02011cc4(NnsV4FndExpHeapMBlockList *list, u32 block, NnsV4FndExpHeapMBlock *prev);
extern u32 FUN_02011cf4(NnsV4FndExpHeapRegion *region, u32 sig);
extern u32 FUN_0201231c(u32 *heap_head, u32 size, u32 align);
extern u32 FUN_02012378(u32 *heap_head, u32 size, u32 align);

extern void FUN_02013810(void);
extern void FUN_020160bc(NnsV4G2dRndCoreSurface *surface, void *cell);
extern void FUN_020164d8(void *oam);
extern s32 FUN_02016e2c(void *font, s32 h_space, const void *str);
extern s32 FUN_02017bf0(void *char_canvas, NnsV4G2dFont *font, s32 x, s32 y, s32 color, u16 ch);
extern void FUN_020182dc(NnsV4G2dTextCanvas *ctx, s32 x, s32 y, s32 area_w, void *tag_cb, u32 flags, void *str, NnsV4G2dTextDir dirs);

extern void FUN_02018e34(void *tex, void **out_tex_key, void **out_tex4x4_key);
extern void *FUN_02018eec(void *tex);
extern s32 FUN_020190f4(void *mdl, void *tex);
extern void FUN_020191f4(void *mdl);
extern s32 FUN_02019360(void *mdl, void *tex);
extern void FUN_02019468(void *mdl);
extern u32 FUN_0201c8a0(void);
extern void FUN_0201c920(const void *dl_ptr, s32 dl_size);
extern void FUN_0201c9d4(u32 op, const void *args, u32 num);
extern void FUN_0201d120(NnsV4G3dResMdlHeader *res_mdl, u32 mat_idx, u32 diff_rgb);
extern void FUN_0201d218(NnsV4G3dResMdlHeader *res_mdl, u32 mat_idx, u32 poly_id);
extern void FUN_0201d290(NnsV4G3dResMdlHeader *res_mdl, u32 mat_idx, u32 enable);
extern void *FUN_0201d43c(void *dict, const void *name);
extern void *FUN_0201d774(void *res_file);
extern u32 FUN_0201ef1c(u8 *res_anm, u32 data_info, s32 frame);
extern u16 FUN_0201f084(const u8 *res_anm, u32 data_info, u32 frame);

extern void FUN_0205bb34(u32 *src, void *dst);
extern s32 FUN_0205c520(s32 numer, s32 denom);
extern s32 FUN_0205e8c4(u32 *out_mtx);
extern s32 FUN_0205e8f4(void *out_vec);
extern void FUN_0206719c(void *mutex);
extern void FUN_02067220(void *mutex);
extern s32 FUN_020672b8(void *mutex);
extern u32 FUN_02069510(u32 player_no, const void *base, u32 offset, void *bank);
extern u32 FUN_02069628(u32 player_no, u32 track_mask, u32 chan_mask);
extern void FUN_0206992c(void);
extern u32 FUN_02069e58(void);
extern void FUN_0206beb8(void *cb_info);
extern void FUN_0206bed0(void *cb_info);

/* ============================================================================
 * Batch 19A Function Symbol Bridges
 * ========================================================================== */

/* Group 1 (targets 1-19) */
#define MSL_StrToL                          FUN_020057d0
#define MSL_DoubleToDecimalStr              FUN_02007b70
#define NNS_SndInit                         FUN_0200d460
#define NNSi_SndPlayerStartSeq              FUN_0200dc34
#define NNS_FndInsertListObject             FUN_02011a5c
#define NNS_FndAllocFromFrmHeapEx           FUN_02012454
#define NNS_G2dBeginRenderingEx             FUN_02014374
#define NNSi_G2dRndCoreDrawCellFast2D       FUN_0201671c
#define NNS_G2dRndCoreDrawCell              FUN_02016a64
#define NNSi_G2dTextCanvasDrawStringLine    FUN_02018228
#define NNSi_G2dTextCanvasDrawAlignedText   FUN_02018568
#define NNSi_G3dAnmObjInsertSorted          FUN_02018ad8
#define NNS_G3dBindMdlSet                   FUN_020194ec
#define NNS_G3dGlbFlushP                    FUN_02019784
#define NNSi_G3dFuncSbc_MTX                 FUN_0201a420
#define NNS_G3dGeGetCurrentMtx              FUN_0201cab8
#define NNS_G3dMdlSetMdlDiffAll             FUN_0201d37c
#define NNS_G3dMdlSetMdlPolygonIDAll        FUN_0201d3bc
#define NNSi_G3dSbcNodeDescCallback         FUN_0201da60

/* Group 2 (targets 20-40) */
#define MSL_Printf                          FUN_0200376c
#define MSL_Scalbn                          FUN_02006bc8
#define MSL_DecimalLessThan                 FUN_0200766c
#define NNSi_SndPlayerAllocSeqPlayer        FUN_0200de70
#define NNS_SndArcInitOnMemory              FUN_0200ea9c
#define NNSi_SndArcPlayerStartSeqEx         FUN_0200ff70
#define NNSi_SndArcPlayerStartSeqArc        FUN_0201006c
#define NNSi_FndRecycleExpHeapRegion        FUN_02012078
#define NNS_G2dFindBinaryBlock              FUN_02012b70
#define NNS_G2dInitRndCoreSurface           FUN_02014318
#define NNS_G3dAnmObjInit                   FUN_020189e4
#define NNS_G3dReleaseMdlSet                FUN_0201959c
#define NNSi_G3dFuncSbc_MAT                 FUN_0201a974
#define NNSi_G3dSendShpDL                   FUN_0201aa24
#define NNSi_G3dFuncSbc_SHP                 FUN_0201aaf8
#define NNS_G3dGetResultMtx                 FUN_0201cb44
#define NNS_G3dResDefaultRelease            FUN_0201ce50
#define NNS_G3dMdlSetMdlFogEnableFlagAll    FUN_0201d3fc
#define NNS_G3dGetMdlSet                    FUN_0201d764
#define NNSi_G3dAnmCalcNsBma                FUN_0201f244
#define NNSi_G3dAnmTexPatBindTex            FUN_0201f834

/* Group 3 types, helpers, globals & externs */

typedef struct MslV4FileStream {
    s32 handle;                         /* +0x00 */
    u32 open_mode : 2;                  /* +0x04 bits 0..1 */
    u32 io_mode : 3;                    /* +0x04 bits 2..4 */
    u32 file_kind : 2;                  /* +0x04 bits 5..6 */
    u32 file_state : 3;                 /* +0x04 bits 7..9 */
    u32 mode_pad : 22;                  /* +0x04 bits 10..31 */
    u32 io_state : 3;                   /* +0x08 bits 0..2 */
    u32 state_pad : 29;                 /* +0x08 bits 3..31 */
    u8 eof;                             /* +0x0c */
    u8 error;                           /* +0x0d */
    u16 state_pad16;                    /* +0x0e */
    s32 pad10[2];                       /* +0x10..+0x17 */
    s32 buffer_len;                     /* +0x18 */
    s32 pad1c[3];                       /* +0x1c..+0x27 */
    s32 unread_len;                     /* +0x28 */
} MslV4FileStream;

typedef struct NnsV4SndHeapBlock {
    u32 pad00[2];                       /* +0x00..+0x07 */
    u32 size;                           /* +0x08 */
    void (*callback)(void *, u32, u32, u32); /* +0x0c */
    u32 data1;                          /* +0x10 */
    u32 data2;                          /* +0x14 */
    u32 link_prev;                      /* +0x18 */
    u32 link_next;                      /* +0x1c */
    u8 payload[1];                      /* +0x20 */
} NnsV4SndHeapBlock;

typedef struct NnsV4SndHeap {
    u32 frm_heap;                       /* +0x00 */
    NnsV4FndList section_list;          /* +0x04 */
} NnsV4SndHeap;

typedef struct NnsV4SndPlayer {
    NnsV4FndList player_list;           /* +0x00..+0x0b */
    u8 pad0c[0x0c];                     /* +0x0c..+0x17 */
    u32 playable_limit;                 /* +0x18 */
    u32 allocatable_channel;            /* +0x1c */
    u32 heap_size;                      /* +0x20 */
} NnsV4SndPlayer;                       /* 36 bytes */

typedef struct NnsV4SndHandle {
    NnsV4SndSeqPlayer *player;          /* +0x00 */
} NnsV4SndHandle;

typedef struct NnsV4SndCaptureState {
    u32 is_active;                      /* +0x00 */
    u32 capture_type;                   /* +0x04 */
    u32 pad08[6];                       /* +0x08..+0x1f */
    u32 lock_channel_mask;              /* +0x20 */
    u32 stop_channel_mask;              /* +0x24 */
    u32 capture_mask;                   /* +0x28 */
    s32 alarm_no;                       /* +0x2c */
} NnsV4SndCaptureState;

typedef struct NnsV4SndArcStrmPlayer {
    u8 strm_obj[92];                    /* +0x000..+0x05b */
    u8 fs_file[140];                    /* +0x05c..+0x0e7 */
    s32 fade_val[10];                   /* +0x0e8..+0x10f */
    union {
        u32 state_flags;
        struct {
            s32 active_bit : 1;
            s32 playing_bit : 1;
            s32 start_bit : 1;
            s32 fade_stop_bit : 1;
            s32 flag_rest : 28;
        };
    };                                  /* +0x110 */
    s32 flag_114;                       /* +0x114 */
    s32 flag_118;                       /* +0x118 */
    u32 pad11c;                         /* +0x11c */
    u32 handle_ptr;                     /* +0x120 */
    u8 num_channels;                    /* +0x124 */
    u8 pad125;                          /* +0x125 */
    u8 ch_no_list[6];                   /* +0x126..+0x12b */
    void *buffer;                       /* +0x12c */
    u32 buf_size;                       /* +0x130 */
    u8 pad134[20];                      /* +0x134..+0x147 */
    s32 player_no;                      /* +0x148 */
    u8 pad14c[8];                       /* +0x14c..+0x153 */
    s32 vol_strm;                       /* +0x154 */
    s32 vol_ctrl;                       /* +0x158 */
    s32 cur_vol;                        /* +0x15c */
    u8 pad160[20];                      /* +0x160..+0x173 */
} NnsV4SndArcStrmPlayer;

typedef struct NnsV4SndWaveArc {
    u8 pad00[0x08];                     /* +0x00..+0x07 */
    u32 file_size;                      /* +0x08 */
    u8 pad0c[0x2c];                     /* +0x0c..+0x37 */
    u32 table_head_idx;                 /* +0x38 */
} NnsV4SndWaveArc;

#define NNS_V4_SND_WAVE_OFFSET_BASE     (0x3c / 4)
#define NNS_V4_SND_WAVE_NEXT_BASE       (0x40 / 4)
#define NNS_V4_SND_WAVE_ALLOC_PAD       0x20u
#define NNS_V4_SND_ARC_STRM_PLAYER_NUM  4
#define NNS_V4_SND_ARC_STRM_BUF_SHIFT   11
#define NNS_V4_SND_ARC_FS_FILE_OFF      0x34

typedef struct NnsV4G2dCellDataBank {
    u16 num_cells;                      /* +0x00 */
    u16 bank_attributes;                /* +0x02 */
    u32 cell_array_base;                /* +0x04 */
} NnsV4G2dCellDataBank;

typedef struct NnsV4G2dMtxCacheState {
    u8 pad00[0x20];                     /* +0x00..+0x1f */
    u32 surface_flags;                  /* +0x20 */
} NnsV4G2dMtxCacheState;

typedef struct NnsV4G2dRendererInstance {
    u8 rnd_core[112];                   /* +0x00..+0x6f */
    u32 surface_list;                   /* +0x70 */
    u32 opt_flag;                       /* +0x74 */
    u32 overwrite_enable_flag;          /* +0x78 */
    u32 overwrite_pltt_no;              /* +0x7c */
    u32 overwrite_priority;             /* +0x80 */
    u32 overwrite_mosaic;               /* +0x84 */
    u16 overwrite_obj_mode;             /* +0x88 */
    u16 pad8a;                          /* +0x8a */
    u32 cb_before_cell;                 /* +0x8c */
    u32 cb_after_cell;                  /* +0x90 */
    u16 cur_z_offset;                   /* +0x94 */
} NnsV4G2dRendererInstance;

typedef struct NnsV4G2dBgCharData {
    u32 pad00;                          /* +0x00 */
    u32 pixel_fmt;                      /* +0x04 */
    u32 pad08[2];                       /* +0x08..+0x0f */
    u32 byte_size;                      /* +0x10 */
    u32 raw_data;                       /* +0x14 */
} NnsV4G2dBgCharData;

typedef struct NnsV4G2dBgCharPos {
    u16 pad00;                          /* +0x00 */
    u16 width;                          /* +0x02 */
    u16 height;                         /* +0x04 */
} NnsV4G2dBgCharPos;

#define NNS_V4_G2D_BG_FMT_8BPP          4u
#define NNS_V4_G2D_DMA_NONE             0xffffffffu

typedef struct NnsV4G3dTexSrtMat {
    u32 pad00[6];                       /* +0x00..+0x17 */
    s32 scale_s;                        /* +0x18 */
    s32 scale_t;                        /* +0x1c */
    s16 sin_r;                          /* +0x20 */
    s16 cos_r;                          /* +0x22 */
    s32 trans_s;                        /* +0x24 */
    s32 trans_t;                        /* +0x28 */
    u16 width;                          /* +0x2c */
    u16 height;                         /* +0x2e */
} NnsV4G3dTexSrtMat;

typedef struct NnsV4G3dPlttBindDesc {
    u16 ofs_mat_idx;                    /* +0x00 */
    u8 num_mat_idx;                     /* +0x02 */
    u8 bound_flag;                      /* +0x03 */
} NnsV4G3dPlttBindDesc;

typedef struct NnsV4G3dPlttData {
    u16 offset;                         /* +0x00 */
    u16 flags;                          /* +0x02 */
} NnsV4G3dPlttData;

typedef struct NnsV4G3dResTexPlttCtx {
    u8 pad00[0x2c];                     /* +0x00..+0x2b */
    u32 pltt_vram_key;                  /* +0x2c */
} NnsV4G3dResTexPlttCtx;

typedef struct NnsV4G3dResMdlMatRef {
    u32 size;                           /* +0x00 */
    u32 ofs_sbc;                        /* +0x04 */
    u32 ofs_mat;                        /* +0x08 */
    u8 pad0c[0x0c];                     /* +0x0c..+0x17 */
    u8 num_mat;                         /* +0x18 */
} NnsV4G3dResMdlMatRef;

typedef struct NnsV4G3dAnmObjMap {
    u32 pad00[3];                       /* +0x00..+0x0b */
    u32 func_anm;                       /* +0x0c */
    u32 pad10[2];                       /* +0x10..+0x17 */
    u8 priority;                        /* +0x18 */
    u8 num_map_data;                    /* +0x19 */
    u16 map_data[1];                    /* +0x1a */
} NnsV4G3dAnmObjMap;

#define NNS_V4_G3D_ANM_MAP_VALID_BIT    0x100u
#define NNS_V4_G3D_MAT_PLTT_BASE_OFF    0x1c

static inline u32 NNSi_V4G3dGetPlttKeyAddr(u32 key)
{
    return (u32)((key & 0x0000ffffu) << 3);
}

static inline void *NNSi_V4G3dGetDictNameByIdx(const NnsV4G3dDictHeader *dict, u32 idx)
{
    if (dict && idx < dict->num_entry) {
        u8 *entry = (u8 *)dict + dict->ofs_entry;
        u8 *names = entry + *(u16 *)(entry + 2);
        return names + idx * 16;
    }
    return 0;
}

#define g_NnsV4SndPlayers               DAT_02102288
#define g_NnsV4SndCaptureMsgQueue       DAT_021027e0
#define g_NnsV4SndCaptureState          DAT_02102820
#define g_NnsV4SndArcStrmPlayers        DAT_0210316c
#define g_NnsV4G2dBgCntRegs             DAT_020ec024
#define g_NnsV4G2dBgDmaNo               DAT_020f96e4
#define g_NnsV4G3dFuncAnmTexPat         DAT_020f6704

extern NnsV4SndPlayer DAT_02102288[];
extern char DAT_021027e0[];
extern NnsV4SndCaptureState DAT_02102820;
extern NnsV4SndArcStrmPlayer DAT_0210316c[NNS_V4_SND_ARC_STRM_PLAYER_NUM];
extern volatile u16 * const DAT_020ec024[];
extern u32 DAT_020f96e4;
extern u32 DAT_020f6704;

#define MSL_V4_FlushAllStreams          FUN_02000e5c
#define MSL_V4_FlushBuffer              FUN_02000f4c
#define NNS_V4_SndUnlockChannel         FUN_0200d5b0
#define NNS_V4_SndUnlockCapture         FUN_0200d5e0
#define NNS_V4_SndFreeAlarm             FUN_0200d644
#define NNS_V4_SndHandleReleaseSound    FUN_0200d7b8
#define NNS_V4_SndPlayerInsertPlayerLst FUN_0200dd94
#define NNS_V4_SndArcGetStrmPlayerInfo  FUN_0200ede0
#define NNS_V4_SndHeapAlloc             FUN_0200f18c
#define NNS_V4_SndHeapCreateSection     FUN_0200f364
#define NNS_V4_SndArcClearAllCache      FUN_0200f3a0
#define NNS_V4_SndWaveArcDisposeCb      FUN_0200fc3c
#define NNS_V4_SndArcStrmFreeBufCb      FUN_02010b68
#define NNS_V4_SndArcStrmSetupBuffer    FUN_02010884
#define NNS_V4_FndGetPrevListObject     FUN_02011b38
#define NNS_V4_FndAllocFromExpHead      FUN_02011f14
#define NNS_V4_FndAllocFromExpTail      FUN_02011fc8
#define NNS_V4_FndFreeToFrmHeap         FUN_02012488
#define NNS_V4_G2dGetMtxCacheByIdx      FUN_02014b1c
#define NNS_V4_G2dInitRndCore           FUN_020167e4
#define NNS_V4_G3dGetDictIdxByName      FUN_0201d5fc
#define NITRO_V4_FsReadFile(f, dst, len)  FUN_0205a150((FSFile *)(f), (dst), (s32)(len))
#define NITRO_V4_FsSeekFile(f, ofs, orig) FUN_0205a160((FSFile *)(f), (s32)(ofs), (orig))
#define NITRO_V4_CpGetDivResult32       FUN_0205c600
#define NITRO_V4_CpSetDiv32_32          FUN_0205c6d8
#define NITRO_V4_MiDmaCopy16            FUN_02064e48
#define NITRO_V4_OsReceiveMessage       FUN_02066fc8
#define NITRO_V4_DcFlushRange           FUN_020673f0
#define NITRO_V4_DcFlushRangeU32(a, sz) FUN_0206740c((const void *)(a), (sz))
#define NITRO_V4_SndStopUnlockedChan    FUN_02069678
#define NITRO_V4_SndSetOutputMode       FUN_02069870
#define NITRO_V4_SndFlushCommand        FUN_02069c30
#define NITRO_V4_SndWaitForCmdProc      FUN_02069dec
#define NITRO_V4_SndGetWaveCount        FUN_0206a6a0
#define NITRO_V4_SndAssignWaveData      FUN_0206a6a8
#define NITRO_V4_SndGetWaveData         FUN_0206a6dc

extern s32 FUN_02000e5c(void);
extern s32 FUN_02000f4c(MslV4FileStream *stream, s32 unused);
extern u32 FUN_0200d5b0(u32 ch_mask);
extern u32 FUN_0200d5e0(u32 cap_mask);
extern u32 FUN_0200d644(s32 alarm_no);
extern void FUN_0200d7b8(NnsV4SndHandle *handle);
extern u32 FUN_0200dd94(NnsV4SndPlayer *player, NnsV4SndSeqPlayerNode *seq_player);
extern u8 *FUN_0200ede0(s32 player_no);
extern void *FUN_0200f18c(void *heap, u32 size, void (*cb)(void), void *user1, u32 user2);
extern void FUN_0200f364(NnsV4SndHeap *heap);
extern void FUN_0200f3a0(void);
extern void FUN_0200fc3c(void);
extern void FUN_02010884(NnsV4SndArcStrmPlayer *strm_player);
extern void FUN_02010b68(void);
extern void *FUN_02011b38(void *list, void *object);
extern s32 FUN_02011f14(s32 *heap, s32 size, s32 align);
extern s32 FUN_02011fc8(s32 *heap, s32 size, s32 align);
extern void FUN_02012488(u32 frm_heap, s32 mode);
extern NnsV4G2dMtxCacheState *FUN_02014b1c(s32 mtx_idx);
extern u32 FUN_020167e4(NnsV4G2dRendererInstance *rnd);
extern s32 FUN_0201d5fc(const void *dict, const void *name);
extern void FUN_02064e48(u32 dma_no, u32 src, u32 dst, u32 size);
extern u32 FUN_02066fc8(void *queue, u32 msg, u32 flags);
extern void FUN_020673f0(void *addr, u32 size);
extern u32 FUN_02069678(u32 ch_mask, u32 cap_mask, u32 alarm_mask, u32 flags);
extern u32 FUN_02069870(u32 a, u32 b, u32 c, u32 d);
extern u32 FUN_02069c30(u32 flags);
extern u32 FUN_02069dec(u32 tag);
extern u32 FUN_0206a6a0(void *wave_arc);
extern void FUN_0206a6a8(void *wave_arc, u32 slot, void *buf);
extern s32 FUN_0206a6dc(void *wave_arc, u32 slot);

/* Group 3 (targets 41-60) */
#define MSL_Fflush                          FUN_02001284
#define MSL_FillMem                         FUN_020015ec
#define NNSi_SndPlayerAllocSeqPlayerEx      FUN_0200db90
#define NNS_SndCaptureStop                  FUN_0200e678
#define NNS_SndArcReadFile                  FUN_0200eef8
#define NNS_SndHeapClear                    FUN_0200f0d0
#define NNS_SndHeapGetCurrentLevel          FUN_0200f314
#define NNSi_SndArcLoadWaveArcSingle        FUN_0200fc84
#define NNS_SndArcStrmSetupPlayer           FUN_02010234
#define NNS_FndAllocFromExpHeapEx           FUN_020121ac
#define NNSi_FndAllocFromFrmHeapHead        FUN_0201231c
#define NNS_G2dGetCellDataByIdx             FUN_02012914
#define NNSi_G2dSetU32Slot                  FUN_02013454
#define NNS_G2dInitRenderer                 FUN_0201424c
#define NNS_G2dLoadBGCharData               FUN_020156a4
#define NNS_G2dRndCoreDrawCellEx            FUN_02016b18
#define NNSi_G3dBindMdlPlttEntry            FUN_02019280
#define NNSi_G3dAnmInitNsBtp                FUN_0201f640
#define NNSi_G3dCalcTexMtxMaya              FUN_0201fb28
#define NNSi_G3dCalcTexMtxMayaNoScale       FUN_0201fc30

/* Group 4 types, helpers, globals & externs */

#define MSL_V4_STRCPY_HI_MASK           0x80808080u
#define MSL_V4_STRCPY_LO_MASK           0xfefefeffu
#define MSL_V4_SIG_MIN                  1
#define MSL_V4_SIG_MAX                  7
#define MSL_V4_SIG_IGN                  ((void (*)(s32))1)
#define MSL_V4_DBL_IMPLICIT_ONE         0x0010000000000000ULL
#define MSL_V4_DBL_MANTISSA_BITS        53

typedef void (*MslV4ExitHook)(void);
typedef void (*MslV4SigHandler)(s32);

typedef struct MslV4Thread {
    char pad00[0x6c];                   /* +0x00..+0x6b */
    s32 id;                             /* +0x6c */
} MslV4Thread;

typedef struct MslV4ThreadInfo {
    s32 reserved00;                     /* +0x00 */
    MslV4Thread *curr;                  /* +0x04 */
} MslV4ThreadInfo;

typedef struct MslV4LockSlot7 {
    char pad00[0x1c];                   /* +0x00..+0x1b */
    s32 val;                            /* +0x1c */
} MslV4LockSlot7;

typedef struct MslV4DecimalFull {
    s8 sign;                            /* +0x00 */
    u8 pad01;                           /* +0x01 */
    s16 exp;                            /* +0x02 */
    u8 length;                          /* +0x04 */
    u8 first_digit;                     /* +0x05 */
    u8 rest_digits[0x20];               /* +0x06..+0x25 */
} MslV4DecimalFull;

#define MSL_V4_DBL_AS_U64(d)            (*(u64 *)&(d))

typedef struct NnsV4SndArcStrmSwitchCtx {
    char pad00[0xc0];                   /* +0x000..+0x0bf */
    u8 strm_format;                     /* +0x0c0 */
    char padc1[3];                      /* +0x0c1..+0x0c3 */
    u16 sample_rate;                    /* +0x0c4 */
    char padc6[0x4a];                   /* +0x0c6..+0x10f */
    u32 flags;                          /* +0x110 */
    char pad114[0x28];                  /* +0x114..+0x13b */
    s32 (*callback)(void *, void *, void *, s32); /* +0x13c */
    s32 cb_arg;                         /* +0x140 */
    u32 strm_no;                        /* +0x144 */
    u32 player_no;                      /* +0x148 */
    char pad14c[0x14];                  /* +0x14c..+0x15f */
    u32 start_offset;                   /* +0x160 */
    s32 (*open_fn)(struct NnsV4SndArcStrmSwitchCtx *, s32); /* +0x164 */
    void (*close_fn)(struct NnsV4SndArcStrmSwitchCtx *);    /* +0x168 */
} NnsV4SndArcStrmSwitchCtx;

typedef struct NnsV4SndArcStrmPlayerFull {
    u8 strm_obj[92];                    /* +0x000..+0x05b */
    u8 fs_file[180];                    /* +0x05c..+0x10f */
    u32 state_flags;                    /* +0x110 */
    u8 pad114[12];                      /* +0x114..+0x11f */
    u32 handle_ptr;                     /* +0x120 */
    u8 num_channels;                    /* +0x124 */
    u8 pad125[7];                       /* +0x125..+0x12b */
    u32 buffer_addr;                    /* +0x12c */
    u32 buf_size;                       /* +0x130 */
    u8 pad134[20];                      /* +0x134..+0x147 */
    s32 player_no;                      /* +0x148 */
    u8 pad14c[40];                      /* +0x14c..+0x173 */
} NnsV4SndArcStrmPlayerFull;

#define NNS_V4_SND_STRM_TASK_COUNT      8
#define NNS_V4_SND_STRM_TASK_STRIDE     48
#define NNS_V4_SND_STRM_PLAYER_STRIDE   372
#define NNS_V4_SND_STRM_FLAG_OFFSET     0x10u
#define NNS_V4_SND_STRM_FLAG_SWITCH     0x20u
#define NNS_V4_SND_STRM_FMT_ADPCM       2
#define NNS_V4_SND_HEAP_ALIGN_MASK      0x1fu
#define NNS_V4_SND_HEAP_HDR_SIZE        0x20u

typedef struct NnsV4G2dFontGlyphTable {
    u8 cell_width;                      /* +0x00 */
    u8 cell_height;                     /* +0x01 */
    u16 cell_size;                      /* +0x02 */
    u8 pad04[3];                        /* +0x04..+0x06 */
    u8 rotate_mode;                     /* +0x07 */
    u8 glyph_data[1];                   /* +0x08 */
} NnsV4G2dFontGlyphTable;

typedef struct NnsV4G2dFontRes {
    u8 font_type;                       /* +0x00 */
    s8 linefeed;                        /* +0x01 */
    u16 alter_char_idx;                 /* +0x02 */
    u32 pad04;                          /* +0x04 */
    NnsV4G2dFontGlyphTable *cglp;       /* +0x08 */
} NnsV4G2dFontRes;

typedef struct NnsV4G2dFontFull {
    NnsV4G2dFontRes *resource;          /* +0x00 */
    s32 (*get_char)(const void **);     /* +0x04 */
} NnsV4G2dFontFull;

typedef struct NnsV4G2dCharCanvas {
    u8 pad00[0x14];                     /* +0x00..+0x13 */
    void (**draw_glyph_fn)(void *, void *, s32, s32, s32, void *); /* +0x14 */
} NnsV4G2dCharCanvas;

typedef struct NnsV4G2dTextSize {
    s32 w;                              /* +0x00 */
    s32 h;                              /* +0x04 */
} NnsV4G2dTextSize;

typedef struct NnsV4G2dRndCoreBeginCtx {
    s32 *surface;                       /* +0x00 */
    s32 pad04;                          /* +0x04 */
    s32 *img_proxy;                     /* +0x08 */
    void *pltt_proxy;                   /* +0x0c */
    u32 base_tex_addr;                  /* +0x10 */
    s32 base_2d_char_ofs;               /* +0x14 */
    s32 base_2d_pltt_ofs;               /* +0x18 */
} NnsV4G2dRndCoreBeginCtx;

#define NNS_V4_G2D_OAM_HIDDEN_Y         192u
#define NNS_V4_G2D_OAM_ATTR_BUF_SIZE    1024u
#define NNS_V4_G2D_OAM_AFFINE_BUF_SIZE  256u
#define NNS_V4_G2D_OAM_INDEX_BUF_SIZE   64u
#define NNS_V4_G2D_OAM_INVALID_VAL      65535u
#define NNS_V4_G2D_GLYPH_NOT_FOUND      0xffffu
#define NNS_V4_G2D_TEXT_H_CENTER        0x10u
#define NNS_V4_G2D_TEXT_H_RIGHT         0x20u
#define NNS_V4_G2D_TEXT_V_CENTER        0x02u
#define NNS_V4_G2D_TEXT_V_BOTTOM        0x04u

static inline NnsV4G2dTextSize NNSi_V4G2dTextCanvasGetSize(NnsV4G2dTextCanvas *ctx, const void *str)
{
    extern NnsV4G2dTextSize FUN_02016ea0(void *, s32, s32, const void *);
    NnsV4G2dTextSize res = FUN_02016ea0(ctx->font, ctx->h_space, ctx->v_space, str);
    return res;
}

typedef struct NnsV4G3dMatDataTex {
    u32 pad00[5];                       /* +0x00..+0x13 */
    u32 tex_image_param;                /* +0x14 */
    u32 pad18[3];                       /* +0x18..+0x23 */
    u32 mag_w;                          /* +0x24 */
    u32 mag_h;                          /* +0x28 */
} NnsV4G3dMatDataTex;

typedef struct NnsV4G3dMatBlockHdr {
    u16 ofs_tex_dict;                   /* +0x00 */
    u16 ofs_pltt_dict;                  /* +0x02 */
} NnsV4G3dMatBlockHdr;

typedef struct NnsV4G3dTexResLoad {
    u32 pad00[2];                       /* +0x00..+0x07 */
    u32 tex_vram_key;                   /* +0x08 */
    u16 tex_size;                       /* +0x0c */
    u16 pad0e;                          /* +0x0e */
    u16 tex_flag;                       /* +0x10 */
    u16 pad12;                          /* +0x12 */
    u32 tex_offset;                     /* +0x14 */
    u32 tex4x4_vram_key;                /* +0x18 */
    u16 tex4x4_size;                    /* +0x1c */
    u16 pad1e;                          /* +0x1e */
    u16 tex4x4_flag;                    /* +0x20 */
    u16 pad22;                          /* +0x22 */
    u32 tex4x4_offset;                  /* +0x24 */
    u32 tex4x4_pltt_idx_offset;         /* +0x28 */
    u32 pad2c[2];                       /* +0x2c..+0x33 */
    u16 ofs_pltt_dict;                  /* +0x34 */
} NnsV4G3dTexResLoad;

typedef struct NnsV4G3dGeBuffer {
    u32 used_words;                     /* +0x00 */
    u32 data[192];                      /* +0x04..+0x303 */
} NnsV4G3dGeBuffer;

typedef struct NnsV4G3dGeState {
    NnsV4G3dGeBuffer *cur_buf;          /* +0x00 */
    u32 dma_active;                     /* +0x04 */
} NnsV4G3dGeState;

typedef struct NnsV4G3dPivotIdx {
    u8 a, b, c, d;
} NnsV4G3dPivotIdx;

#define NNS_V4_G3D_GE_BUF_CAP           192u
#define NNS_V4_G3D_GE_BUF_USED(p)       (*(u32 *)(p))
#define NNS_V4_G3D_GE_BUF_SLOT(p, i)    (*(u32 *)((p) + (i) * 4 + 4))
#define NNS_V4_G3D_TEX4X4_PLTT_BASE     0x20000u
#define NNS_V4_G3D_TEX4X4_ADDR_MASK1    0x1ffffu
#define NNS_V4_G3D_TEX4X4_ADDR_MASK2    0x40000u
#define NNS_V4_G3D_PIVOT_FLAG           0x8000u
#define NNS_V4_G3D_ROT_IDX_MASK         0x7fffu

static inline NnsV4G3dMatDataTex *NNSi_V4G3dGetMatTexByIdx(u8 *mat_block, u32 idx)
{
    if (mat_block) {
        u32 *ofs = (u32 *)NNSi_V4G3dGetDictDataConst((const NnsV4G3dDictHeader *)(mat_block + 4), idx);
        if (ofs)
            return (NnsV4G3dMatDataTex *)(mat_block + *ofs);
    }
    return 0;
}

static inline u8 *NNSi_V4G3dGetMdlMatBlock(NnsV4G3dResMdlMatRef *res_mdl)
{
    if (res_mdl) {
        u32 ofs = res_mdl->ofs_mat;
        if (ofs)
            return (u8 *)res_mdl + ofs;
    }
    return 0;
}

#define g_MslV4ExitControl              UNK_02101880
#define g_MslV4AtExitHooks              UNK_02101890
#define g_MslV4ExitMutex                UNK_021019d8
#define g_MslV4SigMutex                 DAT_02101a80
#define g_MslV4SigLockOwner             DAT_02101990
#define g_MslV4SigLockDepth             DAT_021019b4
#define g_MslV4ThreadInfo               DAT_021181a0
#define g_MslV4SigHandlers              DAT_02101db4
#define g_NnsV4SndArcStrmState          DAT_021028b4
#define g_NnsV4SndArcStrmTaskList       DAT_021028c0
#define g_NnsV4SndArcStrmMutex          DAT_021028cc
#define g_NnsV4SndArcStrmTasks          DAT_021028e4
#define g_NnsV4SndArcStrmThreadHook     DAT_02102a80
#define g_NnsV4SndArcStrmThread         DAT_02102c80
#define g_NnsV4G2dOamAffine0            DAT_02103794
#define g_NnsV4G2dOamAttr0              DAT_02103894
#define g_NnsV4G2dOamIdx0               DAT_02103c94
#define g_NnsV4G2dOamAffine1            DAT_02103cd4
#define g_NnsV4G2dOamAttr1              DAT_02103dd4
#define g_NnsV4G2dOamIdx1               DAT_021041d4
#define g_NnsV4G2dOamAffine2            DAT_02104214
#define g_NnsV4G2dOamAttr2              DAT_02104314
#define g_NnsV4G2dOamIdx2               DAT_02104714
#define g_NnsV4G3dPivotIdxTable         DAT_020ec088
#define g_NnsV4G3dGeState               DAT_02107004

extern u32 UNK_02101880[];
extern MslV4ExitHook UNK_02101890[];
extern u8 UNK_021019d8[];
extern s32 DAT_02101a80[];
extern MslV4LockSlot7 DAT_02101990;
extern MslV4LockSlot7 DAT_021019b4;
extern MslV4ThreadInfo DAT_021181a0;
extern MslV4SigHandler DAT_02101db4[];
extern u32 DAT_021028b4[];
extern char DAT_021028c0[];
extern char DAT_021028cc[];
extern char DAT_021028e4[];
extern char DAT_02102a80[];
extern char DAT_02102c80[];
typedef struct NnsV4G2dOamAttrFull {
    union {
        u32 attr01;
        struct { u16 attr0; u16 attr1; };
        struct {
            u32 y : 8; u32 rs_mode : 2; u32 obj_mode : 2; u32 mosaic : 1; u32 color_mode : 1; u32 shape : 2;
            u32 x : 9; u32 rs_param : 5; u32 size : 2;
        };
    };
    u16 attr2;
    u16 pad06;
} NnsV4G2dOamAttrFull;

typedef struct NnsV4G2dOamAffineSlot {
    u16 pad0[3], pa;
    u16 pad1[3], pb;
    u16 pad2[3], pc;
    u16 pad3[3], pd;
} NnsV4G2dOamAffineSlot;

typedef struct NnsV4G2dOamInstanceBuf {
    union {
        u32 affine_buf[0x40];           /* +0x000..+0x0ff */
        u16 attr_owner[0x80];           /* +0x000..+0x0ff */
    };
    union {
        NnsV4G2dOamAttrFull oam[128];   /* +0x100..+0x4ff */
        NnsV4G2dOamAffineSlot affine[32]; /* +0x100..+0x4ff */
    };
    union {
        u32 tail[0x10];                 /* +0x500..+0x53f */
        u16 affine_owner[0x20];         /* +0x500..+0x53f */
    };
} NnsV4G2dOamInstanceBuf;

typedef struct NnsV4G2dOamManageArea {
    u16 from_idx;                       /* +0x00 */
    u16 to_idx;                         /* +0x02 */
    u16 cur_idx;                        /* +0x04 */
} NnsV4G2dOamManageArea;

typedef struct NnsV4G2dOamManager {
    u32 oam_type;                       /* +0x00 */
    NnsV4G2dOamManageArea attr_area;    /* +0x04..+0x09 */
    NnsV4G2dOamManageArea affine_area;  /* +0x0a..+0x0f */
    u16 owner_id;                       /* +0x10 */
    u16 pad12;                          /* +0x12 */
    s32 use_fast_transfer;              /* +0x14 */
} NnsV4G2dOamManager;

extern NnsV4G2dOamInstanceBuf DAT_02103794[];
extern u8 DAT_02103894[];
extern u8 DAT_02103c94[];
extern u8 DAT_02103cd4[];
extern u8 DAT_02103dd4[];
extern u8 DAT_021041d4[];
extern u8 DAT_02104214[];
extern u8 DAT_02104314[];
extern u8 DAT_02104714[];
extern const NnsV4G3dPivotIdx DAT_020ec088[];
extern u32 DAT_02107004[];

#define MSL_V4_Exit                     FUN_02000cd0
#define MSL_V4_Frexp                    FUN_02006b0c
#define MSL_V4_Int64ToDecimal           FUN_02006f1c
#define MSL_V4_DecimalMul               FUN_02006fe8
#define MSL_V4_DecimalPow2              FUN_02007208
#define MSL_V4_CountBits64              FUN_0200823c
#define MSL_V4_DoubleToInt64            FUN_02008868
#define MSL_V4_ExitFinish               FUN_0200c92c
#define MSL_V4_SignbitD                 __signbitd
#define MSL_V4_FpClassifyD              __fpclassifyd

#define NNS_V4_SndStrmInit              FUN_0200e00c
#define NNS_V4_SndArcGetStrmInfo        FUN_0200ed18
#define NNS_V4_SndArcGetFileSize        FUN_0200eed0
#define NNS_V4_SndArcStrmStartThread    FUN_020109dc
#define NNS_V4_SndArcStrmSetupFile      FUN_020116a8
#define NNS_V4_FndInitList              FUN_02011974
#define NNS_V4_G2dImgProxyGetAddr       FUN_0201345c
#define NNS_V4_G2dImgProxyIsLoaded      FUN_02013464
#define NNS_V4_G2dPlttProxyGetAddr      FUN_020134a8
#define NNS_V4_G2dPlttProxyIsLoaded     FUN_020134b4
#define NNS_V4_G2dFontFindGlyphIdx      FUN_02016cec
#define NNS_V4_G2dFontGetCharWidths     FUN_02016d34
#define NNS_V4_G3dBindMdlTexEntry       FUN_02018f0c
#define NNS_V4_G3dGeWaitDma             FUN_0201c8fc
#define NITRO_V4_FsInitFile             FUN_02059cd4
#define NITRO_V4_GxBeginLoadTex         FUN_0205f7e4
#define NITRO_V4_GxLoadTex              FUN_0205f840
#define NITRO_V4_GxEndLoadTex           FUN_0205f980
#define NITRO_V4_OsInitMutex            FUN_02067184

extern void FUN_02000cd0(s32 status);
extern double FUN_02006b0c(double x, s32 *exp_out);
extern void FUN_02006f1c(MslV4DecimalFull *dec, s64 val);
extern void FUN_02006fe8(MslV4DecimalFull *dst, MslV4DecimalFull *lhs, MslV4DecimalFull *rhs);
extern void FUN_02007208(MslV4DecimalFull *dec, s32 exp2);
extern s32 FUN_0200823c(u64 val);
extern s64 FUN_02008868(double x);
extern void FUN_0200c92c(void);
extern s32 __signbitd(double x);
extern s32 __fpclassifyd(double x);

extern u32 FUN_0200e00c(void *strm);
extern s32 *FUN_0200ed18(u32 strm_no);
extern s32 FUN_0200eed0(u32 file_id);
extern u32 FUN_020109dc(void *thread_ctx, u32 priority);
extern void FUN_020116a8(NnsV4SndArcStrmSwitchCtx *ctx, s32 file_id);
extern u32 FUN_02011974(void *list, u32 offset);
extern s32 FUN_0201345c(void *proxy, s32 target);
extern s32 FUN_02013464(void *proxy, s32 target);
extern s32 FUN_020134a8(void *proxy, s32 target);
extern s32 FUN_020134b4(void *proxy, s32 target);
extern u32 FUN_02016cec(void *font, u16 code);
extern s8 *FUN_02016d34(void *font, u32 idx);
extern void FUN_02018f0c(u8 *mat_block, u8 *entry, u8 *res_tex, void *tex_data);
extern void FUN_0201c8fc(void);
extern void FUN_0205f7e4(void);
extern void FUN_0205f840(const void *src, u32 vram_ofs, u32 size);
extern void FUN_0205f980(void);
extern void FUN_02065554(const void *src, void *dst, u32 size);
extern void FUN_02067184(void *mutex);

/* Group 4 (targets 61-80) */
#define MSL_RunExitCallbacks                FUN_02000d1c
#define MSL_QSort                           FUN_02003914
#define MSL_RaiseSignal                     FUN_02003b40
#define MSL_StrCpy                          FUN_02003c8c
#define MSL_DoubleToDecimal                 FUN_020079f0
#define NNS_SndHeapAlloc                    FUN_0200f18c
#define NNSi_SndArcLoadFile                 FUN_0200f7e4
#define NNS_SndArcStrmInit                  FUN_02010130
#define NNSi_SndArcStrmSwitchNext           FUN_02010d3c
#define NNSi_FndAllocFromFrmHeapTail        FUN_02012378
#define NNS_G2dClearOamManagerTables        FUN_02012c34
#define NNS_G2dRndCoreBeginRendering        FUN_020168f4
#define NNS_G2dCharCanvasDrawChar           FUN_02017bf0
#define NNSi_G2dTextCanvasDrawTextAlign     FUN_02018444
#define NNS_G3dTexLoad                      FUN_02018d7c
#define NNSi_G3dReleaseMdlTexEntry          FUN_0201903c
#define NNS_G3dBindMdlTex                   FUN_020190f4
#define NNS_G3dBindMdlPltt                  FUN_02019360
#define NNS_G3dGeBufferOP_N                 FUN_0201c9d4
#define NNSi_G3dAnmDecodePivotOrPackedRot   FUN_0201edb0

/* Group 5 types, helpers, globals & externs */

typedef struct NnsV4SndArcBankInfo {
    u32 file_id;                        /* +0x00 */
    u16 wave_arc_no[4];                 /* +0x04..+0x0b */
} NnsV4SndArcBankInfo;

typedef struct NnsV4SndArcWaveArcInfo {
    u32 file_id : 24;                   /* +0x00 bits 0..23 */
    u32 flags : 8;                      /* +0x00 bits 24..31 */
} NnsV4SndArcWaveArcInfo;

typedef struct NnsV4SndWaveArcHeader {
    u8 pad00[0x38];                     /* +0x00..+0x37 */
    u32 wave_count;                     /* +0x38 */
} NnsV4SndWaveArcHeader;

#define NNS_V4_SND_ARC_LOAD_ALL         0xffu
#define NNS_V4_SND_ARC_LOAD_BANK        2u
#define NNS_V4_SND_ARC_LOAD_WAVE        4u
#define NNS_V4_SND_ARC_INVALID_WAVE     65535u
#define NNS_V4_SND_WAVE_HDR_SIZE        0x3cu
#define NNS_V4_SND_WAVE_ALLOC_HDR       0x5cu
#define NNS_V4_SND_ERR_INVALID_BANK     4u
#define NNS_V4_SND_ERR_INVALID_WAVEARC  5u
#define NNS_V4_SND_ERR_LOAD_BANK        8u
#define NNS_V4_SND_ERR_LOAD_SINGLE_WAVE 9u

typedef struct NnsV4G2dTilePair {
    u32 lo;                             /* +0x00 */
    u32 hi;                             /* +0x04 */
} NnsV4G2dTilePair;

typedef struct NnsV4G2dCharCanvasFull {
    u8 *char_base;                      /* +0x00 */
    s32 area_width;                     /* +0x04 */
    s32 area_height;                    /* +0x08 */
    u8 dst_bpp;                         /* +0x0c */
    s32 stride_param;                   /* +0x10 */
} NnsV4G2dCharCanvasFull;

typedef struct NnsV4G2dPlttLoadInfo {
    u32 fmt;                            /* +0x00 */
    u32 b_extended;                     /* +0x04 */
    u32 byte_size;                      /* +0x08 */
    void *raw_data;                     /* +0x0c */
} NnsV4G2dPlttLoadInfo;

typedef s32 (*NnsV4G2dRndCullFn)(void *, void *, void *);
typedef void (*NnsV4G2dRndBeforeCellFn)(void *, void *, void *, void *);

typedef struct NnsV4G2dRndSurfaceCb {
    u32 pad00[13];                      /* +0x00..+0x33 */
    NnsV4G2dRndCullFn cull_fn;          /* +0x34 */
    NnsV4G2dRndBeforeCellFn before_cell;/* +0x38 */
} NnsV4G2dRndSurfaceCb;

typedef struct NnsV4G2dRndInstRef {
    u8 pad00[0x74];                     /* +0x00..+0x73 */
    NnsV4G2dRndSurfaceCb *cur_surface;  /* +0x74 */
} NnsV4G2dRndInstRef;

#define NNS_V4_G2D_SIG_NFTR             0x4e465452u
#define NNS_V4_G2D_SIG_FINF             0x46494e46u
#define NNS_V4_G2D_NFTR_VER_1_0         0x0100u
#define NNS_V4_G2D_NFTR_VER_1_1         0x0101u
#define NNS_V4_G2D_OAM_AFFINE_NONE      0xfffeu
#define NNS_V4_G2D_TEXT_LINE_CENTER     0x400u
#define NNS_V4_G2D_TEXT_LINE_RIGHT      0x800u

#define NNS_V4_G3D_MAT_ANM_CONST_FLAG   0x20000000u
#define NNS_V4_G3D_MAT_ANM_STEP_MASK    0xc0000000u
#define NNS_V4_G3D_MAT_ANM_STEP2_FLAG   0x40000000u
#define NNS_V4_G3D_MAT_ANM_LIMIT_MASK   0x1fff0000u
#define NNS_V4_G3D_MAT_ANM_LIMIT_SHIFT  16
#define NNS_V4_G3D_SCREEN_MAX_Y         191

static inline BOOL NNSi_V4G2dIsOamAreaValid(const NnsV4G2dOamManageArea *area)
{
    return (area->cur_idx <= area->to_idx + 1) && (area->from_idx <= area->to_idx);
}

static inline u16 NNSi_V4G2dGetOamAreaCapacity(const NnsV4G2dOamManageArea *area)
{
    if (NNSi_V4G2dIsOamAreaValid(area))
        return (u16)(area->to_idx - area->cur_idx + 1);
    return 0;
}

static inline BOOL NNSi_V4G2dHasOamCapacity(const NnsV4G2dOamManageArea *area, u16 num)
{
    return (NNSi_V4G2dGetOamAreaCapacity(area) >= num) ? 1 : 0;
}

static inline NnsV4G2dOamAttrFull *NNSi_V4G2dGetOamBuf(u32 oam_type)
{
    return DAT_02103794[oam_type].oam;
}

static inline BOOL NNSi_V4G2dIsBinSigValid(const NnsV4G2dBinaryFileHeader *hdr, u32 sig)
{
    if (hdr && hdr->signature == sig)
        return 1;
    return 0;
}

static inline BOOL NNSi_V4G2dIsBinVerValid(const NnsV4G2dBinaryFileHeader *hdr, u16 ver)
{
    if (hdr && hdr->version >= ver)
        return 1;
    return 0;
}

static inline BOOL NNSi_V4G2dIsBinFileValid(const NnsV4G2dBinaryFileHeader *hdr, u32 sig, u16 ver)
{
    if (hdr)
        return NNSi_V4G2dIsBinSigValid(hdr, sig) && NNSi_V4G2dIsBinVerValid(hdr, ver);
    return 0;
}

static inline u32 NNSi_V4G2dMakeTileColor(s32 bpp, s32 color_idx)
{
    u32 packed = (u32)color_idx;
    if (bpp == 4) {
        packed |= packed << 4;
        packed |= packed << 8;
        packed |= packed << 16;
    } else {
        packed |= packed << 8;
        packed |= packed << 16;
    }
    return packed;
}

static inline s32 NNSi_V4G2dCheckMtxStackActive(void)
{
    return g_NnsV4G2dRndState.reserved04 == 0 && g_NnsV4G2dMtxCacheTag != NNS_V4_G2D_RND_CACHE_INVALID;
}

static inline u16 NNSi_V4G2dAllocAffineIdx(void)
{
    u16 cur = SDK_V4_VOL_U16(g_NnsV4G2dRndState.cur_flip_flags);
    SDK_V4_VOL_U16(g_NnsV4G2dRndState.cur_flip_flags) = (u16)(cur + 1);
    return cur;
}

#define g_NnsV4SndVolumeDbTable         DAT_020f1ad4
#define g_NnsV4SndWaveTmpHdr            DAT_02102878
#define g_NnsV4SndWaveTmpHdrAlt         UNK_02102878
#define g_NnsV4G2dMtxStack              DAT_021048e4
#define g_NnsV4G2dMtxStackAux           DAT_02104be4
#define NNS_V4_G2D_FONT_LINEFEED(font)  (((NnsV4G2dFontFull *)(font))->resource->linefeed)
#define g_NnsV4G3dGlbProjMtx            ((const MtxFx44 *)DAT_02105724)

extern s16 DAT_020f1ad4[];
extern NnsV4SndWaveArcHeader DAT_02102878;
extern NnsV4SndWaveArcHeader UNK_02102878;
extern NnsV4G2dMtx23 DAT_021048e4[];
extern NnsV4G2dMtx23 DAT_02104be4[];
extern s32 DAT_02105724[];

#define NNS_V4_SndStrmStop              FUN_0200e2ac
#define NNS_V4_SndStrmSetVolume         FUN_0200e31c
#define NNS_V4_SndArcGetCurrent         FUN_0200eb78
#define NNS_V4_SndArcGetBankInfo        FUN_0200ec50
#define NNS_V4_SndArcGetWaveArcInfo     FUN_0200ecb4
#define NNS_V4_SndArcGetFileAddress     FUN_0200efe0
#define NNS_V4_SndArcSetFileAddress     FUN_0200f008
#define NNS_V4_SndArcLoadWaveArcEx      FUN_0200f758
#define NNS_V4_SndArcLoadBankData       FUN_0200f95c
#define NNS_V4_SndWaveArcTableDispose   FUN_0200fc1c
#define NNS_V4_SndArcLoadSingleWaves    FUN_0200fd4c
#define NNS_V4_SndMoveValueGet          FUN_02011910
#define NNS_V4_SndMoveValueUpdate       FUN_02011944
#define NNS_V4_SndMoveValueIsFinished   FUN_0201195c
#define NNS_V4_FndFindParentHeapList    FUN_02011bb4
#define NNS_V4_G2dPlttProxySetBase      FUN_0201349c
#define NNS_V4_G2dMtx23Concat           FUN_020149f8
#define NNS_V4_G2dBGCopyScreenText      FUN_020158c4
#define NNS_V4_G2dBGCopyScreenAffine    FUN_02015aec
#define NNS_V4_G2dBGCopyScreenAffExt    FUN_02015b54
#define NNS_V4_G2dCharCanvasClearCharS32(d, x, y, w, h, c, b) \
    (((void (*)(void *, s32, s32, s32, s32, u32, s32))FUN_02017048)((d), (x), (y), (w), (h), (c), (b)))
#define NNS_V4_G2dTextCanvasDrawLineRaw(ctx, x, y, a4, cur, out, dir) \
    (((void (*)(void *, s32, s32, void *, const void *, void **, NnsV4G2dTextDir))FUN_02018228)((ctx), (x), (y), (a4), (cur), (out), (dir)))
#define NNS_V4_G2dFontCalcLineWidth     FUN_02016d80
#define NNS_V4_G2dFontUnpackPtrs        FUN_0201879c
#define NNS_V4_G3dGlbGetViewPort        FUN_02019968
#define NITRO_V4_MtxMultVec43           FUN_0205b960
#define NITRO_V4_FxGetInvResult64c      FUN_0205c5dc
#define NITRO_V4_FxSetInvAsync          FUN_0205c638
#define NITRO_V4_GxLoadObjPltt          FUN_0205ec10
#define NITRO_V4_GxLoadSubObjPltt       FUN_0205ec68
#define NITRO_V4_GxBeginLoadObjExtPltt  FUN_0205f574
#define NITRO_V4_GxLoadObjExtPltt       FUN_0205f5bc
#define NITRO_V4_GxEndLoadObjExtPltt    FUN_0205f628
#define NITRO_V4_GxBeginLoadSubExtPltt  FUN_0205f728
#define NITRO_V4_GxLoadSubExtPltt       FUN_0205f740
#define NITRO_V4_GxEndLoadSubExtPltt    FUN_0205f7a4
#define NITRO_V4_GxBeginLoadPltt        FUN_0205f9cc
#define NITRO_V4_GxLoadPltt             FUN_0205fa00
#define NITRO_V4_GxEndLoadPltt          FUN_0205fa6c
#define NITRO_V4_MiDmaFill32            FUN_02064d58
#define NITRO_V4_MiCpuClear8            FUN_020656b8
#define NITRO_V4_MiCpuCopy8             FUN_02065774
#define NITRO_V4_DcFlushRangeAlt        FUN_020673d4
#define NITRO_V4_OsTerminate            FUN_02068728
#define NITRO_V4_SndAssignWaveArc       FUN_0206a324

extern void FUN_0200e2ac(NnsV4SndArcStrmPlayer *player);
extern void FUN_0200e31c(NnsV4SndArcStrmPlayer *player, s32 volume);
extern void *FUN_0200eb78(void);
extern NnsV4SndArcBankInfo *FUN_0200ec50(u32 bank_no);
extern NnsV4SndArcWaveArcInfo *FUN_0200ecb4(u32 wave_arc_no);
extern void *FUN_0200efe0(u32 file_id);
extern void FUN_0200f008(u32 file_id, void *addr);
extern u32 FUN_0200f758(u32 wave_arc_no, u32 flags, u32 heap, u32 cache, void **out_wave);
extern void *FUN_0200f95c(u32 file_id, u32 heap, u32 cache);
extern void FUN_0200fc1c(void);
extern u32 FUN_0200fd4c(void *wave_arc, void *bank, s32 slot, u32 file_id, u32 heap);
extern s32 FUN_02011910(s32 *move_val);
extern void FUN_02011944(s32 *move_val);
extern s32 FUN_0201195c(s32 *move_val);
extern void *FUN_02011bb4(void *heap);
extern void FUN_0201349c(u32 *proxy, s32 vram_type, u32 vram_base);
extern void FUN_020149f8(const s32 *mtx_a, void *mtx_b, void *mtx_dst);
extern void FUN_020158c4(void *dst, u16 *src_info, s32 sx, s32 sy, s32 dx, s32 dy, s32 dw, s32 dh, s32 w, s32 h);
extern void FUN_02015aec(void *dst, u16 *src_info, s32 sx, s32 sy, s32 dx, s32 dy, s32 dw, s32 w, s32 h);
extern void FUN_02015b54(void *dst, u16 *src_info, s32 sx, s32 sy, s32 dx, s32 dy, s32 dw, s32 w, s32 h);
extern s32 FUN_02016d80(void *font, s32 h_space, const void *str, s32 max_len);
extern void FUN_0201879c(void *nftr);
extern void FUN_02019968(s32 *x1, s32 *y1, s32 *x2, s32 *y2);
extern void FUN_0205ec10(const void *src, u32 dst_ofs, u32 size);
extern void FUN_0205ec68(const void *src, u32 dst_ofs, u32 size);
extern void FUN_0205f574(void);
extern void FUN_0205f5bc(const void *src, u32 dst_ofs, u32 size);
extern void FUN_0205f628(void);
extern void FUN_0205f728(void);
extern void FUN_0205f740(const void *src, u32 dst_ofs, u32 size);
extern void FUN_0205f7a4(void);
extern void FUN_0205f9cc(void);
extern void FUN_0205fa00(const void *src, u32 dst_ofs, u32 size);
extern void FUN_0205fa6c(void);
extern void FUN_02064d58(s32 dma_no, void *dst, s32 val, u32 size);
extern void FUN_020673d4(void *addr, u32 size);
extern void FUN_02068728(void);
extern void FUN_0206a324(void *bank, s32 slot, void *wave_arc);

/* Group 5 (targets 81-100) */
#define NNS_SndArcLoadSeq                   FUN_0200f3d8
#define NNS_SndArcLoadBank                  FUN_0200f404
#define NNSi_SndArcLoadBankEx               FUN_0200f618
#define NNSi_SndArcLoadWaveArcTable         FUN_0200fa34
#define NNSi_SndArcStrmMain                 FUN_020103f4
#define NNSi_FndDisposeHeap                 FUN_02011c58
#define NNS_G2dSetOamManagerSprite          FUN_02012e70
#define NNS_G2dEntryOamManagerOamWithAffine FUN_02012f40
#define NNS_G2dResetOamManagerBuffer        FUN_020132ec
#define NNS_G2dLoadPaletteEx                FUN_020136fc
#define NNSi_G2dRndBeforeCellCallback       FUN_020139f4
#define NNS_G2dRotZ                         FUN_020148c4
#define NNS_G2dBGCopyScreen                 FUN_02015c98
#define NNSi_G2dCharCanvasClearChar         FUN_02017048
#define NNS_G2dCharCanvasClearArea          FUN_02017838
#define NNSi_G2dTextCanvasDrawTaggedText    FUN_020182dc
#define NNS_G2dGetUnpackedFont              FUN_02018648
#define NNS_G3dWorldPosToScrPos             FUN_0201cf98
#define NNSi_G3dAnmCalcMatAlpha             FUN_0201f084
#define NNSi_G3dCalcTexMtxMayaRotOnly       FUN_0201fed8

/* Group 6 types, helpers, globals & externs */

#define SDK_V4_VOL_S32(lval)            (*(volatile s32 *)&(lval))

typedef struct MslV4PrintFormat {
    u8 padding;                         /* +0x00 */
    u8 sign;                            /* +0x01 */
    u8 unused2;                         /* +0x02 */
    u8 alternate;                       /* +0x03 */
    u8 unused4;                         /* +0x04 */
    u8 conversion;                      /* +0x05 */
    u16 unused6;                        /* +0x06 */
    s32 width;                          /* +0x08 */
    s32 precision;                      /* +0x0c */
} MslV4PrintFormat;

#define MSL_V4_LONG2STR_MAX_LEN         509
#define MSL_V4_PAD_ZERO                 2

typedef struct NnsV4SndStrm {
    u8 pad00[0x20];                     /* +0x00..+0x1f */
    s32 format;                         /* +0x20 */
    s32 active_flag : 1;                /* +0x24 bit 0 */
    u32 ch_buf_len;                     /* +0x28 */
    s32 interval;                       /* +0x2c */
    s32 callback;                       /* +0x30 */
    s32 callback_arg;                   /* +0x34 */
    s32 cur_buf_index;                  /* +0x38 */
    s32 volume;                         /* +0x3c */
    s32 alarm_no;                       /* +0x40 */
    s32 ch_buf_len_unused;              /* +0x44 */
    s32 num_channels;                   /* +0x48 */
    u8 ch_no_list[4];                   /* +0x4c..+0x4f */
} NnsV4SndStrm;

typedef struct NnsV4SndStrmChInfo {
    u32 buf_addr;                       /* +0x00 */
    u32 volume;                         /* +0x04 */
} NnsV4SndStrmChInfo;

typedef struct NnsV4SndArcGroupItem {
    u8 type;                            /* +0x00 */
    u8 load_flag;                       /* +0x01 */
    u8 pad02[2];                        /* +0x02..+0x03 */
    u32 index;                          /* +0x04 */
} NnsV4SndArcGroupItem;

typedef struct NnsV4SndArcGroupInfo {
    u32 count;                          /* +0x00 */
    NnsV4SndArcGroupItem items[1];      /* +0x04 */
} NnsV4SndArcGroupInfo;

typedef struct NnsV4SndArcStrmTask {
    s32 link_prev;                      /* +0x00 */
    s32 link_next;                      /* +0x04 */
    void *strm_player;                  /* +0x08 */
    s32 status;                         /* +0x0c */
    s32 num_channels;                   /* +0x10 */
    void *buf_list[6];                  /* +0x14..+0x2b */
    s32 buf_len;                        /* +0x2c */
} NnsV4SndArcStrmTask;

typedef struct NnsV4SndArcStrmRefPlayer {
    u8 pad00[0x11c];                    /* +0x000..+0x11b */
    s32 task_count;                     /* +0x11c */
    u32 ref_count;                      /* +0x120 */
} NnsV4SndArcStrmRefPlayer;

typedef struct NnsV4SndArcStrmThreadCtx {
    u8 pad00[0x4c0];                    /* +0x000..+0x4bf */
    u8 thread_queue[0x20];              /* +0x4c0..+0x4df */
    u8 task_list[0x20];                 /* +0x4e0..+0x4ff */
} NnsV4SndArcStrmThreadCtx;

#define NNS_V4_SND_GAIN_MIN             (-32768)
#define NNS_V4_SND_GAIN_MAX             32767
#define NNS_V4_SND_GROUP_SEQ            0
#define NNS_V4_SND_GROUP_BANK           1
#define NNS_V4_SND_GROUP_WAVEARC        2
#define NNS_V4_SND_GROUP_SEQARC         3
#define NNS_V4_SND_STRM_FMT_PCM16       1

typedef struct NnsV4FndArchive {
    u8 fs_archive[92];                  /* +0x00..+0x5b */
    void *header;                       /* +0x5c */
    void *fat_data;                     /* +0x60 */
    void *file_image;                   /* +0x64 */
} NnsV4FndArchive;

#define NNS_V4_NARC_SIG_FATB            0x46415442u
#define NNS_V4_NARC_SIG_FIMG            0x46494d47u
#define NNS_V4_NARC_SIG_FNTB            0x464e5442u

typedef struct NnsV4G2dMtxFx22 {
    s32 _00, _01;
    s32 _10, _11;
} NnsV4G2dMtxFx22;

typedef struct NnsV4G2dRndSurfaceLink {
    u8 pad00[0x30];                     /* +0x00..+0x2f */
    struct NnsV4G2dRndSurfaceLink *next;/* +0x30 */
} NnsV4G2dRndSurfaceLink;

typedef struct NnsV4G2dRndTargetOwner {
    u8 pad00[0x70];                     /* +0x00..+0x6f */
    NnsV4G2dRndSurfaceLink *surface_head; /* +0x70 */
    u8 pad74[8];                        /* +0x74..+0x7b */
    u32 opt_flags;                      /* +0x7c */
} NnsV4G2dRndTargetOwner;

typedef struct NnsV4G2dPlttCompInfo {
    u16 num_palette;                    /* +0x00 */
    u16 pad02;                          /* +0x02 */
    u16 *pltt_idx_tbl;                  /* +0x04 */
} NnsV4G2dPlttCompInfo;

#define GX_V4_BG_PLTT_MAIN_BASE         0x05000000u
#define GX_V4_BG_PLTT_SUB_BASE          0x05000400u
#define NNS_V4_G2D_PLTT_FMT_16          3u
#define NNS_V4_G2D_PLTT_FMT_256         4u
#define NNS_V4_G2D_PLTT_STRIDE_16       0x20u
#define NNS_V4_G2D_PLTT_STRIDE_256      0x200u
#define NNS_V4_G2D_EXT_PLTT_SLOT_STRIDE 0x2000u
#define NNS_V4_G2D_EXT_PLTT_SUB_OFFSET  0x8000u
#define NNS_V4_G2D_MTX_STACK_MAX        32
#define NNS_V4_G2D_AFFINE_SLOT_MAX      0x20u

typedef struct NnsV4G3dResDictTreeNode {
    u8 ref_bit;                         /* +0x00 */
    u8 idx_left;                        /* +0x01 */
    u8 idx_right;                       /* +0x02 */
    u8 idx_entry;                       /* +0x03 */
} NnsV4G3dResDictTreeNode;

typedef struct NnsV4G3dResTexSrtAnm {
    u32 pad00[3];                       /* +0x00..+0x0b */
    NnsV4G3dDictHeader dict;            /* +0x0c..+0x13 */
} NnsV4G3dResTexSrtAnm;

typedef struct NnsV4G3dAnmObjTexSrt {
    u32 pad00[2];                       /* +0x00..+0x07 */
    const void *res_anm;                /* +0x08 */
    void *func_anm;                     /* +0x0c */
    u32 pad10[2];                       /* +0x10..+0x17 */
    u8 priority;                        /* +0x18 */
    u8 num_map_data;                    /* +0x19 */
    u16 map_data[1];                    /* +0x1a */
} NnsV4G3dAnmObjTexSrt;

#define NNS_V4_G3D_RS_FLAG_CUR_NODE_SET 0x0004u
#define NNS_V4_G3D_DICT_LINEAR_LIMIT    16u
#define NNS_V4_G3D_GLB_CMD_MTX_PROJ     0x17101610u
#define NNS_V4_G3D_GLB_CMD_LIGHT_VEC    0x32323232u
#define NNS_V4_G3D_GLB_CMD_MAT_COLOR    0x60293130u
#define NNS_V4_G3D_GLB_CMD_LIGHT_COLOR  0x33333333u
#define NNS_V4_G3D_GLB_CMD_BASE_SRT     0x2a1b19u
#define NNS_V4_G3D_GLB_LIGHT_VEC0       0x2d8b62d8u
#define NNS_V4_G3D_GLB_LIGHT_VEC1       0x40000200u
#define NNS_V4_G3D_GLB_LIGHT_VEC2       0x800001ffu
#define NNS_V4_G3D_GLB_LIGHT_VEC3       0xc0080000u
#define NNS_V4_G3D_GLB_MAT_DEF_COLOR    0x4210c210u
#define NNS_V4_G3D_GLB_POLY_ATTR_DEF    0x1f008fu
#define NNS_V4_G3D_GLB_VIEWPORT_DEF     0xbfff0000u
#define NNS_V4_G3D_GLB_LIGHT_COL0       0x7fffu
#define NNS_V4_G3D_GLB_LIGHT_COL1       0x4000001fu
#define NNS_V4_G3D_GLB_LIGHT_COL2       0x800003e0u
#define NNS_V4_G3D_GLB_LIGHT_COL3       0xc0007c00u
#define NNS_V4_G3D_FX32_NEG_ONE         0xfffff000u

typedef void (*NnsV4VoidFn)(void);
typedef void (*NnsV4PlttLoadFn)(const void *, u32, u32);
typedef enum { NNS_V4_FALSE = 0, NNS_V4_TRUE = 1 } NnsV4BoolEnum;

static inline NnsV4G2dOamAffineSlot *NNSi_V4G2dGetOamAffineBuf(s32 oam_type)
{
    return (NnsV4G2dOamAffineSlot *)DAT_02103794[oam_type].oam;
}

static inline s32 NNSi_V4G2dCheckOamRangeFree(u16 *owner_arr, u16 start_idx, u16 end_idx)
{
    u16 *ptr = &owner_arr[start_idx];
    u16 *end_ptr = &owner_arr[end_idx];

    for (; ptr <= end_ptr; ptr++) {
        if (*ptr != 0xffffu)
            return 0;
    }
    return 1;
}

static inline s32 NNSi_V4G2dCanPushMtx(s32 next_pos)
{
    return (next_pos < NNS_V4_G2D_MTX_STACK_MAX) ? NNS_V4_TRUE : NNS_V4_FALSE;
}

static inline void *NNSi_V4G3dGetMdlMatBlockConst(const NnsV4G3dResMdlMatRef *mdl)
{
    if (mdl && mdl->ofs_mat)
        return (u8 *)mdl + mdl->ofs_mat;
    return 0;
}

static inline const void *NNSi_V4G3dGetDictNameConst(const NnsV4G3dDictHeader *dict, u32 idx)
{
    if (dict && idx < dict->num_entry) {
        const u8 *entry = (const u8 *)dict + dict->ofs_entry;
        return entry + *(const u16 *)(entry + 2) + idx * 16;
    }
    return 0;
}

static inline s32 NNSi_V4G3dFindMatIdxByName(const void *mat_block, const void *name)
{
    if (mat_block)
        return FUN_0201d5fc((const u8 *)mat_block + 4, name);
    return -1;
}

#define g_NnsV4SndArcInfoDisposeCb      DAT_0200f024
#define g_NnsV4SndArcFatDisposeCb       DAT_0200f030
#define g_NnsV4SndArcSymbDisposeCb      DAT_0200f03c
#define g_NnsV4SndStrmActiveList        DAT_0210270c
#define g_NnsV4SndStrmChInfo            DAT_02102758
#define g_NnsV4SndArcStrmQueueList      DAT_02103160
#define g_NnsV4G2dOamOwnerCounter       DAT_02103790
#define g_NnsV4G2dMtxStackAuxFlags      DAT_02104764
#define g_NnsV4G3dFuncAnmTexSrt         DAT_020f6708

extern u8 DAT_0200f024[];
extern u8 DAT_0200f030[];
extern u8 DAT_0200f03c[];
extern s32 DAT_0210270c;
extern NnsV4SndStrmChInfo DAT_02102758[];
extern s32 DAT_02103160[];
extern u16 DAT_02103790;
extern u32 DAT_02104764[NNS_V4_G2D_MTX_STACK_MAX];
extern void *DAT_020f6708;

static inline void NNSi_V4G2dPushMtxStack(void)
{
    s32 next_pos = g_NnsV4G2dRndState.cur_surface + 1;
    if (NNSi_V4G2dCanPushMtx(next_pos)) {
        if (g_NnsV4G2dRndState.reserved04) {
            s32 old_pos = SDK_V4_VOL_S32(g_NnsV4G2dRndState.cur_surface);
            g_NnsV4G2dMtxStack[next_pos].tx = g_NnsV4G2dMtxStack[old_pos].tx;
            g_NnsV4G2dMtxStack[next_pos].ty = g_NnsV4G2dMtxStack[old_pos].ty;
            g_NnsV4G2dMtxStackAuxFlags[next_pos] = g_NnsV4G2dMtxStackAuxFlags[old_pos];
        } else {
            s32 old_pos = SDK_V4_VOL_S32(g_NnsV4G2dRndState.cur_surface);
            g_NnsV4G2dMtxStack[next_pos] = g_NnsV4G2dMtxStack[old_pos];
            g_NnsV4G2dMtxStackAux[next_pos] = g_NnsV4G2dMtxStackAux[old_pos];
            g_NnsV4G2dMtxStackAuxFlags[next_pos] = g_NnsV4G2dMtxStackAuxFlags[old_pos];
        }
        g_NnsV4G2dRndState.cur_surface = next_pos;
    }
}

#define MSL_V4_StrLen                   FUN_02003c70
#define NNS_V4_SndAllocAlarm            FUN_0200d5fc
#define NNS_V4_SndPlayerShutdownSeq     FUN_0200ded8
#define NNS_V4_SndStrmFreeChannel       FUN_0200e0e4
#define NNS_V4_SndStrmStopInternal      FUN_0200e300
#define NNS_V4_SndStrmAlarmHandler      FUN_0200e45c
#define NNS_V4_SndStrmOnAlarm           FUN_0200e46c
#define NNS_V4_SndArcGetGroupInfo       FUN_0200ee44
#define NNS_V4_SndArcLoadSeqArcEx       FUN_0200f5b8
#define NNS_V4_SndArcStrmAllocTask      FUN_02010afc
#define NNS_V4_SndArcStrmFreeTask       FUN_02010b3c
#define NNS_V4_FndCheckNarcHeader       FUN_020125bc
#define NITRO_V4_FsInitArchive          FUN_02059678
#define NITRO_V4_FsRegisterArchiveName  FUN_020596e4
#define NITRO_V4_FsReleaseArchiveName   FUN_02059798
#define NITRO_V4_FsLoadArchive          FUN_0205981c
#define NITRO_V4_MtxIdentity33          FUN_0205aa80
#define NITRO_V4_MtxIdentity43          FUN_0205b16c
#define NITRO_V4_MtxIdentity44          FUN_0205bb08
#define NITRO_V4_GxBeginLoadBgExtPltt   FUN_0205f41c
#define NITRO_V4_GxLoadBgExtPltt        FUN_0205f4bc
#define NITRO_V4_GxEndLoadBgExtPltt     FUN_0205f52c
#define NITRO_V4_GxBeginLoadSubBgExtPlt FUN_0205f66c
#define NITRO_V4_GxLoadSubBgExtPltt     FUN_0205f684
#define NITRO_V4_GxEndLoadSubBgExtPltt  FUN_0205f6e8
#define NITRO_V4_OsWakeupThread         FUN_02066a2c
#define NITRO_V4_OsDisableInterrupts    FUN_020683d4
#define NITRO_V4_OsRestoreInterrupts    FUN_020683e8
#define NITRO_V4_SndStartTimer          FUN_02069538
#define NITRO_V4_SndSetPlayerVolume     FUN_02069578
#define NITRO_V4_SndSetupAlarm          FUN_020696dc
#define NITRO_V4_SndSetupChannelPcm     FUN_020697a4
#define NITRO_V4_SndIsFinishedCmdTag    FUN_02069e84
#define NITRO_V4_SndGetPlayerStatus     FUN_0206a160

extern u32 FUN_02003c70(const char *str);
extern s32 FUN_0200d5fc(void);
extern void FUN_0200ded8(void *seq_player);
extern void FUN_0200e0e4(void *strm_player);
extern void FUN_0200e300(NnsV4SndStrm *strm);
extern void FUN_0200e45c(void);
extern void FUN_0200e46c(NnsV4SndStrm *strm, s32 flag);
extern NnsV4SndArcGroupInfo *FUN_0200ee44(u32 group_no);
extern s32 FUN_0200f5b8(u32 seq_arc_no, u32 load_flags, u32 heap, u32 cache, void *out);
extern NnsV4SndArcStrmTask *FUN_02010afc(void);
extern void FUN_02010b3c(NnsV4SndArcStrmTask *task);
extern u32 FUN_020125bc(const void *narc);
extern u32 FUN_02059678(void *archive);
extern u32 FUN_020596e4(void *archive, const char *name, u32 name_len);
extern u32 FUN_02059798(void *archive);
extern u32 FUN_0205981c(void *archive, u32 base, u32 fat_ofs, u32 fat_sz, u32 fnt_ofs, u32 fnt_sz, u32 read_cb, u32 write_cb);
extern void FUN_0205aa80(void *mtx33);
extern void FUN_0205b16c(void *mtx43);
extern void FUN_0205bb08(void *mtx44);
extern void FUN_0205f41c(void);
extern void FUN_0205f4bc(const void *src, u32 dst_ofs, u32 size);
extern void FUN_0205f52c(void);
extern void FUN_0205f66c(void);
extern void FUN_0205f684(const void *src, u32 dst_ofs, u32 size);
extern void FUN_0205f6e8(void);
extern void FUN_02066a2c(void *queue);
extern void FUN_02069538(s32 player_no);
extern void FUN_02069578(s32 player_no, s32 gain);
extern void FUN_020696dc(s32 alarm_no, s32 tick, s32 period, void (*cb)(void), NnsV4SndStrm *arg);
extern void FUN_020697a4(u8 ch_no, s32 fmt, u32 data_addr, s32 loop, s32 loop_start, u32 len_words, s32 vol, s32 vol_shift, s32 timer, s32 pan);
extern s32 FUN_02069e84(u32 cmd_tag);
extern u32 FUN_0206a160(void);

/* Group 6 (targets 101-120) */
#define MSL_LongToStr                       FUN_02001c2c
#define NNSi_SndPlayerMain                  FUN_0200da2c
#define NNS_SndStrmSetup                    FUN_0200e10c
#define NNS_SndArcSetup                     FUN_0200e8c4
#define NNS_SndArcLoadGroup                 FUN_0200f430
#define NNSi_SndArcStrmDecRefCount          FUN_020109b8
#define NNSi_SndArcStrmCallback             FUN_02010c04
#define NNS_FndMountArchive                 FUN_02012600
#define NNSi_G2dGetCellBankEnd              FUN_020128a8
#define NNS_G2dGetNewOamManagerInstance     FUN_02012cf4
#define NNS_G2dEntryOamManagerAffine        FUN_02013024
#define NNS_G2dAddRendererTargetSurface     FUN_02014308
#define NNS_G2dPushMtx                      FUN_020144f0
#define NNS_G2dLoadBGExtPltt                FUN_02015140
#define NNS_G2dLoadBGPltt                   FUN_02015270
#define NNS_G3dGlbInit                      FUN_02019630
#define NNSi_G3dFuncSbc_NODE                FUN_0201a2a4
#define NNS_G3dGetResDictIdxByName          FUN_0201d5fc
#define NNSi_G3dAnmInitNsBta                FUN_0201f758
#define NNSi_G3dCalcTexMtxMayaNoTrans       FUN_0201fde0

/* Cross-batch forward prototypes */
extern s32 FUN_02001284(MslV4FileStream *stream);
extern double FUN_02006bc8(double val, s32 scale_exp);
extern u32 FUN_0200dc34(NnsV4SndSeqPlayer *seq_player, const void *seq_base, u32 seq_offset, void *bank_ptr);
extern NnsV4SndSeqPlayerNode *FUN_0200de70(s32 priority);
extern s32 FUN_0200eef8(u32 file_id, u8 *dst_buf, s32 byte_count, u32 offset);
extern s32 FUN_02010234(void *snd_heap);
extern u32 FUN_02012454(u32 *heap, u32 byte_size, s32 alignment);
extern NnsV4G2dBinaryBlockHeader *FUN_02012b70(NnsV4G2dBinaryFileHeader *file_hdr, s32 block_sig);
extern void FUN_0201671c(NnsV4G2dRndCoreSurface *surface, NnsV4G2dCellData *cell);
extern void FUN_02017048(void *tile_dst, u32 x, u32 y, u32 width, u32 height, u32 color, u32 bpp);
extern void FUN_02018228(NnsV4G2dTextCanvas *canvas, s32 pos_x, s32 pos_y, void *color_arg, const void *text, void **next_line, NnsV4G2dTextDir dir);
extern void FUN_02019280(u8 *mat_block, NnsV4G3dPlttBindDesc *bind_desc, NnsV4G3dResTexPlttCtx *tex_ctx, NnsV4G3dPlttData *pltt_info);
extern void FUN_0201959c(NnsV4G3dResMdlSet *mdl_set);
extern u32 FUN_0201cab8(void *out_clip_mtx, void *out_vec_mtx);
extern void *FUN_0201d764(void *res_file);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_SDK_ARM_V4_H */
