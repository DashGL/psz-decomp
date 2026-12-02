/* Clean-room structs, constants, MMIO/VRAM helpers, and symbol bridges for
 * Phantasy Star Zero Batch 14C ARM-mode NitroSDK graphics, math, and sound
 * subsystems (0x0205cc08..0x0205fdd8 and 0x020694f0..0x0206a6dc):
 * FX inverse trig, GX display & VRAM bank control, G2/G2S 2D BG pointers &
 * blending, G3/G3X 3D geometry engine & matrix stack, GX VRAM loaders,
 * MATH popcount & CRC tables, and SND command queue, alarms, shared status,
 * volume LUT, and bank helpers.
 */
#ifndef PSZ_NNS_G3D_H
#define PSZ_NNS_G3D_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Codegen-neutral MMIO & casting helpers (keeps .c bodies E1/E2/E4/W7-free) ---- */
#define NNS3D_REG_DISPSTAT             (*(vu16 *)0x04000004)
#define NNS3D_REG_DISPCNT_MAIN         (*(vu32 *)0x04000000)
#define NNS3D_REG_DISPCNT_SUB          (*(vu32 *)0x04001000)
#define NNS3D_REG_BG0CNT_MAIN          (*(vu16 *)0x04000008)
#define NNS3D_REG_BG1CNT_MAIN          (*(vu16 *)0x0400000A)
#define NNS3D_REG_BG0CNT_SUB           (*(vu16 *)0x04001008)
#define NNS3D_REG_BG1CNT_SUB           (*(vu16 *)0x0400100A)
#define NNS3D_REG_MAIN_BASE            ((vu32 *)0x04000000)
#define NNS3D_REG_SUB_BASE             ((vu32 *)0x04001000)
#define NNS3D_REG_BGCNT_AT(base, idx)  (((vu16 *)(base))[idx])
#define NNS3D_REG_VRAMCNT_D            (*(vu8 *)0x04000243)
#define NNS3D_REG_VRAMCNT_H            (*(vu8 *)0x04000248)
#define NNS3D_REG_VRAMCNT_I            (*(vu8 *)0x04000249)

#define NNS3D_REG_DISP3DCNT            (*(vu16 *)0x04000060)
#define NNS3D_REG_EDGE_COLOR           ((void *)0x04000330)
#define NNS3D_REG_FOG_OFFSET           (*(vu16 *)0x0400035C)
#define NNS3D_REG_FOG_TABLE            ((void *)0x04000360)
#define NNS3D_REG_GXFIFO               (*(vu32 *)0x04000400)
#define NNS3D_REG_GXFIFO_PTR           ((void *)0x04000400)
#define NNS3D_REG_MTX_MODE             (*(vu32 *)0x04000440)
#define NNS3D_REG_MTX_POP              (*(vs32 *)0x04000448)
#define NNS3D_REG_MTX_IDENTITY         (*(vu32 *)0x04000454)
#define NNS3D_REG_SHININESS            (*(vs32 *)0x040004D0)
#define NNS3D_REG_GXSTAT               (*(vu32 *)0x04000600)
#define NNS3D_REG_GXSTAT_PTR           ((vu32 *)0x04000600)
#define NNS3D_REG_BLDCNT_AT(addr)      (*(vu16 *)(addr))
#define NNS3D_REG_BLDY_AT(addr)        (*(vu16 *)((addr) + 4))

#define NNS3D_MAIN_BG_VRAM_BASE        0x06000000
#define NNS3D_SUB_BG_VRAM_BASE         0x06200000
#define NNS3D_VRAM_LCDC_CLRIMG_A       0x067E0000u
#define NNS3D_VRAM_LCDC_CLRIMG_B       0x06800000u
#define NNS3D_VRAM_LCDC_CLRIMG_C       0x06820000u
#define NNS3D_VRAM_LCDC_CLRIMG_D       0x06840000u
#define NNS3D_VRAM_LCDC_E_BASE         0x06880000u
#define NNS3D_VRAM_LCDC_F_BASE         0x06890000u
#define NNS3D_VRAM_LCDC_G_BASE         0x06894000u
#define NNS3D_VRAM_LCDC_H_BASE         0x06898000u
#define NNS3D_VRAM_LCDC_I_BASE         0x068A0000u
#define NNS3D_CLEAR_DEPTH_OFFSET       0x20000u

#define NNS3D_TO_PTR(addr)             ((void *)(addr))
#define NNS3D_PTR_TO_U32(ptr)          ((u32)(ptr))
#define NNS3D_PTR_TO_S32(ptr)          ((s32)(ptr))
#define NNS3D_U16_VAL(x)               ((u16)(x))
#define NNS3D_U8_VAL(x)                ((u8)(x))
#define NNS3D_U32_VAL(x)               ((u32)(x))
#define NNS3D_S32_VAL(x)               ((s32)(x))
typedef void (*SndAlarmCallback)(void *arg);

