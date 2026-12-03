/* Clean-room structs, constants, helper macros, and symbol bridges for
 * Phantasy Star Zero Batch 15A ARM-mode NitroSystem subsystems
 * (0x0200d568..0x0201fd18): NNS_Snd (channel lock, seq player & stream
 * control, archive seq/stream, fader), NNS_Fnd (intrusive list, exp/frm
 * heaps), NNS_G2d (OAM/VRAM proxies, renderer & matrix stack, BG setup &
 * screen copy, renderer core, font/text/char canvas, bit reader), and
 * NNS_G3d (anm/render objects, texture/palette VRAM, global state, SBC
 * interpreter, geometry buffer, resource/animation tables, joint/texmtx).
 */
#ifndef PSZ_SDK_ARM_V2_H
#define PSZ_SDK_ARM_V2_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Codegen-neutral macro & MMIO helpers (keeps .c bodies E1/E2/E4/W7-free) ---- */
#define NNS_V2_REG_GXFIFO_PTR                   ((void *)0x04000400)
#define NNS_V2_REG_MTX_MODE                     (*(vu32 *)0x04000440)
#define NNS_V2_REG_MTX_POP                      (*(vu32 *)0x04000448)
#define NNS_V2_REG_GX_MTX_IO                    ((vu32 *)0x04000440)
#define NNS_V2_REG_GXSTAT                       (*(vu32 *)0x04000600)
#define NNS_V2_REG_MAIN_BGCNT_AT(off)           (*(vu16 *)(0x04000000 + (off)))
#define NNS_V2_READ_BGCNT_VOL(idx)              (*(const vu16 *)DAT_020ec024[(idx)])

#define NNS_V2_U8(v)                            ((u8)(v))
#define NNS_V2_S8(v)                            ((s8)(v))
#define NNS_V2_U16(v)                           ((u16)(v))
#define NNS_V2_S16(v)                           ((s16)(v))
#define NNS_V2_U32(v)                           ((u32)(v))
#define NNS_V2_S32(v)                           ((s32)(v))
#define NNS_V2_S64(v)                           ((s64)(v))
#define NNS_V2_PTR(v)                           ((void *)(v))
#define NNS_V2_ADD_BYTES(ptr, off)              ((void *)((u8 *)(ptr) + (off)))
#define NNS_V2_SUB_BYTES(ptr, off)              ((void *)((u8 *)(ptr) - (off)))
#define NNS_V2_VOL_S32(lval)                    (*(vs32 *)&(lval))
#define NNS_V2_VOL_U32(lval)                    (*(vu32 *)&(lval))
#define NNS_V2_VOL_U16(lval)                    (*(vu16 *)&(lval))

typedef enum NnsV2BoolEnum {
    NNS_V2_BOOL_FALSE = 0,
    NNS_V2_BOOL_TRUE = 1
} NnsV2BoolEnum;

#define NNS_V2_BOOL_NZ(expr)                    (((expr) == 0) ? NNS_V2_BOOL_FALSE : NNS_V2_BOOL_TRUE)
#define NNS_V2_IS_LE_ZERO(expr)                 (((expr) <= 0) ? NNS_V2_BOOL_TRUE : NNS_V2_BOOL_FALSE)
#define NNS_V2_IS_BG0_3D(dispcnt)               ((((dispcnt) & 8u) ? 1 : 0) != 0 ? 1 : 0)
#define NNS_V2_IS_BIT_SET(word, bit)            (((word) & (bit)) != 0)
#define NNS_V2_IS_EXT_PLTT_MAIN()               ((REG_DISPCNT & 0x40000000u) != 0)
#define NNS_V2_IS_EXT_PLTT_SUB()                ((REG_DB_DISPCNT & 0x40000000u) != 0)

#define NNS_V2_MI_FILL16(val, dst, sz)          (((void (*)(u32, void *, u32))FUN_020654b4)((val), (dst), (sz)))
#define NNS_V2_MI_FILL32(val, dst, sz)          MI_CpuFill32((void *)(val), (u32)(dst), (sz))
#define NNS_V2_MI_FILL_FAST(val, dst, sz)       MI_CpuFillFast((void *)(val), (u32)(dst), (sz))
#define NNS_V2_MI_COPY8_S32(src, dst, sz)       (((void (*)(void *, void *, s32))FUN_02065774)((src), (dst), (sz)))
#define NNS_V2_SET_MTX_CACHE_MGR(mgr, md, cnt, arr) do { u32 *_p = (u32 *)(mgr); _p[0] = (md); _p[1] = (cnt); _p[2] = (u32)(arr); } while (0)

#define NNS_V2_LIST_LINK(obj, off)              ((NnsV2FndLink *)((u8 *)(obj) + (off)))
#define NNS_V2_LIST_LINK_RAW(obj, off)          ((void **)((u8 *)(obj) + (off)))
#define NNS_V2_EXP_BLOCK_FROM_MEM(ptr)          ((NnsV2FndExpMBlock *)((u8 *)(ptr) - 16))
#define NNS_V2_FONT_WIDTH_ENTRY(blk, idx)       ((void *)((u8 *)(blk) + 8 + ((idx) - (blk)->index_begin) * 3))
#define NNS_V2_RES_DICT_BASE(anm)               ((u8 *)(anm) + 12)
#define NNS_V2_RES_DICT_TABLE(base, anm)        ((u8 *)(base) + (anm)->ofs_dict_data)
#define NNS_V2_RES_DICT_ENTRY(tbl, stride, idx) ((void *)((u8 *)(tbl) + 4 + (stride) * (idx)))
#define NNS_V2_RES_NAME_ENTRY(base, ofs, idx)   ((void *)(((u8 *)(base) + (ofs)) + (idx) * 16))
#define NNS_V2_TEXPAT_FV_TABLE(anm, ofs)        ((NnsV2G3dResTexPatFV *)((u8 *)(anm) + (ofs)))
#define NNS_V2_BLOCK_OFFSET_TABLE(hdr)          ((u32 *)((u8 *)(hdr) + (hdr)->header_size))

/* ---- Domain constants ---- */
#define NNS_SND_PLAYER_INIT_VOLUME              127
#define NNS_SND_FADER_MAX_VOLUME                0x7f00
#define NNS_SND_STRM_FLAG_ACTIVE                1u
#define NNS_SND_STRM_FLAG_FADEOUT               8u

#define NNS_FND_FRM_HEAP_SIG                    0x46524d48u /* 'FRMH' */
#define NNS_FND_FRM_HEAP_STATE_SIZE             16u
#define NNS_FND_FRM_HEAP_STATE_ALIGN            4u

#define NNS_G2D_VRAM_TYPE_MAX                   3
#define NNS_G2D_VRAM_ADDR_NONE                  (-1)
#define NNS_G2D_MTX_CACHE_INVALID_LEVEL         0xfffeu
#define NNS_G2D_RND_FLAG_2D_ONLY                1u
#define NNS_G2D_RND_FLAG_CORE_ACTIVE            2u
#define NNS_G2D_RNDCORE_SIZE                    0x70u
#define NNS_G2D_RNDCORE_FLIP_H                  1u
#define NNS_G2D_RNDCORE_FLIP_V                  2u
#define NNS_G2D_BG_MAIN_MAX                     3
#define NNS_G2D_BG_MODE_MASK                    7u
#define NNS_G2D_BG_MODE_WRAP                    8
#define NNS_G2D_BG_EXTPLTT_SLOT_BIT             0x2000u
#define NNS_G2D_BG_CNT_PRESERVE_MASK            0x43u
#define NNS_G2D_BG_TYPE_TEXT                    0
#define NNS_G2D_BG_TYPE_AFFINE                  1
#define NNS_G2D_BG_TYPE_AFFINE_EXT              2
#define NNS_G2D_BG_PLTT_4BPP                    3u
#define NNS_G2D_BG_SHAPE_MASK                   0xc000
#define NNS_G2D_BG_SHAPE_SHIFT                  14
#define NNS_G2D_FONT_GLYPH_INVALID              0xffff
#define NNS_G2D_CHAR_NEWLINE                    10
#define NNS_G2D_TILE_PIXELS_SHIFT               3
#define NNS_G2D_SCR_PALETTE_SHIFT               12

