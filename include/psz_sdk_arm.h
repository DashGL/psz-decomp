/* Clean-room structs, constants, helper macros, and symbol bridges for
 * Phantasy Star Zero Batch 14D ARM-mode NitroSystem & NitroSDK subsystems
 * (0x0200d4e8..0x02012c00): NNS_Snd (sound driver, player, handle, stream,
 * capture, archive, heap, fader), NNS_Fnd (intrusive list, exp/frm/unit
 * heaps, NARC archive, unit allocator), and NNS_G2d (2D binary block
 * unpackers and transfer state).
 */
#ifndef PSZ_SDK_ARM_H
#define PSZ_SDK_ARM_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Codegen-neutral macro helpers (keeps .c bodies E1/E2/E4/W7-free) ---- */
#define SDK_ARM_U16(val)                        ((u16)(val))
#define SDK_ARM_S16(val)                        ((s16)(val))
#define SDK_ARM_U32(val)                        ((u32)(val))
#define SDK_ARM_S32(val)                        ((s32)(val))
#define SDK_ARM_PTR(val)                        ((void *)(val))
#define SDK_ARM_U8_PTR(val)                     ((u8 *)(val))
#define SDK_ARM_U32_PTR(val)                    ((u32 *)(val))
#define SDK_ARM_ALIGN_UP_4(addr)                (((u32)(addr) + 3u) & ~3u)
#define SDK_ARM_ALIGN_DOWN_4(addr)              ((u32)(addr) & ~3u)
#define SDK_ARM_ADD_BYTES(ptr, off)             ((void *)((u8 *)(ptr) + (off)))
#define SDK_ARM_SUB_BYTES(ptr, off)             ((void *)((u8 *)(ptr) - (off)))
#define SDK_ARM_PTR_DIFF(end_p, start_p)        ((u32)((u8 *)(end_p) - (u8 *)(start_p)))
#define SDK_ARM_REL_PTR(base, off)              (((off) == 0) ? (void *)0 : (void *)((u8 *)(base) + (off)))
#define SDK_ARM_BIT_MASK(idx)                   (1u << (idx))
#define SDK_ARM_BIT_MASK_S(idx)                 (1 << (idx))
#define SDK_ARM_COND_BIT(idx)                   (((idx) >= 0) ? (1u << (idx)) : 0u)
#define SDK_ARM_IS_BIT0_SET(word)               ((((s32)(word) << 31) >> 31) != 0)
#define SDK_ARM_MI_FILL_FAST(val, dst, sz)      MI_CpuFill32((void *)(val), (u32)(dst), (sz))
#define SDK_ARM_FIXUP_REL_PTR(field, base)      ((field) += (u32)(base))
#define SDK_ARM_LIST_LINK_PTR(obj, off)         ((NnsFndLink *)((u8 *)(obj) + (off)))
#define SDK_ARM_LIST_LINK_VOL_PTR(obj, off)     ((NnsFndLink *)((u8 *)(obj) + (off)))
#define SDK_ARM_UNIT_POP(list_ptr)              NNSi_FndUnitHeapPopMemBlock((void ***)(list_ptr))
#define SDK_ARM_UNIT_GET_OPT(heap)              ((u16)((heap)->attribute & 0xffu))
#define SDK_ARM_MBLOCK_ALIGN_PAD(block)         ((u16)(((s32)(block)->attribute >> 8) & 0x7f))
#define SDK_ARM_MBLOCK_REGION_START(block)      ((u32)(block) - SDK_ARM_MBLOCK_ALIGN_PAD(block))
#define SDK_ARM_MBLOCK_REGION_END(block)        ((block)->size + (u32)((block) + 1))
#define SDK_ARM_ARC_OFFSET_TABLE(base, off)     ((NnsSndArcOffsetTable *)SDK_ARM_REL_PTR((base), (off)))

/* ---- Domain constants ---- */
#define NNS_SND_ALARM_COUNT                     8
#define NNS_SND_ALARM_INVALID                   (~0u)
#define NNS_SND_PLAYER_STATUS_STOP              0
#define NNS_SND_PLAYER_STATUS_PLAY              1
#define NNS_SND_PLAYER_STATUS_FADEOUT           2
#define NNS_SND_PLAYER_MUTE_OFF_OR_NORMAL       1
#define NNS_SND_PLAYER_MUTE_EX                  2
#define NNS_SND_PLAYER_VAR_UNSTARTED            (-1)
#define NNS_SND_PLAYER_MIN_VOLUME_DB            (-723)
#define NNS_SND_PLAYER_FADE_SHIFT               8
#define NNS_SND_STRM_BIT_START                  2u
#define NNS_SND_STRM_INFO_BYTES                 0x40
#define NNS_SND_STRM_VOL_MASK                   0xffu
#define NNS_SND_STRM_VOL_SHIFT                  8
#define NNS_SND_HEAP_MIN_SIZE                   16u
#define NNS_SND_HEAP_SECTION_SIZE               20u
#define NNS_SND_HEAP_SECTION_ALIGN              4
#define NNS_SND_HEAP_LINK_OFFSET                12u
#define NNS_SND_HEAP_SAVE_FAIL                  (-1)
#define NNS_SND_ARC_LOAD_OK                     0
#define NNS_SND_ARC_LOAD_ERR_INVALID_ID         3
#define NNS_SND_ARC_LOAD_ERR_NO_MEMORY          7
#define NNS_SND_ARC_LOAD_FLAG_SEQARC            8u
#define NNS_SND_SEQARC_INVALID_OFFSET           0xffffffffu