#define NNS3D_FN_TO_PTR(fn)            ((void *)(fn))
#define NNS3D_TO_ALARM_CB(addr)        ((SndAlarmCallback)(addr))
#define NNS3D_READ_U16_VOL(ptr)        (*(const vu16 *)(ptr))
#define NNS3D_CPU_CLEAR32(val, dst, sz) MI_CpuFill32((void *)(val), (u32)(dst), (sz))
#define NNS3D_PTR_ADD_BYTES(base, off) ((u32)((const u8 *)(base) + (off)))

static inline void G3X_WaitGeometryIdle(void)
{
    while (NNS3D_REG_GXSTAT & 0x08000000u) {
    }
}

/* ---- FX / GX / G2 / G3 / G3X Constants ---- */
#define FX_ACOS_MID_INDEX              0x400
#define FX_ACOS_MAX_INDEX              0x800
#define FX_ACOS_SCALE_DIVISOR          0x2000

#define GX_DISPSTAT_VBLANK_IRQ         0x0008u
#define GX_DISPCNT_MODE_MASK           0x00030000u
#define GX_DISPCNT_MODE_SHIFT          16
#define GX_DISPCNT_MODE_NORMAL         0x00010000u
#define GX_DISPCNT_BGMODE_MASK         0x00000007u
#define GX_DISPCNT_CHAR_STEP_MASK      0x07000000
#define GX_DISPCNT_CHAR_STEP_SHIFT     24
#define GX_DISPCNT_SCR_STEP_MASK       0x38000000
#define GX_DISPCNT_SCR_STEP_SHIFT      27
#define GX_DISPCNT_BG_EXTPLTT_BIT      0x40000000u
#define GX_DISPCNT_OBJ_EXTPLTT_BIT     0x80000000u

#define GX_MASTER_BRIGHT_MODE_MASK     0xC000u
#define GX_MASTER_BRIGHT_MODE_UP       0x4000u
#define GX_MASTER_BRIGHT_MODE_DOWN     0x8000u
#define GX_MASTER_BRIGHT_FACTOR_MASK   0x001Fu

#define GX_VRAM_BANK_A                 0x0001u
#define GX_VRAM_BANK_B                 0x0002u
#define GX_VRAM_BANK_AB                0x0003u
#define GX_VRAM_BANK_C                 0x0004u
#define GX_VRAM_BANK_D                 0x0008u
#define GX_VRAM_BANK_CD                0x000Cu
#define GX_VRAM_BANK_E                 0x0010u
#define GX_VRAM_BANK_F                 0x0020u
#define GX_VRAM_BANK_G                 0x0040u
#define GX_VRAM_BANK_FG                0x0060u
#define GX_VRAM_BANK_H                 0x0080u
#define GX_VRAM_BANK_I                 0x0100u

#define GX_VRAMCNT_SUB_OBJ_D           0x84u
#define GX_VRAMCNT_SUB_OBJ_I           0x82u
#define GX_VRAMCNT_SUB_BG_EXTPLTT_H    0x82u
#define GX_VRAMCNT_SUB_OBJ_EXTPLTT_I   0x83u

#define GX_VRAM_SLOT_BG_ADDR           0x0211259E
#define GX_VRAM_SLOT_OBJ_ADDR          0x021125A0
#define GX_VRAM_SLOT_ARM7_ADDR         0x021125A2
#define GX_VRAM_SLOT_TEX_ADDR          0x021125A4
#define GX_VRAM_SLOT_TEXPLTT_ADDR      0x021125A6
#define GX_VRAM_SLOT_CLRIMG_ADDR       0x021125A8
#define GX_VRAM_SLOT_SUB_BG_ADDR       0x021125AE
#define GX_VRAM_SLOT_SUB_OBJ_ADDR      0x021125B0

#define G2_BGCNT_SCR_BASE_MASK         0x1F00
#define G2_BGCNT_SCR_BASE_SHIFT        8
#define G2_BGCNT_CHAR_BASE_MASK        0x003C
#define G2_BGCNT_CHAR_BASE_SHIFT       2
#define G2_BGCNT_DCBMP_BIT             0x0080u
#define G2_BG2CNT_HALFWORD_IDX         6
#define G2_BG3CNT_HALFWORD_IDX         7
#define G2_BLDCNT_BRIGHT_INC           0x0080
#define G2_BLDCNT_BRIGHT_DEC           0x00C0

#define G3OP_MTX_LOAD_4x4              22u
#define G3OP_MTX_LOAD_4x3              23u
#define G3OP_MTX_MULT_4x3              25u
#define G3OP_MTX_MULT_3x3              26u

#define G3_MTXMODE_PROJECTION          0u
#define G3_MTXMODE_POSITION_VECTOR     2u
#define G3_MTXMODE_TEXTURE             3u