#define NNS_G3D_ANM_CAT_MAT                     0x4du /* 'M' */
#define NNS_G3D_ANM_CAT_JNT                     0x4au /* 'J' */
#define NNS_G3D_ANM_CAT_VIS                     0x56u /* 'V' */
#define NNS_G3D_ANMOBJ_HEADER_SIZE              28u
#define NNS_G3D_ANM_MAP_EXIST_BIT               0x100u
#define NNS_G3D_ANM_MAP_MASK                    0x300u
#define NNS_G3D_ANM_MAP_INDEX_MASK              0xffu
#define NNS_G3D_RENDEROBJ_SIZE                  72u
#define NNS_G3D_RENDEROBJ_FLAG_HINT_DIRTY       0x10u
#define NNS_G3D_TEX_FLAG_LOADED                 1u
#define NNS_G3D_TEX_VRAM_UNIT_SHIFT             3
#define NNS_G3D_TEX_VRAM_KEY_ADDR_MASK          0xffffu
#define NNS_G3D_GLB_FLAG_INV_W_VALID            8u
#define NNS_G3D_GLB_FLAG_SRT_CAM_VALID          128u
#define NNS_G3D_GLB_FLAG_BASE_DIRTY_MASK        0xa4u
#define NNS_G3D_SBC_OP_MASK                     31u
#define NNS_G3D_SBC_OPT_MASK                    224u
#define NNS_G3D_SBC_FLAG_END                    0x20u
#define NNS_G3D_SBC_FLAG_SKIP                   0x40u
#define NNS_G3D_SBC_FLAG_OPT_SKIP_SCALE         0x100u
#define NNS_G3D_SBC_FLAG_OPT_SKIP_MTX           0x200u
#define NNS_G3D_GXSTAT_FIFO_IRQ_MASK            0x3fffffffu
#define NNS_G3D_GXSTAT_FIFO_IRQ_HALF            0x80000000u
#define NNS_G3D_SIG_BTX0                        0x30585442u /* 'BTX0' */
#define NNS_G3D_MAT_ANM_FLAG_TEXMTX_VALID       8u
#define NNS_G3D_TEXIMAGE_TEXGEN_MASK            0xc0000000u
#define NNS_G3D_TEXIMAGE_TEXGEN_TEXCOORD        0x40000000u
#define NNS_G3D_JNT_FLAG_SCALE_ONE              1u
#define NNS_G3D_JNT_FLAG_ROT_ZERO               2u
#define NNS_G3D_JNT_FLAG_TRANS_ZERO             4u
#define NNS_G3D_G3OP_MTX_MULT_4x3               0x19u
#define NNS_G3D_G3OP_MTX_MULT_3x3               0x1au
#define NNS_G3D_G3OP_MTX_SCALE                  0x1bu
#define NNS_G3D_G3OP_MTX_TRANS                  0x1cu

/* ============================================================================
 * NitroSystem Foundation (NNS_Fnd) Types
 * ========================================================================== */

typedef struct NnsV2FndLink {
    void *prev;                     /* +0x00 */
    void *next;                     /* +0x04 */
} NnsV2FndLink;                     /* 0x08 bytes */

typedef struct NnsV2FndList {
    void *head;                     /* +0x00 */
    void *tail;                     /* +0x04 */
    u16 num_objects;                /* +0x08 */
    u16 link_offset;                /* +0x0a */
} NnsV2FndList;                     /* 0x0c bytes */

typedef struct NnsV2FndHeapHead {
    u32 signature;                  /* +0x00 */
    NnsV2FndLink link;              /* +0x04 */
    NnsV2FndList child_list;        /* +0x0c */
    u32 heap_start;                 /* +0x18 */
    u32 heap_end;                   /* +0x1c */
    u32 attribute;                  /* +0x20 */
} NnsV2FndHeapHead;                 /* 0x24 bytes */

typedef struct NnsV2FndExpMBlock {
    u16 signature;                  /* +0x00 */
    u16 attribute;                  /* +0x02 */
    u32 size;                       /* +0x04 */
    struct NnsV2FndExpMBlock *prev; /* +0x08 */
    struct NnsV2FndExpMBlock *next; /* +0x0c */
} NnsV2FndExpMBlock;                /* 0x10 bytes */

typedef struct NnsV2FndExpMBlockList {
    NnsV2FndExpMBlock *head;        /* +0x00 */
    NnsV2FndExpMBlock *tail;        /* +0x04 */
} NnsV2FndExpMBlockList;            /* 0x08 bytes */

typedef struct NnsV2FndMemRegion {
    u32 start;                      /* +0x00 */
    u32 end;                        /* +0x04 */
} NnsV2FndMemRegion;                /* 0x08 bytes */

typedef struct NnsV2FndExpHeap {
    NnsV2FndHeapHead header;        /* +0x00 */
    NnsV2FndExpMBlockList free_list;/* +0x24 */
    NnsV2FndExpMBlockList used_list;/* +0x2c */
    u16 group_id;                   /* +0x34 */
    u16 feature;                    /* +0x36 */
} NnsV2FndExpHeap;                  /* 0x38 bytes */

typedef struct NnsV2FndFrmHeapState {
    u32 tag_name;                   /* +0x00 */
    u32 head_alloc;                 /* +0x04 */
    u32 tail_alloc;                 /* +0x08 */
    struct NnsV2FndFrmHeapState *prev_state; /* +0x0c */
} NnsV2FndFrmHeapState;             /* 0x10 bytes */

typedef struct NnsV2FndFrmHeap {
    NnsV2FndHeapHead header;        /* +0x00 */
    u32 head_alloc;                 /* +0x24 */
    u32 tail_alloc;                 /* +0x28 */
    NnsV2FndFrmHeapState *state_stack; /* +0x2c */
} NnsV2FndFrmHeap;                  /* 0x30 bytes */

/* ============================================================================
 * NitroSystem Sound (NNS_Snd) Types
 * ========================================================================== */

typedef struct NnsV2SndResourceMgr {
    u32 _pad00[2];                  /* +0x00 */
    u32 channel_mask;               /* +0x08 */
} NnsV2SndResourceMgr;

typedef struct NnsV2SndFader {
    s32 origin;                     /* +0x00 */
    s32 target;                     /* +0x04 */
    s32 counter;                    /* +0x08 */
    s32 frame;                      /* +0x0c */
} NnsV2SndFader;                    /* 0x10 bytes */

struct NnsV2SndSeqPlayer;

typedef struct NnsV2SndPlayerHeap {
    NnsV2FndLink link;              /* +0x00 */
    void *snd_heap;                 /* +0x08 */
    struct NnsV2SndSeqPlayer *player; /* +0x0c */
} NnsV2SndPlayerHeap;

typedef struct NnsV2SndPlayerEntry {
    NnsV2FndList player_list;       /* +0x00 */
    NnsV2FndList heap_list;         /* +0x0c */
    u32 _pad18[3];                  /* +0x18 */
} NnsV2SndPlayerEntry;              /* 0x24 (36) bytes */