#define NNS_FND_EXP_HEAP_MIN_SIZE               76u
#define NNS_FND_FRM_HEAP_MIN_SIZE               48u
#define NNS_FND_FRM_HEAP_FREE_HEAD              1u
#define NNS_FND_FRM_HEAP_FREE_TAIL              2u
#define NNS_FND_HEAP_OPT_ZERO_CLEAR             1u
#define NNS_FND_NARC_SIGNATURE                  0x4352414eu /* 'NARC' */
#define NNS_FND_NARC_BOM                        0xfffeu
#define NNS_FND_NARC_VERSION                    0x0100u

#define NNS_G2D_SIG_CEBK                        0x4345424bu /* 'CEBK' */
#define NNS_G2D_SIG_CHAR                        0x43484152u /* 'CHAR' */
#define NNS_G2D_SIG_CPOS                        0x43504f53u /* 'CPOS' */
#define NNS_G2D_SIG_PLTT                        0x504c5454u /* 'PLTT' */
#define NNS_G2D_SIG_PCMP                        0x50434d50u /* 'PCMP' */
#define NNS_G2D_SIG_SCRN                        0x5343524eu /* 'SCRN' */

/* ============================================================================
 * NitroSystem Foundation (NNS_Fnd) Types
 * ========================================================================== */

typedef struct NnsFndLink {
    void *prev;                     /* +0x00 */
    void *next;                     /* +0x04 */
} NnsFndLink;                       /* 0x08 bytes */

typedef struct NnsFndList {
    void *head;                     /* +0x00 */
    void *tail;                     /* +0x04 */
    u16 num_objects;                /* +0x08 */
    u16 link_offset;                /* +0x0a */
} NnsFndList;                       /* 0x0c bytes */

typedef struct NnsFndListVol {
    void *volatile head;            /* +0x00 */
    void *volatile tail;            /* +0x04 */
    volatile u16 num_objects;       /* +0x08 */
    u16 link_offset;                /* +0x0a */
} NnsFndListVol;                    /* 0x0c bytes */

typedef struct NnsFndHeapHead {
    u32 signature;                  /* +0x00 */
    NnsFndLink link;                /* +0x04 */
    NnsFndList child_list;          /* +0x0c */
    u32 heap_start;                 /* +0x18 */
    u32 heap_end;                   /* +0x1c */
    u32 attribute;                  /* +0x20 */
} NnsFndHeapHead;                   /* 0x24 bytes */

typedef struct NnsFndExpMBlock {
    u16 signature;                  /* +0x00 */
    u16 attribute;                  /* +0x02 */
    u32 size;                       /* +0x04 */
    struct NnsFndExpMBlock *prev;   /* +0x08 */
    struct NnsFndExpMBlock *next;   /* +0x0c */
} NnsFndExpMBlock;                  /* 0x10 bytes */

typedef struct NnsFndExpMBlockList {
    NnsFndExpMBlock *head;          /* +0x00 */
    NnsFndExpMBlock *tail;          /* +0x04 */
} NnsFndExpMBlockList;              /* 0x08 bytes */

typedef struct NnsFndMemRegion {
    u32 start;                      /* +0x00 */
    u32 end;                        /* +0x04 */
} NnsFndMemRegion;                  /* 0x08 bytes */

typedef struct NnsFndExpHeap {
    NnsFndHeapHead header;          /* +0x00 */
    NnsFndExpMBlockList free_list;  /* +0x24 */
    NnsFndExpMBlockList used_list;  /* +0x2c */
    u16 group_id;                   /* +0x34 */
    u16 feature;                    /* +0x36 */
} NnsFndExpHeap;                    /* 0x38 bytes */

typedef struct NnsFndFrmHeapState {
    u32 tag_name;                   /* +0x00 */
    u32 head_alloc;                 /* +0x04 */
    u32 tail_alloc;                 /* +0x08 */
    struct NnsFndFrmHeapState *prev_state; /* +0x0c */
} NnsFndFrmHeapState;               /* 0x10 bytes */

typedef struct NnsFndFrmHeap {
    NnsFndHeapHead header;          /* +0x00 */
    u32 head_alloc;                 /* +0x24 */
    u32 tail_alloc;                 /* +0x28 */
    NnsFndFrmHeapState *state_stack;/* +0x2c */
} NnsFndFrmHeap;                    /* 0x30 bytes */

typedef struct NnsFndUnitHeap {
    NnsFndHeapHead header;          /* +0x00 (attribute at +0x20) */
    void *free_list;                /* +0x24 */
    u32 unit_size;                  /* +0x28 */
} NnsFndUnitHeap;                   /* 0x2c bytes */

typedef struct NnsFndUnitHeapHeadView {
    u32 _pad[8];                    /* +0x00 */
    u32 attribute;                  /* +0x20 */
    void *free_list;                /* +0x24 */
    u32 unit_size;                  /* +0x28 */
} NnsFndUnitHeapHeadView;           /* 0x2c bytes */

typedef struct NnsFndAllocator {
    const void *func_table;         /* +0x00 */
    void *heap;                     /* +0x04 */
    u32 heap_param1;                /* +0x08 */
    u32 heap_param2;                /* +0x0c */
} NnsFndAllocator;                  /* 0x10 bytes */

typedef struct NnsFndNarcHeader {
    u32 signature;                  /* +0x00 ('NARC') */
    u16 byte_order;                 /* +0x04 (0xfffe) */
    u16 version;                    /* +0x06 (0x0100) */
} NnsFndNarcHeader;

typedef struct NnsFndArchiveFatEntry {
    u32 file_top;                   /* +0x00 */
    u32 file_bottom;                /* +0x04 */
} NnsFndArchiveFatEntry;            /* 0x08 bytes */

typedef struct NnsFndArchiveFat {
    u32 block_type;                 /* +0x00 */
    u32 block_size;                 /* +0x04 */
    u16 num_files;                  /* +0x08 */
    u16 reserved;                   /* +0x0a */
    NnsFndArchiveFatEntry entries[1]; /* +0x0c */
} NnsFndArchiveFat;