#define G3X_GXSTAT_MTX_BUSY_BIT        0x00004000u
#define G3X_GXSTAT_MTX_OVERFLOW_BIT    0x00008000u
#define G3X_GXSTAT_PV_LEVEL_MASK       0x00001F00u
#define G3X_GXSTAT_PV_LEVEL_SHIFT      8
#define G3X_GXSTAT_PJ_LEVEL_MASK       0x00002000u
#define G3X_GXSTAT_PJ_LEVEL_SHIFT      13

#define G3X_DISP3DCNT_FOG_MASK         0x3F40u
#define G3X_DISP3DCNT_FOG_ENABLE       0x0080u
#define G3X_DISP3DCNT_FOG_CLEAR_MASK   0xCF7Fu
#define G3X_EDGE_COLOR_TABLE_SIZE      0x10
#define G3X_FOG_TABLE_SIZE             0x60
#define G3X_SHININESS_TABLE_WORDS      0x20
#define GX_DMA_NOT_USE                 (~0u)
#define GX_EXTPLTT_G_OFFSET_BIAS       0x4000u

/* ---- MATH Constants ---- */
#define MATH_CRC_TABLE_LEN             256u
#define MATH_CRC_BITS_PER_BYTE         8u
#define MATH_POPCNT_MASK1              0x55555555u
#define MATH_POPCNT_MASK2              0x33333333u
#define MATH_POPCNT_MASK4              0x0F0F0F0Fu

/* ---- SND Constants ---- */
#define SND_CMD_START_SEQ              1
#define SND_CMD_PREPARE_SEQ            2
#define SND_CMD_START_PREPARED_SEQ     3
#define SND_CMD_STOP_SEQ               4
#define SND_CMD_PLAYER_PARAM           6
#define SND_CMD_TRACK_PARAM            7
#define SND_CMD_TRACK_MUTE             9
#define SND_CMD_SETUP_PCM              10
#define SND_CMD_SETUP_PSG              11
#define SND_CMD_SETUP_NOISE            12
#define SND_CMD_STOP_TIMER             13
#define SND_CMD_SETUP_ALARM            18
#define SND_CMD_LOCK_CHANNEL           20
#define SND_CMD_UNLOCK_CHANNEL         21
#define SND_CMD_RESET_OUTPUTS          23
#define SND_CMD_SET_CAPTURE            25
#define SND_CMD_SET_CH_VOLUME          26
#define SND_CMD_SET_CH_TIMER           27
#define SND_CMD_SET_MASTER_VOL         30
#define SND_CMD_SET_OUTPUT_SEL         31
#define SND_CMD_SET_MASTER_PAN         32

#define SND_PLAYER_PARAM_TEMPO_OFF     4u
#define SND_PLAYER_PARAM_TEMPO_SIZE    1u
#define SND_PLAYER_PARAM_PAN_OFF       6u
#define SND_PLAYER_PARAM_PAN_SIZE      2u
#define SND_TRACK_PARAM_8_OFF          9u
#define SND_TRACK_PARAM_8_SIZE         1u
#define SND_TRACK_PARAM_16_OFF         12u
#define SND_TRACK_PARAM_16_SIZE        2u

#define SND_PXI_FIFO_TAG               7
#define SND_PXI_SPIN_CYCLES            100u
#define SND_ALARM_COUNT                8
#define SND_MUTEX_ADDR                 0x021185D8
#define SND_TAG_HALF_RANGE             0x80000000u
#define SND_DB_MIN                     (-723)
#define SND_DB_MAX                     0
#define SND_DB_SHIFT_3_THRESH          (-240)
#define SND_DB_SHIFT_2_THRESH          (-120)
#define SND_DB_SHIFT_1_THRESH          (-60)
#define SND_MAIN_RAM_START             0x02000000u

/* ---- Typed Structs ---- */
typedef struct FxSinCosEntry {
    s16 sin_val;              /* +0x00 */
    s16 cos_val;              /* +0x02 */
} FxSinCosEntry;

typedef struct GxVramBankState {
    u16 lcdc_mask;            /* +0x00 */
    u16 bg_mask;              /* +0x02 */
    u16 obj_mask;             /* +0x04 */
    u16 arm7_mask;            /* +0x06 */
    u16 tex_mask;             /* +0x08 */
    u16 tex_pltt_mask;        /* +0x0a */
    u16 clear_img_mask;       /* +0x0c */
    u16 bg_ext_pltt_mask;     /* +0x0e */
    u16 obj_ext_pltt_mask;    /* +0x10 */
    u16 sub_bg_mask;          /* +0x12 */
    u16 sub_obj_mask;         /* +0x14 */
    u16 sub_bg_ext_pltt_mask; /* +0x16 */
    u16 sub_obj_ext_pltt_mask;/* +0x18 */
} GxVramBankState;

typedef struct GxExtPlttLoadState {
    u32 sub_bg_bank;          /* +0x00 */
    u32 obj_vram_base;        /* +0x04 */
    u32 obj_bank;             /* +0x08 */
    u32 bg_offset_bias;       /* +0x0c */
    u32 bg_vram_base;         /* +0x10 */
    u32 bg_bank;              /* +0x14 */
    u32 sub_obj_bank;         /* +0x18 */
} GxExtPlttLoadState;

