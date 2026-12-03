/* Clean-room structs, constants, helper macros, and symbol bridges for
 * Phantasy Star Zero Batch 16A ARM-mode SDK/runtime subsystems
 * (0x02000b98..0x0201f974): MSL_C / CodeWarrior ARM9 C & C++ runtime
 * (process exit, stdio buffer/console, string/memory, strtod/strtoul/atoi/atof,
 * IEEE-754 double & decimal arithmetic, wide-char, C++ array EH & global
 * destructors), NNS_Snd (player heaps, stream control, capture, sound
 * archive loaders, stream player threads), NNS_Fnd (heap head & exp heap),
 * NNS_G2d (renderer dispatch, 2x3 matrix math, BG screen copy, font/text/
 * char canvas), and NNS_G3d (tex/pltt dict, draw/SBC/GE send, material
 * setters, resource lookup, joint & texpat animation).
 */
#ifndef PSZ_SDK_ARM_V3_H
#define PSZ_SDK_ARM_V3_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================================
 * Codegen-neutral cast, bit-access, & MMIO helpers (keeps .c bodies clean)
 * ========================================================================== */

#define SDK_V3_U8(v)                    ((u8)(v))
#define SDK_V3_S8(v)                    ((s8)(v))
#define SDK_V3_U16(v)                   ((u16)(v))
#define SDK_V3_S16(v)                   ((s16)(v))
#define SDK_V3_U32(v)                   ((u32)(v))
#define SDK_V3_S32(v)                   ((s32)(v))
#define SDK_V3_S64(v)                   ((s64)(v))
#define SDK_V3_CHAR(v)                  ((char)(v))
#define SDK_V3_PTR(v)                   ((void *)(v))
#define SDK_V3_CHAR_PTR(v)              ((char *)(v))
#define SDK_V3_CCHAR_PTR(v)             ((const char *)(v))
#define SDK_V3_SCHAR_PTR(v)             ((s8 *)(v))
#define SDK_V3_U8_PTR(v)                ((u8 *)(v))
#define SDK_V3_CU8_PTR(v)               ((const u8 *)(v))
#define SDK_V3_U16_PTR(v)               ((u16 *)(v))
#define SDK_V3_CU16_PTR(v)              ((const u16 *)(v))
#define SDK_V3_U32_PTR(v)               ((u32 *)(v))
#define SDK_V3_CU32_PTR(v)              ((const u32 *)(v))
#define SDK_V3_ADD_BYTES(p, off)        ((void *)((u8 *)(p) + (off)))
#define SDK_V3_SUB_BYTES(p, off)        ((void *)((u8 *)(p) - (off)))
#define SDK_V3_VOL_U8(lval)             (*(volatile u8 *)&(lval))

/* IEEE-754 little-endian binary64 word accessors */
#define MSL_DBL_LO_U32(d)               (((u32 *)&(d))[0])
#define MSL_DBL_HI_U32(d)               (((u32 *)&(d))[1])
#define MSL_DBL_LO_S32(d)               (*(s32 *)&(d))
#define MSL_DBL_HI_S32(d)               (*((s32 *)&(d) + 1))

#define MSL_DBL_SIGN_MASK               0x80000000u
#define MSL_DBL_ABS_MASK                0x7fffffffu
#define MSL_DBL_EXP_MASK                0x7ff00000u
#define MSL_DBL_FRAC_HI_MASK            0x000fffffu
#define MSL_DBL_SUBNORMAL_LIMIT         0x00100000
#define MSL_DBL_EXP_CLEAR_MASK          0x800fffff
#define MSL_DBL_EXP_HALF_BITS           0x3fe00000
#define MSL_DBL_EXP_BIAS_HALF           1022
#define MSL_DBL_TWO54                   18014398509481984.0
#define MSL_DBL_MIN_NORMAL              2.2250738585072014e-308
#define MSL_DBL_MAX_FINITE              1.7976931348623157e+308

#define MSL_FP_NAN                      1
#define MSL_FP_INFINITE                 2
#define MSL_FP_ZERO                     3
#define MSL_FP_NORMAL                   4
#define MSL_FP_SUBNORMAL                5

#define MSL_ERANGE                      0x22
#define MSL_ULONG_MAX                   0xffffffffUL
#define MSL_INT_MAX_LIMIT               0x7fffffff

#define MSL_LCG_MULT                    0x41c64e6du
#define MSL_LCG_INC                     12345u
#define MSL_RAND_MASK                   32767u

#define MSL_CHAR_CR                     0x0d
#define MSL_CHAR_LF                     0x0a

#define MSL_NEG_WRAP_S32(x)             ((s32)(0u - (u32)(x)))
#define MSL_SKIP_TO_NUL(ptr)            do { while (*(ptr)++) {} (ptr)--; } while (0)
#define MSL_COPY_STR_LOOP(dst, src)     do { while ((*(dst)++ = *(src)++)) {} } while (0)
#define MSL_VOL_STORE_SCHAR(ptr, val)   (*(volatile s8 *)(ptr) = (val))

typedef char *MslVaList;
#define MSL_VA_START(parm)              ((MslVaList)(((u32)(&(parm)) & ~3u) + 4u))

/* C++ new[] cookie helpers */
#define MW_ARRAY_COOKIE_COUNT(base, pad) (*(u32 *)((char *)(base) + (pad) - 4))
#define MW_ARRAY_COOKIE_SIZE(base, pad)  (*(u32 *)((char *)(base) + (pad) - 8))

/* MI_CpuFill16 / MI_CpuFill32 / MI_CpuFillFast ABI wrappers matching nitro_sdk.h */
#define NNS_V3_MI_FILL16(val, dst, sz)     (((void (*)(u32, void *, u32))FUN_020654b4)((val), (dst), (sz)))
#define NNS_V3_MI_FILL32(val, dst, sz)     (((void (*)(s32, void *, s32))FUN_02065510)((val), (dst), (sz)))
#define NNS_V3_MI_FILL_FAST(val, dst, sz)  (((void (*)(u32, void *, s32))FUN_0206557c)((val), (dst), (sz)))

/* ============================================================================
 * MSL_C & CodeWarrior ARM9 Runtime Types
 * ========================================================================== */

typedef struct MslExitState {
    s32 reserved0;                      /* +0x00 */
    void (*exit_hook)(void);            /* +0x04 */
    s32 reserved8;                      /* +0x08 */
    s32 exiting;                        /* +0x0c */
} MslExitState;

typedef struct MslFileModeBits {
    u32 open_mode : 7;                  /* bits 0..6 */
    u32 io_mode : 3;                    /* bits 7..9 */
    u32 orientation : 2;                /* bits 10..11: 0=unset, 1=byte, 2=wide */
    u32 reserved : 20;                  /* bits 12..31 */
} MslFileModeBits;

typedef struct MslFile {
    s32 handle;                         /* +0x00 */
    MslFileModeBits mode;               /* +0x04 */
    u8 state_pad[0x10];                 /* +0x08..+0x17 */
    s32 position;                       /* +0x18 */
    s32 buffer;                         /* +0x1c */
    s32 buffer_size;                    /* +0x20 */
    s32 buffer_ptr;                     /* +0x24 */
    s32 buffer_len;                     /* +0x28 */
    s32 buffer_alignment;               /* +0x2c */
    s32 saved_buffer_len;               /* +0x30 */
    s32 buffer_pos;                     /* +0x34 */
    u8 callback_pad[0x08];              /* +0x38..+0x3f */
    s32 (*write_proc)(s32, s32, s32 *, s32); /* +0x40 */
    s32 close_proc;                     /* +0x44 */
    s32 ref_con;                        /* +0x48 */
} MslFile;                              /* 0x4c bytes */

#define MSL_FILE_STD_COUNT              3
#define MSL_FILE_IS_BINARY(file)        ((((*(u32 *)&(file)->mode) << 19) >> 31) != 0)
#define MSL_FILE_ORIENT_UNSET           0
#define MSL_FILE_ORIENT_BYTE            1
#define MSL_FILE_ORIENT_WIDE            2

typedef struct MslBufferFile {
    u32 words[14];
} MslBufferFile;

#define MSL_BUF_POSITION(f)             ((f)->words[6])
#define MSL_BUF_START(f)                ((f)->words[7])
#define MSL_BUF_SIZE(f)                 ((f)->words[8])
#define MSL_BUF_PTR(f)                  ((f)->words[9])
#define MSL_BUF_LEN(f)                  ((f)->words[10])
#define MSL_BUF_ALIGN(f)                ((f)->words[11])
#define MSL_BUF_POS_SYNC(f)             ((f)->words[13])

typedef struct MslLocaleCharOps {
    s32 reserved;                       /* +0x00 */
    s32 (*encode_mb)(u8 *, u16);        /* +0x04 */
} MslLocaleCharOps;

typedef struct MslLocaleState {
    s32 reserved[2];                    /* +0x00..+0x07 */
    MslLocaleCharOps *char_ops;         /* +0x08 */
} MslLocaleState;

typedef struct MslOutStringCtx {
    char *buffer;                       /* +0x00 */
    u32 max_len;                        /* +0x04 */
    u32 written;                        /* +0x08 */
} MslOutStringCtx;

typedef struct MslInStringCtx {
    const char *cursor;                 /* +0x00 */
    s32 chars_read;                     /* +0x04 */
} MslInStringCtx;