typedef struct NnsFndArchive {
    u8 _fs_archive[0x60];           /* +0x00 */
    NnsFndArchiveFat *fat_data;     /* +0x60 */
    u8 *file_image;                 /* +0x64 */
} NnsFndArchive;                    /* 0x68 bytes */

typedef struct NnsFsFileInternal {
    u32 _link[2];                   /* +0x00 */
    NnsFndArchive *archive;         /* +0x08 */
    u32 _stat_and_cmd[6];           /* +0x0c */
    u32 file_top;                   /* +0x24 */
    u32 _rest[8];                   /* +0x28 */
} NnsFsFileInternal;                /* 0x48 bytes */

/* ============================================================================
 * NitroSystem Sound (NNS_Snd) Types
 * ========================================================================== */

typedef struct NnsSndResMgr {
    u32 capture_mask;               /* +0x00 */
    u32 alarm_mask;                 /* +0x04 */
    u32 channel_mask;               /* +0x08 */
    u32 reserved;                   /* +0x0c */
} NnsSndResMgr;                     /* 0x10 bytes */

typedef struct NnsSndFader {
    s32 origin;                     /* +0x00 */
    s32 target;                     /* +0x04 */
    s32 counter;                    /* +0x08 */
    s32 frame;                      /* +0x0c */
} NnsSndFader;                      /* 0x10 bytes */

typedef struct NnsSndPlayerSlot {
    NnsFndList player_list;         /* +0x00 */
    NnsFndList heap_list;           /* +0x0c */
    u32 playable_seq_count;         /* +0x18 */
    u32 alloc_ch_bitflag;           /* +0x1c */
    u32 volume;                     /* +0x20 */
} NnsSndPlayerSlot;                 /* 0x24 bytes */

typedef struct NnsSndPlayerPlayableEntry {
    u32 playable_count;             /* +0x00 */
    u8 _stride_pad[0x20];           /* +0x04 */
} NnsSndPlayerPlayableEntry;        /* 0x24 bytes */

typedef struct NnsSndPlayerChMaskEntry {
    u32 alloc_ch_bitflag;           /* +0x00 */
    u8 _stride_pad[0x20];           /* +0x04 */
} NnsSndPlayerChMaskEntry;          /* 0x24 bytes */

struct NnsSndHandle;
struct NnsSndPlayerHeap;
struct NnsSndHeap;

typedef struct NnsSndSeqPlayer {
    struct NnsSndHandle *handle;    /* +0x00 */
    NnsSndPlayerSlot *owner;        /* +0x04 */
    struct NnsSndPlayerHeap *heap;  /* +0x08 */
    NnsFndLink player_link;         /* +0x0c */
    NnsFndLink prio_link;           /* +0x14 */
    NnsSndFader fader;              /* +0x1c */
    u8 status;                      /* +0x2c */
    u8 start_flag;                  /* +0x2d */
    u8 pause_flag;                  /* +0x2e */
    u8 _pad2f[5];                   /* +0x2f */
    u16 mute_mode;                  /* +0x34 */
    u16 _pad36;                     /* +0x36 */
    u16 mute_track_mask;            /* +0x38 */
    u16 mute_flags;                 /* +0x3a */
    u8 player_no;                   /* +0x3c */
    u8 prio;                        /* +0x3d */
    u8 _pad3e[2];                   /* +0x3e */
    u8 init_volume;                 /* +0x40 */
    u8 ext_volume;                  /* +0x41 */
} NnsSndSeqPlayer;

typedef struct NnsSndHandle {
    NnsSndSeqPlayer *volatile player; /* +0x00 */
} NnsSndHandle;

typedef struct NnsSndPlayerHeap {
    NnsFndLink link;                /* +0x00 */
    struct NnsSndHeap *snd_heap;    /* +0x08 */
    NnsSndSeqPlayer *seq_player;    /* +0x0c */
    u32 player_no;                  /* +0x10 */
} NnsSndPlayerHeap;

typedef struct NnsSndStrmChEntry {
    u32 flags;                      /* +0x00 */
    s32 volume;                     /* +0x04 */
} NnsSndStrmChEntry;                /* 0x08 bytes */

typedef struct NnsSndStrm {
    NnsFndLink link;                /* +0x00 */
    u8 alarm_work[0x0c];            /* +0x08 */
    u8 sub_work[0x10];              /* +0x14 */
    union {
        u32 raw;
        struct {
            int active_flag : 1;
            int start_flag : 1;
            int rest_bits : 30;
        } bits;
    } state;                        /* +0x24 */
    u8 _pad28[0x14];                /* +0x28 */
    s32 volume;                     /* +0x3c */
    u32 alarm_no;                   /* +0x40 */
    u32 ch_bit_mask;                /* +0x44 */
    s32 num_channels;               /* +0x48 */
    u8 channels[16];                /* +0x4c */
} NnsSndStrm;

typedef struct NnsSndCaptureState {
    u32 active;                     /* +0x00 */
    u32 _pad04[8];                  /* +0x04 */
    u32 channel_mask;               /* +0x24 */
    u32 capture_mask;               /* +0x28 */
    s32 alarm_no;                   /* +0x2c */
} NnsSndCaptureState;

typedef struct NnsSndArcOffsetTable {
    u32 count;                      /* +0x00 */
    u32 offsets[1];                 /* +0x04 */
} NnsSndArcOffsetTable;

typedef struct NnsSndArcInfoHeader {
    u32 block_type;                 /* +0x00 */
    u32 block_size;                 /* +0x04 */
    u32 seq_info_off;               /* +0x08 */
    u32 seq_arc_info_off;           /* +0x0c */
    u32 bank_info_off;              /* +0x10 */
    u32 wave_arc_info_off;          /* +0x14 */
    u32 player_info_off;            /* +0x18 */
    u32 group_info_off;             /* +0x1c */
    u32 strm_player_info_off;       /* +0x20 */
    u32 strm_info_off;              /* +0x24 */
} NnsSndArcInfoHeader;