typedef struct NnsV2SndSeqPlayer {
    void *handle;                   /* +0x00 */
    NnsV2FndList *player_list;      /* +0x04 */
    NnsV2SndPlayerHeap *heap;       /* +0x08 */
    NnsV2FndLink player_link;       /* +0x0c */
    NnsV2FndLink prio_link;         /* +0x14 */
    NnsV2SndFader fader;            /* +0x1c */
    u8 status;                      /* +0x2c */
    u8 start_flag;                  /* +0x2d */
    u8 pause_flag;                  /* +0x2e */
    u8 prepare_flag;                /* +0x2f */
    u32 command_tag;                /* +0x30 */
    u16 seq_type;                   /* +0x34 */
    u8 _pad36[7];                   /* +0x36 */
    u8 prio;                        /* +0x3d */
    u16 tempo_ratio;                /* +0x3e */
    u8 init_volume;                 /* +0x40 */
    u8 ext_volume;                  /* +0x41 */
} NnsV2SndSeqPlayer;

typedef struct NnsV2SndStrm {
    u8 _pad00[0x24];                /* +0x00 */
    s32 active_flag : 1;            /* +0x24 bit 0 */
    s32 start_flag  : 1;            /* +0x24 bit 1 */
    u8 _pad28[0x10];                /* +0x28 */
    s32 pending_bufs;               /* +0x38 */
    s32 _pad3c;                     /* +0x3c */
    s32 alarm_no;                   /* +0x40 */
    u32 ch_bit_mask;                /* +0x44 */
} NnsV2SndStrm;

typedef struct NnsV2SndStrmRaw {
    u8 _pad00[0x24];                /* +0x00 */
    u32 flags;                      /* +0x24 */
    u8 _pad28[0x18];                /* +0x28 */
    u32 alarm_no;                   /* +0x40 */
} NnsV2SndStrmRaw;

typedef struct NnsV2SndArcSeqArcInfo {
    u32 file_id;                    /* +0x00 */
} NnsV2SndArcSeqArcInfo;

typedef struct NnsV2SndSeqArcSeqInfo {
    u32 offset;                     /* +0x00 */
    u16 bank_no;                    /* +0x04 */
    u8 volume;                      /* +0x06 */
    u8 channel_prio;                /* +0x07 */
    u8 player_prio;                 /* +0x08 */
    u8 player_no;                   /* +0x09 */
} NnsV2SndSeqArcSeqInfo;

typedef struct NnsV2SndArcStrmPlayer {
    u8 _pad00[0xe8];                /* +0x00 */
    NnsV2SndFader fader;            /* +0xe8 */
    u8 _padf8[0x18];                /* +0xf8 */
    s32 active_flag : 1;            /* +0x110 bit 0 */
    s32 start_flag  : 1;            /* +0x110 bit 1 */
    s32 rest_flags  : 30;           /* +0x110 bits 2..31 */
    u8 _pad114[8];                  /* +0x114 */
    u32 pending_tasks;              /* +0x11c (284) */
    u8 _pad120[0x30];               /* +0x120 */
    u32 fade_counter;               /* +0x150 */
} NnsV2SndArcStrmPlayer;

#define NNS_V2_STRM_PLAYER_FLAGS_WORD(pl)   (*(u32 *)((u8 *)(pl) + 0x110))

typedef struct NnsV2SndStrmLoadTask {
    NnsV2FndLink link;              /* +0x00 */
    NnsV2SndArcStrmPlayer *owner;   /* +0x08 */
} NnsV2SndStrmLoadTask;

/* ============================================================================
 * NitroSystem 2D Graphics (NNS_G2d) Types
 * ========================================================================== */

typedef struct NnsV2G2dOamWork {
    u8 _pad00[0x100];               /* +0x000 */
    u8 oam_data[0x440];             /* +0x100 */
} NnsV2G2dOamWork;                  /* 0x540 bytes */

typedef struct NnsV2G2dVramLocation {
    s32 base_addr[NNS_G2D_VRAM_TYPE_MAX]; /* +0x00 */
} NnsV2G2dVramLocation;

typedef struct NnsV2G2dPaletteProxy {
    u32 _pad00[2];                  /* +0x00 */
    NnsV2G2dVramLocation vram_loc;  /* +0x08 */
} NnsV2G2dPaletteProxy;

typedef struct NnsV2G2dMtx23 {
    fx32 m[6];                      /* +0x00: [0..3]=2x2, [4..5]=tx,ty */
} NnsV2G2dMtx23;                    /* 0x18 bytes */

typedef struct NnsV2G2dMtxTransSlot {
    fx32 tx;                        /* +0x00 */
    fx32 ty;                        /* +0x04 */
    fx32 _next_linear[4];           /* +0x08 */
} NnsV2G2dMtxTransSlot;             /* 0x18 bytes */

typedef struct NnsV2G2dRndInstance {
    u8 _pad00[0x74];                /* +0x00 */
    u32 surface_active;             /* +0x74 */
    void *surface_list;             /* +0x78 */
    u32 render_flags;               /* +0x7c */
    s32 z_offset_step;              /* +0x80 */
} NnsV2G2dRndInstance;

typedef struct NnsV2G2dRndGlobal {
    u32 mtx_dirty;                  /* +0x00 */
    u32 flag_2d_only;               /* +0x04 */
    NnsV2G2dRndInstance *cur_rnd;   /* +0x08 */
    vs32 mtx_stack_pos;             /* +0x0c */
} NnsV2G2dRndGlobal;

typedef struct NnsV2G2dMtxCache {
    s32 affine_idx[NNS_G2D_VRAM_TYPE_MAX]; /* +0x00 */
    u32 mtx_words[9];               /* +0x0c */
} NnsV2G2dMtxCache;                 /* 0x30 (48) bytes */

typedef struct NnsV2G2dMtxCacheMgr {
    u32 mode;                       /* +0x00 */
    u32 count;                      /* +0x04 */
    u32 cache_array_addr;           /* +0x08 */
} NnsV2G2dMtxCacheMgr;

#define NNS_V2_MTX_CACHE_AT(idx)    ((NnsV2G2dMtxCache *)(g_NnsG2dMtxCacheMgr.cache_array_addr + (idx) * sizeof(NnsV2G2dMtxCache)))

typedef struct NnsV2G2dAutoZState {
    s32 _pad00;                     /* +0x00 */
    s32 current_z;                  /* +0x04 */
    s32 enabled;                    /* +0x08 */
} NnsV2G2dAutoZState;

typedef struct NnsV2G2dBGSizeEntry {
    u16 width;                      /* +0x00 */
    u16 height;                     /* +0x02 */
    u16 size_code;                  /* +0x04 */
} NnsV2G2dBGSizeEntry;

typedef struct NnsV2G2dScreenData {
    u16 screen_width;               /* +0x00 */
    u16 screen_height;              /* +0x02 */
    u16 color_mode;                 /* +0x04 */
    u16 screen_format;              /* +0x06 */
    u32 sz_byte;                    /* +0x08 */
    u8 raw_data[1];                 /* +0x0c */
} NnsV2G2dScreenData;

typedef struct NnsV2G2dScreenData16 {
    u16 screen_width;               /* +0x00 */
    u16 screen_height;              /* +0x02 */
    u16 color_mode;                 /* +0x04 */
    u16 screen_format;              /* +0x06 */
    u32 sz_byte;                    /* +0x08 */
    u16 raw_data[1];                /* +0x0c */
} NnsV2G2dScreenData16;

typedef struct NnsV2G2dPaletteData {
    u32 fmt;                        /* +0x00 */
} NnsV2G2dPaletteData;