typedef struct GxTexLoadModeEntry {
    u16 base_block;           /* +0x00 */
    u16 slot_size;            /* +0x02 */
    u16 slot_stride;          /* +0x04 */
} GxTexLoadModeEntry;

typedef struct GxTexLoadState {
    u32 clear_img_bank;       /* +0x00 */
    u32 tex_vram_base;        /* +0x04 */
    u32 tex_pltt_base;        /* +0x08 */
    u32 tex_pltt_bank;        /* +0x0c */
    u32 clear_img_base;       /* +0x10 */
    u32 tex_bank;             /* +0x14 */
    u32 tex_slot_size;        /* +0x18 */
    u32 tex_slot_stride;      /* +0x1c */
} GxTexLoadState;

typedef struct SndCommandNode {
    struct SndCommandNode *next; /* +0x00 */
    u32 id;                      /* +0x04 */
    u32 word0;                   /* +0x08 */
    u32 word1;                   /* +0x0c */
    u32 word2;                   /* +0x10 */
    u32 word3;                   /* +0x14 */
} SndCommandNode;

typedef struct SndCommandQueue {
    SndCommandNode *free_head;    /* +0x00 */
    u32 finished_tag;             /* +0x04 */
    SndCommandNode *waiting_head; /* +0x08 */
    SndCommandNode *waiting_tail; /* +0x0c */
    SndCommandNode *free_tail;    /* +0x10 */
    u32 _reserved14[3];           /* +0x14..+0x1f */
    u32 current_tag;              /* +0x20 */
} SndCommandQueue;

typedef struct SndAlarmSlot {
    SndAlarmCallback callback;    /* +0x00 */
    void *arg;                    /* +0x04 */
    u8 generation;                /* +0x08 */
    u8 _pad09[3];                 /* +0x09..+0x0b */
} SndAlarmSlot;

typedef struct SndPlayerSharedWork {
    s16 local_vars[16];           /* +0x00..+0x1f */
    u32 tick_counter;             /* +0x20 */
} SndPlayerSharedWork;

typedef struct SndSharedWork {
    u32 channel_status;              /* +0x00 */
    u32 player_status;               /* +0x04 */
    u32 _reserved08[6];              /* +0x08..+0x1f */
    SndPlayerSharedWork players[16]; /* +0x20..+0x25f */
    s16 global_vars[16];             /* +0x260..+0x27f */
} SndSharedWork;

typedef struct SndWaveArcLink {
    void *wave_arc;                  /* +0x00 */
    struct SndWaveArcLink *next;     /* +0x04 */
} SndWaveArcLink;

typedef struct SndBankData {
    u32 _header[6];                  /* +0x00..+0x17 */
    SndWaveArcLink *wave_arc_link;   /* +0x18 */
    u32 _reserved1c[7];              /* +0x1c..+0x37 */
    s32 entry_count;                 /* +0x38 */
    u32 entry_offsets[1];            /* +0x3c.. */
} SndBankData;

typedef struct SndWaveRange {
    s32 start;                       /* +0x00 */
    s32 end;                         /* +0x04 */
} SndWaveRange;

/* ---- Global Data Symbol Bridges (exact twin relocation names) ---- */
#define g_FxSinCosTable                DAT_020ed83c
#define g_GxTexPlttBaseTable           data_020f1940
#define g_GxTexLoadModeTable           DAT_020f1950
#define g_SndDecibelSquareTable        DAT_020f21d4
#define g_GxDispOnFlag                 DAT_020f96e0
#define g_GxDispOnFlagPtr              data_020f96e0
#define g_GxDefaultDmaChannel          DAT_020f96e4
#define g_GxSavedDispMode              DAT_02112598
#define g_GxSavedDispModePtr           data_02112598
#define g_GxVramBankState              DAT_0211259c
#define g_GxVramLcdcMask               D_0211259c
#define g_GxVramBankTable              G_0211259C
#define g_GxExtPlttState               DAT_021125b8
#define g_GxTexLoadState               DAT_021125d4
#define g_GxTexPlttState               data_021125d4
#define g_SndInitialized               D_021185d4
#define g_SndMutex                     D_021185d8
#define g_SndCmdQueue                  DAT_02118600
#define g_SndAlarmTable                DAT_0211a0e0
#define g_SndSharedWork                DAT_0211a140

extern const FxSinCosEntry DAT_020ed83c[];
extern const u16 data_020f1940[];
extern const GxTexLoadModeEntry DAT_020f1950[];
extern const u8 DAT_020f21d4[];
extern u16 DAT_020f96e0;
extern u16 data_020f96e0[];
extern u32 DAT_020f96e4;
extern u16 DAT_02112598;
extern u16 data_02112598[];
extern GxVramBankState DAT_0211259c;
extern u16 D_0211259c;
extern GxVramBankState G_0211259C;
extern GxExtPlttLoadState DAT_021125b8;
extern GxTexLoadState DAT_021125d4;
extern GxTexLoadState data_021125d4;
extern s32 D_021185d4;
extern s32 D_021185d8;
extern SndCommandQueue DAT_02118600;
extern SndAlarmSlot DAT_0211a0e0[];
extern SndSharedWork *DAT_0211a140;