typedef struct NnsSndArcFatEntry {
    u32 offset;                     /* +0x00 */
    u32 size;                       /* +0x04 */
    void *mem;                      /* +0x08 */
    u32 reserved;                   /* +0x0c */
} NnsSndArcFatEntry;                /* 0x10 bytes */

typedef struct NnsSndArcFat {
    u32 block_type;                 /* +0x00 */
    u32 block_size;                 /* +0x04 */
    u32 count;                      /* +0x08 */
    NnsSndArcFatEntry entries[1];   /* +0x0c */
} NnsSndArcFat;

typedef struct NnsSndArcFileId {
    u32 archive_ptr;                /* +0x00 */
    u32 file_id;                    /* +0x04 */
} NnsSndArcFileId;                  /* 0x08 bytes */

typedef struct NnsSndArc {
    u8 _header[0x7c];               /* +0x00 */
    NnsSndArcFileId file_id;        /* +0x7c */
    NnsSndArcFat *fat;              /* +0x84 */
    void *symbol;                   /* +0x88 */
    NnsSndArcInfoHeader *info;      /* +0x8c */
} NnsSndArc;

typedef struct NnsSndArcSeqInfo {
    u32 file_id;                    /* +0x00 */
    u16 bank_no;                    /* +0x04 */
    u8 volume;                      /* +0x06 */
    u8 channel_prio;                /* +0x07 */
    u8 player_prio;                 /* +0x08 */
    u8 player_no;                   /* +0x09 */
    u8 reserved[2];                 /* +0x0a */
} NnsSndArcSeqInfo;

typedef struct NnsSndArcSeqArcInfo {
    u32 file_id;                    /* +0x00 */
} NnsSndArcSeqArcInfo;

typedef struct NnsSndArcStrmInfo {
    u32 file_id;                    /* +0x00 */
    u8 volume;                      /* +0x04 */
    u8 player_prio;                 /* +0x05 */
    u8 player_no;                   /* +0x06 */
    u8 flags;                       /* +0x07 */
} NnsSndArcStrmInfo;

typedef struct NnsSndHeap {
    void *frm_heap;                 /* +0x00 */
    NnsFndList section_list;        /* +0x04 (num_objects at +0x0c) */
} NnsSndHeap;                       /* 0x10 bytes */

struct NnsSndStrmHandle;

typedef struct NnsSndArcStrmPlayer {
    NnsSndStrm strm;                /* +0x00..+0x5b */
    FSFile file;                    /* +0x5c..+0xa3 */
    u32 file_offset;                /* +0xa4 (or mem ptr when memory-backed) */
    u8 strm_info[0x40];             /* +0xa8..+0xe7 */
    u8 _pad_e8[0x28];               /* +0xe8..+0x10f */
    union {
        s32 raw;
        struct {
            int active_flag : 1;
            int play_flag : 1;
            int start_flag : 1;
            int prepare_flag : 1;
            int rest_bits : 28;
        } bits;
    } state;                        /* +0x110 */
    u8 _pad_114[0x0c];              /* +0x114 */
    s32 alloc_ch_ref;               /* +0x120 */
    u8 _pad_124[0x28];              /* +0x124 */
    struct NnsSndStrmHandle *handle;/* +0x14c */
    s32 priority;                   /* +0x150 */
    s32 seq_no;                     /* +0x154 */
    u32 volume;                     /* +0x158 */
    s32 pan;                        /* +0x15c */
    u8 _pad_160[0x08];              /* +0x160 */
    void (*close_fn)(struct NnsSndArcStrmPlayer *); /* +0x168 */
} NnsSndArcStrmPlayer;

typedef struct NnsSndStrmHandle {
    NnsSndArcStrmPlayer *player;    /* +0x00 */
} NnsSndStrmHandle;

static inline int NnsSndStrmHandle_IsAttached(const NnsSndStrmHandle *h)
{
    return h->player != 0;
}

typedef struct NnsSndArcStrmTask {
    NnsFndLink link;                /* +0x00 */
    NnsSndArcStrmPlayer *player;    /* +0x08 */
} NnsSndArcStrmTask;

typedef struct NnsSndArcStrmThreadCtx {
    u8 _thread[0x4c0];              /* +0x000 */
    u8 thread_queue[0x08];          /* +0x4c0 */
    u8 mutex[0x18];                 /* +0x4c8 */
    NnsFndList task_list;           /* +0x4e0 */
} NnsSndArcStrmThreadCtx;

typedef struct NnsSndArcStrmWork {
    s32 initialized;                /* +0x00 */
    NnsSndArcStrmThreadCtx *thread_ctx; /* +0x04 */
} NnsSndArcStrmWork;

typedef struct NnsSndSeqArcEntry {
    u32 offset;                     /* +0x00 (0xffffffff = invalid) */
    u16 bank_no;                    /* +0x04 */
    u8 volume;                      /* +0x06 */
    u8 channel_prio;                /* +0x07 */
    u8 player_prio;                 /* +0x08 */
    u8 player_no;                   /* +0x09 */
    u8 reserved[2];                 /* +0x0a */
} NnsSndSeqArcEntry;                /* 0x0c bytes */

typedef struct NnsSndSeqArc {
    u8 _header[0x1c];               /* +0x00 */
    u32 count;                      /* +0x1c */
    NnsSndSeqArcEntry entries[1];   /* +0x20 */
} NnsSndSeqArc;

/* ============================================================================
 * NitroSystem 2D Graphics (NNS_G2d) Types
 * ========================================================================== */

typedef struct NnsG2dBinaryBlockHeader {
    u32 kind;                       /* +0x00 */
    u32 size;                       /* +0x04 */
    u8 payload[1];                  /* +0x08 */
} NnsG2dBinaryBlockHeader;