typedef struct MslDecimal {
    u8 sign;                            /* +0x00 */
    u8 pad;                             /* +0x01 */
    s16 exp;                            /* +0x02 */
    u8 length;                          /* +0x04 */
    u8 digits[1];                       /* +0x05.. */
} MslDecimal;

typedef struct MwDestructorNode {
    struct MwDestructorNode *next;      /* +0x00 */
    void (*dtor)(void *, s32);          /* +0x04 */
    void *object;                       /* +0x08 */
} MwDestructorNode;

typedef struct MwGlobalDtorNode {
    struct MwGlobalDtorNode *next;      /* +0x00 */
    void (*cleanup)(void *);            /* +0x04 */
    void *object;                       /* +0x08 */
} MwGlobalDtorNode;

typedef struct MwLocalDtorEntry {
    void *object;                       /* +0x00 */
    u32 reserved;                       /* +0x04 */
    void (*destroy)(void *, s32);       /* +0x08 */
} MwLocalDtorEntry;

typedef void (*MwInitFn)(void);
typedef void (*MwArrayElemFn)(void *);
typedef void (*MwTerminateFn)(void);
typedef s32 (*MslStringWriteFn)(MslOutStringCtx *, const char *, u32);
typedef void (*MslCharReadFn)(void);

/* ============================================================================
 * NitroSystem Foundation (NNS_Fnd) Types & Constants
 * ========================================================================== */

#define NNS_V3_FND_EXP_HEAP_SIG         0x45585048u /* 'EXPH' */
#define NNS_V3_FND_FREE_BLOCK_SIG       0x4652u     /* 'FR' */

typedef struct NnsV3FndLink {
    void *prev;                         /* +0x00 */
    void *next;                         /* +0x04 */
} NnsV3FndLink;

typedef struct NnsV3FndList {
    void *head;                         /* +0x00 */
    void *tail;                         /* +0x04 */
    u16 count;                          /* +0x08 */
    u16 offset;                         /* +0x0a */
} NnsV3FndList;

typedef struct NnsV3FndHeapHead {
    u32 signature;                      /* +0x00 */
    NnsV3FndLink link;                  /* +0x04 */
    NnsV3FndList child_list;            /* +0x0c */
    u32 heap_start;                     /* +0x18 */
    u32 heap_end;                       /* +0x1c */
    u32 opt_flag : 8;                   /* +0x20 bits 0..7 */
    u32 reserved_attr : 24;             /* +0x20 bits 8..31 */
} NnsV3FndHeapHead;                     /* 0x24 bytes */

#define NNS_V3_HEAP_CLEAR_ATTR(h)       (*(u32 *)((char *)(h) + 0x20) = 0)

typedef struct NnsV3FndExpMBlock {
    u32 header_info;                    /* +0x00 */
    u32 block_size;                     /* +0x04 */
    struct NnsV3FndExpMBlock *prev;     /* +0x08 */
    struct NnsV3FndExpMBlock *next;     /* +0x0c */
} NnsV3FndExpMBlock;                    /* 0x10 bytes */

typedef struct NnsV3FndExpHeap {
    NnsV3FndHeapHead head;              /* +0x00..+0x23 */
    NnsV3FndExpMBlock *free_head;       /* +0x24 */
    NnsV3FndExpMBlock *free_tail;       /* +0x28 */
    NnsV3FndExpMBlock *used_head;       /* +0x2c */
    NnsV3FndExpMBlock *used_tail;       /* +0x30 */
    u16 group_id;                       /* +0x34 */
    u16 alloc_mode : 1;                 /* +0x36 bit 0 */
    u16 feature_pad : 15;               /* +0x36 bits 1..15 */
    u32 payload_start;                  /* +0x38 */
} NnsV3FndExpHeap;

#define NNS_V3_EXP_HEAP_CLEAR_OPT(h)    (*(u16 *)((char *)(h) + 0x36) = 0)

/* ============================================================================
 * NitroSystem Sound (NNS_Snd) Types & Constants
 * ========================================================================== */

#define NNS_V3_SND_SEQ_PLAYER_COUNT     16
#define NNS_V3_SND_PLAYER_SLOT_COUNT    32
#define NNS_V3_SND_PLAYER_INIT_VOL      127
#define NNS_V3_SND_PLAYER_HEAP_HDR_SZ   20u

#define NNS_V3_SND_ARC_LOAD_WAVE        4u
#define NNS_V3_SND_ARC_WAVE_SINGLE_FLAG 1u
#define NNS_V3_SND_ARC_ERR_OK           0
#define NNS_V3_SND_ARC_ERR_NO_INFO      5
#define NNS_V3_SND_ARC_ERR_LOAD_FAIL    9
#define NNS_V3_SND_ARC_GROUP_TYPE_SEQ   1
#define NNS_V3_SND_STRM_THREAD_STACK_SZ 1024u

typedef struct NnsV3SndSeqPlayerSlot {
    u8 reserved0[44];                   /* +0x00..+0x2b */
    u8 active_flag;                     /* +0x2c */
    u8 reserved1[15];                   /* +0x2d..+0x3b */
    u8 player_no;                       /* +0x3c */
    u8 reserved2[7];                    /* +0x3d..+0x43 */
} NnsV3SndSeqPlayerSlot;                /* 0x44 (68) bytes */

typedef struct NnsV3SndPlayerSlot {
    NnsV3FndList player_list;           /* +0x00..+0x0b */
    NnsV3FndList heap_list;             /* +0x0c..+0x17 */
    u32 playable_count;                 /* +0x18 */
    u32 allocatable_channels;           /* +0x1c */
    u8 volume;                          /* +0x20 */
    u8 pad[3];                          /* +0x21..+0x23 */
} NnsV3SndPlayerSlot;                   /* 0x24 (36) bytes */

typedef struct NnsV3SndPlayerHeapNode {
    NnsV3FndLink link;                  /* +0x00..+0x07 */
    void *snd_heap;                     /* +0x08 */
    void *player;                       /* +0x0c */
    u32 player_no;                      /* +0x10 */
} NnsV3SndPlayerHeapNode;               /* 0x14 (20) bytes */

typedef struct NnsV3SndStrmChannel {
    s32 buffer_addr;                    /* +0x00 */
    s32 volume;                         /* +0x04 */
} NnsV3SndStrmChannel;

typedef void (*NnsV3SndStrmCallback)(s32, u32, s32 *, u32, s32, s32);

typedef struct NnsV3SndStrm {
    NnsV3FndLink link;                  /* +0x00..+0x07 */
    void (*timer_cb)(void);             /* +0x08 */
    void *timer_arg;                    /* +0x0c */
    u32 timer_pad;                      /* +0x10 */
    void (*alarm_cb)(void);             /* +0x14 */
    void *alarm_arg;                    /* +0x18 */
    u32 alarm_pad[2];                   /* +0x1c..+0x23 */
    s32 active_flag : 1;                /* +0x24 bit 0 */
    s32 start_flag : 1;                 /* +0x24 bit 1 */
    s32 flags_pad : 30;                 /* +0x24 bits 2..31 */
    u32 ch_buf_len;                     /* +0x28 */
    u32 interval;                       /* +0x2c */
    NnsV3SndStrmCallback callback;      /* +0x30 */
    s32 callback_arg;                   /* +0x34 */
    s32 cur_buffer;                     /* +0x38 */
    s32 volume;                         /* +0x3c */
    s32 alarm_no;                       /* +0x40 */
    u32 ch_bit_mask;                    /* +0x44 */
    s32 num_channels;                   /* +0x48 */
    u8 channel_no[16];                  /* +0x4c..+0x5b */
} NnsV3SndStrm;

/* View of NnsV3SndStrm used by NNSi_SndStrmUpdateBuffer (format at +0x20) */
typedef struct NnsV3SndStrmUpdateView {
    s32 pad[8];                         /* +0x00..+0x1f */
    s32 format;                         /* +0x20 */
    s32 flags_raw;                      /* +0x24 */
    u32 ch_buf_len;                     /* +0x28 */
    u32 interval;                       /* +0x2c */
    NnsV3SndStrmCallback callback;      /* +0x30 */
    s32 callback_arg;                   /* +0x34 */
    s32 cur_buffer;                     /* +0x38 */
    s32 volume;                         /* +0x3c */
    s32 alarm_no;                       /* +0x40 */
    s32 ch_bit_mask;                    /* +0x44 */
    s32 num_channels;                   /* +0x48 */
    u8 channel_no[16];                  /* +0x4c..+0x5b */
} NnsV3SndStrmUpdateView;

typedef struct NnsV3SndCaptureWork {
    u32 active_flag;                    /* +0x00 */
    u32 format;                         /* +0x04 */
    u32 pad1[7];                        /* +0x08..+0x23 */
    u32 capture_bit;                    /* +0x24 */
    u32 pad2[5];                        /* +0x28..+0x3b */
    u32 fader[4];                       /* +0x3c..+0x4b */
    u32 fade_out_flag;                  /* +0x4c */
    s32 cur_volume;                     /* +0x50 */
} NnsV3SndCaptureWork;

typedef struct NnsV3FsFileId {
    u32 archive;                        /* +0x00 */
    u32 file_id;                        /* +0x04 */
} NnsV3FsFileId;

typedef struct NnsV3SndArcFatEntry {
    u32 offset;                         /* +0x00 */
    u32 size;                           /* +0x04 */
    void *mem_addr;                     /* +0x08 */
    u32 reserved;                       /* +0x0c */
} NnsV3SndArcFatEntry;                  /* 0x10 bytes */