/* ---- External Callee Symbol Bridges ---- */
#define GXi_EnableBanksForLCDC         FUN_0205cfdc
#define GXi_DisableVramBank            FUN_0205dcf8
#define GXi_DisableVramBankEx          func_0205dcf8
#define GXi_ResetVramBank              func_0205de00
#define GX_DisableBankForBGExtPltt     FUN_0205dd2c
#define GX_DisableBankForOBJExtPltt    FUN_0205dd50
#define GXS_DisableBankForBGExtPltt    FUN_0205ddb0
#define GXS_DisableBankForOBJExtPltt   FUN_0205ddd8
#define G3Xi_SendFlushCommand          FUN_0205ea38
#define G3i_SendMtx43Words             FUN_0205fc58
#define G3i_SendMtx44Words             FUN_0205fc7c
#define MI_DmaFill32                   FUN_02064d58
#define MI_DmaFill32Async              FUN_02064eb4
#define MI_DmaCopy32Async              FUN_02064f78
#define MI_Copy32B                     FUN_02065630
#define OS_InitMutex                   FUN_02067184
#define OS_LockMutexAddr               FUN_0206719c
#define OS_UnlockMutexAddr             FUN_02067220
#define DC_InvalidateRange             FUN_020673d4
#define DC_StoreRange                  FUN_020673f0
#define PXI_SetFifoRecvCallback        FUN_02068850
#define PXI_IsCallbackReady            FUN_0206889c
#define PXI_SendWordByFifo             FUN_020688c0
#define SND_CommandModuleInit          FUN_0206998c
#define SND_RecvCommandReply           FUN_02069a60
#define SND_AllocCommand               FUN_02069b70
#define SND_PxiRecvCallback            FUN_02069f68
#define SND_IsCommandReady             FUN_0206a05c

extern void FUN_0205cfdc(u32 mask);
extern u32 FUN_0205dcf8(s32 slot_addr);
extern u32 func_0205dcf8(s32 slot_addr);
extern u32 func_0205de00(s32 slot_addr);
extern s32 FUN_0205dd2c(void);
extern u32 FUN_0205dd50(void);
extern u32 FUN_0205ddb0(void);
extern u32 FUN_0205ddd8(void);
extern void FUN_0205ea38(void *fifo_ptr);
extern void FUN_0205fc58(const void *mtx, void *fifo_ptr);
extern void FUN_0205fc7c(const void *mtx, void *fifo_ptr);
extern void FUN_02064d58(u32 dma_no, void *dest, u32 data, u32 size);
extern void FUN_02064eb4(u32 dma_no, void *dest, u32 data, u32 size, void *cb, void *arg);
extern void FUN_02064f78(u32 dma_no, const void *src, void *dest, u32 size, void *cb, void *arg);
extern void FUN_02065630(const void *src, void *dest);
extern void FUN_02067184(void *mutex);
extern void FUN_0206719c(s32 mutex_addr);
extern void FUN_02067220(s32 mutex_addr);
extern void FUN_020673d4(const void *start_addr, u32 nbytes);
extern void FUN_020673f0(const void *start_addr, u32 nbytes);
extern void FUN_02068850(s32 fifotag, void *callback);
extern s32 FUN_0206889c(s32 fifotag, s32 proc);
extern s32 FUN_020688c0(s32 fifotag, u32 data, s32 err);
extern void FUN_0206998c(void);
extern s32 FUN_02069a60(s32 wait);
extern SndCommandNode *FUN_02069b70(s32 flags);
extern void FUN_02069f68(void);
extern s32 FUN_0206a05c(void);

/* ---- Batch 14C Domain Function Bridges (120 ARM-mode functions) ---- */

/* FX Inverse Trig (1) */
#define FX_AcosIdx                     FUN_0205cc08

/* GX Display & Brightness (5) */
#define GX_VBlankIntr                  FUN_0205cdd4
#define GX_DispOff                     FUN_0205ce08
#define GX_DispOn                      FUN_0205ce44
#define GXS_SetGraphicsMode            FUN_0205cef4
#define GXi_GetMasterBright            FUN_0205cf38