typedef struct NnsG2dCharData {
    u8 _header[0x14];               /* +0x00 */
    u32 raw_data_ptr;               /* +0x14 */
} NnsG2dCharData;

typedef struct NnsG2dPaletteCompressInfo {
    u32 _header;                    /* +0x00 */
    u32 pltt_idx_tbl_ptr;           /* +0x04 */
} NnsG2dPaletteCompressInfo;

typedef struct NnsG2dPaletteData {
    u8 _header[0x0c];               /* +0x00 */
    u32 raw_data_ptr;               /* +0x0c */
} NnsG2dPaletteData;

/* ============================================================================
 * Global Data Symbols (exact ROM relocation symbol names preserved)
 * ========================================================================== */

#define g_NnsSndResMgr                  DAT_02101e24
#define g_NnsSndCaptureMask             D_02101e24
#define g_NnsSndPlayerPlayable          DAT_021022a0
#define g_NnsSndPlayerChMask            DAT_021022a4
#define g_NnsSndSeqPlayerFreeList       DAT_02101e30
#define g_NnsSndSeqPlayerPrioList       DAT_02101e3c
#define g_NnsSndPlayerTable             DAT_02102288
#define g_NnsSndStrmChTable             DAT_02102758
#define g_NnsSndCaptureWorkA            A_021027D8
#define g_NnsSndCaptureWorkB            B_02102820
#define g_NnsSndCaptureState            DAT_02102820
#define g_NnsSndArcCurrentSwap          G_02102874
#define g_NnsSndArcCurrent              DAT_02102874
#define g_NnsSndArcStrmWork             DAT_021028b4
#define g_NnsSndArcStrmTaskList         DAT_02103160
#define g_NnsFndRootHeapList            DAT_02103740
#define g_NnsFndUnitAllocFuncs          DAT_020ebe0c
#define g_NnsG2dTransferState           G_0210374C

extern NnsSndResMgr DAT_02101e24;
extern u32 D_02101e24[];
extern NnsSndPlayerPlayableEntry DAT_021022a0[];
extern NnsSndPlayerChMaskEntry DAT_021022a4[];
extern NnsFndList DAT_02101e30;
extern NnsFndList DAT_02101e3c;
extern NnsSndPlayerSlot DAT_02102288[];
extern NnsSndStrmChEntry DAT_02102758[];
extern s32 A_021027D8;
extern s32 B_02102820;
extern NnsSndCaptureState DAT_02102820;
extern NnsSndArc *G_02102874;
extern NnsSndArc *DAT_02102874;
extern NnsSndArcStrmWork DAT_021028b4;
extern NnsFndList DAT_02103160;
extern NnsFndList DAT_02103740;
extern const u8 DAT_020ebe0c[];
extern s32 G_0210374C[];

/* ============================================================================
 * External NitroSDK 4.2 & Neighbor Callee Bridges
 * ========================================================================== */

#define OS_SleepThread                      FUN_020669dc
#define OS_LockMutex                        FUN_0206719c
#define OS_UnlockMutex                      FUN_02067220
#define SND_StopSeq                         FUN_020694f0
#define SND_PauseSeq                        FUN_02069558
#define SND_SetPlayerVolume                 FUN_02069578
#define SND_SetPlayerTempoRatio             FUN_02069590
#define SND_SetPlayerLocalVariable          FUN_020695a8
#define SND_SetPlayerGlobalVariable         FUN_020695d0
#define SND_SetTrackVolume                  FUN_020695f0
#define SND_SetTrackPitch                   FUN_0206960c
#define SND_StopTimer                       FUN_02069650
#define SND_StopUnlockedChannel             FUN_02069678
#define SND_UnlockChannel                   FUN_0206973c
#define SND_SetChannelVolume                FUN_0206975c
#define SND_InvalidateWaveData              FUN_02069830
#define SND_RecvCommandReply                FUN_02069a60
#define SND_FlushCommand                    FUN_02069c30
#define SND_WaitForCommandProc              FUN_02069dec
#define SND_GetCurrentCommandTag            FUN_02069e58
#define SND_GetPlayerLocalVariable          FUN_0206a18c
#define SND_GetPlayerGlobalVariable         FUN_0206a1d4
#define SND_CalcChannelVolume               FUN_0206a2b4
#define SND_AssignWaveArc                   FUN_0206a6a8
#define SND_GetWaveArc                      FUN_0206a6dc
#define SND_StrmCancelAlarmA                FUN_0206beb8
#define SND_StrmCancelAlarmB                FUN_0206bed0

#define NNS_SndLockChannel                  FUN_0200d568
#define NNSi_SndPlayerMain                  FUN_0200da2c
#define NNSi_SndPlayerStopSeq               FUN_0200dc84
#define NNSi_SndCaptureMain                 FUN_0200e5f8
#define NNS_SndArcReadFile                  FUN_0200eef8
#define NNS_SndArcGetFileAddress            FUN_0200efe0
#define NNS_SndHeapClear                    FUN_0200f0d0
#define NNSi_SndArcLoadFile                 FUN_0200f8f0
#define NNSi_SndArcPlayerStartSeqEx         FUN_0200ff70
#define NNSi_SndArcStrmMain                 FUN_020103f4
#define NNSi_SndArcStrmPrepareEx            FUN_020105bc
#define NNSi_SndArcStrmStopImpl             FUN_0201082c
#define NNSi_SndArcStrmStopStream           FUN_020109b8
#define NNSi_SndArcStrmPopTask              FUN_02010aac
#define NNSi_SndArcStrmFreeTask             FUN_02010b3c
#define NNSi_SndArcStrmExecTask             FUN_02010e80
#define NNSi_SndFaderGet                    FUN_02011910
#define NNS_FndInitList                     FUN_02011974
#define NNS_FndAppendListObject             FUN_020119b8
#define NNS_FndInsertListObject             FUN_02011a5c
#define NNS_FndRemoveListObject             FUN_02011ac0
#define NNSi_FndFinalizeHeap                FUN_02011c58
#define NNSi_FndInitExpHeap                 FUN_02011d20
#define NNSi_FndInitFrmHeap                 FUN_020122d4
#define NNS_FndAllocFromFrmHeapEx           FUN_02012454
#define NNS_FndRecordStateForFrmHeap        FUN_020124b4
#define NNS_G2dUnpackNCE                    FUN_0201293c
#define NNS_G2dFindBinaryBlock              FUN_02012b70
#define NNS_G2dUnpackAnimBankData           FUN_02012bb8