typedef struct NnsV3SndArcFatBlock {
    u32 magic;                          /* +0x00 */
    u32 size;                           /* +0x04 */
    u32 count;                          /* +0x08 */
    NnsV3SndArcFatEntry entries[1];     /* +0x0c (note: mem_addr at +0x14 = 20) */
} NnsV3SndArcFatBlock;

typedef struct NnsV3SndArc {
    u8 header[0x30];                    /* +0x00..+0x2f */
    u32 file_open;                      /* +0x30 */
    FSFile file;                        /* +0x34..+0x7b */
    NnsV3FsFileId file_id;              /* +0x7c..+0x83 */
    NnsV3SndArcFatBlock *fat;           /* +0x84 */
    void *symbol;                       /* +0x88 */
    void *info;                         /* +0x8c */
    u32 load_block_size;                /* +0x90 */
} NnsV3SndArc;

typedef struct NnsV3SndArcWaveArcInfo {
    u32 file_id : 24;                   /* bits 0..23 */
    u32 flags : 8;                      /* bits 24..31 */
} NnsV3SndArcWaveArcInfo;

typedef struct NnsV3SndArcGroupItem {
    u8 type;                            /* +0x00 */
    u8 load_flag;                       /* +0x01 */
    u16 index;                          /* +0x02 */
    u16 group_tag;                      /* +0x04 */
    u16 pad;                            /* +0x06 */
    u32 reserved;                       /* +0x08 */
} NnsV3SndArcGroupItem;

typedef struct NnsV3SndArcPlayerInfo {
    u8 seq_max;                         /* +0x00 */
    u8 pad;                             /* +0x01 */
    u16 alloc_ch_bit_flag;              /* +0x02 */
    u32 heap_size;                      /* +0x04 */
} NnsV3SndArcPlayerInfo;

typedef struct NnsV3SndArcStrmPlayer {
    u8 strm_core[0x110];                /* +0x000..+0x10f */
    s32 active_flag : 1;                /* +0x110 bit 0 */
    s32 start_flag : 1;                 /* +0x110 bit 1 */
    s32 pause_flag : 1;                 /* +0x110 bit 2 */
    s32 prepare_flag : 1;               /* +0x110 bit 3 */
    s32 flags_rest : 28;                /* +0x110 bits 4..31 */
    u8 pad114[0x0c];                    /* +0x114..+0x11f */
    s32 strm_id;                        /* +0x120 */
    u8 active_byte;                     /* +0x124 */
    u8 pad125[0x07];                    /* +0x125..+0x12b */
    s32 play_id;                        /* +0x12c: stream play/buffer slot */
    void *mem_buf;                      /* +0x130 */
    u8 pad134[0x18];                    /* +0x134..+0x14b */
    struct NnsV3SndArcStrmPlayer **handle; /* +0x14c */
    s32 priority;                       /* +0x150 */
    s32 volume;                         /* +0x154 */
    s32 pan;                            /* +0x158 */
    s32 reserved_15c;                   /* +0x15c */
    u32 reserved_160;                   /* +0x160 */
    u32 open_cb;                        /* +0x164 */
    u32 close_cb;                       /* +0x168 */
    u32 read_cb;                        /* +0x16c */
    void (*cancel_cb)(struct NnsV3SndArcStrmPlayer *); /* +0x170 */
} NnsV3SndArcStrmPlayer;                /* 0x174 bytes */

#define NNS_V3_STRM_PLAYER_FLAG_WORD(p) (*(s32 *)((char *)(p) + 0x110))
#define NNS_V3_STRM_PLAYER_IS_STARTED(p) (((NNS_V3_STRM_PLAYER_FLAG_WORD(p) << 30) >> 31) != 0)
#define NNS_V3_STRM_PLAYER_IS_ACTIVE(p)  (((NNS_V3_STRM_PLAYER_FLAG_WORD(p) << 31) >> 31) != 0)
#define NNS_V3_STRM_CANCEL_FN(sym)       ((void (*)(NnsV3SndArcStrmPlayer *))(sym))

typedef struct NnsV3SndArcStrmThread {
    u8 thread_area[0x4c0];              /* +0x000..+0x4bf: OSThread + stack */
    u32 stack_sentinel;                 /* +0x4c0 */
    u32 queue_head;                     /* +0x4c4 */
    u8 mutex[0x18];                     /* +0x4c8..+0x4df */
    NnsV3FndList command_list;          /* +0x4e0..+0x4eb */
} NnsV3SndArcStrmThread;

typedef struct NnsV3SndArcStrmWork {
    s32 initialized;                    /* +0x00 */
    NnsV3SndArcStrmThread *thread;      /* +0x04 */
} NnsV3SndArcStrmWork;

/* ============================================================================
 * NitroSystem 2D Graphics (NNS_G2d) Types & Constants
 * ========================================================================== */

#define NNS_V3_G2D_BG_MAIN_MAX          3
#define NNS_V3_G2D_VRAM_MAIN_BG_BASE    0x06000000
#define NNS_V3_G2D_VRAM_SUB_BG_BASE     0x06200000
#define NNS_V3_G2D_BGCNT_SCR_BASE_MASK  0x1f00
#define NNS_V3_G2D_BGCNT_SCR_BASE_SHIFT 8
#define NNS_V3_G2D_SCR_BLOCK_SHIFT      11
#define NNS_V3_G2D_DISPCNT_SCR_MASK     0x38000000u
#define NNS_V3_G2D_DISPCNT_SCR_SHIFT    27
#define NNS_V3_G2D_TILE_PIXELS_SHIFT    3
#define NNS_V3_G2D_SCREEN_TILE_SPAN     32
#define NNS_V3_G2D_SCREEN_BLOCK_STRIDE  0x3e0
#define NNS_V3_G2D_SCR_PALETTE_SHIFT    12

#define NNS_V3_G2D_FONT_GLYPH_INVALID   0xffffu
#define NNS_V3_G2D_FONT_CMAP_DIRECT     0
#define NNS_V3_G2D_FONT_CMAP_TABLE      1
#define NNS_V3_G2D_FONT_CMAP_SCAN       2
#define NNS_V3_G2D_SIG_FINF             0x46494e46u /* 'FINF' */
#define NNS_V3_G2D_SIG_CWDH             0x43574448u /* 'CWDH' */
#define NNS_V3_G2D_SIG_CMAP             0x434d4150u /* 'CMAP' */
#define NNS_V3_G2D_SIG_CGLP             0x43474c50u /* 'CGLP' */

#define NNS_V3_G2D_READ_BGCNT(bg)       (*DAT_020ec024[(bg)])
#define NNS_V3_G2D_MAIN_BG_SCR_OFFSET() (((REG_DISPCNT & NNS_V3_G2D_DISPCNT_SCR_MASK) >> NNS_V3_G2D_DISPCNT_SCR_SHIFT) << 16)

typedef struct NnsV3G2dMtx23 {
    fx32 m[6];                          /* _00, _01, _10, _11, _20, _21 */
} NnsV3G2dMtx23;

typedef struct NnsV3G2dRndSurface {
    u8 pad0[0x3c];                      /* +0x00..+0x3b */
    void (*draw_cell_cb)(void *, struct NnsV3G2dRndSurface *, s32, void *); /* +0x3c */
    u32 pad40;                          /* +0x40 */
    void (*draw_mc_cb)(void *, struct NnsV3G2dRndSurface *, s32, s32, void *); /* +0x44 */
} NnsV3G2dRndSurface;

typedef struct NnsV3G2dRndInstance {
    u8 pad0[0x74];                      /* +0x00..+0x73 */
    NnsV3G2dRndSurface *cur_surface;    /* +0x74 */
} NnsV3G2dRndInstance;

typedef struct NnsV3G2dRndState {
    s32 active;                         /* +0x00 */
    s32 is_2d_only;                     /* +0x04 */
    NnsV3G2dRndInstance *renderer;      /* +0x08 */
    s32 mtx_stack_idx;                  /* +0x0c */
} NnsV3G2dRndState;

typedef struct NnsV3G2dRndIdentityMtx {
    fx32 pad[2];                        /* +0x00..+0x07 */
    fx32 m[4];                          /* +0x08..+0x17 */
    fx32 tx;                            /* +0x18 */
    fx32 ty;                            /* +0x1c */
} NnsV3G2dRndIdentityMtx;

typedef struct NnsV3G2dScreenData {
    u16 pixel_width;                    /* +0x00 */
    u16 pixel_height;                   /* +0x02 */
    s32 color_mode;                     /* +0x04 */
    s32 data_size;                      /* +0x08 */
    s32 raw_data;                       /* +0x0c */
} NnsV3G2dScreenData;

typedef u16 (*NnsV3G2dFontReadCharFn)(s32 *);

typedef struct NnsV3G2dFont {
    u16 *info;                          /* +0x00 */
    NnsV3G2dFontReadCharFn read_char_cb;/* +0x04 */
} NnsV3G2dFont;

typedef struct NnsV3G2dCharCanvas {
    u8 *char_base;                      /* +0x00 */
    s32 area_width;                     /* +0x04 */
    s32 area_height;                    /* +0x08 */
    u8 bpp;                             /* +0x0c */
    s32 pitch;                          /* +0x10 */
} NnsV3G2dCharCanvas;

typedef struct NnsV3G2dFontCMapScanEntry {
    u16 code;                           /* +0x00 */
    u16 glyph_index;                    /* +0x02 */
} NnsV3G2dFontCMapScanEntry;