/* GX VRAM Bank Control (16) */
#define GX_SetBankForLCDC              FUN_0205dac0
#define GX_SetBankForSubOBJ            FUN_0205db88
#define GX_SetBankForSubBGExtPltt      FUN_0205dbf8
#define GX_SetBankForSubOBJExtPltt     FUN_0205dc78
#define GX_DisableBankForTex           FUN_0205dd74
#define GX_DisableBankForTexPltt       FUN_0205dd88
#define GX_DisableBankForClearImage    FUN_0205dd9c
#define GX_ResetBankForBG              FUN_0205dee0
#define GX_ResetBankForOBJ             FUN_0205def4
#define GX_ResetBankForTex             FUN_0205df50
#define GX_ResetBankForTexPltt         FUN_0205df64
#define GX_ResetBankForClearImage      FUN_0205df78
#define GX_ResetBankForARM7            FUN_0205df8c
#define GX_ResetBankForSubBG           FUN_0205dfb4
#define GX_ResetBankForSubOBJ          FUN_0205dfc8
#define GX_GetBankForBGExtPltt         FUN_0205e02c

/* G2 / G2S 2D BG Pointers & Blending (15) */
#define G2_GetBG0ScrPtr                FUN_0205e03c
#define G2S_GetBG0ScrPtr               FUN_0205e070
#define G2_GetBG1ScrPtr                FUN_0205e090
#define G2S_GetBG1ScrPtr               FUN_0205e0c4
#define G2S_GetBG2ScrPtr               FUN_0205e168
#define G2S_GetBG3ScrPtr               FUN_0205e260
#define G2_GetBG0CharPtr               FUN_0205e2d4
#define G2S_GetBG0CharPtr              FUN_0205e308
#define G2_GetBG1CharPtr               FUN_0205e328
#define G2S_GetBG1CharPtr              FUN_0205e35c
#define G2_GetBG2CharPtr               FUN_0205e37c
#define G2S_GetBG2CharPtr              FUN_0205e3cc
#define G2_GetBG3CharPtr               FUN_0205e40c
#define G2S_GetBG3CharPtr              FUN_0205e464
#define G2x_ChangeBlendBrightness      FUN_0205e4c8

/* G3 / G3X 3D Geometry Engine (12) */
#define G3_LoadMtx44                   FUN_0205e534
#define G3_LoadMtx43                   FUN_0205e550
#define G3_MultMtx43                   FUN_0205e56c
#define G3_MultMtx33                   FUN_0205e588
#define G3X_ResetFlush                 FUN_0205e71c
#define G3X_ResetMtxStack              FUN_0205e7dc
#define G3X_SetFog                     FUN_0205e86c
#define G3X_SetFogTable                FUN_0205e924
#define G3X_ClearToonAndFogTables      FUN_0205e938
#define G3X_GetMtxStackLevelPV         FUN_0205e9d8
#define G3X_GetMtxStackLevelPJ         FUN_0205ea08
#define G3_PerspectiveW                FUN_0205eacc

/* GX VRAM Loaders (14) */
#define GX_BeginLoadBGExtPltt          FUN_0205f41c
#define GX_LoadBGExtPltt               FUN_0205f4bc
#define GX_BeginLoadOBJExtPltt         FUN_0205f574
#define GX_LoadOBJExtPltt              FUN_0205f5bc
#define GXS_BeginLoadBGExtPltt         FUN_0205f66c
#define GXS_LoadBGExtPltt              FUN_0205f684
#define GXS_BeginLoadOBJExtPltt        FUN_0205f728
#define GXS_LoadOBJExtPltt             FUN_0205f740
#define GX_BeginLoadTex                FUN_0205f7e4
#define GX_BeginLoadTexPltt            FUN_0205f9cc
#define GX_LoadTexPltt                 FUN_0205fa00
#define GX_BeginLoadClearImage         FUN_0205fab0
#define GX_LoadClearImageColor         FUN_0205fb40
#define GX_LoadClearImageDepth         FUN_0205fba8

/* MATH Bit & CRC Utilities (6) */
#define MATH_CountPopulation           FUN_0205fc98
#define MATH_CRC8InitTable             FUN_0205fcdc
#define MATH_CRC8Update                FUN_0205fd1c
#define MATH_CRC16InitTable            FUN_0205fd54
#define MATH_CRC16Update               FUN_0205fd98
#define MATH_CRC32InitTable            FUN_0205fdd8

/* SND Commands (26) */
#define SND_StartSeq                   FUN_020694f0
#define SND_PrepareSeq                 FUN_02069510
#define SND_StartPreparedSeq           FUN_02069538
#define SND_StopSeq                    FUN_02069558
#define SND_SetPlayerPan               FUN_02069578
#define SND_SetPlayerTempoRatio        FUN_02069590
#define SND_SetupChannelPcm            FUN_020695a8
#define SND_SetupChannelPsg            FUN_020695d0
#define SND_SetTrackParam16            FUN_020695f0
#define SND_SetTrackParam8             FUN_0206960c
#define SND_SetTrackMute               FUN_02069628
#define SND_SetupChannelNoise          FUN_02069650
#define SND_StopTimer                  FUN_02069678
#define SND_SetupAlarm                 FUN_020696dc
#define SND_SetChannelVolume           FUN_0206971c
#define SND_SetChannelTimer            FUN_0206973c
#define SND_LockChannel                FUN_0206975c
#define SND_UnlockChannel              FUN_02069784
#define SND_SetMasterVolume            FUN_020697f0
#define SND_SetOutputSelector          FUN_02069810
#define SND_SetMasterPan               FUN_02069830
#define SND_ResetOutputs               FUN_02069850
#define SND_SetCapture                 FUN_02069870
#define SND_PushPlayerParamCmd         FUN_02069898
#define SND_PushTrackParamCmd          FUN_020698c0
#define SND_PushCommand                FUN_020698e8