typedef struct NnsV2G2dRndCoreSurface {
    u32 _pad00[5];                  /* +0x00 */
    u32 is_2d_surface;              /* +0x14 */
} NnsV2G2dRndCoreSurface;

typedef struct NnsV2G2dRndCoreInstance {
    NnsV2G2dRndCoreSurface *surface;/* +0x00 */
    u32 surface_type;               /* +0x04 */
    void *img_proxy;                /* +0x08 */
    void *pltt_proxy;               /* +0x0c */
    u32 cur_affine_idx;             /* +0x10 */
    u32 _pad14[2];                  /* +0x14 */
    void *oam_reg_func;             /* +0x1c */
    void *oam_affine_reg_func;      /* +0x20 */
    u32 flip_flag;                  /* +0x24 */
    u32 affine_params;              /* +0x28 */
    const NnsV2G2dMtx23 *mtx_2d;    /* +0x2c */
    u32 base_2d_flag;               /* +0x30 */
    fx32 z_for_3d;                  /* +0x34 */
    u32 _pad38[2];                  /* +0x38 */
    fx32 mtx_3d[12];                /* +0x40..+0x6f */
} NnsV2G2dRndCoreInstance;          /* 0x70 bytes */

typedef struct NnsV2G2dFontCodeMap {
    u16 ccode_begin;                /* +0x00 */
    u16 ccode_end;                  /* +0x02 */
    u32 mapping_method;             /* +0x04 */
    struct NnsV2G2dFontCodeMap *next; /* +0x08 */
} NnsV2G2dFontCodeMap;

typedef struct NnsV2G2dFontWidth {
    u16 index_begin;                /* +0x00 */
    u16 index_end;                  /* +0x02 */
    struct NnsV2G2dFontWidth *next; /* +0x04 */
} NnsV2G2dFontWidth;

typedef struct NnsV2G2dFontInfo {
    u8 font_type;                   /* +0x00 */
    s8 line_feed;                   /* +0x01 */
    u16 alter_char_index;           /* +0x02 */
    u8 default_width[4];            /* +0x04 */
    void *glyph_block;              /* +0x08 */
    NnsV2G2dFontWidth *width_list;  /* +0x0c */
    NnsV2G2dFontCodeMap *cmap_list; /* +0x10 */
} NnsV2G2dFontInfo;

typedef s32 (*NnsV2G2dReadCharFn)(const void **str_ptr);

typedef struct NnsV2G2dFont {
    NnsV2G2dFontInfo *info;         /* +0x00 */
    NnsV2G2dReadCharFn cb_read_char;/* +0x04 */
} NnsV2G2dFont;

typedef struct NnsV2G2dTextRect {
    s32 width;                      /* +0x00 */
    s32 height;                     /* +0x04 */
} NnsV2G2dTextRect;

typedef struct NnsV2G2dOamSizeKey {
    u8 size;                        /* +0x00 */
    u8 shape;                       /* +0x01 */
} NnsV2G2dOamSizeKey;

typedef struct NnsV2G2dCharCanvas {
    u8 *char_base;                  /* +0x00 */
    s32 area_width;                 /* +0x04 */
    s32 area_height;                /* +0x08 */
    u8 dst_bpp;                     /* +0x0c */
    s32 stride;                     /* +0x10 */
    void *draw_glyph_fn;            /* +0x14 */
} NnsV2G2dCharCanvas;

typedef struct NnsV2G2dBitReader {
    const u8 *src;                  /* +0x00 */
    s8 available_bits;              /* +0x04 */
    u8 bits;                        /* +0x05 */
} NnsV2G2dBitReader;

static inline u32 NNSi_G2dMakeFillColor(s32 bpp, s32 color)
{
    u32 word = (u32)color;

    if (bpp == 4) {
        word |= word << 4;
        word |= word << 8;
        word |= word << 16;
    } else {
        word |= word << 8;
        word |= word << 16;
    }
    return word;
}

/* ============================================================================
 * NitroSystem 3D Graphics (NNS_G3d) Types
 * ========================================================================== */

typedef struct NnsV2G3dAnmHeader {
    u8 category0;                   /* +0x00: 'M'/'J'/'V' */
    u8 revision;                    /* +0x01 */
    u16 category1;                  /* +0x02 */
    u16 num_frame;                  /* +0x04 */
} NnsV2G3dAnmHeader;

typedef struct NnsV2G3dResMdlInfo {
    u8 _pad00[0x17];                /* +0x00 */
    u8 num_node;                    /* +0x17 */
    u8 num_mat;                     /* +0x18 */
} NnsV2G3dResMdlInfo;

typedef struct NnsV2G3dAnmObj {
    fx32 frame;                     /* +0x00 */
    fx32 ratio;                     /* +0x04 */
    NnsV2G3dAnmHeader *res_anm;     /* +0x08 */
    void *func_anm;                 /* +0x0c */
    struct NnsV2G3dAnmObj *next;    /* +0x10 */
    void *res_tex;                  /* +0x14 */
    u8 priority;                    /* +0x18 */
    u8 num_map_data;                /* +0x19 */
    u16 map_data[1];                /* +0x1a */
} NnsV2G3dAnmObj;

typedef void (*NnsV2G3dMatAnmFn)(void *result, NnsV2G3dAnmObj *anm_obj, u32 data_idx);
typedef void (*NnsV2G3dVisAnmFn)(u32 *result, NnsV2G3dAnmObj *anm_obj, u32 data_idx);

typedef struct NnsV2G3dMatAnmObj {
    fx32 frame;                     /* +0x00 */
    fx32 ratio;                     /* +0x04 */
    NnsV2G3dAnmHeader *res_anm;     /* +0x08 */
    NnsV2G3dMatAnmFn func_anm;      /* +0x0c */
    struct NnsV2G3dMatAnmObj *next; /* +0x10 */
    void *res_tex;                  /* +0x14 */
    u8 priority;                    /* +0x18 */
    u8 num_map_data;                /* +0x19 */
    u16 map_data[1];                /* +0x1a */
} NnsV2G3dMatAnmObj;

typedef struct NnsV2G3dVisAnmObj {
    fx32 frame;                     /* +0x00 */
    fx32 ratio;                     /* +0x04 */
    NnsV2G3dAnmHeader *res_anm;     /* +0x08 */
    NnsV2G3dVisAnmFn func_anm;      /* +0x0c */
    struct NnsV2G3dVisAnmObj *next; /* +0x10 */
    void *res_tex;                  /* +0x14 */
    u8 priority;                    /* +0x18 */
    u8 num_map_data;                /* +0x19 */
    u16 map_data[1];                /* +0x1a */
} NnsV2G3dVisAnmObj;

typedef struct NnsV2G3dRenderObj {
    u32 flag;                       /* +0x00 */
    void *res_mdl;                  /* +0x04 */
    NnsV2G3dAnmObj *anm_mat;        /* +0x08 */
    void *func_blend_mat;           /* +0x0c */
    NnsV2G3dAnmObj *anm_jnt;        /* +0x10 */
    void *func_blend_jnt;           /* +0x14 */
    NnsV2G3dAnmObj *anm_vis;        /* +0x18 */
    void *func_blend_vis;           /* +0x1c */
    u32 _pad20[7];                  /* +0x20 */
    u32 hint_mat_anm_exist;         /* +0x3c */
    u32 hint_jnt_anm_exist;         /* +0x40 */
    u32 hint_vis_anm_exist;         /* +0x44 */
} NnsV2G3dRenderObj;                /* 0x48 (72) bytes */