typedef struct NnsV3G2dFontCMap {
    u16 code_begin;                     /* +0x00 */
    u16 code_end;                       /* +0x02 */
    u16 mapping_method;                 /* +0x04 */
    u16 reserved;                       /* +0x06 */
    struct NnsV3G2dFontCMap *next;      /* +0x08 */
    u16 map_info[1];                    /* +0x0c */
} NnsV3G2dFontCMap;

#define NNS_V3_CMAP_SCAN_ENTRIES(cmap)  ((NnsV3G2dFontCMapScanEntry *)((u8 *)(cmap) + 14))
#define NNS_V3_CMAP_SCAN_MID(lo, hi)    ((lo) + (((s32)((u8 *)(hi) - (u8 *)(lo)) / 4) / 2))

typedef struct NnsV3G2dNftrHeader {
    u32 signature;                      /* +0x00 */
    u16 byte_order;                     /* +0x04 */
    u16 version;                        /* +0x06 */
    u32 file_size;                      /* +0x08 */
    u16 header_size;                    /* +0x0c */
    u16 data_blocks;                    /* +0x0e */
} NnsV3G2dNftrHeader;

typedef struct NnsV3G2dNftrBlock {
    u32 kind;                           /* +0x00 */
    u32 size;                           /* +0x04 */
    u32 field08;                        /* +0x08 */
    u32 cwdh_next;                      /* +0x0c */
    u32 cglp_or_cmap_next;              /* +0x10 */
    u32 finf_cwdh;                      /* +0x14 */
    u32 finf_cmap;                      /* +0x18 */
} NnsV3G2dNftrBlock;

#define NNS_V3_NFTR_FIRST_BLOCK(hdr)    ((NnsV3G2dNftrBlock *)((u8 *)(hdr) + (hdr)->header_size))
#define NNS_V3_NFTR_NEXT_BLOCK(blk)     ((NnsV3G2dNftrBlock *)((u8 *)(blk) + (blk)->size))

static inline u32 NNS_V3_G2dMakeFillColor(s32 bpp, s32 color)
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

static inline u16 *NNS_V3_G2dScreenTilePtr(u16 *base, s32 x, s32 y, s32 w, s32 h)
{
    s32 bx = x / 32;
    s32 by = y / 32;
    s32 rx = x % 32;
    s32 ry = y % 32;
    s32 w32 = w / 32;
    s32 h32 = h / 32;
    s32 ew = (bx == w32) ? (w % 32) : 32;
    s32 eh = (by == h32) ? (h % 32) : 32;
    return &base[(by * (w << 5)) + (bx * (eh << 5)) + (ew * ry) + rx];
}

/* ============================================================================
 * NitroSystem 3D Graphics (NNS_G3d) Types, Constants, & Resource Helpers
 * ========================================================================== */

#define NNS_V3_G3D_RENDEROBJ_HINT_DIRTY 0x10
#define NNS_V3_G3D_SBC_FLAG_SKIP        0x40u
#define NNS_V3_G3D_SBC_FLAG_OPT_SKIP    0x100u
#define NNS_V3_G3D_SBC_SHP_CMD_LEN      9
#define NNS_V3_G3D_SBC_CB_BEFORE        1
#define NNS_V3_G3D_SBC_CB_AFTER         3
#define NNS_V3_G3D_GE_DMA_MIN_BYTES     0x100u
#define NNS_V3_G3D_MAT_DIFF_MASK        0x7fffu
#define NNS_V3_G3D_MAT_ALPHA_MASK       0x3f000000u
#define NNS_V3_G3D_MAT_ALPHA_SHIFT      24
#define NNS_V3_G3D_MAT_POLYID_MASK      0x001f0000u
#define NNS_V3_G3D_MAT_POLYID_SHIFT     16
#define NNS_V3_G3D_MAT_FOG_BIT          0x8000u
#define NNS_V3_G3D_ANM_MAP_EXIST_BIT    0x100u
#define NNS_V3_G3D_JNT_FLAG_TRANS_ZERO  4u
#define NNS_V3_G3D_TEXPAT_NO_PLTT       0xffu
#define NNS_V3_G3D_TEX_PLTT_ADDR_MASK   0x1fffffffu

typedef struct NnsV3G3dResDict {
    u8 revision;                        /* +0x00 */
    u8 num_entry;                       /* +0x01 */
    u16 size_unit;                      /* +0x02 */
    u16 ofs_entry;                      /* +0x04 */
    u16 ofs_data;                       /* +0x06 */
} NnsV3G3dResDict;

typedef struct NnsV3G3dRenderObj {
    s32 flag;                           /* +0x00 */
    void *res_mdl;                      /* +0x04 */
    void *anm_mat;                      /* +0x08 */
    void *func_blend_mat;               /* +0x0c */
    void *anm_jnt;                      /* +0x10 */
    void *func_blend_jnt;               /* +0x14 */
    void *anm_vis;                      /* +0x18 */
    void *func_blend_vis;               /* +0x1c */
    u8 pad20[0x1c];                     /* +0x20..+0x3b */
    u32 hint_mat_anm_exist;             /* +0x3c */
    u32 hint_jnt_anm_exist;             /* +0x40 */
    u32 hint_vis_anm_exist;             /* +0x44 */
} NnsV3G3dRenderObj;

typedef struct NnsV3G3dRS {
    u8 *cmd;                            /* +0x00 */
    u32 render_obj;                     /* +0x04 */
    u32 flag;                           /* +0x08 */
    u8 pad0c[0x28];                     /* +0x0c..+0x33 */
    void (*cb_vec)(struct NnsV3G3dRS *);/* +0x34 */
    u8 pad38[0x5e];                     /* +0x38..+0x95 */
    u8 cb_timing;                       /* +0x96 */
    u8 pad97[0x31];                     /* +0x97..+0xc7 */
    u8 *node_info_dict;                 /* +0xc8 */
} NnsV3G3dRS;

typedef struct NnsV3G3dGeState {
    s32 reserved0;                      /* +0x00 */
    s32 dma_active;                     /* +0x04 */
    s32 use_fast_dma;                   /* +0x08 */
} NnsV3G3dGeState;

typedef struct NnsV3G3dResTex {
    u8 pad0[0x2c];                      /* +0x00..+0x2b */
    u32 pltt_vram_key_lo : 16;          /* +0x2c bits 0..15 */
    u32 pltt_vram_key_hi : 16;          /* +0x2c bits 16..31 */
    u8 pad30[4];                        /* +0x30..+0x33 */
    u16 ofs_pltt_dict;                  /* +0x34 */
} NnsV3G3dResTex;

#define NNS_V3_G3D_TEX_PLTT_BASE(tex)   ((u16)((*(u32 *)((char *)(tex) + 0x2c)) & 0xffffu))

typedef struct NnsV3G3dAnmObj {
    fx32 frame;                         /* +0x00 */
    fx32 ratio;                         /* +0x04 */
    void *res_anm;                      /* +0x08 */
    u32 func_anm;                       /* +0x0c */
    void *next;                         /* +0x10 */
    void *res_tex;                      /* +0x14 */
    u8 priority;                        /* +0x18 */
    u8 num_map_data;                    /* +0x19 */
    u16 map_data[1];                    /* +0x1a.. */
} NnsV3G3dAnmObj;

typedef struct NnsV3G3dMatResWord {
    u32 size;                           /* +0x00 */
    u32 diff_amb;                       /* +0x04 */
    u32 spec_emi;                       /* +0x08 */
    u32 poly_attr;                      /* +0x0c */
} NnsV3G3dMatResWord;

typedef struct NnsV3G3dJntAnmResult {
    u32 flag;                           /* +0x00 */
    u8 pad04[0x48];                     /* +0x04..+0x4b */
    VecFx32 trans;                      /* +0x4c..+0x57 */
} NnsV3G3dJntAnmResult;

typedef struct NnsV3G3dNodeData {
    u16 flag;                           /* +0x00 */
    u16 rot00;                          /* +0x02 */
    VecFx32 trans;                      /* +0x04..+0x0f */
} NnsV3G3dNodeData;

typedef struct NnsV3G3dResFileHeader {
    u32 signature;                      /* +0x00 */
    u16 byte_order;                     /* +0x04 */
    u16 version;                        /* +0x06 */
    u32 file_size;                      /* +0x08 */
    u16 header_size;                    /* +0x0c */
    u16 data_blocks;                    /* +0x0e */
} NnsV3G3dResFileHeader;

typedef struct NnsV3G3dResTexPatAnm {
    u8 header_pad[6];                   /* +0x00..+0x05 */
    u16 num_entries;                    /* +0x06 */
    u8 body_pad[12];                    /* +0x08..+0x13 */
    u16 entry_offsets[1];               /* +0x14 */
} NnsV3G3dResTexPatAnm;

typedef struct NnsV3G3dResMdlHeader {
    u8 pad0[0x17];                      /* +0x00..+0x16 */
    u8 num_mat;                         /* +0x17 */
} NnsV3G3dResMdlHeader;