/* SND Core Init / Mutex / Queue / Sync (12) */
#define SND_Init                       FUN_0206992c
#define SND_LockMutex                  FUN_02069964
#define SND_UnlockMutex                FUN_02069978
#define SND_EnqueueCommand             FUN_02069bf8
#define SND_WaitForCommandProc         FUN_02069dec
#define SND_GetCurrentCommandTag       FUN_02069e58
#define SND_IsFinishedCommandTag       FUN_02069e84
#define SND_CountFreeCommand           FUN_02069ed4
#define SND_CountWaitingCommand        FUN_02069f10
#define SND_CommandInit                FUN_02069f8c
#define SND_SendCommandPxi             FUN_02069fec
#define SND_PopFreeCommand             FUN_0206a014

/* SND Alarm Table (4) */
#define SND_AlarmInit                  FUN_0206a09c
#define SND_AlarmCancel                FUN_0206a0cc
#define SND_AlarmSetCallback           FUN_0206a0ec
#define SND_AlarmDispatch              FUN_0206a11c

/* SND Shared Driver Info & Volume LUT (5) */
#define SND_GetPlayerStatus            FUN_0206a160
#define SND_GetPlayerLocalVariable     FUN_0206a18c
#define SND_GetPlayerGlobalVariable    FUN_0206a1d4
#define SND_GetChannelStatus           FUN_0206a210
#define SND_CalcDecibelSquare          FUN_0206a2b4

/* SND Bank Wave Archive Helpers (4) */
#define SND_ClearBankWaveLinks         FUN_0206a488
#define SND_MakeEmptyWaveRange         FUN_0206a4d0
#define SND_GetBankEntryCount          FUN_0206a6a0
#define SND_GetBankEntry               FUN_0206a6dc

/* ---- Prototypes for Batch 14C Functions ---- */
extern u16 FUN_0205cc08(s32 cos_val);
extern u32 FUN_0205cdd4(s32 enable);
extern void FUN_0205ce08(void);
extern void FUN_0205ce44(void);
extern void FUN_0205cef4(u32 bg_mode);
extern s32 FUN_0205cf38(const vu16 *bright_reg);
extern void FUN_0205dac0(u32 bank_mask);
extern void FUN_0205db88(s32 bank_mask);
extern void FUN_0205dbf8(u16 bank_mask);
extern void FUN_0205dc78(u16 bank_mask);
extern u32 FUN_0205dd74(void);
extern u32 FUN_0205dd88(void);
extern u32 FUN_0205dd9c(void);
extern u32 FUN_0205dee0(void);
extern u32 FUN_0205def4(void);
extern u32 FUN_0205df50(void);
extern u32 FUN_0205df64(void);
extern u32 FUN_0205df78(void);
extern u32 FUN_0205df8c(void);
extern u32 FUN_0205dfb4(void);
extern u32 FUN_0205dfc8(void);
extern s32 FUN_0205e02c(void);
extern void *FUN_0205e03c(void);
extern void *FUN_0205e070(void);
extern void *FUN_0205e090(void);
extern void *FUN_0205e0c4(void);
extern void *FUN_0205e168(void);
extern void *FUN_0205e260(void);
extern void *FUN_0205e2d4(void);
extern void *FUN_0205e308(void);
extern void *FUN_0205e328(void);
extern void *FUN_0205e35c(void);
extern void *FUN_0205e37c(void);
extern void *FUN_0205e3cc(void);
extern void *FUN_0205e40c(void);
extern void *FUN_0205e464(void);
extern void FUN_0205e4c8(u32 reg_addr, s32 plane_mask, s32 brightness);
extern void FUN_0205e534(const MtxFx44 *mtx);
extern void FUN_0205e550(const MtxFx43 *mtx);
extern void FUN_0205e56c(const MtxFx43 *mtx);
extern void FUN_0205e588(const MtxFx33 *mtx);
extern void FUN_0205e71c(void);
extern void FUN_0205e7dc(void);
extern void FUN_0205e86c(s32 enable, u32 fog_mode, u32 fog_slope, u32 fog_offset);
extern void FUN_0205e924(const void *fog_table);
extern void FUN_0205e938(void);
extern s32 FUN_0205e9d8(u32 *out_level);
extern s32 FUN_0205ea08(u32 *out_level);
extern void FUN_0205eacc(fx32 fovy_sin, fx32 fovy_cos, fx32 aspect, fx32 near_z,
                         fx32 far_z, fx32 scale_w, s32 draw, MtxFx44 *out_mtx);