typedef struct NnsV2G3dResTex {
    u8 _pad00[8];                   /* +0x00 */
    u32 tex_vram_key;               /* +0x08 */
    u16 tex_size_unit;              /* +0x0c */
    u16 tex_dict_ofs;               /* +0x0e */
    u16 tex_flag;                   /* +0x10 */
    u16 _pad12;                     /* +0x12 */
    u32 tex_data_ofs;               /* +0x14 */
    u32 tex4x4_vram_key;            /* +0x18 */
    u16 tex4x4_size_unit;           /* +0x1c */
    u16 tex4x4_dict_ofs;            /* +0x1e */
    u16 tex4x4_flag;                /* +0x20 */
    u16 _pad22;                     /* +0x22 */
    u32 _pad24[2];                  /* +0x24 */
    u32 pltt_vram_key;              /* +0x2c */
    u16 pltt_size_unit;             /* +0x30 */
    u16 pltt_flag;                  /* +0x32 */
    u32 _pad34;                     /* +0x34 */
    u32 pltt_data_ofs;              /* +0x38 */
} NnsV2G3dResTex;

typedef struct NnsV2G3dGlb {
    u8 _pad00[0xa0];                /* +0x00 */
    u32 viewport;                   /* +0xa0 */
    u8 _pada4[0x48];                /* +0xa4 */
    VecFx32 base_scale;             /* +0xec */
    u32 _padf8;                     /* +0xf8 */
    u32 flag;                       /* +0xfc */
} NnsV2G3dGlb;

typedef struct NnsV2G3dRS {
    u8 *cursor;                     /* +0x00 */
    NnsV2G3dRenderObj *render_obj;  /* +0x04 */
    u32 flag;                       /* +0x08 */
    void (*cb_pre)(struct NnsV2G3dRS *);  /* +0x0c */
    void (*cb_post)(struct NnsV2G3dRS *); /* +0x10 */
    u32 _pad14[0x30];               /* +0x14 */
    fx32 pos_scale;                 /* +0xd4 */
    fx32 inv_pos_scale;             /* +0xd8 */
} NnsV2G3dRS;

typedef void (*NnsV2G3dSbcHandler)(NnsV2G3dRS *rs, u32 opt);

typedef struct NnsV2G3dGeState {
    u32 *cmd_buf;                   /* +0x00 */
    u32 dma_active;                 /* +0x04 */
} NnsV2G3dGeState;

static inline u32 NNSi_G3dGeIsDmaActive(void);

typedef struct NnsV2G3dResFileHeader {
    u32 signature;                  /* +0x00 */
    u8 _pad04[8];                   /* +0x04 */
    u16 header_size;                /* +0x0c */
    u16 data_blocks;                /* +0x0e */
} NnsV2G3dResFileHeader;

typedef struct NnsV2G3dResTexPatAnm {
    u8 _hdr[6];                     /* +0x00 */
    u8 num_tex;                     /* +0x06 */
    u8 num_pltt;                    /* +0x07 */
    u16 ofs_tex_name;               /* +0x08 */
    u16 ofs_pltt_name;              /* +0x0a */
    u8 dict_rev;                    /* +0x0c */
    u8 dict_num_entry;              /* +0x0d */
    u8 _pad0e[4];                   /* +0x0e */
    u16 ofs_dict_data;              /* +0x12 */
} NnsV2G3dResTexPatAnm;

typedef struct NnsV2G3dResTexPatTrack {
    u16 num_fv;                     /* +0x00 */
    u16 flag;                       /* +0x02 */
    s16 ratio_data_frame;           /* +0x04 */
    u16 ofs_fv;                     /* +0x06 */
} NnsV2G3dResTexPatTrack;

typedef struct NnsV2G3dResTexPatFV {
    u16 idx_frame;                  /* +0x00 */
    u8 id_tex;                      /* +0x02 */
    u8 id_pltt;                     /* +0x03 */
} NnsV2G3dResTexPatFV;

typedef struct NnsV2G3dMatAnmResult {
    u32 flag;                       /* +0x00 */
    u32 _pad04[3];                  /* +0x04 */
    u32 prm_tex_image;              /* +0x10 */
} NnsV2G3dMatAnmResult;

typedef struct NnsV2G3dJntAnmResult {
    u32 flag;                       /* +0x00 */
    VecFx32 scale;                  /* +0x04 */
    u32 _pad10[6];                  /* +0x10 */
    MtxFx33 rot;                    /* +0x28 */
    VecFx32 trans;                  /* +0x4c */
} NnsV2G3dJntAnmResult;

typedef struct NnsV2G3dTexMtxWork {
    fx32 m00;                       /* +0x00 */
    fx32 m01;                       /* +0x04 */
    fx32 m02;                       /* +0x08 */
    fx32 m03;                       /* +0x0c */
    fx32 m10;                       /* +0x10 */
    fx32 m11;                       /* +0x14 */
    fx32 scale_s;                   /* +0x18 */
    fx32 scale_t;                   /* +0x1c */
    fx32 rot;                       /* +0x20 */
    fx32 trans_s;                   /* +0x24 */
    fx32 trans_t;                   /* +0x28 */
    u16 tex_width;                  /* +0x2c */
    u16 tex_height;                 /* +0x2e */
    fx32 m30;                       /* +0x30 */
    fx32 m31;                       /* +0x34 */
} NnsV2G3dTexMtxWork;

/* ============================================================================
 * Global Symbol Bridges (exact ROM relocation symbol names)
 * ========================================================================== */

#define g_NnsSndResMgr              DAT_02101e24
#define g_NnsSndPrioList            DAT_02101e3c
#define g_NnsSndPlayerTable         DAT_02102288
#define g_NnsSndStrmList            DAT_0210270c
#define g_NnsSndStrmFreeTaskList    DAT_021028c0

#define g_NnsG2dOamWork             DAT_02103794
#define g_NnsG2dRndState            DAT_02104754
#define g_NnsG2dMtxZStack           DAT_02104764
#define g_NnsG2dMtxStack2D          DAT_021048e4
#define g_NnsG2dMtxTrans2D          DAT_021048f4
#define g_NnsG2dMtxStack3D          DAT_02104be4
#define g_NnsG2dMtxTrans3D          DAT_02104bf4
#define g_NnsG2dMtxCacheDirtyLevel  DAT_020f66d4
#define g_NnsG2dMtxCacheMgr         DAT_021056ec
#define g_NnsG2dAutoZState          G_021056F8
#define g_NnsG2dAutoZStep           DAT_020f66f4
#define g_NnsG2dBGModeTableExt      DAT_020ebedc
#define g_NnsG2dBGExtPlttRegOfs     DAT_020ebeec
#define g_NnsG2dBGModeTableAffine   DAT_020ebefc
#define g_NnsG2dBGSizeTableExt      DAT_020ebf0c
#define g_NnsG2dBGSizeTableAffine   DAT_020ebf24
#define g_NnsG2dBGSizeTableText     DAT_020ebf3c
#define g_NnsG2dBGModeTableText     DAT_020ebf54
#define g_NnsG2dBGCharDrawFn        DAT_020ebfac
#define g_NnsG2dOamSizeTable        DAT_020ebfe4
#define g_NnsG2dBGCntRegs           DAT_020ec024
#define g_NnsG2dBGAffineAreaOver    DAT_02105714
#define g_NnsG2dCurRndCore          DAT_02105718
#define g_NnsG2dUtf16ReadCharFn     ((NnsV2G2dReadCharFn)DAT_020188d8)