#define NNS_V3_G3D_FIRST_BLOCK(file)    ((const u8 *)(file) + *(const u32 *)((const u8 *)(file) + (file)->header_size))
#define NNS_V3_G3D_BLOCK_DICT(blk)      ((const NnsV3G3dResDict *)((blk) + 8))
#define NNS_V3_G3D_TEXPAT_WORD(anm, of) (*(u32 *)((u8 *)(anm) + (of)))
#define NNS_V3_G3D_MAT_WORD(mdl)        ((NnsV3G3dMatResWord *)(mdl))
#define NNS_V3_G3D_MAT_TEX_DICT(base)   ((base) + *(u16 *)(base))
#define NNS_V3_G3D_MAT_PLTT_DICT(base)  ((base) + *(u16 *)((base) + 2))
#define NNS_V3_G3D_DICT_COUNT_VOL(dict) (*(volatile u8 *)((dict) + 1))
#define NNS_V3_G3D_READ_U32_LE(p)       ((u32)((p)[0] | ((p)[1] << 8) | ((p)[2] << 16) | ((p)[3] << 24)))
#define NNS_V3_G3D_RS_NODE_IDX(rs)      ((*(u8 **)(rs))[1])
#define NNS_V3_G3D_NODE_DATA(p)         ((NnsV3G3dNodeData *)(p))

static inline u8 *NNS_V3_G3dGetMatSet(u8 *res_mdl)
{
    if (res_mdl && *(u32 *)(res_mdl + 8) != 0)
        return res_mdl + *(u32 *)(res_mdl + 8);
    return 0;
}

static inline void *NNS_V3_G3dGetDictDataRaw(u8 *dict, u32 idx)
{
    if (dict != 0 && idx < dict[1]) {
        u16 off = *(u16 *)(dict + 6);
        u16 stride = *(u16 *)(dict + off);
        return dict + off + 4 + stride * idx;
    }
    return 0;
}

static inline void *NNS_V3_G3dGetResDictData(const NnsV3G3dResDict *dict, u32 idx)
{
    if (dict && idx < dict->num_entry) {
        const u8 *base = (const u8 *)dict + dict->ofs_data;
        u16 size_unit = *(const u16 *)base;
        return (void *)(base + 4 + size_unit * idx);
    }
    return 0;
}

static inline u8 *NNS_V3_G3dGetMatByIdx(u8 *mat_set, u32 idx)
{
    if (mat_set != 0) {
        u32 *entry = (u32 *)NNS_V3_G3dGetDictDataRaw(mat_set + 4, idx);
        if (entry != 0)
            return mat_set + *entry;
    }
    return 0;
}

static inline u8 *NNS_V3_G3dGetNodeDataByIdx(u8 *dict, u32 idx)
{
    if (dict != 0) {
        u32 *entry = (u32 *)NNS_V3_G3dGetDictDataRaw(dict, idx);
        if (entry != 0)
            return dict + *entry;
    }
    return 0;
}

/* ============================================================================
 * Global Symbol Bridges & Extern Declarations
 * ========================================================================== */

/* MSL_C / CodeWarrior globals */
#define g_MslStdFiles                   DAT_020f6100
#define g_MslStderrFile                 D_020f61e4
#define g_MslNanF32Bits                 DAT_020f6220
#define g_MslLocaleState                DAT_020f6280
#define g_MslRandSeed                   DAT_020f6488
#define g_MslToLowerTable               DAT_020eb958
#define g_MslExitState                  D_02101880
#define g_MslErrno                      DAT_02101db0
#define g_MwStaticInitTable             UNK_020f6058
#define g_MwTerminateHandler            DAT_020f65c8
#define g_MwGlobalDtorChain             DAT_02101dd0

extern MslFile DAT_020f6100[];
extern s32 D_020f61e4;
extern const u32 DAT_020f6220[];
extern MslLocaleState DAT_020f6280;
extern u32 DAT_020f6488[];
extern const u8 DAT_020eb958[];
extern MslExitState D_02101880;
extern s32 DAT_02101db0;
extern MwInitFn UNK_020f6058[];
extern MwTerminateFn DAT_020f65c8;
extern MwDestructorNode *DAT_02101dd0;

/* NitroSystem globals */
#define g_NnsSndPlayerHeapFreeCb        DAT_0200df5c
#define g_NnsSndStrmFsOpenCb            DAT_02011728
#define g_NnsSndStrmFsCloseCb           DAT_0201179c
#define g_NnsSndStrmFsReadCb            DAT_020117ac
#define g_NnsSndStrmFsCancelCb          DAT_020117e4
#define g_NnsSndStrmMemOpenCb           DAT_020117f4
#define g_NnsSndStrmMemCloseCb          DAT_0201181c
#define g_NnsSndStrmMemReadCb           DAT_02011820
#define g_NnsSndStrmMemCancelCb         DAT_0201183c
#define g_NnsSndSeqPlayerFreeList       DAT_02101e30
#define g_NnsSndSeqPlayerPrioList       DAT_02101e3c
#define g_NnsSndSeqPlayerPool           DAT_02101e48
#define g_NnsSndPlayerSlots             DAT_02102288
#define g_NnsSndStrmListInited          DAT_02102708
#define g_NnsSndStrmList                DAT_0210270c
#define g_NnsSndStrmBufPtrs             DAT_02102718
#define g_NnsSndStrmChannels            DAT_02102758
#define g_NnsSndCaptureWork             DAT_02102820
#define g_NnsSndArcCurrent              DAT_02102874
#define g_NnsSndArcStrmWork             DAT_021028b4
#define g_NnsSndArcStrmMutex            DAT_02103148
#define g_NnsSndArcStrmPlayers          DAT_0210316c
#define g_NnsFndRootListInited          DAT_0210373c
#define g_NnsFndRootList                DAT_02103740
#define g_NnsG2dBgCntRegs               DAT_020ec024
#define g_NnsG2dRndIdentityMtx          DAT_020f66d4
#define g_NnsG2dRndState                DAT_02104754
#define g_NnsG2dRndZStack               DAT_02104764
#define g_NnsG2dRndMtxStack2D           DAT_021048e4
#define g_NnsG2dRndMtxStack3D           DAT_02104be4
#define g_NnsG3dAnmTexPatFunc           DAT_020f6700
#define g_NnsG3dGeDmaChannel            DAT_020f96e4
#define g_NnsG3dCurRS                   DAT_02105980
#define g_NnsG3dGeState                 DAT_02107004
#define g_NnsG3dGeDmaBusy               DAT_02107008

extern u8 DAT_0200df5c[];
extern u8 DAT_02011728[];
extern u8 DAT_0201179c[];
extern u8 DAT_020117ac[];
extern u8 DAT_020117e4[];
extern u8 DAT_020117f4[];
extern u8 DAT_0201181c[];
extern u8 DAT_02011820[];
extern u8 DAT_0201183c[];
extern NnsV3FndList DAT_02101e30;
extern NnsV3FndList DAT_02101e3c;
extern NnsV3SndSeqPlayerSlot DAT_02101e48[];
extern NnsV3SndPlayerSlot DAT_02102288[];
extern u32 DAT_02102708;
extern NnsV3FndList DAT_0210270c;
extern s32 DAT_02102718[];
extern NnsV3SndStrmChannel DAT_02102758[];
extern NnsV3SndCaptureWork DAT_02102820;
extern NnsV3SndArc *DAT_02102874;
extern NnsV3SndArcStrmWork DAT_021028b4;
extern s32 DAT_02103148;
extern NnsV3SndArcStrmPlayer DAT_0210316c[];
extern u32 DAT_0210373c;
extern NnsV3FndList DAT_02103740;
extern volatile u16 * const DAT_020ec024[];
extern NnsV3G2dRndIdentityMtx DAT_020f66d4;
extern NnsV3G2dRndState DAT_02104754;
extern fx32 DAT_02104764[];
extern NnsV3G2dMtx23 DAT_021048e4[];
extern NnsV3G2dMtx23 DAT_02104be4[];
extern u32 DAT_020f6700;
extern s32 DAT_020f96e4;
extern NnsV3G3dRS *DAT_02105980;
extern s32 DAT_02107004[];
extern s32 DAT_02107008;

/* ============================================================================
 * Function Symbol Bridges & Prototypes
 * ========================================================================== */