extern void FUN_0205f41c(void);
extern void FUN_0205f4bc(const void *src, u32 dest_offset, u32 size);
extern void FUN_0205f574(void);
extern void FUN_0205f5bc(const void *src, u32 dest_offset, u32 size);
extern void FUN_0205f66c(void);
extern void FUN_0205f684(const void *src, u32 dest_offset, u32 size);
extern void FUN_0205f728(void);
extern void FUN_0205f740(const void *src, u32 dest_offset, u32 size);
extern void FUN_0205f7e4(void);
extern void FUN_0205f9cc(void);
extern void FUN_0205fa00(const void *src, u32 dest_offset, u32 size);
extern void FUN_0205fab0(void);
extern void FUN_0205fb40(const void *src, u32 size);
extern void FUN_0205fba8(const void *src, u32 size);
extern u32 FUN_0205fc98(u32 bits);
extern void FUN_0205fcdc(u8 *table, u32 poly);
extern void FUN_0205fd1c(const u8 *table, u8 *state, const u8 *data, u32 length);
extern void FUN_0205fd54(u16 *table, u32 poly);
extern void FUN_0205fd98(const u16 *table, u16 *state, const u8 *data, u32 length);
extern void FUN_0205fdd8(u32 *table, u32 poly);
extern void FUN_020694f0(u32 player_no);
extern void FUN_02069510(u32 player_no, u32 seq_base, u32 seq_offset, s32 bank_addr);
extern void FUN_02069538(u32 player_no);
extern void FUN_02069558(u32 player_no, u32 fade_frames);
extern void FUN_02069578(u32 player_no, u32 pan_val);
extern void FUN_02069590(u32 player_no, u32 tempo_ratio);
extern void FUN_020695a8(u32 ch_no, u32 format_flags, u32 wave_addr);
extern void FUN_020695d0(u32 ch_no, u32 duty_flags);
extern void FUN_020695f0(u32 player_no, u32 track_bitmask, u32 param_val, u32 unused_arg);
extern void FUN_0206960c(u32 player_no, u32 track_bitmask, u32 param_val, u32 unused_arg);
extern void FUN_02069628(u32 player_no, u32 track_bitmask, u32 mute_flag);
extern void FUN_02069650(u32 ch_no, u32 vol_flags, u32 pan_flags, s32 timer_val);
extern void FUN_02069678(u32 ch_bitmask, u32 cap_bitmask, u32 alarm_bitmask, u32 flags);
extern void FUN_020696dc(u32 alarm_no, u32 tick_delay, u32 tick_period, s32 callback_addr, u32 callback_arg);
extern void FUN_0206971c(u32 ch_bitmask, u32 vol_param);
extern void FUN_0206973c(u32 ch_bitmask, u32 timer_val);
extern void FUN_0206975c(u32 ch_bitmask, u32 flags, u32 lock_id);
extern void FUN_02069784(u32 ch_bitmask, u32 flags);
extern void FUN_020697f0(u32 volume, u32 flags);
extern void FUN_02069810(u32 left_out, u32 right_out);
extern void FUN_02069830(u32 pan_val, u32 flags);
extern void FUN_02069850(u32 flags);
extern void FUN_02069870(u32 cap_no, u32 buf_addr, u32 len_words, s32 flags);
extern void FUN_02069898(u32 player_no, u32 field_offset, u32 field_val, s32 field_size);
extern void FUN_020698c0(u32 player_no, u32 track_bitmask, u32 field_offset, u32 field_val, u32 field_size);
extern void FUN_020698e8(s32 cmd_id, u32 val_a, u32 val_b, u32 val_c, u32 val_d);
extern void FUN_0206992c(void);
extern void FUN_02069964(void);
extern void FUN_02069978(void);
extern void FUN_02069bf8(SndCommandNode *cmd);
extern void FUN_02069dec(u32 target_tag);
extern u32 FUN_02069e58(void);
extern u32 FUN_02069e84(u32 requested_tag);
extern u32 FUN_02069ed4(void);
extern u32 FUN_02069f10(void);
extern void FUN_02069f8c(void);
extern void FUN_02069fec(void);
extern SndCommandNode *FUN_0206a014(void);
extern void FUN_0206a09c(void);
extern u32 FUN_0206a0cc(u32 alarm_no);
extern u8 FUN_0206a0ec(s32 alarm_no, s32 callback_addr, s32 callback_arg);
extern void FUN_0206a11c(s32 alarm_token);
extern u32 FUN_0206a160(void);
extern s32 FUN_0206a18c(u32 player_no, u32 var_no);
extern s32 FUN_0206a1d4(u32 var_no);
extern u32 FUN_0206a210(void);
extern u16 FUN_0206a2b4(s32 decibel);
extern void FUN_0206a488(SndBankData *bank);
extern SndWaveRange FUN_0206a4d0(void);
extern s32 FUN_0206a6a0(const SndBankData *bank);
extern u32 FUN_0206a6dc(const SndBankData *bank, u32 entry_idx);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_NNS_G3D_H */