#define g_NnsG3dDefaultBlendVis     D_020f6710
#define g_NnsG3dDefaultBlendJnt     D_020f6714
#define g_NnsG3dDefaultBlendMat     D_020f6718
#define g_NnsG3dSbcFuncTable        DAT_020f6894
#define g_NnsG3dGlb                 DAT_0210571c
#define g_NnsG3dGlbAlt              data_0210571c
#define g_NnsG3dGlbCameraMtx        DAT_02105768
#define g_NnsG3dGlbBaseMtx          DAT_021057d8
#define g_NnsG3dGlbBaseTrans        DAT_021057fc
#define g_NnsG3dGlbBaseScale        DAT_02105808
#define g_NnsG3dGlbInvCameraMtx     DAT_0210581c
#define g_NnsG3dGlbSrtCameraMtx     DAT_0210584c
#define g_NnsG3dGlbInvSrtCameraMtx  DAT_0210587c
#define g_NnsG3dGeState             DAT_02107004

extern NnsV2SndResourceMgr DAT_02101e24;
extern NnsV2FndList DAT_02101e3c;
extern NnsV2SndPlayerEntry DAT_02102288[];
extern NnsV2FndList DAT_0210270c;
extern NnsV2FndList DAT_021028c0;

extern NnsV2G2dOamWork DAT_02103794[];
extern NnsV2G2dRndGlobal DAT_02104754;
extern fx32 DAT_02104764[];
extern NnsV2G2dMtx23 DAT_021048e4[];
extern NnsV2G2dMtxTransSlot DAT_021048f4[];
extern NnsV2G2dMtx23 DAT_02104be4[];
extern NnsV2G2dMtxTransSlot DAT_02104bf4[];
extern u16 DAT_020f66d4;
extern NnsV2G2dMtxCacheMgr DAT_021056ec;
extern NnsV2G2dAutoZState G_021056F8;
extern s32 DAT_020f66f4[];
extern u8 DAT_020ebedc[];
extern u16 DAT_020ebeec[];
extern u8 DAT_020ebefc[];
extern u8 DAT_020ebf0c[];
extern u8 DAT_020ebf24[];
extern u8 DAT_020ebf3c[];
extern u8 DAT_020ebf54[];
extern u8 DAT_020ebfac[];
extern u32 DAT_020ebfe4[][4];
extern u16 *DAT_020ec024[];
extern s32 DAT_02105714;
extern NnsV2G2dRndCoreInstance *DAT_02105718;
extern u8 DAT_020188d8[];

extern void *D_020f6710[];
extern void *D_020f6714[];
extern void *D_020f6718[];
extern NnsV2G3dSbcHandler DAT_020f6894[];
extern NnsV2G3dGlb DAT_0210571c;
extern NnsV2G3dGlb data_0210571c;
extern MtxFx43 DAT_02105768;
extern MtxFx43 DAT_021057d8;
extern VecFx32 DAT_021057fc;
extern VecFx32 DAT_02105808;
extern MtxFx43 DAT_0210581c;
extern MtxFx43 DAT_0210584c;
extern MtxFx43 DAT_0210587c;
extern NnsV2G3dGeState DAT_02107004;

static inline u32 NNSi_G3dGeIsDmaActive(void)
{
    return NNS_V2_VOL_U32(g_NnsG3dGeState.dma_active);
}

/* ============================================================================
 * External Callee Bridges & Prototypes
 * ========================================================================== */

#define CRT_DivS32                          FUN_0200a3a0
#define NNS_SndFreeAlarm                    FUN_0200d644
#define NNSi_SndPlayerInsertPrioList        FUN_0200dde4
#define NNSi_SndStrmCallbackStep            FUN_0200e46c
#define NNS_SndArcGetSeqArcInfo             FUN_0200ebec
#define NNS_SndArcGetFileAddress            FUN_0200efe0
#define NNS_SndHeapClear                    FUN_0200f0d0
#define NNSi_SndArcPlayerStartSeqArcImpl    FUN_0201006c
#define NNSi_SndArcStrmShutdown             FUN_02010884
#define NNS_SndSeqArcGetSeqInfo             FUN_02011890
#define NNSi_SndFaderInit                   FUN_020118d0
#define NNSi_SndFaderSet                    FUN_020118e8
#define NNSi_FndSetFirstObject              FUN_0201198c
#define NNS_FndInsertListObject             FUN_02011a5c
#define NNS_FndGetNextListObject            FUN_02011b20
#define NNSi_FndInitHeapHead                FUN_02011bdc
#define NNSi_FndExpHeapGetRegionOfMBlock    FUN_02011c70
#define NNSi_FndExpHeapRemoveMBlock         FUN_02011c9c
#define NNSi_FndExpHeapRecycleRegion        FUN_02012078
#define NNSi_FndFrmHeapAllocFromHead        FUN_0201231c
#define NNSi_G2dDrawCellImpl                FUN_02013e0c
#define NNSi_G2dBGFindSizeEntry             FUN_02015094
#define NNSi_G2dBGLoadExtPalette            FUN_02015140
#define NNSi_G2dBGLoadStdPalette            FUN_02015270
#define NNSi_G2dBGLoadCharData              FUN_020156a4
#define NNSi_G2dBGLoadScreenData            FUN_02015768
#define NNSi_G2dFontGetGlyphIndexFromMap    FUN_02016c00
#define NNS_G2dTextCanvasGetTextLineWidth   FUN_02016d80
#define NNSi_G2dFontInitCommon              FUN_02018648
#define NNSi_G3dAppendAnmObjToList          FUN_02018ad8
#define NNS_G3dGlbInit                      FUN_02019630
#define NNS_G3dGeBufferOP_N                 FUN_0201c9d4
#define NNSi_G3dCalcTexPatResult            FUN_0201dc70
#define NNSi_G3dCalcTexSrtResult            FUN_0201f540

#define GX_SetGraphicsMode                  FUN_0205ce8c
#define GXS_SetGraphicsMode                 FUN_0205cef4
#define GX_GetBankForBGExtPltt              FUN_0205e02c
#define G3X_Init                            FUN_0205e5a4
#define GX_BeginLoadTexPltt                 FUN_0205f9cc
#define GX_LoadTexPltt                      FUN_0205fa00
#define GX_EndLoadTexPltt                   FUN_0205fa6c
#define SND_StartTimer                      FUN_02069650
#define SND_StopTimer                       FUN_02069678
#define SND_LockChannel                     FUN_0206971c
#define SND_FlushCommand                    FUN_02069c30
#define SND_WaitForCommandProc              FUN_02069dec
#define SND_GetCurrentCommandTag            FUN_02069e58

extern s32 FUN_0200a3a0(s32 numer, s32 denom);
extern void FUN_0200d644(u32 alarm_no);
extern void FUN_0200dde4(NnsV2SndSeqPlayer *seq_player);
extern void FUN_0200e46c(NnsV2SndStrm *strm, s32 step);
extern NnsV2SndArcSeqArcInfo *FUN_0200ebec(u32 seq_arc_no);
extern void *FUN_0200efe0(u32 file_id);
extern void FUN_0200f0d0(void *snd_heap);
extern s32 FUN_0201006c(void *handle, u8 player_no, u16 bank_no, u8 player_prio,
                        NnsV2SndSeqArcSeqInfo *info, void *seq_arc,
                        u32 seq_arc_no, u32 index);