/* MSL_C / CodeWarrior ARM9 runtime (0x02000b98..0x0200c92c) */
#define MSL_NoOpHook0                   FUN_02000b98
#define MSL_NoOpHook1                   FUN_02000b9c
#define MSL_Abort                       FUN_02000cac
#define MSL_Exit                        FUN_02000cd0
#define MSL_ExitProcess                 FUN_02000d1c
#define MSL_GetNaNDouble                FUN_02000e44
#define MSL_FlushAllStreams             FUN_02000e5c
#define MSL_Abs                         FUN_02000ec4
#define MSL_LAbs                        FUN_02000ed0
#define MSL_AssertionFailed             FUN_02000edc
#define MSL_FileWritePrepareStub        FUN_02000f18
#define MSL_PrepFileBuffer              FUN_02000f1c
#define MSL_FlushFileBuffer             FUN_02000f4c
#define MSL_FWrite                      FUN_02000fd4
#define MSL_FFlush                      FUN_02001284
#define MSL_StrNICmp                    FUN_0200136c
#define MSL_StoreSingleByte             FUN_0200142c
#define MSL_WideCharToMultiByte         FUN_02001440
#define MSL_WideStrToMultiByte          FUN_0200145c
#define MSL_MemCopy                     FUN_020014d4
#define MSL_MemMove                     FUN_020014f4
#define MSL_MemSet                      FUN_02001540
#define MSL_MemChr                      FUN_02001554
#define MSL_MemRChr                     FUN_02001580
#define MSL_MemCmp                      FUN_020015ac
#define MSL_FillMem                     FUN_020015ec
#define MSL_PFormatter                  FUN_02002ed8
#define MSL_StreamWrite                 FUN_020036fc
#define MSL_StringBufWrite              FUN_02003728
#define MSL_FPrintF                     FUN_0200376c
#define MSL_VSnPrintf                   FUN_02003884
#define MSL_Rand                        FUN_02003a78
#define MSL_SRand                       FUN_02003aac
#define MSL_ReadStringChar              FUN_02003abc
#define MSL_RaiseSignal                 FUN_02003b40
#define MSL_StrLen                      FUN_02003c70
#define MSL_StrCat                      FUN_02003da4
#define MSL_StrNCat                     FUN_02003dd4
#define MSL_StrChr                      FUN_02003f6c
#define MSL_StrStr                      FUN_02003fa8
#define MSL_StrToLDoubleCore            FUN_02004014
#define MSL_StrToDouble                 FUN_02005260
#define MSL_AsciiToDouble               FUN_02005340
#define MSL_StrToULongCore              FUN_02005350
#define MSL_StrToULong                  FUN_02005738
#define MSL_StrToLong                   FUN_020057d0
#define MSL_AsciiToInt                  FUN_02005898
#define MSL_FileSetOrientation          FUN_020058ac
#define MSL_WideStrLen                  FUN_02005920
#define MSL_PowCore                     FUN_0200593c
#define MSL_CopySign                    FUN_02006ac4
#define MSL_FAbs                        FUN_02006aec
#define MSL_FrExp                       FUN_02006b0c
#define MSL_LdExp                       FUN_02006bc8
#define MSL_Pow                         FUN_02006e14
#define MSL_DecCompareHalf              FUN_02006e20
#define MSL_DecIncrementDigit           FUN_02006e8c
#define MSL_DecRoundToLength            FUN_02006edc
#define MSL_UInt64ToDec                 FUN_02006f1c
#define MSL_DecEquals                   FUN_0200758c
#define MSL_PopCount64                  FUN_0200823c
#define MSL_DoubleSignBit               FUN_020082d0
#define MSL_DoubleClassify              FUN_020082e4
#define MSL_ScaleByPow2                 FUN_02008354
#define MSL_StrICmp                     FUN_02008380
#define MSL_StrNICmpVeneer              FUN_020083e8
#define MSL_StrICmpVeneer               FUN_020083f4
#define MSL_FloatBitsToDoubleBits       FUN_02009bcc
#define MSL_ConsoleNoOp                 FUN_0200acec
#define MSL_ConsolePutChar              FUN_0200acf0
#define MSL_ConsoleGetChar              FUN_0200ad04
#define MSL_RuntimeSubInit              FUN_0200ad18
#define MSL_ConsoleReadLine             FUN_0200ad28
#define MSL_ConsoleWriteBuf             FUN_0200ad78
#define MW_DestroyLocalEntry            FUN_0200c1e8
#define MW_CallStaticInitializers       FUN_0200c210
#define MW_DestroyGlobalChain           FUN_0200c23c
#define MW_DestroyArrayRange            FUN_0200c280
#define MW_ConstructNewArray            FUN_0200c2dc
#define MW_ConstructArray               FUN_0200c394
#define MW_DestroyArray                 FUN_0200c444
#define MW_DestroyArrayTerminate        FUN_0200c4d4
#define MW_DefaultTerminateHandler      FUN_0200c564
#define MW_Terminate                    FUN_0200c57c
#define MW_RegisterGlobalDestructor     FUN_0200c594
#define MW_RuntimeInitVeneer            FUN_0200c92c
#define MW_OperatorNewArray             FUN_020ba8a0
#define MW_OperatorDeleteArray          FUN_020ba8b4

extern void FUN_02000b98(void);
extern void FUN_02000b9c(void);
extern void FUN_02000cac(void);
extern void FUN_02000cd0(s32 status);
extern void FUN_02000d1c(s32 status);
extern u64 FUN_02000e44(void);
extern s32 FUN_02000e5c(void);
extern s32 FUN_02000ec4(s32 x);
extern s32 FUN_02000ed0(s32 x);
extern void FUN_02000edc(s32 a, s32 b, s32 c, s32 d);
extern void FUN_02000f18(void);
extern void FUN_02000f1c(MslBufferFile *file);
extern s32 FUN_02000f4c(MslFile *file, s32 *bytes_flushed);
extern u32 FUN_02000fd4(const void *buf, u32 elem_size, u32 count, void *stream);
extern s32 FUN_02001284(MslFile *file);
extern s32 FUN_0200136c(const char *a, const char *b, s32 count);
extern s32 FUN_0200142c(u8 *dst, u32 value);
extern s32 FUN_02001440(u8 *dst, u16 wc);
extern u32 FUN_0200145c(u8 *dst, u16 *src, u32 max_len);
extern void *FUN_020014d4(void *dst, const void *src, u32 count);
extern void *FUN_020014f4(void *dst, const void *src, u32 length);
extern void *FUN_02001540(void *dest, s32 value, u32 count);
extern void *FUN_02001554(const u8 *buf, u32 value, u32 count);
extern void *FUN_02001580(const u8 *buf, u32 value, u32 count);
extern s32 FUN_020015ac(const u8 *a, const u8 *b, u32 count);
extern void FUN_020015ec(void *dest, s32 value, u32 count);
extern u32 FUN_02002ed8(MslStringWriteFn writer, MslOutStringCtx *ctx, const char *fmt, MslVaList args);
extern void *FUN_020036fc(void *stream, const void *buf, u32 count);
extern s32 FUN_02003728(MslOutStringCtx *ctx, const char *src, u32 count);
extern void FUN_0200376c(void *stream, s32 a, s32 b, s32 c, s32 d);
extern u32 FUN_02003884(char *dst, u32 size, const char *fmt, MslVaList args);
extern u32 FUN_02003a78(void);
extern void FUN_02003aac(s32 seed);
extern void FUN_02003abc(void);
extern void FUN_02003b40(s32 sig);
extern u32 FUN_02003c70(const s8 *str);
extern s8 *FUN_02003da4(s8 *dst, const s8 *src);
extern s8 *FUN_02003dd4(s8 *dst, const s8 *src, u32 count);
extern s8 *FUN_02003f6c(const s8 *str, s32 ch);
extern u8 *FUN_02003fa8(const u8 *text, const u8 *pattern);
extern double FUN_02004014(s32 max_width, MslCharReadFn reader, MslInStringCtx *ctx, s32 *chars_read, s32 *overflow);
extern double FUN_02005260(const char *str, const char **endptr);
extern double FUN_02005340(const char *str);
extern unsigned long FUN_02005350(s32 base, u32 max_width, MslCharReadFn reader, MslInStringCtx *ctx, s32 *chars_read, s32 *neg, s32 *overflow);
extern unsigned long FUN_02005738(const char *str, char **endptr, s32 base);
extern s32 FUN_020057d0(const char *str, char **endptr, s32 base);
extern s32 FUN_02005898(const char *str);
extern s32 FUN_020058ac(MslFile *file, s32 mode);
extern s32 FUN_02005920(u16 *str);
extern double FUN_0200593c(double base, double exp);
extern double FUN_02006ac4(double value, double sign);
extern double FUN_02006aec(double value);
extern double FUN_02006b0c(double value, s32 *exp_out);
extern double FUN_02006bc8(double value, s32 exp);
extern double FUN_02006e14(double base, double exp);
extern s32 FUN_02006e20(MslDecimal *dec, s32 pos);
extern void FUN_02006e8c(MslDecimal *dec, s32 count);
extern void FUN_02006edc(MslDecimal *dec, s32 count);
extern void FUN_02006f1c(MslDecimal *dec, u64 value);
extern s32 FUN_0200758c(MslDecimal *lhs, MslDecimal *rhs);
extern u32 FUN_0200823c(u64 value);
extern u32 FUN_020082d0(double value, ...);
extern s32 FUN_020082e4(double value, ...);
extern double FUN_02008354(double value, s32 exp_delta);
extern s32 FUN_02008380(const char *lhs, const char *rhs);
extern s32 FUN_020083e8(const char *lhs, const char *rhs, s32 count);
extern s32 FUN_020083f4(const char *lhs, const char *rhs);
extern u64 FUN_02009bcc(u32 f32_bits);
extern void FUN_0200acec(void);
extern void FUN_0200acf0(char *ch_ptr);
extern char FUN_0200ad04(void);
extern void FUN_0200ad18(void);
extern s32 FUN_0200ad28(u32 handle, char *buf, u32 *count_ptr);
extern s32 FUN_0200ad78(s32 handle, char *buf, u32 *len_ptr);
extern void FUN_0200c1e8(MwLocalDtorEntry *entry);
extern void FUN_0200c210(void);
extern void FUN_0200c23c(void);
extern void FUN_0200c280(void *ptr, void *end, u32 size, MwArrayElemFn dtor);
extern void *FUN_0200c2dc(u32 count, u32 size, u32 pad, MwArrayElemFn ctor, MwArrayElemFn dtor);
extern void FUN_0200c394(void *ptr, u32 count, u32 size, MwArrayElemFn ctor, MwArrayElemFn dtor);
extern void FUN_0200c444(void *ptr, u32 count, u32 size, MwArrayElemFn dtor);
extern void FUN_0200c4d4(void *ptr, u32 count, u32 size, MwArrayElemFn dtor);
extern void FUN_0200c564(void);
extern void FUN_0200c57c(void);
extern void *FUN_0200c594(void *object, void (*cleanup)(void *, s32), MwDestructorNode *node);
extern void FUN_0200c92c(void);
extern void *FUN_020ba8a0(u32 size);
extern void FUN_020ba8b4(void *ptr);