extern int FUN_02059f44(FSFile *file, NnsSndArcFileId id);
extern void FUN_020669dc(void *queue);
extern void FUN_0206719c(void *mutex);
extern void FUN_02067220(void *mutex);
extern u32 FUN_020694f0(u32 player_no);
extern void FUN_02069558(u8 player_no, u8 flag);
extern u32 FUN_02069578(u32 player_no, s32 volume);
extern void FUN_02069590(u32 player_no, u32 ratio);
extern void FUN_020695a8(u8 player_no, u32 var_no, u32 val);
extern u32 FUN_020695d0(u32 var_no, s32 val);
extern void FUN_020695f0(u32 player_no, u32 track_mask, u32 volume);
extern void FUN_0206960c(u32 player_no, u32 track_mask, u32 pitch);
extern void FUN_02069650(u32 ch_mask, s32 cap_mask, s32 alarm_mask, s32 flags);
extern void FUN_02069678(u32 ch_mask, u32 cap_mask, u32 alarm_mask, u32 flags);
extern void FUN_0206973c(u32 ch_mask, s32 flags);
extern void FUN_0206975c(u32 ch_mask, u32 volume, s32 shift);
extern void FUN_02069830(u32 start, u32 end);
extern s32 FUN_02069a60(s32 flags);
extern void FUN_02069c30(u32 flags);
extern void FUN_02069dec(u32 tag);
extern u32 FUN_02069e58(void);
extern s32 FUN_0206a18c(u32 player_no, u32 var_no);
extern s32 FUN_0206a1d4(u32 var_no);
extern u32 FUN_0206a2b4(s32 decibel);
extern void FUN_0206a6a8(void *bank_data, s32 idx, void *wave_arc);
extern void *FUN_0206a6dc(void *bank_data, s32 idx);
extern void FUN_0206beb8(void *work);
extern void FUN_0206bed0(void *work);

extern s32 FUN_0200d568(u32 ch_mask);
extern void FUN_0200da2c(void);
extern void FUN_0200dc84(NnsSndSeqPlayer *seq_player, s32 fade_frames);
extern void FUN_0200e5f8(void);
extern s32 FUN_0200eef8(u32 file_id, void *buf, s32 size, s32 offset);
extern void *FUN_0200efe0(u32 file_id);
extern void FUN_0200f0d0(NnsSndHeap *heap);
extern void *FUN_0200f8f0(u32 file_id, void *heap, void *dispose_cb);
extern s32 FUN_0200ff70(NnsSndHandle *handle, u8 player_no, u16 bank_no, u8 player_prio, NnsSndArcSeqInfo *info, s32 seq_no);
extern void FUN_020103f4(void);
extern s32 FUN_020105bc(NnsSndStrmHandle *handle, NnsSndArcStrmInfo *info, s32 player_no, s32 prio, u32 strm_no, u32 offset, s32 a6, s32 a7, s32 a8, s32 a9);
extern void FUN_0201082c(NnsSndArcStrmPlayer *strm_player, u32 fade_frames);
extern void FUN_020109b8(NnsSndArcStrmPlayer *strm_player);
extern void *FUN_02010aac(NnsFndList *task_list);
extern void FUN_02010b3c(void *task);
extern void FUN_02010e80(void *task);
extern s32 FUN_02011910(NnsSndFader *fader);
extern void FUN_02011974(NnsFndList *list, u32 offset);
extern void FUN_020119b8(NnsFndList *list, void *obj);
extern void FUN_02011a5c(NnsFndList *list, void *target, void *obj);
extern void FUN_02011ac0(NnsFndList *list, void *obj);
extern void FUN_02011c58(void *heap);
extern void *FUN_02011d20(u32 start, u32 end, u32 flags);
extern void *FUN_020122d4(u32 start, u32 end, u32 flags);
extern void *FUN_02012454(void *frm_heap, u32 size, s32 align);
extern s32 FUN_020124b4(void *frm_heap, u16 tag_name);
extern void FUN_0201293c(void *data);
extern NnsG2dBinaryBlockHeader *FUN_02012b70(void *file_data, u32 kind);
extern void FUN_02012bb8(void *data);

/* ============================================================================
 * Batch 14D Function Bridges (120 ARM-mode NitroSystem functions)
 * ========================================================================== */

/* ---- NNS_Snd: Driver, Resource Lock & Player Table (0x0200d4e8..0x0200d6a0) ---- */
#define NNS_SndMain                         FUN_0200d4e8
#define NNS_SndStopSoundAll                 FUN_0200d524
#define NNS_SndUnlockChannel                FUN_0200d5b0
#define NNS_SndUnlockCapture                FUN_0200d5e0
#define NNS_SndAllocAlarm                   FUN_0200d5fc
#define NNS_SndFreeAlarm                    FUN_0200d644
#define NNSi_SndInitResourceMgr             FUN_0200d664
#define NNS_SndPlayerSetPlayableSeqCount    FUN_0200d680
#define NNS_SndPlayerSetAllocatableChannel  FUN_0200d6a0