extern void FUN_02010884(NnsV2SndArcStrmPlayer *strm_player);
extern NnsV2SndSeqArcSeqInfo *FUN_02011890(void *seq_arc, u32 index);
extern void FUN_020118d0(NnsV2SndFader *fader);
extern void FUN_020118e8(NnsV2SndFader *fader, s32 target, u32 frame);
extern void FUN_0201198c(NnsV2FndList *list, void *obj);
extern void *FUN_02011a5c(NnsV2FndList *list, void *target, void *obj);
extern void *FUN_02011b20(NnsV2FndList *list, void *obj);
extern void FUN_02011bdc(NnsV2FndHeapHead *head, u32 sig, void *start, void *end, u32 flags);
extern void FUN_02011c70(NnsV2FndMemRegion *region, NnsV2FndExpMBlock *block);
extern void FUN_02011c9c(NnsV2FndExpMBlockList *list, NnsV2FndExpMBlock *block);
extern u32 FUN_02012078(NnsV2FndExpMBlockList *free_list, NnsV2FndMemRegion *region);
extern NnsV2FndFrmHeapState *FUN_0201231c(u32 *head_ptr, u32 size, u32 align);
extern void FUN_02013e0c(void *cell);
extern NnsV2G2dBGSizeEntry *FUN_02015094(void *table, s32 width, s32 height);
extern void FUN_02015140(s32 slot, void *pltt_data, u32 mode);
extern void FUN_02015270(s32 bg, void *pltt_data, u32 mode);
extern void FUN_020156a4(u32 bg, void *char_data, u32 offset);
extern void FUN_02015768(u32 bg, void *scn_data);
extern s32 FUN_02016c00(NnsV2G2dFontCodeMap *cmap, u16 char_code);
extern s32 FUN_02016d80(NnsV2G2dFont *font, s32 spacing, const void *str, const void **next_str);
extern void FUN_02018648(void *resource, NnsV2G2dFont *font);
extern void FUN_02018ad8(NnsV2G3dAnmObj **list_head, NnsV2G3dAnmObj *anm_obj);
extern void FUN_02019630(void);
extern void FUN_0201c9d4(u32 op, const void *params, u32 count);
extern void FUN_0201dc70(NnsV2G3dAnmHeader *res_anm, u32 data_idx, fx32 frame, void *result);
extern void FUN_0201f540(NnsV2G3dAnmHeader *res_anm, u16 data_idx, s32 frame_int, NnsV2G3dMatAnmResult *result);

#pragma thumb on
extern void FUN_0205ce8c(u32 disp_mode, u32 bg_mode, u32 bg0_2d_3d);
#pragma thumb reset
extern void FUN_0205cef4(u32 bg_mode);
extern s32 FUN_0205e02c(void);
extern void FUN_0205e5a4(void);
extern void FUN_0205f9cc(void);
extern void FUN_0205fa00(const void *src, u32 dest_slot_addr, u32 sz_byte);
extern void FUN_0205fa6c(void);
extern void FUN_02065554(const void *src, void *dest, u32 size);
extern void FUN_02069650(u32 ch_mask, s32 cap_mask, s32 alarm_mask, s32 flags);
extern void FUN_02069678(u32 ch_mask, s32 cap_mask, s32 alarm_mask, s32 flags);
extern void FUN_0206971c(u32 ch_mask, u32 flags);
extern void FUN_02069c30(u32 flags);
extern void FUN_02069dec(u32 tag);
extern u32 FUN_02069e58(void);

/* ============================================================================
 * Batch 15A Function Bridges (120 ARM-mode NitroSystem functions)
 * ========================================================================== */

/* ---- NNS_Snd (14 functions: 0x0200d568..0x02011910) ---- */
#define NNS_SndLockChannel                  FUN_0200d568
#define NNSi_SndPlayerAllocSeqPlayer        FUN_0200dcf8
#define NNSi_SndPlayerInitSeqPlayer         FUN_0200dd4c
#define NNSi_SndPlayerInsertPlayerList      FUN_0200dd94
#define NNSi_SndPlayerSetSeqPlayerPriority  FUN_0200dfac
#define NNSi_SndStrmFreeResources           FUN_0200e42c
#define NNSi_SndStrmStopHardware            FUN_0200e51c
#define NNSi_SndStrmStartHardware           FUN_0200e568
#define NNS_SndArcPlayerStartSeqArc         FUN_0200fef0
#define NNSi_SndArcStrmStopImpl             FUN_0201082c
#define NNSi_SndArcStrmPopTask              FUN_02010aac
#define NNSi_SndArcStrmAllocTask            FUN_02010afc
#define NNSi_SndArcStrmFreeTask             FUN_02010b3c
#define NNSi_SndFaderGet                    FUN_02011910

/* ---- NNS_Fnd (6 functions: 0x020119b8..0x020124b4) ---- */
#define NNS_FndAppendListObject             FUN_020119b8
#define NNS_FndPrependListObject            FUN_02011a0c
#define NNS_FndRemoveListObject             FUN_02011ac0
#define NNS_FndFreeToExpHeap                FUN_020121dc
#define NNSi_FndInitFrmHeap                 FUN_020122d4
#define NNS_FndRecordStateForFrmHeap        FUN_020124b4

/* ---- NNS_G2d (59 functions: 0x02013414..0x020188ec) ---- */
#define NNSi_G2dGetOamManagerAffineBuffer   FUN_02013414
#define NNSi_G2dGetTableU16                 FUN_0201342c
#define NNSi_G2dInitImageVramLocation       FUN_02013438
#define NNSi_G2dGetImageVramLocation        FUN_0201345c
#define NNSi_G2dInitPaletteVramLocation     FUN_0201347c
#define NNSi_G2dGetPaletteVramLocation      FUN_020134a8
#define NNSi_G2dResetMtxCacheAffineIdx      FUN_020137f4
#define NNS_G2dLoadIdentity                 FUN_02013810
#define NNS_G2dEndRendering                 FUN_0201441c
#define NNS_G2dDrawCell                     FUN_02014488
#define NNS_G2dPopMtx                       FUN_02014714
#define NNS_G2dSetTrans                     FUN_02014860
#define NNS_G2dGetRendererSurfaceList       FUN_020149e4
#define NNS_G2dSetRendererImageProxy        FUN_020149ec
#define NNSi_G2dGetMtxCacheByIdx            FUN_02014b1c
#define NNS_G2dInitMtxCacheModule           FUN_02014b34
#define NNSi_G2dSetAutoZOffsetEnable        FUN_02014e00
#define NNSi_G2dResetAutoZOffset            FUN_02014e10
#define NNSi_G2dSetAutoZOffsetStep          FUN_02014e24
#define NNSi_G2dGetAutoZOffsetStep          FUN_02014e34
#define NNSi_G2dBGChangeMainGraphicsMode    FUN_020150d4
#define NNSi_G2dBGChangeSubGraphicsMode     FUN_02015118
#define NNSi_G2dBGGetExtPlttSlot            FUN_02015380
#define NNSi_G2dBGSetupTextEx               FUN_020153ac
#define NNSi_G2dBGSetupAffineEx             FUN_02015440
#define NNSi_G2dBGSetupAffineExtEx          FUN_020154bc
#define NNSi_G2dBGSetupText                 FUN_02015538
#define NNSi_G2dBGSetupAffine               FUN_02015578
#define NNSi_G2dBGSetupAffineExt            FUN_020155b8
#define NNSi_G2dBGLoadPaletteToSlot         FUN_020155f8
#define NNSi_G2dBGLoadPalette               FUN_02015630
#define NNSi_G2dBGSetupControl              FUN_02015834
#define NNSi_G2dBGCopyScreen8               FUN_02015aec
#define NNSi_G2dBGCopyScreen16              FUN_02015b54
#define NNSi_G2dBGLoadResources             FUN_02015bc0
#define NNS_G2dBGSetupEx                    FUN_02015c1c
#define NNS_G2dInitRndCore                  FUN_020167e4
#define NNS_G2dSetRndCoreImageProxy         FUN_02016824
#define NNS_G2dSetRndCoreOamRegisterFunc    FUN_02016830
#define NNS_G2dSetRndCoreCurrentMtx3D       FUN_0201683c
#define NNS_G2dSetRndCoreCurrentMtx2D       FUN_020168a4
#define NNS_G2dSetRndCore3DSoftSpriteZvalue FUN_020168bc
#define NNS_G2dSetRndCoreSurface            FUN_020168c4
#define NNS_G2dIsRndCoreFlipH               FUN_020168cc
#define NNS_G2dIsRndCoreFlipV               FUN_020168e0
#define NNS_G2dRndCoreEndRendering          FUN_02016a00
#define NNS_G2dFontInitUTF16                FUN_02016cc8
#define NNS_G2dFontFindGlyphIndex           FUN_02016cec
#define NNS_G2dFontGetCharWidthsFromIndex   FUN_02016d34
#define NNS_G2dTextCanvasGetTextHeight      FUN_02016e2c
#define NNS_G2dTextCanvasGetTextRect        FUN_02016ea0
#define NNS_G2dGetOamSizeCode               FUN_0201702c
#define NNS_G2dCharCanvasClear              FUN_02017768
#define NNSi_G2dCharCanvasInitCommon        FUN_02017bc8
#define NNS_G2dCharCanvasInitForBG          FUN_02017d14
#define NNS_G2dMapScrToCharText             FUN_02017e78
#define NNS_G2dCharCanvasCalcRequiredOBJ1D  FUN_02017ed4
#define NNSi_G2dBitReaderRead               FUN_02018878
#define NNSi_G2dBGGetScreenSize             FUN_020188ec