/* Wrapper for FUN_02000f18 when called with 2 args by FUN_02000f4c */
#define MSL_CALL_FILE_PREP_STUB(buf, len_ptr) (((void (*)(s32, s32 *))FUN_02000f18)((buf), (len_ptr)))

/* ASCII tolower inline used by MSL_StrICmp / MSL_StrNICmp */
static inline s32 MSL_ToLowerAscii(s32 ch)
{
    return (ch < 0 || ch >= 0x80) ? ch : (s32)g_MslToLowerTable[ch];
}

/* NitroSystem Sound (NNS_Snd) bridges & prototypes */
#define NNS_SndPlayerSetPlayableSeqCount FUN_0200d680
#define NNS_SndPlayerSetAllocatableChannel FUN_0200d6a0
#define NNS_SndPlayerCreateHeap         FUN_0200d6b8
#define NNSi_SndPlayerInit              FUN_0200d978
#define NNS_SndStrmInit                 FUN_0200e00c
#define NNS_SndStrmFreeChannel          FUN_0200e0e4
#define NNS_SndStrmStop                 FUN_0200e3b8
#define NNSi_SndStrmShutdown            FUN_0200e42c
#define NNSi_SndStrmUpdateBuffer        FUN_0200e46c
#define NNSi_SndStrmOnTimer             FUN_0200e51c
#define NNSi_SndStrmOnAlarm             FUN_0200e568
#define NNSi_SndCaptureMain             FUN_0200e5f8
#define NNS_SndCaptureStopEffect        FUN_0200e678
#define NNS_SndArcInit                  FUN_0200e834
#define NNSi_SndArcInitOnMemory         FUN_0200e8c4
#define NNS_SndArcGetCurrent            FUN_0200eb78
#define NNS_SndArcGetWaveArcInfo        FUN_0200ecb4
#define NNS_SndArcGetPlayerInfo         FUN_0200ed7c
#define NNS_SndArcGetFileAddress        FUN_0200efe0
#define NNS_SndArcSetFileAddress        FUN_0200f008
#define NNS_SndHeapCreate               FUN_0200f048
#define NNS_SndHeapAlloc                FUN_0200f18c
#define NNSi_SndArcLoadWaveArc          FUN_0200f758
#define NNSi_SndArcLoadFile             FUN_0200f7e4
#define NNS_SndArcLoadSeq               FUN_0200f884
#define NNS_SndArcLoadSeqArc            FUN_0200f8f0
#define NNS_SndArcLoadBank              FUN_0200f95c
#define NNS_SndArcLoadWaveArc           FUN_0200f9c8
#define NNSi_SndArcLoadWaveArcSingle    FUN_0200fa34
#define NNSi_SndArcDisposeSeq           FUN_0200fb94
#define NNSi_SndArcDisposeBank          FUN_0200fbbc
#define NNSi_SndArcDisposeWaveArc       FUN_0200fbec
#define NNSi_SndArcLoadGroupEntry       FUN_0200fc84
#define NNS_SndArcLoadGroup             FUN_0200fd4c
#define NNS_SndArcPlayerSetup           FUN_0200fe0c
#define NNS_SndArcStrmStopByHandle      FUN_020103dc
#define NNSi_SndArcStrmAllocPlayer      FUN_02010504
#define NNSi_SndArcStrmStopPlayer       FUN_02010884
#define NNSi_SndArcStrmReleasePlayer    FUN_0201091c
#define NNS_SndArcStrmCreateThread      FUN_020109dc
#define NNSi_SndArcStrmOnEnd            FUN_02010b68
#define NNSi_SndArcStrmSetupCallbacks   FUN_020116a8
#define NNSi_SndArcStrmThreadMain       FUN_02011840
#define NNSi_SndFaderGet                FUN_02011910
#define NNSi_SndFaderUpdate             FUN_02011944
#define NNSi_SndFaderIsFinished         FUN_0201195c
#define NNS_SndStrmStopAsync            FUN_0200e300

extern void FUN_0200d680(s32 player_no, u8 playable_count);
extern void FUN_0200d6a0(s32 player_no, u16 alloc_ch_mask);
extern s32 FUN_0200d6b8(s32 player_no, void *heap, u32 size);
extern u32 FUN_0200d978(void);
extern void FUN_0200e00c(NnsV3SndStrm *strm);
extern void FUN_0200e0e4(void *strm);
extern void FUN_0200e300(void *strm);
extern void FUN_0200e3b8(NnsV3SndStrm *strm);
extern void FUN_0200e42c(void *strm);
extern void FUN_0200e46c(NnsV3SndStrmUpdateView *strm, s32 status);
extern void FUN_0200e51c(void);
extern void FUN_0200e568(void);
extern void FUN_0200e5f8(void);
extern void FUN_0200e678(void);
extern u32 FUN_0200e834(NnsV3SndArc *arc, const char *path, void *heap, u32 load_flag);
extern u32 FUN_0200e8c4(void *arc, void *heap, u32 load_flag);
extern void *FUN_0200eb78(void);
extern NnsV3SndArcWaveArcInfo *FUN_0200ecb4(u32 wave_arc_no);
extern NnsV3SndArcPlayerInfo *FUN_0200ed7c(s32 player_no);
extern void *FUN_0200efe0(u32 file_id);
extern void *FUN_0200f008(u32 file_id, void *addr);
extern void *FUN_0200f048(void *start_addr, u32 size);
extern void *FUN_0200f18c(void *heap, u32 size, void *dispose_cb, void *data1, u32 data2);
extern s32 FUN_0200f758(u32 wave_arc_no, u32 load_flag, void *heap, u32 set_addr, void **out_addr);
extern void *FUN_0200f7e4(u32 file_id, void (*dispose_cb)(void), void *data1, u32 data2, void *heap);
extern void *FUN_0200f884(u32 file_id, void *heap, u32 set_addr);
extern void *FUN_0200f8f0(u32 file_id, void *heap, u32 set_addr);
extern void *FUN_0200f95c(u32 file_id, void *heap, u32 set_addr);
extern void *FUN_0200f9c8(u32 file_id, void *heap, u32 set_addr);
extern void *FUN_0200fa34(u32 file_id, void *heap, u32 set_addr);
extern void FUN_0200fb94(void);
extern void FUN_0200fbbc(void);
extern void FUN_0200fbec(void);
extern s32 FUN_0200fc84(void *heap, u16 item_index, void *arc_ctx, void *arg);
extern s32 FUN_0200fd4c(void *heap, void *iter, s32 group_tag, void *arc_ctx, void *arg);
extern s32 FUN_0200fe0c(void *heap);
extern void FUN_020103dc(NnsV3SndArcStrmPlayer **handle);
extern NnsV3SndArcStrmPlayer *FUN_02010504(NnsV3SndArcStrmPlayer **handle, s32 player_no, s32 prio);
extern void FUN_02010884(NnsV3SndArcStrmPlayer *player);
extern void FUN_0201091c(void *player);
extern void FUN_020109dc(NnsV3SndArcStrmThread *thread_obj, u32 priority);
extern void FUN_02010b68(s32 play_id, s32 status, NnsV3SndArcStrmPlayer *player);
extern void FUN_020116a8(NnsV3SndArcStrmPlayer *player, u32 file_id);
extern void FUN_02011840(void);
extern s32 FUN_02011910(void *fader);
extern void FUN_02011944(void *fader);
extern s32 FUN_0201195c(void *fader);

/* NitroSDK OS/FS/SND/MI helpers referenced by NNS_Snd / NNS_G3d */
#define FS_ConvertPathToFileID          FUN_02059ebc
#define MI_SendGXCommandAsync           FUN_020651cc
#define MI_SendGXCommandAsyncFast       FUN_020653d0
#define OS_CreateThread                 FUN_020666f8
#define OS_WakeupThreadDirect           FUN_02066a94
#define OS_InitMutex                    FUN_02067184
#define OS_LockMutex                    FUN_0206719c
#define OS_UnlockMutex                  FUN_02067220
#define SND_StopTimer                   FUN_02069678
#define SND_SetCaptureVolume            FUN_0206975c
#define SND_FlushCommand                FUN_02069c30
#define SND_WaitForCommandProc          FUN_02069dec
#define SND_GetCurrentCommandTag        FUN_02069e58
#define NNSi_SndArcGroupIterInit        FUN_0206a4d0
#define NNSi_SndArcGroupIterNext        FUN_0206a4f0
#define OS_CancelAlarm                  FUN_0206bee8
#define OS_CancelAlarmSecondary         FUN_0206bf00

extern u32 FUN_02059ebc(NnsV3FsFileId *out_id, const char *path);
extern u32 FUN_02059f44(FSFile *file, NnsV3FsFileId file_id);
extern void FUN_020651cc(s32 dma_no, u32 *src, u32 size, void (*cb)(void), s32 *arg);
extern void FUN_020653d0(s32 dma_no, u32 *src, u32 size, void (*cb)(void), s32 *arg);
extern u32 FUN_020666f8(void *thread, void (*entry)(void), void *arg, void *stack_top, u32 stack_size, u32 prio);
extern void FUN_02066a94(void *thread);
extern u32 FUN_02067184(void *mutex);
extern void FUN_0206719c(void *mutex);
extern void FUN_02067220(void *mutex);
extern void FUN_02069678(u32 ch_mask, s32 cap_mask, s32 alarm_mask, s32 flags);
extern void FUN_0206975c(u32 cap_bit, s32 volume, s32 frames);
extern void FUN_02069c30(s32 flags);
extern void FUN_02069dec(u32 tag);
extern u32 FUN_02069e58(void);
extern NnsV3FsFileId FUN_0206a4d0(void);
extern s32 FUN_0206a4f0(void *iter, NnsV3SndArcGroupItem *out_item, NnsV3FsFileId *state);
extern void FUN_0206bee8(void *alarm);
extern void FUN_0206bf00(void *alarm);