/* ---- NNS_Snd: Player & Handle Control (0x0200d74c..0x0200df5c) ---- */
#define NNS_SndPlayerStopSeq                FUN_0200d74c
#define NNS_SndPlayerPauseAll               FUN_0200d75c
#define NNS_SndHandleInit                   FUN_0200d7ac
#define NNS_SndHandleReleaseSound           FUN_0200d7b8
#define NNS_SndPlayerSetPlayerPriority      FUN_0200d7d8
#define NNS_SndPlayerSetVolume              FUN_0200d7ec
#define NNS_SndPlayerMoveVolume             FUN_0200d800
#define NNS_SndPlayerSetTempoRatio          FUN_0200d82c
#define NNS_SndPlayerSetTrackVolume         FUN_0200d84c
#define NNS_SndPlayerSetTrackPitch          FUN_0200d86c
#define NNS_SndPlayerSetTrackMute           FUN_0200d88c
#define NNS_SndPlayerSetTrackMuteEx         FUN_0200d8b0
#define NNS_SndPlayerReadVariable           FUN_0200d8dc
#define NNS_SndPlayerReadGlobalVariable     FUN_0200d928
#define NNS_SndPlayerWriteVariable          FUN_0200d940
#define NNS_SndPlayerWriteGlobalVariable    FUN_0200d968
#define NNSi_SndPlayerFreeSeqPlayer         FUN_0200dc28
#define NNSi_SndPlayerPause                 FUN_0200dcd0
#define NNSi_SndPlayerInsertPrioList        FUN_0200dde4
#define NNSi_SndPlayerForceStopSeq          FUN_0200de38
#define NNSi_SndPlayerShutdownSeq           FUN_0200ded8
#define NNSi_SndPlayerDestroyHeap           FUN_0200df5c

/* ---- NNS_Snd: Stream & Capture Core (0x0200e084..0x0200e760) ---- */
#define NNS_SndStrmAllocChannel             FUN_0200e084
#define NNS_SndStrmStop                     FUN_0200e2ac
#define NNS_SndStrmSetVolume                FUN_0200e31c
#define NNSi_SndCaptureInit                 FUN_0200e5d8
#define NNS_SndCaptureStop                  FUN_0200e760

/* ---- NNS_Snd: Sound Archive (0x0200eb60..0x0200f008) ---- */
#define NNS_SndArcSetCurrent                FUN_0200eb60
#define NNS_SndArcGetCurrent                FUN_0200eb78
#define NNS_SndArcGetSeqInfo                FUN_0200eb88
#define NNS_SndArcGetSeqArcInfo             FUN_0200ebec
#define NNS_SndArcGetBankInfo               FUN_0200ec50
#define NNS_SndArcGetWaveArcInfo            FUN_0200ecb4
#define NNS_SndArcGetStrmInfo               FUN_0200ed18
#define NNS_SndArcGetPlayerInfo             FUN_0200ed7c
#define NNS_SndArcGetStrmPlayerInfo         FUN_0200ede0
#define NNS_SndArcGetGroupInfo              FUN_0200ee44
#define NNS_SndArcGetFileOffset             FUN_0200eea8
#define NNS_SndArcGetFileSize               FUN_0200eed0
#define NNS_SndArcGetFileId                 FUN_0200efc0
#define NNS_SndArcSetFileAddress            FUN_0200f008

/* ---- NNS_Snd: Sound Heap (0x0200f048..0x0200f364) ---- */
#define NNS_SndHeapCreate                   FUN_0200f048
#define NNS_SndHeapDestroy                  FUN_0200f0b8
#define NNS_SndHeapSaveState                FUN_0200f1f4
#define NNSi_SndHeapInitSection             FUN_0200f320
#define NNSi_SndHeapInit                    FUN_0200f330
#define NNSi_SndHeapNewSection              FUN_0200f364

/* ---- NNS_Snd: Archive Load, Archive Stream & Fader (0x0200f5b8..0x0201195c) ---- */
#define NNSi_SndArcLoadSeqArc               FUN_0200f5b8
#define NNSi_SndArcDisposeCallback          FUN_0200fb3c
#define NNSi_SndArcWaveArcDisposeCallback   FUN_0200fc3c
#define NNS_SndArcPlayerStartSeq            FUN_0200fea8
#define NNS_SndArcStrmPrepare               FUN_020102fc
#define NNS_SndArcStrmStartPrepared         FUN_02010358
#define NNS_SndArcStrmStart                 FUN_02010378
#define NNS_SndArcStrmStop                  FUN_020103a0
#define NNS_SndArcStrmSetVolume             FUN_020103bc
#define NNS_SndStrmHandleInit               FUN_020103d0
#define NNS_SndStrmHandleRelease            FUN_020103dc
#define NNSi_SndArcStrmFree                 FUN_02010590
#define NNSi_SndArcStrmStopAndFree          FUN_0201091c
#define NNSi_SndArcStrmAllocChannel         FUN_02010980
#define NNSi_SndArcStrmRemoveLoadTask       FUN_02010a3c
#define NNSi_SndArcStrmOpenFile             FUN_02011728
#define NNSi_SndArcStrmReadFile             FUN_020117ac
#define NNSi_SndArcStrmOpenMem              FUN_020117f4
#define NNSi_SndArcStrmReadMem              FUN_02011820
#define NNSi_SndArcStrmThread               FUN_02011840
#define NNS_SndSeqArcGetSeqInfo             FUN_02011890
#define NNSi_SndFaderInit                   FUN_020118d0
#define NNSi_SndFaderSet                    FUN_020118e8
#define NNSi_SndFaderUpdate                 FUN_02011944
#define NNSi_SndFaderIsFinished             FUN_0201195c