/* ---- NNS_G3d (41 functions: 0x02018984..0x0201fd18) ---- */
#define NNS_G3dAnmObjCalcSizeRequired       FUN_02018984
#define NNS_G3dRenderObjInit                FUN_02018a84
#define NNSi_G3dUpdateHintVec               FUN_02018b90
#define NNS_G3dRenderObjAddAnmObj           FUN_02018bf8
#define NNSi_G3dRemoveAnmObjFromList        FUN_02018c78
#define NNS_G3dRenderObjRemoveAnmObj        FUN_02018cec
#define NNS_G3dTexGetRequiredSize           FUN_02018d40
#define NNS_G3dTex4x4GetRequiredSize        FUN_02018d54
#define NNS_G3dTexSetTexKey                 FUN_02018d68
#define NNS_G3dTexReleaseTexKey             FUN_02018e34
#define NNS_G3dPlttGetRequiredSize          FUN_02018e80
#define NNS_G3dPlttSetPlttKey               FUN_02018e94
#define NNS_G3dPlttLoad                     FUN_02018e9c
#define NNS_G3dPlttReleasePlttKey           FUN_02018eec
#define NNS_G3dGlbSetBaseTrans              FUN_020197fc
#define NNS_G3dGlbSetBaseScale              FUN_0201982c
#define NNS_G3dGlbGetInvW                   FUN_0201985c
#define NNSi_G3dGlbCalcSrtCameraMtx         FUN_020198a0
#define NNS_G3dGlbGetSrtCameraMtx           FUN_020198f8
#define NNS_G3dGlbGetInvSrtCameraMtx        FUN_02019930
#define NNS_G3dGlbGetViewPort               FUN_02019968
#define NNS_G3dBlendMat                     FUN_020199dc
#define NNSi_G3dBlendVecAdd                 FUN_02019a48
#define NNS_G3dBlendVis                     FUN_02019ea4
#define NNSi_G3dDrawSbcLoop                 FUN_02019f2c
#define NNSi_G3dSbcUpdateHintVec            FUN_0201a110
#define NNSi_G3dFuncSbc_NOP                 FUN_0201a254
#define NNSi_G3dFuncSbc_RET                 FUN_0201a27c
#define NNSi_G3dFuncSbc_SCALE               FUN_0201be9c
#define NNS_G3dGeFlushBuffer                FUN_0201c8a0
#define NNS_G3dGeWaitSendDL                 FUN_0201c8fc
#define NNS_G3dInit                         FUN_0201cbf0
#define NNS_G3dGetTex                       FUN_0201d774
#define NNS_G3dGetTexDataByIdx              FUN_0201d810
#define NNS_G3dGetPlttDataByIdx             FUN_0201d83c
#define NNSi_G3dGetTexPatKeyFrame           FUN_0201d868
#define NNSi_G3dGetTexPatDictDataByIdx      FUN_0201d8dc
#define NNSi_G3dAnmCalcNsbtp                FUN_0201d98c
#define NNSi_G3dAnmCalcNsbta                FUN_0201f714
#define NNS_G3dSendJointSRT_Basic           FUN_0201fa6c
#define NNSi_G3dCalcTexMtx_MayaNoRot        FUN_0201fd18

/* ---- Prototypes for intra-batch callees ---- */
extern void *FUN_0200dd94(NnsV2FndList *player_list, NnsV2SndSeqPlayer *seq_player);
extern void FUN_020119b8(NnsV2FndList *list, void *obj);
extern void FUN_02011ac0(NnsV2FndList *list, void *obj);
extern void FUN_020137f4(NnsV2G2dMtxCache *cache);
extern void FUN_02014e00(s32 enable);
extern void FUN_02014e10(void);
extern void FUN_02014e24(s32 step);
extern s32 FUN_02014e34(void);
extern void FUN_020150d4(u8 *mode_table);
extern void FUN_02015118(u8 *mode_table);
extern u32 FUN_02015380(u32 bg_id);
extern void FUN_020153ac(s32 bg_id, s32 size_code, s32 color_mode, s32 scr_base, s32 char_base);
extern void FUN_02015440(s32 bg_id, s32 size_code, s32 area_over, s32 scr_base, s32 char_base);
extern void FUN_020154bc(s32 bg_id, s32 size_code, s32 area_over, s32 scr_base, s32 char_base);
extern void FUN_02015538(s32 bg_id, s32 color_mode, s32 width, s32 height, s32 scr_base, s32 char_base);
extern void FUN_02015578(s32 bg_id, s32 width, s32 height, s32 scr_base, s32 char_base);
extern void FUN_020155b8(s32 bg_id, s32 width, s32 height, s32 scr_base, s32 char_base);
extern void FUN_020155f8(s32 bg_id, s32 is_ext_pltt, void *pltt_data, u32 mode);
extern void FUN_02015630(s32 bg_id, NnsV2G2dPaletteData *pltt_data, NnsV2G2dScreenData *scn_data, u32 mode);
extern void FUN_02015834(u32 bg_id, u32 bg_type, s32 color_mode, u32 width, u32 height, u32 scr_base, u32 char_base);
extern void FUN_02015bc0(u32 bg_id, NnsV2G2dScreenData *scn_data, void *char_data, NnsV2G2dPaletteData *pltt_data, u32 char_ofs, u32 pltt_mode);
extern void FUN_02016824(NnsV2G2dRndCoreInstance *rnd_core, void *img_proxy, void *pltt_proxy);
extern void FUN_02016a00(void);
extern NnsV2G2dCharCanvas *FUN_02017bc8(NnsV2G2dCharCanvas *canvas, void *char_base, s32 area_width, s32 area_height, u32 dst_bpp, void *draw_glyph_fn, s32 stride);
extern void FUN_02018b90(u32 *hint_bits, NnsV2G3dAnmObj *anm_list);
extern s32 FUN_02018c78(NnsV2G3dAnmObj **list_head, NnsV2G3dAnmObj *target);
extern void FUN_020198a0(void);
extern void FUN_0201c8fc(void);
extern NnsV2G3dResTexPatTrack *FUN_0201d8dc(NnsV2G3dResTexPatAnm *tex_pat_anm, u32 track_idx);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_SDK_ARM_V2_H */