/* NitroSystem Foundation (NNS_Fnd) bridges & prototypes */
#define NNS_FndInitList                 FUN_02011974
#define NNS_FndAppendListObject         FUN_020119b8
#define NNSi_FndFindListContainingHeap  FUN_02011bb4
#define NNSi_FndInitHeapHead            FUN_02011bdc
#define NNSi_FndInitExpMBlock           FUN_02011cf4
#define NNS_FndCreateExpHeapEx          FUN_02011d20
#define NNS_FndGetAllocatableSizeForExpHeapEx FUN_02012240

extern u32 FUN_02011974(void *list, u32 offset);
extern u32 FUN_020119b8(void *list, void *object);
extern void *FUN_02011bb4(void *heap);
extern u32 FUN_02011bdc(NnsV3FndHeapHead *heap, u32 signature, u32 heap_start, u32 heap_end, u16 opt_flag);
#define NNS_V3_FND_INIT_HEAP_HEAD_U32(h, sig, s, e, flg) (((void (*)(void *, u32, void *, u32, u32))FUN_02011bdc)((h), (sig), (s), (e), (flg)))
#define NNS_V3_SND_ARC_GET_CURRENT_VOID() (((void (*)(void))FUN_0200eb78)())
extern NnsV3FndExpMBlock *FUN_02011cf4(u32 *range, u32 sig);
extern NnsV3FndExpHeap *FUN_02011d20(NnsV3FndExpHeap *heap, u32 heap_end, u32 opt_flag);
extern u32 FUN_02012240(NnsV3FndExpHeap *heap, s32 alignment);

/* NitroSystem 2D Graphics (NNS_G2d) bridges & prototypes */
#define NNSi_G2dRndDrawCell             FUN_02013b08
#define NNSi_G2dRndDrawMultiCell        FUN_02013d78
#define NNS_G2dTranslate                FUN_02014764
#define NNSi_G2dMtx23Mul                FUN_020149f8
#define NNS_G2dBGLoadScreenRect         FUN_02015768
#define NNSi_G2dBGCopyScreen2D          FUN_020158c4
#define NNSi_G2dBGCopyScreenRect        FUN_02015c98
#define NNSi_G2dFontFindGlyphIndex      FUN_02016c00
#define NNS_G2dFontFindGlyphIndex       FUN_02016cec
#define NNS_G2dFontGetCharWidthsFromIndex FUN_02016d34
#define NNS_G2dTextCanvasGetStringWidth FUN_02016d80
#define NNS_G2dCharCanvasClear          FUN_020177b8
#define NNS_G2dCharCanvasMakeTextArea   FUN_02017dc8
#define NNSi_G2dCharCanvasMakeTextArea1D FUN_02017e78
#define NNSi_G2dFontResolvePointers     FUN_0201879c
#define NNSi_G2dBGGetScreenSize         FUN_020188ec

extern void FUN_02013b08(s32 unused_arg, s32 cell_data);
extern void FUN_02013d78(s32 unused_arg, s32 mc_data, s32 extra_arg);
extern void FUN_02014764(fx32 x, fx32 y, fx32 z);
extern void FUN_020149f8(const NnsV3G2dMtx23 *lhs, const NnsV3G2dMtx23 *rhs, NnsV3G2dMtx23 *out);
extern void FUN_02015768(s32 bg_id, NnsV3G2dScreenData *scr_data);
extern void FUN_020158c4(u16 *dest, u16 *source, s32 src_x, s32 src_y, s32 dst_x, s32 dst_y, s32 dst_w, s32 dst_h, s32 width, s32 height);
extern void FUN_02015c98(s32 vram_ptr, void *scr_data, s32 src_x, s32 src_y, s32 dst_x, s32 dst_y, s32 dst_w, s32 dst_h, s32 copy_w, s32 copy_h);
extern u32 FUN_02016c00(NnsV3G2dFontCMap *cmap, u32 char_code);
extern s32 FUN_02016cec(NnsV3G2dFont *font, s32 ch);
extern s8 *FUN_02016d34(NnsV3G2dFont *font, s32 glyph_idx);
extern s32 FUN_02016d80(NnsV3G2dFont *font, s32 h_space, s32 str_addr, s32 *out_next_line);
extern void FUN_020177b8(NnsV3G2dCharCanvas *canvas, s32 color);
extern void FUN_02017dc8(u16 *dest, s32 width, s32 height, s32 x, s32 y, s32 stride, u32 tile, u32 palette);
extern void FUN_02017e78(u16 *dest, s32 width, s32 height, s32 stride, u32 tile, u32 palette);
extern void FUN_0201879c(NnsV3G2dNftrHeader *font_hdr);
extern void FUN_020188ec(s32 *out_w, s32 *out_h, s32 bg_id);

/* NitroSystem 3D Graphics (NNS_G3d) bridges & prototypes */
#define NNSi_G3dTexReleaseEntry         FUN_0201903c
#define NNS_G3dTexReleaseAll            FUN_020191f4
#define NNS_G3dPlttClearAllBoundFlags   FUN_02019468
#define NNSi_G3dDraw                    FUN_02019f74
#define NNSi_G3dRenderObjUpdateHint     FUN_0201a110
#define NNS_G3dDraw                     FUN_0201a178
#define NNSi_G3dFuncSbc_SHP             FUN_0201bdc0
#define NNS_G3dGeFlushBuffer            FUN_0201c8a0
#define NNSi_G3dGeDmaCallback           FUN_0201c914
#define NNS_G3dGeSendDL                 FUN_0201c920
#define NNSi_G3dGeSendDLCpu             FUN_0201c9d4
#define NNS_G3dMdlSetMdlDiff            FUN_0201d120
#define NNS_G3dMdlSetMdlAlpha           FUN_0201d1a0
#define NNS_G3dMdlSetMdlPolygonID       FUN_0201d218
#define NNS_G3dMdlSetMdlFogEnableFlag   FUN_0201d290
#define NNS_G3dMdlGetMdlAlpha           FUN_0201d30c
#define NNS_G3dGetResDataByName         FUN_0201d43c
#define NNS_G3dGetAnmByIdx              FUN_0201d7b4
#define NNSi_G3dTexPatGetTexName        FUN_0201d810
#define NNSi_G3dTexPatGetPlttName       FUN_0201d83c
#define NNSi_G3dTexPatGetFV             FUN_0201d868
#define NNSi_G3dAnmObjInitTexPat        FUN_0201d910
#define NNSi_G3dGetJointS               FUN_0201d9c8
#define NNSi_G3dSetTexPatTex            FUN_0201f834
#define NNSi_G3dSetTexPatPltt           FUN_0201f90c
#define NNSi_G3dAnmCalcTexPat           FUN_0201f974

extern void FUN_0201903c(void *mat_set, void *entry);
extern void FUN_020191f4(u8 *res_mdl);
extern void FUN_02019468(u8 *res_mdl);
extern void FUN_02019f74(void *rs, void *render_obj);
extern void FUN_0201a110(u32 *hint_bits, void *anm_list);
extern void FUN_0201a178(NnsV3G3dRenderObj *render_obj);
extern void FUN_0201bdc0(NnsV3G3dRS *rs);
extern void FUN_0201c8a0(void);
extern void FUN_0201c914(void);
extern void FUN_0201c920(u32 *src, u32 size);
extern void FUN_0201c9d4(u32 first_cmd, u32 *params, u32 word_count);
extern void FUN_0201d120(u8 *res_mdl, u32 mat_idx, u32 diff_rgb);
extern void FUN_0201d1a0(u8 *res_mdl, u32 mat_idx, u32 alpha);
extern void FUN_0201d218(u8 *res_mdl, u32 mat_idx, u32 poly_id);
extern void FUN_0201d290(u8 *res_mdl, u32 mat_idx, u32 enable);
extern u32 FUN_0201d30c(u8 *res_mdl, u32 mat_idx);
extern u16 *FUN_0201d43c(u8 *dict, u32 name_key);
extern void *FUN_0201d7b4(const NnsV3G3dResFileHeader *res_file, u32 idx);
extern void *FUN_0201d810(void *res_anm, u8 tex_idx);
extern void *FUN_0201d83c(void *res_anm, u8 pltt_idx);
extern u8 *FUN_0201d868(void *res_anm, u16 mat_idx, u16 frame);
extern void FUN_0201d910(NnsV3G3dAnmObj *anm_obj, NnsV3G3dResTexPatAnm *res_anm, NnsV3G3dResMdlHeader *res_mdl);
extern void FUN_0201d9c8(NnsV3G3dJntAnmResult *out);
extern void FUN_0201f834(void *res_tex, void *tex_name, void *mat_result);
extern u32 FUN_0201f90c(NnsV3G3dResTex *res_tex, u32 name_key, u32 *mat_result);
extern void FUN_0201f974(void *mat_result, NnsV3G3dAnmObj *anm_obj, s32 mat_idx);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_SDK_ARM_V3_H */