/* ---- NNS_Fnd: List, Heaps, Archive & Unit Allocator (0x0201198c..0x02012890) ---- */
#define NNSi_FndSetFirstObject              FUN_0201198c
#define NNS_FndGetNextListObject            FUN_02011b20
#define NNS_FndGetPrevListObject            FUN_02011b38
#define NNSi_FndFindContainHeap             FUN_02011b4c
#define NNSi_FndFindListContainHeap         FUN_02011bb4
#define NNSi_FndExpHeapGetRegionOfMBlock    FUN_02011c70
#define NNSi_FndExpHeapRemoveMBlock         FUN_02011c9c
#define NNSi_FndExpHeapInsertMBlock         FUN_02011cc4
#define NNSi_FndExpHeapInitMBlock           FUN_02011cf4
#define NNS_FndCreateExpHeapEx              FUN_02012168
#define NNS_FndDestroyExpHeap               FUN_020121a0
#define NNS_FndGetTotalFreeSizeForExpHeap   FUN_02012218
#define NNS_FndSetAllocModeForExpHeap       FUN_020122c4
#define NNSi_FndFrmHeapFreeHead             FUN_020123d0
#define NNSi_FndFrmHeapFreeTail             FUN_020123e4
#define NNS_FndCreateFrmHeapEx              FUN_02012410
#define NNS_FndDestroyFrmHeap               FUN_02012448
#define NNS_FndFreeToFrmHeap                FUN_02012488
#define NNS_FndLoadStateForFrmHeap          FUN_02012504
#define NNSi_FndUnitHeapPopMemBlock         FUN_02012554
#define NNS_FndAllocFromUnitHeap            FUN_0201256c
#define NNSi_FndIsValidNarcHeader           FUN_020125bc
/* FUN_02012770 = NNS_FndGetArchiveFileByName (bridged in nitro_sdk.h) */
/* FUN_020127c0 = NNS_FndGetArchiveFileByIndex (bridged in nitro_sdk.h) */
#define NNSi_FndAllocFromUnitHeapAllocator  FUN_02012828
#define NNS_FndInitAllocatorForUnitHeap     FUN_02012890

/* ---- NNS_G2d: 2D Binary Unpackers & Transfer State (0x020128c8..0x02012c00) ---- */
#define NNS_G2dUnpackAnimBankBlock          FUN_020128c8
#define NNS_G2dGetUnpackedCellBank          FUN_020128d8
#define NNS_G2dGetUnpackedCharacterData     FUN_020129d8
#define NNS_G2dUnpackCharacterData          FUN_02012a14
#define NNS_G2dGetUnpackedBGCharacterData   FUN_02012a24
#define NNS_G2dGetUnpackedCharacterPosInfo  FUN_02012a60
#define NNS_G2dUnpackBGCharacterData        FUN_02012a94
#define NNS_G2dGetUnpackedPaletteData       FUN_02012aa4
#define NNS_G2dGetUnpackedPaletteCompInfo   FUN_02012ae0
#define NNS_G2dUnpackPaletteCompInfo        FUN_02012b1c
#define NNS_G2dUnpackPaletteData            FUN_02012b2c
#define NNS_G2dGetUnpackedScreenData        FUN_02012b3c
#define NNS_G2dSetCellTransferState         FUN_02012c00

/* ---- Prototypes for intra-batch callees ---- */
extern void FUN_0200dcd0(NnsSndSeqPlayer *seq_player, u8 pause_flag);
extern void FUN_0200ded8(NnsSndSeqPlayer *seq_player);
extern s32 FUN_0200e084(NnsSndStrm *strm, s32 num_channels, const u8 *ch_list);
extern void FUN_0200e760(void);
extern NnsSndArc *FUN_0200eb60(NnsSndArc *arc);
extern NnsSndArcSeqInfo *FUN_0200eb88(s32 seq_no);
extern NnsSndArcSeqArcInfo *FUN_0200ebec(s32 seq_arc_no);
extern NnsSndArcStrmInfo *FUN_0200ed18(s32 strm_no);
extern u32 FUN_0200eea8(u32 file_id);
extern void FUN_0200efc0(NnsSndArcFileId *out_id);
extern void FUN_0200f008(u32 file_id, void *addr);
extern void FUN_0200f0b8(NnsSndHeap *heap);
extern void FUN_0200f320(NnsFndList *section_list);
extern u32 FUN_0200f330(NnsSndHeap *heap, void *frm_heap);
extern u32 FUN_0200f364(NnsSndHeap *heap);
extern s32 FUN_020102fc(NnsSndStrmHandle *handle, u32 strm_no, u32 offset);
extern void FUN_02010358(NnsSndStrmHandle *handle);
extern void FUN_02010590(NnsSndArcStrmPlayer *strm_player);
extern void FUN_02010a3c(NnsFndList *task_list, NnsSndArcStrmPlayer *strm_player);
extern void FUN_020118e8(NnsSndFader *fader, s32 target, s32 frame);
extern void *FUN_02011b20(NnsFndList *list, void *obj);
extern NnsFndHeapHead *FUN_02011b4c(NnsFndList *list, u32 address);
extern void FUN_020123d0(NnsFndFrmHeap *frm_heap);
extern void FUN_020123e4(NnsFndFrmHeap *frm_heap);
extern void *FUN_02012410(u32 start_addr, u32 size, u32 flags);
extern void FUN_02012448(void *frm_heap);
extern s32 FUN_02012504(NnsFndFrmHeap *frm_heap, u32 tag_name);
extern void *FUN_02012554(void ***list_head);
extern void *FUN_0201256c(NnsFndUnitHeapHeadView *heap);
extern void FUN_02012a14(NnsG2dCharData *char_data);
extern void FUN_02012a94(NnsG2dCharData *char_data);
extern void FUN_02012b1c(NnsG2dPaletteCompressInfo *comp_info);
extern void FUN_02012b2c(NnsG2dPaletteData *pltt_data);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_SDK_ARM_H */
