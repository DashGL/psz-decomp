/* Clean-room structs, constants, codegen-neutral helpers, and symbol bridges
 * for Phantasy Star Zero Batch 20A ARM-mode tail subsystems
 * (0x02000000..0x0206cfff): MSL_C runtime, NitroSystem (NNS_Snd/Fnd/G2d/G3d/Gfd),
 * NitroWiFi (CPS/WCM), and NitroSDK 4.2 (WM/CARD/CTRDG/MATH/FS/FX/MTX/GX/G3X/
 * MB/MI/OS/PXI/SND/TP).
 */
#ifndef PSZ_ARM_TAIL_V1_H
#define PSZ_ARM_TAIL_V1_H

/* Override nitro_sdk.h declarations where Batch 20A defines or calls the
 * true NitroSDK ABI or richer typed struct pointers without modifying
 * any existing header in include/.
 */
#define FUN_020654b4 _at1_orig_FUN_020654b4
#define FUN_02065510 _at1_orig_FUN_02065510
#define FUN_0206557c _at1_orig_FUN_0206557c
#define FUN_02057d30 _at1_orig_FUN_02057d30
#define FUN_02057d80 _at1_orig_FUN_02057d80
#define FUN_02057ed4 _at1_orig_FUN_02057ed4
#define FUN_02059cd4 _at1_orig_FUN_02059cd4
#define FUN_02059ffc _at1_orig_FUN_02059ffc
#define FUN_0205a624 _at1_orig_FUN_0205a624
#define FUN_0205b300 _at1_orig_FUN_0205b300
#define FUN_0205c520 _at1_orig_FUN_0205c520
#define FUN_020654dc _at1_orig_FUN_020654dc
#define FUN_02065774 _at1_orig_FUN_02065774
#define FUN_0206740c _at1_orig_FUN_0206740c
#define FUN_020683d4 _at1_orig_FUN_020683d4
#define FUN_020683e8 _at1_orig_FUN_020683e8
#define FUN_02068444 _at1_orig_FUN_02068444
#define FUN_02068658 _at1_orig_FUN_02068658
#define FUN_02003f38 _at1_orig_FUN_02003f38
#define FUN_02012748 _at1_orig_FUN_02012748
#define FUN_02057388 _at1_orig_FUN_02057388
#define FUN_0205a150 _at1_orig_FUN_0205a150
#define FUN_0206552c _at1_orig_FUN_0206552c
#define FUN_02065668 _at1_orig_FUN_02065668
#define FUN_020656b8 _at1_orig_FUN_020656b8
#define FUN_0205c600 _at1_orig_FUN_0205c600
#define FUN_0205c638 _at1_orig_FUN_0205c638
#include <psz_core.h>
#undef FUN_020654b4
#undef FUN_02065510
#undef FUN_0206557c
#undef FUN_02057d30
#undef FUN_02057d80
#undef FUN_02057ed4
#undef FUN_02059cd4
#undef FUN_02059ffc
#undef FUN_0205a624
#undef FUN_0205b300
#undef FUN_0205c520
#undef FUN_020654dc
#undef FUN_02065774
#undef FUN_0206740c
#undef FUN_020683d4
#undef FUN_020683e8
#undef FUN_02068444
#undef FUN_02068658
#undef FUN_02003f38
#undef FUN_02012748
#undef FUN_02057388
#undef FUN_0205a150
#undef FUN_0206552c
#undef FUN_02065668
#undef FUN_020656b8
#undef FUN_0205c600
#undef FUN_0205c638

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================================
 * Codegen-neutral primitive & pointer helpers (keeps .c bodies E1/E2/W7-free)
 * ========================================================================== */

typedef volatile u8  At1Vu8;
typedef volatile u16 At1Vu16;
typedef volatile u32 At1Vu32;
typedef volatile u64 At1Vu64;
typedef volatile s32 At1Vs32;

#define AT1_S8(v)                       ((s8)(v))
#define AT1_U8(v)                       ((u8)(v))
#define AT1_S16(v)                      ((s16)(v))
#define AT1_U16(v)                      ((u16)(v))
#define AT1_S32(v)                      ((s32)(v))
#define AT1_U32(v)                      ((u32)(v))
#define AT1_S64(v)                      ((s64)(v))
#define AT1_U64(v)                      ((u64)(v))
#define AT1_INT(v)                      ((int)(v))
#define AT1_PTR(v)                      ((void *)(v))
#define AT1_CPTR(v)                     ((const void *)(v))
#define AT1_CHAR_PTR(v)                 ((char *)(v))
#define AT1_U8_PTR(v)                   ((u8 *)(v))
#define AT1_CU8_PTR(v)                  ((const u8 *)(v))
#define AT1_U16_PTR(v)                  ((u16 *)(v))
#define AT1_CU16_PTR(v)                 ((const u16 *)(v))
#define AT1_U32_PTR(v)                  ((u32 *)(v))
#define AT1_CU32_PTR(v)                 ((const u32 *)(v))
#define AT1_S32_PTR(v)                  ((s32 *)(v))
#define AT1_FN_PTR(fn)                  ((void *)(fn))
#define AT1_ADD_BYTES(p, off)           ((void *)((char *)(p) + (off)))
#define AT1_U8_AT(p, off)               (*(u8 *)((char *)(p) + (off)))
#define AT1_U16_AT(p, off)              (*(u16 *)((char *)(p) + (off)))
#define AT1_S32_AT(p, off)              (*(s32 *)((char *)(p) + (off)))
#define AT1_U32_AT(p, off)              (*(u32 *)((char *)(p) + (off)))
#define AT1_PTR_AT(p, off)              (*(void **)((char *)(p) + (off)))
#define AT1_VOL_U8(lval)                (*(volatile u8 *)&(lval))
#define AT1_VOL_U16(lval)               (*(volatile u16 *)&(lval))
#define AT1_VOL_U32(lval)               (*(volatile u32 *)&(lval))
#define AT1_BOOL(expr)                  ((expr) ? 1 : 0)
#define AT1_BOOL_NEZ(expr)              (((expr) ? 1 : 0) != 0)
#define AT1_ALIGN32(v)                  (((v) + 0x1fu) & ~0x1fu)
#define AT1_ALIGN32_PLUS32(v)           (((v) + 0x3fu) & ~0x1fu)

/* ============================================================================
 * Shared ARM9 Hardware MMIO & Boot-Area Registers
 * ========================================================================== */

#define AT1_REG_BG0CNT                  (*(At1Vu16 *)0x04000008u)
#define AT1_REG_BG0HOFS_VOFS            (*(At1Vu32 *)0x04000010u)
#define AT1_REG_VCOUNT                  (*(At1Vu16 *)0x04000006u)
#define AT1_REG_DISP3DCNT               (*(At1Vu16 *)0x04000060u)
#define AT1_REG_TM1CNT_H                (*(At1Vu16 *)0x04000106u)
#define AT1_REG_KEYINPUT                (*(At1Vu16 *)0x04000130u)
#define AT1_REG_VRAMCNT_C               (*(At1Vu8 *)0x04000242u)
#define AT1_REG_VRAMCNT_D               (*(At1Vu8 *)0x04000243u)
#define AT1_REG_VRAMCNT_H               (*(At1Vu8 *)0x04000248u)
#define AT1_REG_VRAMCNT_I               (*(At1Vu8 *)0x04000249u)
#define AT1_REG_CLEAR_COLOR             (*(At1Vu32 *)0x04000350u)
#define AT1_REG_CLEAR_DEPTH             (*(At1Vu16 *)0x04000354u)
#define AT1_REG_CLRIMAGE_OFFSET         (*(At1Vu16 *)0x04000356u)
#define AT1_REG_FOG_COLOR               (*(At1Vu32 *)0x04000358u)
#define AT1_REG_FOG_OFFSET              (*(At1Vu16 *)0x0400035cu)
#define AT1_REG_POLY_ATTR               (*(At1Vu32 *)0x040004a4u)
#define AT1_REG_TEXIMAGE_PARAM          (*(At1Vu32 *)0x040004a8u)
#define AT1_REG_PLTT_BASE               (*(At1Vu32 *)0x040004acu)
#define AT1_REG_SWAP_BUFFERS            (*(At1Vu32 *)0x04000504u)
#define AT1_REG_GXSTAT                  (*(At1Vu32 *)0x04000600u)
#define AT1_REG_KEYXY                   (*(At1Vu16 *)0x027fffa8u)
static inline void At1_SetDtcmIrqCheckFlag(u32 mask)
{
    At1Vu32 *dtcm = (At1Vu32 *)0x027e0000u;
    dtcm[0xffe] |= mask;
}

#define AT1_GXSTAT_BUSY_BIT             0x08000000u
#define AT1_GXSTAT_FIFO_IRQ_MASK        0xc0000000u
#define AT1_GXSTAT_FIFO_IRQ_LESS_HALF   0x40000000u
#define AT1_GXSTAT_FIFO_IRQ_EMPTY       0x80000000u
#define AT1_GXSTAT_FIFO_UNDER_HALF_BIT  0x00008000u
#define AT1_GXSTAT_FIFO_STATUS_SHIFT    24
#define AT1_GXSTAT_FIFO_STATUS_MASK     0x07000000u
#define AT1_GXSTAT_FIFO_LESS_HALF_FLAG  2u
#define AT1_G3X_IsGeometryBusy()        (AT1_REG_GXSTAT & AT1_GXSTAT_BUSY_BIT)
#define AT1_MI_IsGxFifoWaiting()        ((((AT1_REG_GXSTAT & AT1_GXSTAT_FIFO_STATUS_MASK) >> AT1_GXSTAT_FIFO_STATUS_SHIFT) & AT1_GXSTAT_FIFO_LESS_HALF_FLAG) == 0)

/* ============================================================================
 * Batch 1: WCM (0x020300a4..0x020301ac)
 * ========================================================================== */

#define WCM_MAIN_THREAD_TAG_ADDR        0x01ff81ccu
#define WCM_IND_DCF_SEND_DONE           18
#define WCM_LINK_LEVEL_RING_SIZE        16
#define WCM_LINK_LEVEL_INACTIVE_OFFSET  25
#define WCM_BSSID_LEN                   6

typedef struct At1WcmDcfMutex {
    u32 _pad00[2];            /* +0x00..+0x07 */
    u32 owner_tag;            /* +0x08 */
    u32 lock_count;           /* +0x0c */
} At1WcmDcfMutex;

typedef struct At1WcmIndMessage {
    u16 api_id;               /* +0x00 */
    u16 err_code;             /* +0x02 */
} At1WcmIndMessage;

#define g_WcmMainThreadTag              DAT_01ff81cc
#define g_WcmWorkWords                  ((u32 *)G_02108C10)
#define g_WcmDcfWaitQueue               ((void *)G_02108C14)
#define g_WcmLinkLevelCount             DAT_02108c3c
#define g_WcmLinkLevelRing              DAT_02108c40

extern char DAT_01ff81cc[];
extern char G_02108C10[];
extern char G_02108C14[];
extern u8 DAT_02108c3c;
extern u8 DAT_02108c40[];

#define WCMi_NotifyDcfSendIdle          FUN_0202e8cc
#define WCMi_DcfSendDoneCallback        FUN_020300a4
#define WCMi_TryLockDcfMutex            FUN_020300f8
#define WCMi_UnlockDcfMutex             FUN_02030148
#define WCMi_CompareBssid               FUN_02030180
#define WCMi_UpdateLinkLevel            FUN_020301ac

extern void FUN_0202e8cc(void);
extern void FUN_020300a4(At1WcmIndMessage *message);
extern int  FUN_020300f8(At1WcmDcfMutex *mutex);
extern void FUN_02030148(At1WcmDcfMutex *mutex);
extern int  FUN_02030180(const u8 *bssid_a, const u8 *bssid_b);
extern void FUN_020301ac(int link_flags);

/* ============================================================================
 * Batch 1: MSL Decimal (0x02002650, 0x0200716c)
 * ========================================================================== */

typedef struct At1MslDecimal {
    char sign;                /* +0x00 */
    char unused_pad;          /* +0x01 */
    s16 exponent;             /* +0x02 */
    struct {
        u8 length;            /* +0x04 */
        u8 text[36];          /* +0x05 */
    } sig;
} At1MslDecimal;

typedef struct At1MslDigitDecimal {
    char sign;                /* +0x00 */
    s16 exponent;             /* +0x02 */
    u8 length;                /* +0x04 */
    u8 digits[32];            /* +0x05 */
} At1MslDigitDecimal;

#define MSL_RoundDecimal                FUN_02002650
#define MSLi_DecimalCarryRound          FUN_02006e8c
#define MSL_DecimalFromDigits           FUN_0200716c

extern void FUN_02002650(At1MslDecimal *dec, int new_length);
extern void FUN_02006e8c(void *dec, u8 len);
extern void FUN_0200716c(At1MslDigitDecimal *dec, s8 *digit_str, s16 exponent);

/* ============================================================================
 * Batch 1: CPS DNS Resolver (0x02025a90)
 * ========================================================================== */

#define g_CpsDnsServers                 DAT_021070b4
#define g_CpsRngWords                   DAT_02107054

extern int DAT_021070b4[];
#ifndef AT1_CPS_USE_STATE_STRUCT
extern u64 DAT_02107054[];

static inline u32 At1_CpsRngNextU32(void)
{
    g_CpsRngWords[13] = g_CpsRngWords[14] * g_CpsRngWords[13] + g_CpsRngWords[15];
    return (u32)(g_CpsRngWords[13] >> 32);
}
#endif

#define AT1_CPS_RAND_PORT()             ((u16)((((u64)At1_CpsRngNextU32() * 0x10000ULL) >> 32)))
#define CPSi_ParseNumericIp             FUN_02025990
#define CPSi_QueryDnsServer             FUN_02025a2c
#define CPS_Resolve                     FUN_02025a90

extern int FUN_02025990(void *hostname, int *out_addr);
extern int FUN_02025a2c(void *hostname, int dns_server, u16 src_port);
extern int FUN_02025a90(void *hostname);

/* ============================================================================
 * Batch 1: NitroSDK WM (0x02053fd4, 0x02054fdc, 0x020552d4)
 * ========================================================================== */

#define WM_APIID_START_SCAN             10
#define WM_ERRCODE_SUCCESS              0
#define WM_ERRCODE_OPERATING            2
#define WM_ERRCODE_INVALID_PARAM        6
#define WM_ERRCODE_PORT_SEND_FAILURE    10
#define WM_DS_RING_MASK                 3
#define WM_DS_STATE_SEND_FAILED         4
#define WM_DS_STATE_ERROR               5

typedef struct At1WmScanParam {
    void *scan_buf;           /* +0x00 */
    u16 channel;              /* +0x04 */
    u16 max_channel_time;     /* +0x06 */
    u8 bssid[6];              /* +0x08..+0x0d */
} At1WmScanParam;

typedef struct At1WmScanCmdPacket {
    u16 command;              /* +0x00 */
    u16 channel;              /* +0x02 */
    void *scan_buf;           /* +0x04 */
    u16 max_channel_time;     /* +0x08 */
    u8 bssid[6];              /* +0x0a..+0x0f */
} At1WmScanCmdPacket;

typedef struct At1WmDataSetSlot {
    u16 received_bitmap;      /* +0x00 */
    u16 sent_bitmap;          /* +0x02 */
    u8 payload[0x1fc];        /* +0x04..+0x1ff */
} At1WmDataSetSlot;

typedef struct At1WmDataSharingInfo {
    At1WmDataSetSlot slots[4]; /* +0x000..+0x7ff */
    u16 seq_nums[4];           /* +0x800..+0x807 */
    u16 write_index;           /* +0x808 */
    u16 send_index;            /* +0x80a */
    u16 read_index;            /* +0x80c */
    u16 aid_bitmap;            /* +0x80e */
    u16 data_length;           /* +0x810 */
    u16 port;                  /* +0x812 */
    u16 port_pad;              /* +0x814 */
    u16 double_mode_pad;       /* +0x816 */
    u16 double_mode;           /* +0x818 */
    u16 state_pad;             /* +0x81a */
    u16 state;                 /* +0x81c */
} At1WmDataSharingInfo;

typedef struct At1WmPortCallbackMsg {
    u16 api_id;               /* +0x00 */
    u16 err_code;             /* +0x02 */
    u16 wl_cmd_id;            /* +0x04 */
    u16 wl_result;            /* +0x06 */
    u16 state;                /* +0x08 */
    u16 port;                 /* +0x0a */
    u8 _pad0c[0x0e];          /* +0x0c..+0x19 */
    u16 length;               /* +0x1a */
    u16 _pad1c[2];            /* +0x1c..+0x1f */
    void *arg;                /* +0x20 */
} At1WmPortCallbackMsg;

typedef struct At1WmArm9PortEntry {
    u8 _pad00[0xcc];          /* +0x00..+0xcb */
    void *callback;           /* +0xcc */
    u8 _padD0[0x3c];          /* +0xd0..+0x10b */
    At1WmDataSharingInfo *ds_info; /* +0x10c */
} At1WmArm9PortEntry;

#define WMi_GetPortEntry(base, port)    ((At1WmArm9PortEntry *)((char *)(base) + ((port) << 2)))

#define WMi_SetCallbackTable            FUN_02052de4
#define WMi_SendCommandDirect           FUN_02052f00
#define WMi_GetSystemWork               FUN_02052f70
#define WMi_CheckStateEx                FUN_02052fe4
#define WMi_IsParentMode                FUN_02053464
#define WM_StartScan                    FUN_02053fd4
#define WMi_DataSharingPortCallback     FUN_02054fdc
#define WMi_DataSharingParentCb         FUN_020550b4
#define WMi_DataSharingChildCb          FUN_020551e0
#define WMi_DataSharingReceiveData      FUN_020552d4
#define WMi_GetDataSetPtr               FUN_02055548

extern void FUN_02052de4(u32 api_id, u32 callback);
extern int  FUN_02052f00(void *cmd_buf, u32 cmd_size);
extern void *FUN_02052f70(void);
extern int  FUN_02052fe4(u32 count, ...);
extern int  FUN_02053464(void);
extern int  FUN_02053fd4(u32 callback, At1WmScanParam *param);
extern void FUN_02054fdc(At1WmPortCallbackMsg *msg);
extern void FUN_020550b4(void);
extern void FUN_020552d4(At1WmDataSharingInfo *ds_info, int aid, void *recv_data);
extern int  FUN_02055548(void *ds_info, u16 aid_bitmap, void *slot_buf, int aid);

/* ============================================================================
 * Batch 1: NitroSDK CARD & CTRDG (0x020561b0, 0x02056b88, 0x02057034)
 * ========================================================================== */

#define CARD_PXI_TAG                    11
#define CARD_STAT_INIT_PXI              0x02u
#define CARD_STAT_BUSY                  0x04u
#define CARD_STAT_REQ_PENDING           0x20u
#define CARD_RESULT_SUCCESS             0
#define CARD_RESULT_TIMEOUT             4
#define CARD_RESULT_BUF_SIZE            0x60

typedef struct At1CardResultBuf {
    int result;               /* +0x00 */
    int _pad04;               /* +0x04 */
    int _pad08;               /* +0x08 */
    int src_offset;           /* +0x0c */
    void *dst_ptr;            /* +0x10 */
    int byte_len;             /* +0x14 */
} At1CardResultBuf;

typedef struct At1CardCommonWork {
    At1CardResultBuf *result_buf; /* +0x00 */
    int pxi_cmd;                  /* +0x04 */
    At1Vs32 lock_owner;           /* +0x08 */
    int lock_ref;                 /* +0x0c */
    int lock_queue_head;          /* +0x10 */
    int lock_queue_tail;          /* +0x14 */
    At1Vs32 lock_target;          /* +0x18 */
    u32 src_addr;                 /* +0x1c */
    u32 dst_addr;                 /* +0x20 */
    u32 length;                   /* +0x24 */
    int dma_no;                   /* +0x28 */
    int req_type;                 /* +0x2c */
    int retry_count;              /* +0x30 */
    int req_mode;                 /* +0x34 */
    int callback;                 /* +0x38 */
    int callback_arg;             /* +0x3c */
    int _pad40;                   /* +0x40 */
    int task_thread[48];          /* +0x44..+0x103 */
    int cur_thread;               /* +0x104 */
    int task_priority;            /* +0x108 */
    int busy_queue;               /* +0x10c */
    int _pad110;                  /* +0x110 */
    u32 flags;                    /* +0x114 */
    int rom_ctrl_normal;          /* +0x118 */
    int rom_ctrl_backup;          /* +0x11c */
} At1CardCommonWork;

typedef struct At1CtrdgModuleInfo {
    u16 module_id;            /* +0x00 */
    u16 maker_code;           /* +0x02 */
    u8  rom_code;             /* +0x04 */
    u8  is_agb_cart : 1;      /* +0x05 bit 0 */
    u8  detect_pull_out : 1;  /* +0x05 bit 1 */
    u8  reserved_bits : 6;    /* +0x05 bits 2..7 */
    u16 _pad06;               /* +0x06 */
    u32 game_code;            /* +0x08 */
} At1CtrdgModuleInfo;

typedef struct At1CtrdgWork {
    u16 _pad00;               /* +0x00 */
    u16 _pad02;               /* +0x02 */
    u16 _pad04;               /* +0x04 */
    u16 lock_id;              /* +0x06 */
} At1CtrdgWork;

typedef struct At1GbaRomHeader {
    u8  _pad00[0xac];         /* +0x00..+0xab */
    u32 game_code;            /* +0xac */
    u8  _padB0[2];            /* +0xb0..+0xb1 */
    u8  fixed_value;          /* +0xb2 (0x96 on standard GBA ROM) */
    u8  _padB3[0x0b];         /* +0xb3..+0xbd */
    u16 option_id;            /* +0xbe */
} At1GbaRomHeader;

#define CTRDG_MODULE_INFO_PTR           ((At1CtrdgModuleInfo *)0x027ffc30u)
#define CTRDG_GBA_ROM_HEADER_PTR        ((At1GbaRomHeader *)0x08000000u)
#define CTRDG_OPTION_ALT_ID_REG         (*(u16 *)0x0801fffeu)
#define CTRDG_INVALID_MODULE_ID         0xffffu
#define CTRDG_GBA_FIXED_MAGIC           0x96u

#define g_CardCommonWork                DAT_021116a0
#define g_CardInitToken                 DAT_02000c1c
#define g_CtrdgWork                     DAT_02111f08

extern At1CardCommonWork DAT_021116a0;
extern int DAT_02000c1c[];
extern At1CtrdgWork DAT_02111f08;

#define AT1_CardNotifyInit              FUN_02000b9c
#define CARDi_StartTask                 FUN_020558bc
#define CARDi_BackupTaskProc            FUN_02055fc0
#define CARD_TransferBackup             FUN_020561b0
#define CARDi_RequestPxi                FUN_02056b88
#define CTRDG_IsOptionCartridge         FUN_02057034
#define CTRDGi_ChangeLatestAccessCycle  FUN_02057140
#define CTRDGi_RestoreAccessCycle       FUN_02057188
#define CTRDGi_LockByProcessor          FUN_020571bc
#define CTRDGi_UnlockByProcessor        FUN_02057218

extern void FUN_02000b9c(void *token);
extern void FUN_020558bc(void (*task_fn)(void *));
extern void FUN_02055fc0(void *work);
extern int  FUN_020561b0(int src, int dst, int len, int cb, int cb_arg, int is_async, int req_type, int retry_cnt, int req_mode);
extern int  FUN_02056b88(At1CardCommonWork *work, int cmd, int retry_max);
extern int  FUN_02057034(void);
extern void FUN_02057140(void *cycle_save);
extern void FUN_02057188(void *cycle_save);
extern void FUN_020571bc(u16 lock_id, void *lock_save);
extern void FUN_02057218(u16 lock_id, void *lock_save);

/* ============================================================================
 * Batch 1: NitroSDK MATH HMAC-SHA1 (0x020580d0)
 * ========================================================================== */

#define MATH_SHA1_DIGEST_SIZE           0x14
#define MATH_SHA1_BLOCK_SIZE            0x40
#define MATH_SHA1_CONTEXT_SIZE          0x68

typedef struct At1MathHmacAlgo {
    int digest_size;          /* +0x00 */
    int block_size;           /* +0x04 */
    void *ctx_buf;            /* +0x08 */
    void *hash_buf;           /* +0x0c */
    void *init_fn;            /* +0x10 */
    void *update_fn;          /* +0x14 */
    void *get_hash_fn;        /* +0x18 */
} At1MathHmacAlgo;

#define MATH_SHA1Init_Raw               FUN_02057d30
#define MATH_SHA1Update_Raw             FUN_02057d80
#define MATH_SHA1GetHash_Raw            FUN_02057ed4
#define MATH_CalcHMACSHA1               FUN_020580d0
#define MATHi_CalcHMAC                  FUN_02058164

extern void FUN_02057d30(void);
extern void FUN_02057ed4(void);
extern int  FUN_020580d0(int mac_out, int data, int data_len, int key, int key_len);

/* ============================================================================
 * Batch 1: NitroSDK FS (0x020589d0, 0x0205a624)
 * ========================================================================== */

#define FS_OVERLAY_ENTRY_SIZE           0x20u
#define FS_DIR_ENTRY_LEN_MASK           0x7f
#define FS_DIR_ENTRY_IS_DIR_SHIFT       7
#define FS_DIR_ID_MASK                  0xfff

typedef struct At1FsDirEntry {
    int archive;              /* +0x00 */
    u16 dir_id;               /* +0x04 */
    u16 file_id_hi;           /* +0x06 */
    int pos;                  /* +0x08 */
    int is_directory;         /* +0x0c */
    int name_len;             /* +0x10 */
    char name[1];             /* +0x14 */
} At1FsDirEntry;

typedef struct At1FsDirCursor {
    int _pad00;               /* +0x00 */
    int _pad04;               /* +0x04 */
    int archive;              /* +0x08 */
    u8  _pad0c[0x1a];         /* +0x0c..+0x25 */
    u16 cur_file_id;          /* +0x26 */
    int cur_pos;              /* +0x28 */
    int _pad2c;               /* +0x2c */
    At1FsDirEntry *out_entry; /* +0x30 */
    int skip_name;            /* +0x34 */
} At1FsDirCursor;

typedef struct At1FsFileId {
    int archive;              /* +0x00 */
    int file_id;              /* +0x04 */
} At1FsFileId;

typedef struct At1FsRomOverlayHeader {
    int arm9_ovt_off;         /* +0x00 */
    int arm9_ovt_len;         /* +0x04 */
    int arm7_ovt_off;         /* +0x08 */
    int arm7_ovt_len;         /* +0x0c */
} At1FsRomOverlayHeader;

typedef struct At1FsOvtCache {
    u8 *buf;                  /* +0x00 */
    u32 len;                  /* +0x04 */
} At1FsOvtCache;

#define FS_ROM_OVT_HEADER_PTR           ((At1FsRomOverlayHeader *)0x027ffe50u)
#define g_FsArm9OvtCache                DAT_0211252c
#define g_FsArm7OvtCache                DAT_02112534
#define g_FsRomArchive                  DAT_0211253c

extern At1FsOvtCache DAT_0211252c;
extern At1FsOvtCache DAT_02112534;
extern u8 DAT_0211253c[];

#define FSi_ReadRomBytes                FUN_020587ec
#define FSi_ReadDirEntry                FUN_020589d0
#define AT1_FS_InitFile                 FUN_02059cd4
#define AT1_FS_OpenFileFast             FUN_02059f44
#define AT1_FS_CloseFile                FUN_02059ffc
#define FSi_GetOverlayFileId            FUN_0205a504
#define FSi_LoadOverlayInfoFromRom      FUN_0205a52c
#define AT1_FS_LoadOverlayInfo          FUN_0205a624

extern int  FUN_020587ec(void *ctx, void *dst, int len);
extern int  FUN_020589d0(At1FsDirCursor *cursor);
extern void FUN_02059cd4(void *file);
extern int  FUN_02059f44(void *file, At1FsFileId file_id);
extern void FUN_02059ffc(void *file);
extern void FUN_0205a504(void *out_id, void *ov_info);
extern int  FUN_0205a52c(int *ov_info, int target, u32 id, void *arc, int o9, int l9, int o7, int l7);
extern int  FUN_0205a624(int *ov_info, int target, u32 id);

/* ============================================================================
 * Batch 1: NitroSDK FX / GX / G3X (0x0205c9e4, 0x0205da14, 0x0205dae0, 0x0205e5a4)
 * ========================================================================== */

#define FX_ATAN_IDX_45                  8192
#define FX_ATAN_IDX_90                  16384
#define FX_ATAN_IDX_135                 24576
#define FX_ATAN_IDX_180                 32768
#define FX_ATAN_IDX_225                 40960
#define FX_ATAN_IDX_270                 49152
#define FX_ATAN_IDX_315                 57344
#define FX_ATAN_IDX_NEG_90              (-16384)
#define FX_ATAN_IDX_NEG_180             (-32768)

#define GX_VRAM_ARM7_NONE               0
#define GX_VRAM_ARM7_C                  4
#define GX_VRAM_ARM7_D                  8
#define GX_VRAM_ARM7_CD                 0xc
#define GX_VRAM_SUB_BG_NONE             0
#define GX_VRAM_SUB_BG_C                4
#define GX_VRAM_SUB_BG_H                0x80
#define GX_VRAM_SUB_BG_HI               0x180

#define g_FxAtanIdxTable                data_020f183c
#define g_GxVramBankState               DAT_0211259c

extern s16 data_020f183c[];
extern u16 DAT_0211259c[];

#define AT1_FX_Div                      FUN_0205c520
#define AT1_FX_Atan2Idx                 FUN_0205c9e4
#define GXi_DisableVramBanks            FUN_0205cfdc
#define GX_SetBankForARM7               FUN_0205da14
#define GX_SetBankForSubBG              FUN_0205dae0
#define G3X_Init                        FUN_0205e5a4
#define G3X_ResetMtxStack               FUN_0205e71c
#define G3X_InitMtxStack                FUN_0205e744
#define G3X_InitTable                   FUN_0205e938

extern int  FUN_0205c520(int numer, int denom);
extern u16  FUN_0205c9e4(int y, int x);
extern void FUN_0205cfdc(u16 disabled_banks);
extern void FUN_0205da14(int bank_mask);
extern void FUN_0205dae0(int bank_mask);
extern void FUN_0205e5a4(void);
extern void FUN_0205e71c(void);
extern void FUN_0205e744(void);
extern void FUN_0205e938(void);

/* ============================================================================
 * Batch 1: NitroSDK MB Cache / MI GXFIFO (0x02064b4c, 0x020651cc)
 * ========================================================================== */

#define MB_CACHE_CMD_BLOCK              7
#define MB_CACHE_CMD_HEADER_ONLY        8
#define MB_CACHE_CMD_HEADER_DATA        9
#define MI_GX_FIFO_IRQ_MASK             0x200000

typedef struct At1MbCacheWork {
    int _pad00;               /* +0x00 */
    int page_table_base;      /* +0x04 */
    int payload_size;         /* +0x08 */
    int max_page_index;       /* +0x0c */
} At1MbCacheWork;

typedef struct At1MiGxDmaWork {
    At1Vs32 is_busy;          /* +0x00 */
    int dma_no;               /* +0x04 */
    int src_addr;             /* +0x08 */
    int byte_size;            /* +0x0c */
    int callback;             /* +0x10 */
    int callback_arg;         /* +0x14 */
    int saved_fifo_cond;      /* +0x18 */
    int saved_irq_handler;    /* +0x1c */
} At1MiGxDmaWork;

#define g_MbCacheWork                   DAT_021180e4
#define g_MiGxDmaWork                   DAT_021180f8

extern At1MbCacheWork DAT_021180e4;
extern At1MiGxDmaWork DAT_021180f8;

#define AT1_MI_IsGxDmaBusy()            (g_MiGxDmaWork.is_busy)

#define MBi_DecodeCacheEntry            FUN_02064b4c
#define MBi_CommitCacheEntry            FUN_02064c68
#define MBi_CheckCachePageReady         FUN_02064cf4
#define MI_WaitDma                      FUN_02065010
#define MI_SendGXCommandAsyncCore       FUN_02065178
#define MI_SendGXCommandAsync           FUN_020651cc
#define MIi_GxFifoIrqCallback           FUN_020652c4
#define AT1_MI_CpuFill16                FUN_020654b4
#define AT1_MI_CpuCopy16                FUN_020654dc
#define AT1_MI_CpuFill32                FUN_02065510
#define AT1_MI_CpuFillFast              FUN_0206557c
#define AT1_MI_CpuCopy8                 FUN_02065774

extern u8  *FUN_02064b4c(u8 *src, u8 *dst, u8 *cursor);
extern u8  *FUN_02064c68(u8 *dst, u8 *cursor);
extern int  FUN_02064cf4(u8 *cursor);
extern void FUN_02065010(int dma_no);
extern void FUN_02065178(int dma_no, int src, int len, int async_flag);
extern void FUN_020651cc(int dma_no, int src, int len, void (*callback)(int), int callback_arg);
extern void FUN_020652c4(void);
extern void FUN_020654b4(int data, int dest, int size);
extern void FUN_020654dc(void *src, int dest, int size);
extern void FUN_02065510(u32 data, void *dest, u32 size);
extern void FUN_0206557c(u32 data, void *dest, u32 size);
extern void FUN_02065774(const void *src, void *dest, int size);

/* ============================================================================
 * Batch 1: NitroSDK OS / PXI / DC / SND / TP
 * (0x020664d8, 0x02067fe8, 0x02068288, 0x02068658, 0x0206a4f0, 0x0206abcc, 0x0206ae00)
 * ========================================================================== */

#define OS_IRQ_MASK_TIMER1              0x10
#define OS_PROCMODE_IRQ                 0x12
#define OS_THREAD_STATE_TERMINATED      2
#define PXI_FIFO_TAG_TP                 6
#define TP_CMD_AUTO_SAMPLING            0x02000100u
#define TP_CMD_SAMPLING_CFG             0x01010000u
#define TP_FLAG_SAMPLING_BUSY           2u
#define TP_CB_RESULT_SEND_FAIL          4
#define TP_VALIDITY_INVALID_X           1u
#define TP_VALIDITY_INVALID_Y           2u
#define TP_VALIDITY_INVALID_XY          3u

typedef struct At1OsThread {
    u8  _pad00[0x64];         /* +0x00..+0x63 */
    int state;                /* +0x64 */
} At1OsThread;

typedef struct At1OsThreadSchedState {
    void (*switch_cb)(At1OsThread *, At1OsThread *); /* +0x00 */
    int disable_resched;                             /* +0x04 */
    At1OsThread **cur_thread_ptr;                    /* +0x08 */
    u8  _pad0c[0x1a];                                /* +0x0c..+0x25 */
    u16 irq_depth;                                   /* +0x26 */
    At1OsThread *current_thread;                     /* +0x28 */
} At1OsThreadSchedState;

typedef struct At1OsThreadGlobal {
    u16 need_resched;                                /* +0x00 */
    u16 _pad02;                                      /* +0x02 */
    int current_thread_raw;                          /* +0x04 */
    int _pad08;                                      /* +0x08 */
    void (*thread_cb)(At1OsThread *, At1OsThread *); /* +0x0c */
} At1OsThreadGlobal;

typedef void (*At1OsAlarmHandler)(void *);

typedef struct At1OsAlarm {
    At1OsAlarmHandler handler; /* +0x00 */
    void *arg;                /* +0x04 */
    u32 tag;                  /* +0x08 */
    u64 fire;                 /* +0x0c */
    struct At1OsAlarm *prev;  /* +0x14 */
    struct At1OsAlarm *next;  /* +0x18 */
    u64 period;               /* +0x1c */
    u64 start;                /* +0x24 */
} At1OsAlarm;

typedef struct At1OsAlarmQueue {
    int lock_word;            /* +0x00 */
    At1OsAlarm *head;         /* +0x04 */
    At1OsAlarm *tail;         /* +0x08 */
} At1OsAlarmQueue;

typedef struct At1OsSystemWork {
    u8  _pad000[0x3c];        /* +0x000..+0x03b */
    u32 rtc_offset;           /* +0x03c */
    u8  _pad040[0x40];        /* +0x040..+0x07f */
    u8  nvram_user_info[0x74];/* +0x080..+0x0f3 */
    u8  mac_address[6];       /* +0x0f4..+0x0f9 */
    u8  _pad0fa[0xee];        /* +0x0fa..+0x1e7 */
    u32 boot_checksum_a;      /* +0x1e8 */
    u32 boot_checksum_b;      /* +0x1ec */
    u8  _pad1f0[0x1a0];       /* +0x1f0..+0x38f */
    u32 rtc_date_word;        /* +0x390 */
    u16 rtc_time_word;        /* +0x394 */
    u16 _pad396;              /* +0x396 */
    u16 touch_status;         /* +0x398 */
    u8  _pad39a[0x0e];        /* +0x39a..+0x3a7 */
    u16 vblank_count_hi;      /* +0x3a8 */
    u16 mic_raw_a;            /* +0x3aa */
    u16 mic_raw_b;            /* +0x3ac */
} At1OsSystemWork;

typedef struct At1SndInstPayload5 {
    u16 w0, w1, w2, w3, w4;
} At1SndInstPayload5;

typedef struct At1SndInstPayload6 {
    u16 w0, w1, w2, w3, w4, w5;
} At1SndInstPayload6;

typedef struct At1SndInstCursor {
    u32 inst_index;           /* +0x00 */
    u32 sub_index;            /* +0x04 */
} At1SndInstCursor;

typedef struct At1TpSample {
    u16 x;                    /* +0x00 */
    u16 y;                    /* +0x02 */
    u16 touch;                /* +0x04 */
    u16 validity;             /* +0x06 */
} At1TpSample;

typedef struct At1TpWork {
    int _pad00;                                      /* +0x00 */
    void (*callback)(int, int, int);                 /* +0x04 */
    int _pad08;                                      /* +0x08 */
    int _pad0c;                                      /* +0x0c */
    u16 latest_index;                                /* +0x10 */
    u16 sampling_freq;                               /* +0x12 */
    At1TpSample *ring_buf;                           /* +0x14 */
    u16 ring_length;                                 /* +0x18 */
    u16 _pad1a;                                      /* +0x1a */
    s32 cal_x0;                                      /* +0x1c (+28) */
    s32 cal_x_dot_size;                              /* +0x20 (+32) */
    s32 cal_x_dot_inv;                               /* +0x24 (+36) */
    s32 cal_y0;                                      /* +0x28 (+40) */
    s32 cal_y_dot_size;                              /* +0x2c (+44) */
    s32 cal_y_dot_inv;                               /* +0x30 (+48) */
    u16 cal_enabled;                                 /* +0x34 (+52) */
    u16 _pad36;                                      /* +0x36 */
    u16 error_flags;                                 /* +0x38 */
    u16 busy_flags;                                  /* +0x3a */
} At1TpWork;

#define OS_SYSTEM_WORK_PTR              ((const At1OsSystemWork *)0x027ffc00u)
#define g_OsThreadSchedState            DAT_0211817c
#define g_OsThreadGlobal                DAT_021181a0
#define g_OsTickCounter                 DAT_021184dc
#define g_OsAlarmQueue                  DAT_021184e4
#define g_TpWork                        DAT_0211a144
#define AT1_TP_VOL_RING_BUF(work)       (*(At1TpSample * volatile *)&(work).ring_buf)

extern At1OsThreadSchedState DAT_0211817c;
extern At1OsThreadGlobal DAT_021181a0;
extern At1Vu64 DAT_021184dc;
extern At1OsAlarmQueue DAT_021184e4;
extern At1TpWork DAT_0211a144;

#define AT1_SND_INST_COUNT(bank_addr)   (*(u32 *)((bank_addr) + 56u))
#define AT1_SND_INST_WORD(bank_addr, i) (*(u32 *)((bank_addr) + 60u + 4u * (i)))
#define AT1_SND_COPY_INST5(dst, src)    (*(At1SndInstPayload5 *)((dst) + 2u) = *(At1SndInstPayload5 *)(src))
#define AT1_SND_COPY_INST6(dst, src)    (*(At1SndInstPayload6 *)(dst) = *(At1SndInstPayload6 *)(src))

#define OS_SetIrqFunction               FUN_02065c30
#define OS_GetIrqFunction               FUN_02065cb8
#define OS_EnableIrqMask                FUN_02065e00
#define OS_DisableIrqMask               FUN_02065e30
#define OS_RescheduleThread             FUN_020664d8
#define OS_SleepThread                  FUN_020669dc
#define OS_WakeupThreadDirect           FUN_02066a2c
#define OSi_SelectNextThread            FUN_02066abc
#define OSi_SaveContext                 FUN_02066e5c
#define OSi_LoadContext                 FUN_02066ea8
#define DC_InvalidateRange              FUN_020673d4
#define AT1_DC_FlushRange               FUN_0206740c
#define DC_WaitWriteBufferEmpty         FUN_02067430
#define OS_GetTick                      FUN_02067e0c
#define OSi_GetTickLo                   FUN_02067eac
#define OSi_SetAlarmTimer               FUN_02067ebc
#define OSi_InsertAlarm                 FUN_02067fe8
#define OSi_AlarmHandler                FUN_02068288
#define AT1_OS_DisableInterrupts        FUN_020683d4
#define AT1_OS_RestoreInterrupts        FUN_020683e8
#define OS_GetProcMode                  FUN_02068438
#define AT1_OS_SpinWait                 FUN_02068444
#define AT1_OS_GetLowEntropyData        FUN_02068658
#define PXI_IsCallbackReady             FUN_0206889c
#define PXI_SendWordByFifo              FUN_020688c0
#define SND_GetNextInstData             FUN_0206a4f0
#define TP_RequestSamplingAsync         FUN_0206abcc
#define TP_GetLatestRawPointInAuto      FUN_0206ae00

extern void FUN_02065c30(int mask, int fn);
extern int  FUN_02065cb8(int mask);
extern void FUN_02065e00(int mask);
extern u32  FUN_02065e30(u32 mask);
extern void FUN_020664d8(void);
extern void FUN_020669dc(void *queue);
extern void FUN_02066a2c(void *queue);
extern At1OsThread *FUN_02066abc(void);
extern int  FUN_02066e5c(At1OsThread *thread);
extern void FUN_02066ea8(At1OsThread *thread);
extern void FUN_020673d4(void *addr, int size);
extern void FUN_0206740c(void *addr, int size);
extern void FUN_02067430(void);
extern u64  FUN_02067e0c(void);
extern u32  FUN_02067eac(void);
extern void FUN_02067ebc(At1OsAlarm *alarm);
extern void FUN_02067fe8(At1OsAlarm *alarm, u64 fire);
extern void FUN_02068288(void);
extern int  FUN_020683d4(void);
extern void FUN_020683e8(int irq);
extern int  FUN_02068438(void);
extern void FUN_02068444(int cycles);
extern void FUN_02068658(u32 *out_buf);
extern int  FUN_0206889c(int tag, int proc);
extern int  FUN_020688c0(int tag, u32 data, int err);
extern u32  FUN_0206a4f0(u32 bank_addr, u32 out_addr, At1SndInstCursor *cursor);
extern void FUN_0206abcc(int vcount, u16 freq, At1TpSample *buf, u32 length);
extern At1TpSample *FUN_0206ae00(At1TpSample *out_sample);

static inline u8 At1_TpSendTwoWords(u32 word_a, u32 word_b)
{
    if (PXI_SendWordByFifo(PXI_FIFO_TAG_TP, word_a, 0) < 0)
        return 0;
    if (PXI_SendWordByFifo(PXI_FIFO_TAG_TP, word_b, 0) < 0)
        return 0;
    return 1;
}

/* ============================================================================
 * Batch 2: CPS UDP, WM, CARD, MATH, FS, MTX, GX, MB, OS Heap, SND, TP
 * ========================================================================== */

/* ---- Shared MMIO additions for Batch 2 ---- */
#define AT1_REG_DISPCNT                 (*(At1Vu32 *)0x04000000u)
#define AT1_REG_DISPSTAT                (*(At1Vu16 *)0x04000004u)
#define AT1_REG_BG2PA                   (*(At1Vu16 *)0x04000020u)
#define AT1_REG_BG2PD                   (*(At1Vu16 *)0x04000026u)
#define AT1_REG_BG3PA                   (*(At1Vu16 *)0x04000030u)
#define AT1_REG_BG3PD                   (*(At1Vu16 *)0x04000036u)
#define AT1_REG_MASTER_BRIGHT           (*(At1Vu16 *)0x0400006cu)
#define AT1_REG_DB_BG2PA                (*(At1Vu16 *)0x04001020u)
#define AT1_REG_DB_BG2PD                (*(At1Vu16 *)0x04001026u)
#define AT1_REG_DB_BG3PA                (*(At1Vu16 *)0x04001030u)
#define AT1_REG_DB_BG3PD                (*(At1Vu16 *)0x04001036u)
#define AT1_REG_ROMCTRL                 (*(At1Vu32 *)0x040001a4u)
#define AT1_REG_ROMCTRL_S32             (*(At1Vs32 *)0x040001a4u)
#define AT1_REG_GCDATAIN                (*(At1Vu32 *)0x04100010u)
#define AT1_REG_VRAMCNT_A               (*(At1Vu8 *)0x04000240u)
#define AT1_REG_VRAMCNT_B               (*(At1Vu8 *)0x04000241u)
#define AT1_REG_VRAMCNT_E               (*(At1Vu8 *)0x04000244u)
#define AT1_REG_VRAMCNT_F               (*(At1Vu8 *)0x04000245u)
#define AT1_REG_VRAMCNT_G               (*(At1Vu8 *)0x04000246u)
#define AT1_REG_DIVCNT                  (*(At1Vu16 *)0x04000280u)
#define AT1_REG_DIV_NUMER_32            (*(At1Vu32 *)0x04000290u)
#define AT1_REG_DIV_DENOM_U64           (*(At1Vu64 *)0x04000298u)
#define AT1_REG_DIV_RESULT_S32          (*(At1Vs32 *)0x040002a0u)
#define AT1_REG_POWCNT                  (*(At1Vu16 *)0x04000304u)
#define AT1_BOOT_TYPE_REG               (*(At1Vu16 *)0x027ffc40u)
#define AT1_ROM_HEADER_SRC_ADDR         ((const void *)0x027ffe00u)
#define AT1_ROM_HEADER_COPY_ADDR        ((void *)0x027ffa80u)
#define AT1_MAIN_2D_REG_BASE            ((void *)0x04000008u)
#define AT1_SUB_2D_REG_BASE             ((void *)0x04001000u)

#define AT1_CP_IsDivBusy()              (AT1_REG_DIVCNT & 0x8000u)
#define AT1_IsCloneBoot()               ((AT1_BOOT_TYPE_REG == 2) ? 1 : 0)

/* ---- CPS UDP Send (0x02022220) ---- */
#define AT1_BSWAP16(x)                  ((u16)(((int)(x) >> 8) | ((x) << 8)))
#define CPS_IP_PROTO_UDP                0x11
#define CPS_UDP_PSEUDO_PROTO_BE         0x1100u

typedef struct At1CpsUdpSoc {
    u8  _pad00[0x0a];         /* +0x00..+0x09 */
    u16 local_port;           /* +0x0a */
    u8  _pad0c[0x0c];         /* +0x0c..+0x17 */
    u16 remote_port;          /* +0x18 */
    u16 _pad1a;               /* +0x1a */
    u32 remote_ip;            /* +0x1c */
    u8  _pad20[0x2c];         /* +0x20..+0x4b */
    char *tx_buf;             /* +0x4c */
} At1CpsUdpSoc;

#define g_CpsMyIpWord                   (((At1Vu32 *)DAT_02107054)[0x14])
#define AT1_CPS_UDP_HDR_PTR(soc)        ((u16 *)((soc)->tx_buf + 0x22))

#define CPSi_ChecksumPartial            FUN_020213c0
#define CPSi_ChecksumFinish             FUN_02021474
#define CPSi_SendIpv4Packet             FUN_02021f78
#define CPSi_SendUdpDatagram            FUN_02022220

extern u32  FUN_020213c0(const void *buf, int len, u32 sum);
extern u16  FUN_02021474(u16 sum);
extern void FUN_02021f78(void *hdr, int hdr_len, const void *payload, int len, u32 dst_ip, int proto);
extern void FUN_02022220(const void *payload, int len, At1CpsUdpSoc *soc);

/* ---- NitroSDK WM Batch 2 (0x02053508, 0x020540c0, 0x02054404, 0x020551e0, 0x020553a0) ---- */
#define WM_APIID_START_MP               0x0e
#define WM_APIID_START_SCAN_EX          0x26
#define WM_APIID_PORT_RECV              0x82
#define WM_STATECODE_PORT_INIT          0x19
#define WM_STATECODE_PORT_RECV          0x15
#define WM_ERRCODE_ILLEGAL_STATE        3
#define WM_ERRCODE_SEND_QUEUE_FULL      7
#define WM_MAX_SCAN_EX_BUF_SIZE         0x400
#define WM_MAX_SSID_LEN                 0x20

typedef void (*At1WmPortCbFn)(void *);

typedef struct At1WmPortInitEvent {
    u16 api_id;               /* +0x00 */
    u16 err_code;             /* +0x02 */
    u16 state;                /* +0x04 */
    u16 port;                 /* +0x06 */
    int recv_buf;             /* +0x08 */
    int data;                 /* +0x0c */
    u16 length;               /* +0x10 */
    u16 seq_no;               /* +0x12 */
    u8  mac_addr[6];          /* +0x14..+0x19 */
    u16 aid;                  /* +0x1a */
    int arg;                  /* +0x1c */
    u16 my_aid;               /* +0x20 */
    u16 connected_aid_bitmap; /* +0x22 */
    u8  _pad24[0x20];         /* +0x24..+0x43 */
} At1WmPortInitEvent;

typedef struct At1WmScanExParam {
    int scan_buf;             /* +0x00 */
    u16 scan_buf_size;        /* +0x04 */
    u16 channel_list;         /* +0x06 */
    u16 max_channel_time;     /* +0x08 */
    u8  bssid[6];             /* +0x0a..+0x0f */
    u16 scan_type;            /* +0x10 */
    u16 ssid_len;             /* +0x12 */
    u8  ssid[0x20];           /* +0x14..+0x33 */
    u16 ssid_match_len;       /* +0x34 */
} At1WmScanExParam;

typedef struct At1WmScanExCmdPacket {
    u16 command;              /* +0x00 */
    u16 channel_list;         /* +0x02 */
    int scan_buf;             /* +0x04 */
    u16 scan_buf_size;        /* +0x08 */
    u16 max_channel_time;     /* +0x0a */
    u8  bssid[6];             /* +0x0c..+0x11 */
    u16 scan_type;            /* +0x12 */
    u16 ssid_len;             /* +0x14 */
    u8  ssid[0x20];           /* +0x16..+0x35 */
    u16 ssid_match_len;       /* +0x36 */
    u8  _pad38[4];            /* +0x38..+0x3b */
} At1WmScanExCmdPacket;

typedef struct At1WmArm7Status {
    u8  _pad00[0x0c];         /* +0x00..+0x0b */
    int mp_flag;              /* +0x0c */
    u8  _pad10[0x8c];         /* +0x10..+0x9b */
    u16 mp_ignore_size_check; /* +0x9c */
    u8  _pad9e[0x28];         /* +0x9e..+0xc5 */
    u16 vblank_sync_flag;     /* +0xc6 */
    u8  _padC8[0xc0];         /* +0xc8..+0x187 */
    u16 dcf_flag;             /* +0x188 */
} At1WmArm7Status;

typedef struct At1WmStartMpCmd {
    u16 command;              /* +0x00 */
    u16 _pad02;               /* +0x02 */
    int recv_buf;             /* +0x04 */
    u32 recv_buf_size_half;   /* +0x08 */
    int send_buf;             /* +0x0c */
    u32 send_buf_size;        /* +0x10 */
    char reserved[0x1c];      /* +0x14..+0x2f */
    char default_param[0x10]; /* +0x30..+0x3f */
} At1WmStartMpCmd;

typedef struct At1WmDsRing {
    u16 slots[4][256];        /* +0x000..+0x7ff */
    u16 seq_nums[4];          /* +0x800..+0x807 */
    u16 write_idx;            /* +0x808 */
    u16 send_idx;             /* +0x80a */
    u16 read_idx;             /* +0x80c */
    u16 aid_bitmap;           /* +0x80e */
    u16 data_length;          /* +0x810 */
    u16 port;                 /* +0x812 */
    u16 data_set_length;      /* +0x814 */
    u16 port_num;             /* +0x816 */
    u16 double_mode;          /* +0x818 */
    u16 _pad81a;              /* +0x81a */
    u16 state;                /* +0x81c */
    u16 _pad81e;              /* +0x81e (pads sizeof to 0x820) */
} At1WmDsRing;

typedef struct At1WmPortRecvMsg {
    u16 api_id;               /* +0x00 */
    u16 err_code;             /* +0x02 */
    u16 state;                /* +0x04 */
    u16 port;                 /* +0x06 */
    void *recv_buf;           /* +0x08 */
    u16 *data;                /* +0x0c */
    u16 length;               /* +0x10 */
    u16 seq_no;               /* +0x12 */
    u8  mac_addr[6];          /* +0x14..+0x19 */
    u16 aid;                  /* +0x1a */
    u8  *ds_info_raw;         /* +0x1c */
} At1WmPortRecvMsg;

#define AT1_WM_ARM7_STATUS(sys_work)    (*(At1WmArm7Status **)((char *)(sys_work) + 4))
#define AT1_WM_GET_AID_ARG(x)           (((int (*)(int))FUN_02053464)(x))
#define AT1_WM_CALL_MI_COPY16(s, d, n)  (((void (*)(const void *, void *, int))FUN_020654dc)((s), (d), (n)))
#define AT1_WM_CALL_MI_FILL16(v, d, n)  (((void (*)(u32, void *, u32))FUN_020654b4)((v), (d), (n)))
#define AT1_WM_DS_RING_SLOT(p, idx)     ((p) + ((idx) << 9))
#define AT1_WM_DS_SEQ_SLOT(p, idx)      (*(u16 *)((p) + ((idx) << 1) + 0x800))

#define WMi_CheckInitialized            FUN_02052f80
#define WMi_GetConnectedAidBitmap       FUN_02053494
#define WM_SetPortCallback              FUN_02053508
#define WMi_GetMinMpSendSize            FUN_0205362c
#define WMi_GetMinMpRecvSize            FUN_02053698
#define WM_StartScanEx                  FUN_020540c0
#define WM_Disconnect                   FUN_0205431c
#define WMi_StartMP                     FUN_02054404
#define WMi_SetMPDataToPortEx           FUN_02054680
#define WMi_DataSharingAdvance          FUN_020553a0

extern int  FUN_02052f80(void);
extern u16  FUN_02053494(void);
extern int  FUN_02053508(int port, At1WmPortCbFn callback, int arg);
extern int  FUN_0205362c(void);
extern int  FUN_02053698(void);
extern int  FUN_020540c0(int callback, At1WmScanExParam *scan_cfg);
extern void FUN_0205431c(void *callback, u32 aid);
extern int  FUN_02054404(int cb, int recv_buf, int recv_size, int send_buf, u16 send_size, const void *def_param);
extern int  FUN_02054680(void (*cb)(void *), void *arg, void *send_data, u16 send_size, u16 dest_bitmap, u16 port, u16 prio);
extern void FUN_020551e0(At1WmPortRecvMsg *msg);
extern void FUN_020553a0(At1WmDsRing *ring, int is_local_clear);

/* ---- NitroSDK CARD Batch 2 (0x02055a08, 0x020562c0, 0x02056550, 0x020567ac, 0x020568f8) ---- */
#define CARD_ROM_PAGE_SIZE              0x200u
#define CARD_ROM_PAGE_MASK              0x1ffu
#define CARD_ROM_CMD_READ_PAGE          0xb7000000u
#define CARD_ROMCTRL_DATA_READY         0x00800000u
#define CARD_ROMCTRL_BUSY               0x80000000u
#define CARD_IRQ_MASK_DATA_TRANSFER     0x00080000
#define CARD_STAT_TASK_WAKEUP           0x10u
#define CARD_STAT_CLEAR_MASK            0x4cu
#define CARD_THREAD_STACK_SIZE          0x400
#define CARD_ROM_HEADER_COPY_SIZE       0x160

typedef struct At1CardRomStat {
    void (*read_func)(struct At1CardRomStat *); /* +0x00 */
    int rom_ctrl;                               /* +0x04 */
    u32 cache_page_addr;                        /* +0x08 */
    u32 _pad0c[5];                              /* +0x0c..+0x1f */
    u32 cache_buf[128];                         /* +0x20..+0x21f */
} At1CardRomStat;

typedef void (*At1CardDoneCbInt)(int);
typedef void (*At1CardDoneCbPtr)(void *);

#define g_CardResultBufWords            DAT_02111640
#define g_CardTaskStack                 DAT_02111cc0
#define g_CardRomStat                   DAT_02111ce0
#define g_CardInitFuncToken             FUN_02000c1c

extern int DAT_02111640[];
extern int DAT_02111cc0[];
extern At1CardRomStat DAT_02111ce0;
extern void FUN_02000c1c(void);

#define AT1_CARD_NOTIFY_FN(fn)          (((void (*)(void (*)(void)))FUN_02000b9c)(fn))
#define AT1_CARD_DST_U32_PTR(work)      (*(u32 **)&(work)->dst_addr)
#define AT1_CARD_LOCK_THREAD_ADDR(work) ((void *)(work)->task_thread)
#define AT1_CARD_SCRATCH_BYTE(work)     ((void *)((char *)(work) + 0x120))
#define AT1_CARD_CALL_DONE_INT(work)    ((At1CardDoneCbInt)(work)->callback)
#define AT1_CARD_CALL_DONE_PTR(work)    ((At1CardDoneCbPtr)(work)->callback)

#define CARDi_InitCommon                FUN_02055a08
#define CARDi_CheckValidity             FUN_02055b28
#define CARDi_InitRomCache              FUN_02055b40
#define CARDi_IdentifyBackupCore        FUN_02055c78
#define CARD_IdentifyBackup             FUN_020562c0
#define CARDi_CopyFromCache             FUN_02056410
#define CARDi_SetRomCommand             FUN_0205649c
#define CARDi_StartDmaNextPage          FUN_020564fc
#define CARDi_OnReadPageDmaDone         FUN_02056550
#define CARDi_ReadRomPageCpu            FUN_020567ac
#define CARDi_GetCurrentRomId           FUN_0205689c
#define CARDi_OnReadPageDone            FUN_020568f8
#define CARDi_OnBackupPxiRecv           FUN_02056b04
#define CARDi_TaskThreadProc            FUN_02056b38
#define CARDi_SetRomAccessTime          FUN_02056df8

extern void FUN_02055a08(void);
extern void FUN_02055b28(void);
extern void FUN_02055b40(int mode);
extern void FUN_02055c78(int backup_type);
extern int  FUN_020562c0(int backup_type);
extern int  FUN_02056410(void *rom_stat);
extern void FUN_0205649c(u32 cmd_hi, u32 cmd_lo);
extern void FUN_020564fc(void);
extern void FUN_02056550(void);
extern void FUN_020567ac(At1CardRomStat *rom_stat);
extern int  FUN_0205689c(void);
extern void FUN_020568f8(void);
extern void FUN_02056b04(void);
extern void FUN_02056b38(void);
extern void FUN_02056df8(int rom_id);

/* ---- NitroSDK MATH Batch 2 (0x0205797c, 0x02057d80, 0x02058164) ---- */
#define MATH_SHA1_BLOCK_MASK            0x3fu

typedef struct At1MathSha1Ctx {
    u8  _pad00[0x14];         /* +0x00..+0x13 */
    u32 count_lo;             /* +0x14 */
    u32 count_hi;             /* +0x18 */
    u32 buffered;             /* +0x1c */
    u8  block[0x40];          /* +0x20..+0x5f */
} At1MathSha1Ctx;

typedef struct At1MathHmacDesc {
    int digest_size;
    int block_size;
    void *context;
    void *digest;
    void (*initialize)(void *);
    void (*update)(void *, const void *, int);
    void (*finalize)(void *, void *);
} At1MathHmacDesc;

#define g_MathMd5IndexTable             UNK_020f93f4
#define g_MathMd5SinTable               UNK_020f94b4
#define g_MathSha1ProcessBlockFn        DAT_020f95b8

extern const u32 UNK_020f93f4[];
extern const u32 UNK_020f94b4[];
extern void (*DAT_020f95b8)(At1MathSha1Ctx *, const void *, u32);

static inline u32 At1_Md5Rotl(u32 x, int shift) { return (x << shift) | (x >> (32 - shift)); }
static inline u32 At1_Md5F(u32 b, u32 c, u32 d) { return (b & c) | (~b & d); }
static inline u32 At1_Md5G(u32 b, u32 c, u32 d) { return (b & d) | (c & ~d); }
static inline u32 At1_Md5H(u32 b, u32 c, u32 d) { return b ^ c ^ d; }
static inline u32 At1_Md5I(u32 b, u32 c, u32 d) { return c ^ (b | ~d); }

#define AT1_MD5_STEP(fn, a, b, c, d, w, t, s) \
    ((a) = (b) + At1_Md5Rotl((a) + fn(b, c, d) + (w) + (t), s))

#define MATHi_MD5Transform              FUN_0205797c
#define AT1_MATH_SHA1Update             FUN_02057d80
#define AT1_MATHi_CalcHMAC              FUN_02058164

extern void FUN_0205797c(u32 *state);
extern void FUN_02057d80(At1MathSha1Ctx *ctx, const u8 *data, u32 len);
extern void FUN_02058164(void *out, const void *message, int message_size, const u8 *key, int key_size, At1MathHmacDesc *desc);

/* ---- NitroSDK FS Batch 2 (0x0205860c, 0x0205988c, 0x0205994c, 0x02059cfc, 0x0205a314, 0x0205a934) ---- */
#define FS_ARCHIVE_FLAG_LOADED          0x002u
#define FS_ARCHIVE_FLAG_TABLE_LOAD      0x004u
#define FS_ARCHIVE_FLAG_UNLOADING       0x080u
#define FS_ARCHIVE_FLAG_SYNC_BUSY       0x100u
#define FS_ARCHIVE_FLAG_ASYNC_BUSY      0x200u
#define FS_ARCHIVE_FLAG_UNLOAD_CLR      0x0a2u
#define FS_FILE_STATUS_SYNC             0x04u
#define FS_RESULT_PROC_ASYNC            6
#define FS_RESULT_PROC_DEFAULT          7
#define FS_RESULT_PROC_UNKNOWN          8
#define FS_RESULT_CANCELED              3
#define FS_COMMAND_FINDPATH             4
#define FS_ROM_ARCHIVE_NAME_LEN         3
#define FS_ROM_PROC_MASK                0x602

typedef struct At1FsFileNode At1FsFileNode;
typedef struct At1FsArchive At1FsArchive;

struct At1FsArchive {
    u8  _pad00[0x0c];         /* +0x00..+0x0b */
    At1Vu32 sync_wait_queue;  /* +0x0c */
    u8  _pad10[0x0c];         /* +0x10..+0x1b */
    u32 flags;                /* +0x1c */
    int _pad20;               /* +0x20 */
    At1FsFileNode *cmd_list;  /* +0x24 */
    u32 base_offset;          /* +0x28 */
    u32 fat_offset;           /* +0x2c */
    u32 fat_size;             /* +0x30 */
    u32 fnt_offset;           /* +0x34 */
    u32 fnt_size;             /* +0x38 */
    u32 fat_bak;              /* +0x3c */
    u32 fnt_bak;              /* +0x40 */
    u32 load_mem;             /* +0x44 */
    u8  _pad48[0x08];         /* +0x48..+0x4f */
    void *table_func;         /* +0x50 */
    int (*user_proc)(void *, int); /* +0x54 */
    u32 proc_flag;            /* +0x58 */
};

struct At1FsFileNode {
    int _pad00;               /* +0x00 */
    At1FsFileNode *next;      /* +0x04 */
    At1FsArchive *archive;    /* +0x08 */
    At1Vu32 status;           /* +0x0c */
    u32 command;              /* +0x10 */
    int error;                /* +0x14 */
};

typedef struct At1FsDirPos {
    void *archive;            /* +0x00 */
    u16 dir_id;               /* +0x04 */
    u16 _pad06;               /* +0x06 */
    u32 pos;                  /* +0x08 */
} At1FsDirPos;

typedef struct At1FsFindPathFile {
    u8  _pad00[0x08];         /* +0x00..+0x07 */
    void *archive;            /* +0x08 */
    u8  _pad0c[0x24];         /* +0x0c..+0x2f */
    At1FsDirPos base_dir;     /* +0x30 (+48) */
    const u8 *path;           /* +0x3c (+60) */
    u32 find_directory;       /* +0x40 (+64) */
    u32 result_ptr;           /* +0x44 (+68) */
} At1FsFindPathFile;

typedef struct At1FsRomInitWork {
    int lock_id;              /* +0x00 */
    int default_dma_no;       /* +0x04 */
    int ovt9_offset;          /* +0x08 */
    int ovt9_len;             /* +0x0c */
    int ovt7_offset;          /* +0x10 */
    int ovt7_len;             /* +0x14 */
} At1FsRomInitWork;

typedef void (*At1FsDtorFn)(u32);

typedef struct At1FsDtorNode {
    struct At1FsDtorNode *next; /* +0x00 */
    At1FsDtorFn dtor_fn;        /* +0x04 */
    u32 dtor_arg;               /* +0x08 */
} At1FsDtorNode;

typedef struct At1FsBootRomInfo {
    u16 boot_type;            /* +0x000 (0x027ffc40) */
    u8  _pad002[0x1fe];       /* +0x002..+0x1ff */
    u32 fnt_offset;           /* +0x200 */
    u32 fnt_size;             /* +0x204 */
    u32 fat_offset;           /* +0x208 */
    u32 fat_size;             /* +0x20c */
} At1FsBootRomInfo;

#define g_FsDefaultCmdTable             DAT_020ed7d8
#define g_FsRomName                     DAT_020f96d4
#define g_FsGlobalDtorList              DAT_02101dd0
#define g_FsCurrentDir                  data_02112514
#define g_FsRomInitWork                 DAT_02112524
#define g_FsBootRomInfo                 DAT_027ffc40

extern int (*DAT_020ed7d8[])(At1FsFileNode *);
extern u8 DAT_020f96d4[];
extern At1FsDtorNode *DAT_02101dd0;
extern At1FsDirPos data_02112514;
extern At1FsRomInitWork DAT_02112524;
extern At1FsBootRomInfo DAT_027ffc40;

static inline int At1_FsIsArchiveLoaded(const volatile At1FsArchive *arc)
{
    return (arc->flags & FS_ARCHIVE_FLAG_LOADED) ? 1 : 0;
}

static inline int At1_FsIsArchiveTableLoaded(const volatile At1FsArchive *arc)
{
    return (arc->flags & FS_ARCHIVE_FLAG_TABLE_LOAD) ? 1 : 0;
}

extern int FUN_02059afc(At1FsArchive *arc);

static inline int At1_FsSuspendArchive(At1FsArchive *arc)
{
    return FUN_02059afc(arc);
}

static inline int At1_FsIsArchiveLoadedRaw(char *arc)
{
    enum { NOT_LOADED = 0, IS_LOADED = 1 };
    return (*(u32 *)(arc + 28) & 2) ? IS_LOADED : NOT_LOADED;
}

#define CARD_Init                       FUN_02056a88
#define FSi_NotifyAsyncDone             FUN_020585b0
#define FSi_TranslateCommand            FUN_0205860c
#define FSi_ReadTableFromMem            FUN_020591d0
#define FSi_SendCommand                 FUN_020594d4
#define FS_InitArchive                  FUN_02059678
#define FS_FindArchive                  FUN_020596a4
#define FS_RegisterArchiveName          FUN_020596e4
#define FS_LoadArchive                  FUN_0205981c
#define FS_UnloadArchive                FUN_0205988c
#define FS_LoadArchiveTables            FUN_0205994c
#define FS_SuspendArchive               FUN_02059afc
#define FS_ResumeArchive                FUN_02059b98
#define FS_SetArchiveProc               FUN_02059c08
#define FSi_FindPath                    FUN_02059cfc
#define FS_OpenFileDirect               FUN_02059efc
#define AT1_FS_ReadFile                 FUN_0205a150
#define FSi_RomReadCallback             FUN_0205a248
#define FSi_RomWriteCallback            FUN_0205a290
#define FSi_RomArchiveProc              FUN_0205a298
#define FSi_RomEmptyReadCallback        FUN_0205a304
#define FSi_RomEmptyProc                FUN_0205a30c
#define FSi_InitRom                     FUN_0205a314
#define FSi_EndOverlay                  FUN_0205a934

extern void FUN_02056a88(void);
extern void FUN_020585b0(At1FsFileNode *file, int result);
extern int  FUN_0205860c(At1FsFileNode *file, int cmd);
extern void FUN_020591d0(void);
extern int  FUN_020594d4(void *file, u32 cmd);
extern void FUN_02059678(void *arc);
extern char *FUN_020596a4(const char *name, int len);
extern void FUN_020596e4(void *arc, void *name, int len);
extern void FUN_0205981c(void *arc, int base, u32 fat, u32 fat_len, u32 fnt, u32 fnt_len, void (*read_cb)(void), void (*write_cb)(void));
extern int  FUN_0205988c(At1FsArchive *arc);
extern u32  FUN_0205994c(At1FsArchive *arc, u32 addr, u32 limit);
extern int  FUN_02059afc(At1FsArchive *arc);
extern void FUN_02059b98(At1FsArchive *arc);
extern void FUN_02059c08(void *arc, void (*proc)(void), int flags);
extern int  FUN_02059cfc(At1FsFindPathFile *req, const u8 *path, u32 file_out, u32 dir_out);
extern int  FUN_02059efc(void *file, void *arc, int start, int end, int id);
extern int  FUN_0205a150(void *file, u32 dst, u32 len);
extern void FUN_0205a248(void);
extern void FUN_0205a290(void);
extern void FUN_0205a298(void);
extern void FUN_0205a304(void);
extern void FUN_0205a30c(void);
extern void FUN_0205a314(int default_dma_no);
extern void FUN_0205a934(u32 *ov_info);

/* ---- NitroSDK MTX / GX Batch 2 (0x0205b300, 0x0205cc88, 0x0205d094, 0x0205d620, 0x0205f840) ---- */
#define AT1_FX_PROD64(a, b)             ((u64)((s64)(a) * (s64)(b)))
#define AT1_FX_MINOR(a, b, c, d, rnd)   ((int)((AT1_FX_PROD64(a, b) - AT1_FX_PROD64(c, d) + (rnd)) >> 12))
#define AT1_FX_SCALE(a, b)              ((int)(AT1_FX_PROD64(a, b) >> 12))
#define AT1_FX_NEG(a)                   ((int)(0u - (u32)(a)))
#define AT1_FX_DET3(m0, a, m1, b, m2, c) ((int)((AT1_FX_PROD64(m0, a) - AT1_FX_PROD64(m1, b) + AT1_FX_PROD64(m2, c) + 2048) >> 12))
#define AT1_FX_DOT3_NEG(a0, b0, a1, b1, a2, b2) AT1_FX_NEG((int)((AT1_FX_PROD64(a0, b0) + AT1_FX_PROD64(a1, b1) + AT1_FX_PROD64(a2, b2)) >> 12))

typedef struct At1GxTexLoadState {
    int _pad00;               /* +0x00 */
    u32 base_addr_primary;    /* +0x04 */
    int _pad08[4];            /* +0x08..+0x17 */
    u32 base_addr_secondary;  /* +0x18 */
    u32 split_boundary;       /* +0x1c */
} At1GxTexLoadState;

#define g_GxVramBankWords               data_0211259c
#define g_GxInitLockWord                (((At1Vu16 *)DAT_02112598)[1])
#define g_GxDefaultDmaNo                DAT_020f96e0
#define g_GxTexDmaNo                    DAT_020f96e4
#define g_GxTexLoadState                DAT_021125d4

extern u16 data_0211259c[];
extern u16 DAT_02112598[];
extern int DAT_020f96e0[];
extern int DAT_020f96e4;
extern At1GxTexLoadState DAT_021125d4;

#define AT1_MTX_Inverse43               FUN_0205b300
#define AT1_FX_GetDivResult             FUN_0205c600
#define AT1_FX_InvAsync                 FUN_0205c638
#define GX_Init                         FUN_0205cc88
#define GXi_InitVramState               FUN_0205cf7c
#define GX_SetBankForBG                 FUN_0205d094
#define GX_SetBankForTex                FUN_0205d620
#define GX_LoadTex                      FUN_0205f840

extern int  FUN_0205b300(const int *src_mtx, int *dst_mtx);
extern int  FUN_0205c600(void);
extern void FUN_0205c638(int denom);
extern void FUN_0205cc88(void);
extern void FUN_0205cf7c(void);
extern void FUN_0205d094(int bank_mask);
extern void FUN_0205d620(u32 bank_mask);
extern void FUN_0205f840(char *src_tex, u32 vram_offset, u32 byte_len);

/* ---- NitroSDK MB Batch 2 (0x02060b94, 0x020641ec, 0x020646a8) ---- */
#define MB_MAX_CHILD_AID                15
#define MB_CHILD_STATE_REQ_ENTRY        5
#define MB_COMM_NO_TARGET               0x15
#define MB_COMM_SEND_ENTRY_SIZE         0xea
#define MB_ENTRY_HEADER_TYPE            3
#define MB_ENTRY_PAYLOAD_SIZE           0xe4
#define MB_FILE_INFO_STRIDE             0x5d4u

typedef struct At1MbParentWork {
    u8  _pad0000[0x1340];     /* +0x0000..+0x133f */
    u8  child_info[15][0x16]; /* +0x1340..+0x1489 */
    u16 child_version[15];    /* +0x148a..+0x14a7 */
    u32 child_ggid[15];       /* +0x14a8..+0x14e3 */
    u32 _pad14e4;             /* +0x14e4 */
    u32 child_state[15];      /* +0x14e8..+0x1523 */
    u16 _pad1524;             /* +0x1524 */
    s8  child_file_id[15];    /* +0x1526..+0x1534 */
    u8  connected_count;      /* +0x1535 */
    u16 connected_bitmap;     /* +0x1536 */
    u8  _pad1538[0x21c];      /* +0x1538..+0x1753 */
    u16 child_recv_flag[15];  /* +0x1754..+0x1771 */
    u8  _pad1772[0x5da];      /* +0x1772..+0x1d4b */
    u16 file_update_bmp;      /* +0x1d4c */
    u16 file_target_bmp;      /* +0x1d4e */
    u16 file_cancel_bmp;      /* +0x1d50 */
} At1MbParentWork;

typedef struct At1MbCommonHeader {
    u32 _pad00, _pad04, _pad08;
    At1MbParentWork *parent_work; /* +0x0c (0x021180ac) */
} At1MbCommonHeader;

typedef void (*At1MbTaskCallback)(void *);

typedef struct At1MbTaskNode {
    struct At1MbTaskNode *next; /* +0x00 */
    u32 flags;                  /* +0x04 (bit 0 = busy, >>1 = priority) */
    At1MbTaskCallback task_fn;  /* +0x08 */
    At1MbTaskCallback done_fn;  /* +0x0c */
} At1MbTaskNode;

#define g_MbSendFileCursor              DAT_020f96e8
#define g_MbCommonHeader                DAT_021180a0
#define g_MbParentWorkRaw               DAT_021180ac

extern u8 DAT_020f96e8;
extern At1MbCommonHeader DAT_021180a0;
extern u8 *DAT_021180ac;

#define AT1_MB_FILE_SLOT_OFF(grp)       ((u8)(grp) * MB_FILE_INFO_STRIDE)
#define AT1_MB_FILE_SLOT_AT(off)        ((At1MbParentWork *)((u8 *)g_MbCommonHeader.parent_work + (off)))
#define AT1_MB_RAW_CHILD_STATE(raw, i)  (*(u32 *)((raw) + (i) * 4 + 0x14e4))
#define AT1_MB_RAW_CHILD_FILE(raw, i)   (*(s8 *)((raw) + (i) + 0x1525))
#define AT1_MB_RAW_FILE_ACTIVE(raw, k)  ((raw)[(k) * MB_FILE_INFO_STRIDE + 0x1d52])
#define AT1_MB_RAW_FILE_DESC(raw, f)    ((raw) + 0x1788 + (f) * MB_FILE_INFO_STRIDE)
#define AT1_MB_TASK_HEAD(ctx)           (*(At1MbTaskNode * volatile *)((char *)(ctx) + 0xc0))
#define AT1_MB_TASK_END_SENTINEL(ctx)   ((ctx) + 0xc4)

#define MBi_CommParentSendKick          FUN_02060b94
#define MBi_SendParentMpData            FUN_02061f90
#define MBi_WmParentCallback            FUN_020629b4
#define MBi_ClearChildSlot              FUN_020641ec
#define MBi_TaskThread                  FUN_020646a8
#define MBi_ClearChildCache             FUN_02064a84
#define MBi_BuildSendPacketHeader       FUN_02064ac8

extern int   FUN_02060b94(void);
extern u32   FUN_02061f90(u32 size, u32 aid_bitmap, u32 send_buf);
extern void  FUN_020629b4(void);
extern void  FUN_020641ec(u32 aid);
extern void  FUN_020646a8(char *task_ctx);
extern void  FUN_02064a84(u32 aid);
extern void *FUN_02064ac8(void *hdr_req, void *send_buf);

/* ---- NitroSDK MI / OS / PXI / SND / TP Batch 2 ---- */
#define OS_HEAP_ALIGN_ROUND             0x3f
#define OS_HEAP_ALIGN_MASK              0x1f
#define OS_HEAP_MIN_SPLIT_SIZE          0x40u
#define OS_HEAP_HEADER_SIZE             0x20
#define PXI_FIFO_TAG_SND                7
#define SND_CMD_POOL_COUNT              256
#define SND_CMD_POOL_LAST               0xff
#define SND_CMD_POOL_BYTES              0x1800u
#define SND_CMD_QUEUE_LIMIT             8
#define SND_CMD_ID_SET_SHARED_WORK      0x1d
#define SND_BANK_CACHE_FLUSH_SIZE       0x3c

typedef struct At1OsHeapBlock {
    struct At1OsHeapBlock *prev; /* +0x00 */
    struct At1OsHeapBlock *next; /* +0x04 */
    int size;                    /* +0x08 */
} At1OsHeapBlock;

typedef struct At1OsHeapDesc {
    void *prev_free;             /* +0x00 */
    At1OsHeapBlock *free_list;   /* +0x04 */
    At1OsHeapBlock *alloc_list;  /* +0x08 */
} At1OsHeapDesc;

typedef struct At1SndCommand {
    struct At1SndCommand *next;  /* +0x00 */
    int id;                      /* +0x04 */
    int data0;                   /* +0x08 */
    int data1;                   /* +0x0c */
    int data2;                   /* +0x10 */
    int data3;                   /* +0x14 */
} At1SndCommand;

typedef struct At1SndCmdWorkHdr {
    u32 free_head;
    u32 free_count_or_pad;
    u32 reserve_head;
    u32 reserve_tail;
    u32 free_tail;
    u32 waiting_tag;
    int sent_ring_idx;
    int sent_count;
    int next_tag;
} At1SndCmdWorkHdr;

typedef struct At1SndCommandWork {
    At1SndCommand *free_head;    /* +0x00 */
    int free_count_or_pad;       /* +0x04 */
    u32 reserve_head;            /* +0x08 */
    u32 reserve_tail;            /* +0x0c */
    At1SndCommand *free_tail;    /* +0x10 */
    int waiting_tag;             /* +0x14 */
    int sent_ring_idx;           /* +0x18 */
    int sent_count;              /* +0x1c */
    int next_tag;                /* +0x20 */
    u32 sent_ring[15];           /* +0x24..+0x5f */
    u32 shared_work_buf[0xa0];   /* +0x60..+0x2df */
    At1SndCommand cmd_pool[256]; /* +0x2e0.. */
} At1SndCommandWork;

typedef struct At1SndWaveArcLink {
    void *owner;                      /* +0x00 */
    struct At1SndWaveArcLink *next;   /* +0x04 */
} At1SndWaveArcLink;

typedef struct At1SndBankOrWaveArc {
    u8  _pad00[0x18];                 /* +0x00..+0x17 */
    At1SndWaveArcLink links[1];       /* +0x18 */
} At1SndBankOrWaveArc;

#define g_OsHeapArenaTable              DAT_02118400
#define g_SndCommandWork                DAT_02118600
#define AT1_CARD_WORK(p)                ((At1CardCommonWork *)(p))
#define AT1_CARD_ROM_STAT(p)            ((At1CardRomStat *)(p))
#define g_SndSentRing                   DAT_02118624
#define g_SndCmdPoolBytes               DAT_021188e0
#define g_SndSharedWorkPtr              DAT_0211a140

extern int *DAT_02118400[];
#ifdef AT1_SND_USE_FULL_WORK
extern At1SndCommandWork DAT_02118600;
#else
extern At1SndCmdWorkHdr DAT_02118600;
#endif
extern u32 DAT_02118624[];
extern u8 DAT_021188e0[];
extern int DAT_0211a140;

#define AT1_OS_HEAP_DESC(arena, idx)    ((At1OsHeapDesc *)(arena)[4] + (idx))
#define AT1_OS_HEAP_BLOCK_SPLIT(b, sz)  ((At1OsHeapBlock *)((char *)(b) + (sz)))
#define AT1_OS_HEAP_BLOCK_PAYLOAD(b)    ((char *)(b) + OS_HEAP_HEADER_SIZE)
#define AT1_MI_FILL8_ADDR(addr, v, n)   (((void (*)(u32, int, u32))FUN_020656b8)((addr), (v), (n)))
#define AT1_MI_COPY32_ADDR(d, s, n)     (((void (*)(void *, u32, u32))FUN_0206552c)((d), (s), (n)))

#define MI_DmaFill32                    FUN_02064d58
#define MI_DmaCopy32                    FUN_02064dd8
#define MI_DmaCopy32Async               FUN_02064f78
#define MI_StopDma                      FUN_02065078
#define AT1_MI_CpuCopy32                FUN_0206552c
#define AT1_MI_Copy48B                  FUN_02065668
#define AT1_MI_CpuFill8                 FUN_020656b8
#define OS_ClearIrqCheckFlag            FUN_02065e60
#define OS_GetLockID                    FUN_020661c4
#define OS_CreateThread                 FUN_020666f8
#define OS_ExitThread                   FUN_020667f4
#define OS_WakeupThreadDirectSingle     FUN_02066a94
#define OS_SetThreadPriority            FUN_02066bb8
#define OS_GetThreadPriority            FUN_02066c60
#define DC_StoreRange                   FUN_020673f0
#define OSi_HeapListInsert              FUN_02067818
#define OSi_HeapListRemove              FUN_02067834
#define OS_AllocFromHeap                FUN_02067904
#define OS_GetMacAddress                FUN_020684f4
#define OS_Terminate                    FUN_02068728
#define PXI_SetFifoRecvCallback         FUN_02068850
#define SND_LockMutex                   FUN_02069964
#define SND_UnlockMutex                 FUN_02069978
#define SND_CommandModuleInit           FUN_0206998c
#define SND_RecvCommandReply            FUN_02069a60
#define SND_AllocCommand                FUN_02069b70
#define SND_PushCommand                 FUN_02069bf8
#define SND_FlushCommand                FUN_02069c30
#define SNDi_GetPendingReplyCount       FUN_02069f4c
#define SNDi_InitSharedWorkQueue        FUN_02069f8c
#define SNDi_RequestCommandProc         FUN_02069fec
#define SNDi_PopFreeCommand             FUN_0206a014
#define SNDi_IsCommandAvailable         FUN_0206a05c
#define SNDi_InitSharedWorkBuf          FUN_0206a238
#define SND_AssignWaveArc               FUN_0206a324
#define TP_SetCalibrateParam            FUN_0206aaa4

extern void FUN_02064d58(int dma_no, const void *dst, void *val, int size);
extern void FUN_02064dd8(int dma_no, void *src, u32 dst, u32 size);
extern void FUN_02064f78(int dma_no, void *src, u32 dst, u32 size, int cb, int arg);
extern void FUN_02065078(int dma_no);
extern void FUN_0206552c(const void *src, void *dst, int size);
extern void FUN_02065668(const void *src, void *dst);
extern void FUN_020656b8(void *dst, int val, int size);
extern void FUN_02065e60(int mask);
extern int  FUN_020661c4(void);
typedef struct At1OsThreadFull At1OsThreadFull;
typedef void (*At1OsThreadFunc)(void *);
extern void FUN_020666f8(At1OsThreadFull *thread, At1OsThreadFunc func, void *arg, void *stack, u32 stack_size, u32 prio);
extern void FUN_020667f4(void);
extern void FUN_02066a94(void *thread);
extern void FUN_02066bb8(void *thread, u32 prio);
extern u32  FUN_02066c60(void *thread);
extern void FUN_020673f0(void *addr, u32 size);
extern At1OsHeapBlock *FUN_02067818(At1OsHeapBlock *list, At1OsHeapBlock *blk);
extern At1OsHeapBlock *FUN_02067834(At1OsHeapBlock *list, At1OsHeapBlock *blk);
extern void *FUN_02067904(int arena_id, int heap_id, int byte_size);
extern void FUN_020684f4(void *mac_out);
extern void FUN_02068728(void);
extern void FUN_02068850(int tag, void *cb);
extern void FUN_02069964(void);
extern void FUN_02069978(void);
extern void FUN_0206998c(void);
extern u32  FUN_02069a60(u32 flags);
extern At1SndCommand *FUN_02069b70(u32 flags);
extern void FUN_02069bf8(At1SndCommand *cmd);
extern u32  FUN_02069c30(u32 flags);
extern int  FUN_02069f4c(void);
extern void FUN_02069f8c(void);
extern void FUN_02069fec(void);
extern At1SndCommand *FUN_0206a014(void);
extern int  FUN_0206a05c(void);
extern void FUN_0206a238(void *work_buf);
extern void FUN_0206a324(At1SndBankOrWaveArc *bank, int slot_idx, At1SndBankOrWaveArc *wave_arc);
extern void FUN_0206aaa4(const s16 *cal_values);

#define AT1_SND_WAIT_QUEUE_ROOM() \
    do { SND_RecvCommandReply(1); } while (g_SndCommandWork.sent_count >= SND_CMD_QUEUE_LIMIT)

/* ============================================================================
 * Batch 3: MSL, NNS_Snd/Fnd/G2d/G3d, NitroSDK WM/CARD/G2/MB/OS/PXI/TP/PM
 * ========================================================================== */

/* ---- Shared MMIO additions for Batch 3 ---- */
#define AT1_REG_BG3CNT                  (*(At1Vu16 *)0x0400000eu)
#define AT1_VRAM_MAIN_BG_BASE           0x06000000u
#define AT1_REG_PXI_FIFO_CNT            (*(At1Vu16 *)0x04000184u)
#define AT1_REG_PXI_SEND_FIFO           (*(At1Vu32 *)0x04000188u)
#define AT1_REG_PXI_RECV_FIFO           (*(At1Vu32 *)0x04100000u)
#define AT1_REG_IME16                   (*(At1Vu16 *)0x04000208u)
#define AT1_REG_IF32                    (*(At1Vu32 *)0x04000214u)
#define AT1_REG_MTX_SCALE               (*(At1Vs32 *)0x0400046cu)
#define AT1_REG_MTX_TRANS               (*(At1Vs32 *)0x04000470u)
#define AT1_REG_TEXCOORD                (*(At1Vu32 *)0x04000488u)
#define AT1_REG_VTX_10                  (*(At1Vu32 *)0x04000490u)
#define AT1_REG_BEGIN_VTXS              (*(At1Vu32 *)0x04000500u)
#define AT1_REG_END_VTXS                (*(At1Vu32 *)0x04000504u)
#define AT1_REG_DB_DISPCNT              (*(At1Vu32 *)0x04001000u)
#define AT1_REG_VBLANK_COUNT            (*(At1Vu32 *)0x027ffc3cu)
#define AT1_REG_OS_THREAD_INFO_PTR      (*(void **)0x027fffa0u)

#define AT1_PM_FLUSH_IME_READ()         ((void)AT1_REG_IME16)
#define AT1_MI_FILL16_U8(v, d, n)       (((void (*)(u8, void *, u32))FUN_020654b4)((v), (d), (n)))
#define AT1_MI_COPY16_ADDR(s, d, n)     (((void (*)(u32, void *, int))FUN_020654dc)((s), (d), (n)))
#define AT1_MI_FILL32_ADDR(v, d, n)     (((void (*)(u32, u32, u32))FUN_02065510)((v), (d), (n)))
#define AT1_DC_STORE_U32(a, n)          (((void (*)(u32, u32))FUN_020673f0)((a), (n)))
#define AT1_DC_INV_U32(a, n)            (((void (*)(u32, u32))FUN_020673d4)((a), (n)))
#define AT1_DC_FLUSH_U32(a, n)          (((void (*)(const void *, u32))FUN_0206740c)((a), (n)))
#define CPS_FRAG_BUF_EXTRA_LEN          0x100eu
#define CPS_SSL_EXP_OFF                 0x598
#define CPS_SSL_MOD_OFF                 0x494
#define AT1_OS_SET_IRQ_PTR(m, fn)       (((void (*)(u32, void *))FUN_02065c30)((m), (fn)))
#define AT1_WM_SET_PORT_CB_PTR(c, f, p) (((int (*)(u32, void (*)(void *), void *))FUN_02053508)((c), (void (*)(void *))(f), (p)))
#define AT1_OS_CREATE_THREAD_FULL(t, f, a, s, sz, p) \
    (((void (*)(void *, void (*)(void *), void *, void *, u32, u32))FUN_020666f8)((t), (void (*)(void *))(f), (void *)(a), (s), (u32)(sz), (u32)(p)))

/* ---- MSL_C Batch 3 (0x02001e78, 0x02003f38) ---- */
#define MSL_INT64_MIN_RAW               ((s64)0x8000000000000000ULL)
#define MSL_FORMAT_BUF_MAX              509

typedef struct At1MslPrintFormat {
    u8  padding;              /* +0x00 */
    u8  sign;                 /* +0x01 */
    u8  _pad02;               /* +0x02 */
    u8  alternate;            /* +0x03 */
    u8  _pad04;               /* +0x04 */
    u8  conversion;           /* +0x05 */
    u16 _pad06;               /* +0x06 */
    int width;                /* +0x08 */
    int precision;            /* +0x0c */
} At1MslPrintFormat;

#define MSL_LongLongToStr               FUN_02001e78
#define MSL_StrNCmp                     FUN_02003f38

extern char *FUN_02001e78(s64 num, char *buff_end, At1MslPrintFormat fmt);
extern s32   FUN_02003f38(u8 *str_a, u8 *str_b, u32 max_len);

/* ---- NNS_SndArc Batch 3 (0x0200f534, 0x0200fbbc, 0x0200fbec) ---- */
typedef struct At1NnsSndArcSeqInfo {
    u32 file_id;              /* +0x00 */
    u16 bank_no;              /* +0x04 */
} At1NnsSndArcSeqInfo;

#define NNS_SndArcGetSeqInfo            FUN_0200eb88
#define NNS_SndArcGetFileAddress        FUN_0200efe0
#define NNSi_SndArcLoadSeqFile          FUN_0200f534
#define NNSi_SndArcLoadBankInternal     FUN_0200f618
#define NNS_SndArcLoadFile              FUN_0200f884
#define NNSi_SndArcDisposeCommon        FUN_0200fb3c
#define NNSi_SndArcDisposeBank          FUN_0200fbbc
#define NNSi_SndArcDisposeWaveArc       FUN_0200fbec
#define SND_InvalidateBankData          FUN_02069810
#define SND_InvalidateWaveData          FUN_02069830
#define SND_DestroyBank                 FUN_0206a3f0
#define SND_DestroyWaveArc              FUN_0206a488

extern s32  FUN_0200eb88(s32 seq_no);
extern s32  FUN_0200efe0(s32 file_id);
extern int  FUN_0200f534(u32 seq_no, u32 load_flags, u32 heap, u32 is_root, u32 *out_addr);
extern s32  FUN_0200f618(s32 bank_no, s32 load_flags, s32 heap, s32 is_root, s32 out_addr);
extern s32  FUN_0200f884(s32 file_id, s32 heap, s32 is_root);
extern void FUN_0200fb3c(void *base, void *heap_addr, void *cb_arg);
extern void FUN_0200fbbc(void *base, u32 byte_len, void *heap_addr, void *cb_arg);
extern void FUN_0200fbec(void *base, u32 byte_len, void *heap_addr, void *cb_arg);
extern void FUN_02069810(void *start, void *end);
extern void FUN_02069830(void *start, void *end);
extern void FUN_0206a3f0(void *bank);
extern void FUN_0206a488(void *wave_arc);

/* ---- NNS_Fnd List & ExpHeap Batch 3 (0x02011974, 0x02011d94, 0x02011f14, 0x02011fc8) ---- */
#define NNS_FND_EXPHEAP_SIG_FREE        0x4652u
#define NNS_FND_EXPHEAP_SIG_USED        0x5544u
#define NNS_FND_EXPHEAP_BLOCK_HDR_SIZE  16u
#define NNS_FND_EXPHEAP_MIN_FREE_SPLIT  20u

typedef struct At1NnsFndList {
    u32 head;                 /* +0x00 */
    u32 tail;                 /* +0x04 */
    u16 count;                /* +0x08 */
    u16 offset;               /* +0x0a */
} At1NnsFndList;

typedef struct At1NnsFndRegion {
    u32 head;                 /* +0x00 */
    u32 tail;                 /* +0x04 */
} At1NnsFndRegion;

typedef struct At1NnsFndExpBlock {
    u16 signature;            /* +0x00 */
    u16 attribute;            /* +0x02 */
    u32 block_size;           /* +0x04 */
    struct At1NnsFndExpBlock *prev; /* +0x08 */
    struct At1NnsFndExpBlock *next; /* +0x0c */
} At1NnsFndExpBlock;

typedef struct At1NnsFndExpHeap {
    u8  _pad00[0x24];         /* +0x00..+0x23 */
    At1NnsFndExpBlock *free_head; /* +0x24 */
    At1NnsFndExpBlock *free_tail; /* +0x28 */
    u8  _pad2c[0x0a];         /* +0x2c..+0x35 */
    u16 feature_flags;        /* +0x36 */
} At1NnsFndExpHeap;

#define NNS_FndInitList                 FUN_02011974
#define NNSi_FndGetBlockRegion          FUN_02011c70
#define NNSi_FndRemoveMBlock            FUN_02011c9c
#define NNSi_FndAppendMBlock            FUN_02011cc4
#define NNSi_FndInitMBlock              FUN_02011cf4
#define NNSi_FndAllocUsedBlock          FUN_02011d94
#define NNSi_FndAllocFromExpHead        FUN_02011f14
#define NNSi_FndAllocFromExpTail        FUN_02011fc8

extern void FUN_02011974(At1NnsFndList *list, u16 link_offset);
extern void FUN_02011c70(At1NnsFndRegion *out_region, u32 block_addr);
extern u32  FUN_02011c9c(u32 list_addr, u32 block_addr);
extern u32  FUN_02011cc4(u32 list_addr, u32 block_addr, u32 prev_addr);
extern u32  FUN_02011cf4(At1NnsFndRegion *region, u16 signature);
extern u32  FUN_02011d94(u32 list_addr, u32 old_block, u32 alloc_addr, u32 size, u16 direction);
extern int  FUN_02011f14(At1NnsFndExpHeap *heap, u32 len, u32 align);
extern int  FUN_02011fc8(At1NnsFndExpHeap *heap, u32 len, u32 align);

static inline u16 At1_FndGetHeapOpt(u32 list_addr)
{
    return (u16)(*(u32 *)(list_addr - 4) & 0xff);
}

static inline void At1_FndFillAllocMemory(u32 list_addr, u32 addr, u32 size)
{
    if (At1_FndGetHeapOpt(list_addr) & 1)
        AT1_MI_FILL32_ADDR(0, addr, size);
}

static inline void At1_FndSetBlockDir(u32 hdr, u16 dir)
{
    *(u16 *)(hdr + 2) &= ~0x8000u;
    *(u16 *)(hdr + 2) |= (dir & 1) << 15;
}

static inline void At1_FndSetBlockAlign(u32 hdr, u16 align)
{
    *(u16 *)(hdr + 2) &= ~0x7f00u;
    *(u16 *)(hdr + 2) |= (align & 0x7f) << 8;
}

static inline void At1_FndSetBlockGroup(u32 hdr, u8 group_id)
{
    *(u16 *)(hdr + 2) &= ~0x00ffu;
    *(u16 *)(hdr + 2) |= (group_id & 0xff);
}

#define AT1_FND_HEAP_GROUP_ID(list_addr) (*(u16 *)((list_addr) + 16))
#define AT1_FND_HEAP_USED_TAIL(list_addr) (*(u32 *)((list_addr) + 12))
#define AT1_FND_CALL_ALLOC_USED(h, n, o, l, d) \
    (((int (*)(u32 *, u32 *, u32, u32, u32))FUN_02011d94)((u32 *)(h), (u32 *)(n), (o), (l), (d)))

/* ---- NNS_G2d Batch 3 (0x0201293c, 0x02013464, 0x0201349c, 0x020134d0, 0x020138b0, 0x02013b8c, 0x02014e44) ---- */
typedef struct At1G2dCellDataBank {
    u16 num_cells;            /* +0x00 */
    u16 bank_attr;            /* +0x02 */
    u32 cell_data_array;      /* +0x04 */
    u32 mapping_mode;         /* +0x08 */
    u32 vram_transfer_data;   /* +0x0c */
    u32 _pad10;               /* +0x10 */
    u32 user_ext_attr;        /* +0x14 */
} At1G2dCellDataBank;

typedef struct At1G2dCharData {
    u16 height_tiles;         /* +0x00 */
    u16 width_tiles;          /* +0x02 */
    u32 pixel_fmt;            /* +0x04 */
    u32 maping_type;          /* +0x08 */
    u32 char_order;           /* +0x0c */
    u32 byte_size;            /* +0x10 */
    void *raw_data;           /* +0x14 */
} At1G2dCharData;

typedef struct At1G2dAffineEntry {
    u16 affine_idx;           /* +0x00 */
    u16 group_id;             /* +0x02 */
    u16 state;                /* +0x04 */
    u16 _pad06;               /* +0x06 */
} At1G2dAffineEntry;

typedef struct At1G2dAffineSlot {
    int pa;                   /* +0x00 */
    int pb;                   /* +0x04 */
    int pc;                   /* +0x08 */
    int pd;                   /* +0x0c */
    u16 oam_refs[8];          /* +0x10..+0x1f */
} At1G2dAffineSlot;

typedef struct At1G2dMtx32 {
    int m00, m01, m10, m11, tx, ty;
} At1G2dMtx32;

typedef struct At1G2dTempMtxBuf {
    int m00, m01, m10, m11, m20, m21, tx, ty;
} At1G2dTempMtxBuf;

typedef void (*At1G2dRndSurfaceDrawFn)(void *, void *, int, int, void *);

#define g_G2dRndCoreStateWords          DAT_02104754
#define g_G2dRndCoreAffineEntries       DAT_021047e4
#define g_G2dRndCoreMtxStackA           DAT_021048e4
#define g_G2dRndCoreMtxStackB           DAT_02104be4
#define g_G2dRndCoreAffineSlots         DAT_02104ee4
#define g_G2dRndCoreTempMtx             DAT_020f66d4
#define g_G2dRndCoreStateRaw            UNK_02104754
#define g_G2dRndCoreMtxRaw              UNK_021048e4
#define g_G2dRndCoreMtxTxRaw            UNK_021048f4
#define g_G2dRndCoreMtxTyRaw            UNK_021048f8
#define g_G2dRndCoreTempMtxRaw          UNK_020f66d4
#define g_G2dRndCoreTempMtxSubRaw       UNK_020f66dc
#define g_G2dOamWidthTable              UNK_020ebe34
#define g_G2dOamHeightTable             UNK_020ebe1c
#define g_G2dSoftSpriteZState           UNK_021056f8
#define g_G2dSoftSpriteZStep            UNK_020f66f4

extern u32 DAT_02104754[];
extern At1G2dAffineEntry DAT_021047e4[];
extern At1G2dMtx32 DAT_021048e4[];
extern At1G2dMtx32 DAT_02104be4[];
extern At1G2dAffineSlot DAT_02104ee4[];
extern At1G2dTempMtxBuf DAT_020f66d4;
extern u8 UNK_02104754[];
extern u8 UNK_021048e4[];
extern u8 UNK_021048f4[];
extern u8 UNK_021048f8[];
extern u8 UNK_020f66d4[];
extern u8 UNK_020f66dc[];
extern const u16 UNK_020ebe34[4][4];
extern const u16 UNK_020ebe1c[4][4];
extern At1Vs32 UNK_021056f8[];
extern int UNK_020f66f4;

#define AT1_G2D_PLTT_BASE_SLOT(base, idx)   (*(u32 *)((u8 *)(base) + (idx) * 4 + 8))
#define AT1_G2D_RND_CONTEXT                 (*(u8 **)(UNK_02104754 + 8))
#define AT1_G2D_RND_WORD(p, off)            (*(u32 *)((u8 *)(p) + (off)))
#define AT1_G2D_RND_HALF(p, off)            (*(u16 *)((u8 *)(p) + (off)))
#define AT1_G2D_RND_VOL_WORD(p, off)        (*(At1Vu32 *)((u8 *)(p) + (off)))
#define AT1_G2D_RND_SURFACE_PTR(ctx)        (*(u8 **)((ctx) + 0x74))
#define AT1_G2D_RND_DRAW_CB(obj)            (*(At1G2dRndSurfaceDrawFn *)((obj) + 0x40))

static inline int At1_G2dGetOamWidth(u32 shape_size)
{
    return g_G2dOamWidthTable[(int)(shape_size & 0xc000) >> 14][(shape_size & 0xc0000000u) >> 30];
}

static inline int At1_G2dGetOamHeight(u32 shape_size)
{
    return g_G2dOamHeightTable[(int)(shape_size & 0xc000) >> 14][(shape_size & 0xc0000000u) >> 30];
}

static inline void At1_G3Translate(int x, int y, int z)
{
    AT1_REG_MTX_TRANS = x;
    AT1_REG_MTX_TRANS = y;
    AT1_REG_MTX_TRANS = z;
}

static inline void At1_G3Scale(int x, int y, int z)
{
    AT1_REG_MTX_SCALE = x;
    AT1_REG_MTX_SCALE = y;
    AT1_REG_MTX_SCALE = z;
}

static inline void At1_G3TexCoord(int s, int t)
{
    AT1_REG_TEXCOORD = ((u32)(u16)((s16)(s >> 8))) | (((u32)(u16)((s16)(t >> 8))) << 16);
}

static inline int At1_G2dSoftSpriteZ(int z)
{
    if (g_G2dSoftSpriteZState[2])
        return (z << 12) + g_G2dSoftSpriteZState[1];
    return z << 12;
}

static inline int *At1_G2dGetCurrentMtx(void)
{
    if (!g_G2dRndCoreStateWords[1])
        return &g_G2dRndCoreMtxStackB[g_G2dRndCoreStateWords[3]].m00;
    {
        int cur = g_G2dRndCoreStateWords[3];
        g_G2dRndCoreTempMtx.tx = g_G2dRndCoreMtxStackA[cur].tx;
        g_G2dRndCoreTempMtx.ty = g_G2dRndCoreMtxStackA[cur].ty;
        return &g_G2dRndCoreTempMtx.m10;
    }
}

#define NNSi_G2dGetCellBankBase         FUN_020128a8
#define NNSi_G2dUnpackUserExtAttr       FUN_020128c8
#define NNSi_G2dGetCellEntryPtr         FUN_02012914
#define NNS_G2dUnpackNCE                FUN_0201293c
#define NNS_G2dLookupPlttMap            FUN_0201342c
#define NNS_G2dImgProxySetLocation      FUN_02013454
#define NNS_G2dImgProxyIsLoaded         FUN_02013464
#define NNS_G2dPlttProxySetBase         FUN_0201349c
#define NNS_G2dLoadImage1DMapping       FUN_020134d0
#define NNSi_G2dRndCoreCommitAffineMtx  FUN_020138b0
#define NNSi_G2dRndCoreDrawCell         FUN_02013b8c
#define NNSi_G2dRndCoreGetPlttMap       FUN_020149e4
#define NNSi_G2dSetupSpriteTexUV        FUN_02014b98
#define NNS_G2dDrawSpriteFast           FUN_02014e44
#define GX_LoadOBJ                      FUN_0205ed6c
#define GXS_LoadOBJ                     FUN_0205edc4
#define GX_BeginLoadTex                 FUN_0205f7e4
#define GX_EndLoadTex                   FUN_0205f980

extern u32   FUN_020128a8(At1G2dCellDataBank *bank);
extern void  FUN_020128c8(void *ext_attr);
extern void *FUN_02012914(At1G2dCellDataBank *bank, int index);
extern void  FUN_0201293c(At1G2dCellDataBank *bank);
extern u32   FUN_0201342c(void *pltt_map, u16 slot);
extern void  FUN_02013454(u32 *proxy, int vram_type, u32 base_addr);
extern int   FUN_02013464(u32 *table, int index);
extern void  FUN_0201349c(u32 *base, int index, u32 value);
extern void  FUN_020134d0(At1G2dCharData *char_data, u32 vram_offset, int vram_type, u32 *img_proxy);
extern void  FUN_020138b0(void);
extern void  FUN_02013b8c(u8 *oam_rec, int x, int y);
extern void *FUN_020149e4(void *rnd_ctx);
extern void  FUN_02014b98(const u32 *oam, const void *tex_img, u32 tex_base, u32 pltt_base, u32 *out_uv);
extern void  FUN_02014e44(int x, int y, int z, const u32 *oam, const void *tex_img, u32 tex_base, u32 pltt_base);
extern void  FUN_0205ed6c(const void *src, u32 offset, u32 size);
extern void  FUN_0205edc4(const void *src, u32 offset, u32 size);
extern void  FUN_0205f7e4(void);
extern void  FUN_0205f980(void);

/* ---- NNS_G3d Batch 3 (0x02019f74, 0x0201cc18, 0x0201d43c, 0x0201daf0, 0x0201f170, 0x0201f540) ---- */
#define NNS_G3D_SIG_NSBMD               0x30444d42u
#define NNS_G3D_SIG_NSBTX               0x30585442u
#define NNS_G3D_SIG_NSBCA               0x30414342u
#define NNS_G3D_SIG_NSBMA               0x30414d42u
#define NNS_G3D_SIG_NSBTA               0x30415442u
#define NNS_G3D_SIG_NSBVA               0x30415642u
#define NNS_G3D_SIG_NSBTP               0x30505442u

typedef struct At1G3dResDict {
    u8  revision;             /* +0x00 */
    u8  num_entry;            /* +0x01 */
    u16 size_dict_blk;        /* +0x02 */
    u16 ofs_tree;             /* +0x04 */
    u16 ofs_entry;            /* +0x06 */
} At1G3dResDict;

typedef struct At1G3dDictTreeNode {
    u8  ref_bit;              /* +0x00 */
    u8  idx_left;             /* +0x01 */
    u8  idx_right;            /* +0x02 */
    u8  idx_entry;            /* +0x03 */
} At1G3dDictTreeNode;

typedef struct At1G3dDictEntryHdr {
    u16 size_unit;            /* +0x00 */
    u16 ofs_name;             /* +0x02 */
} At1G3dDictEntryHdr;

typedef struct At1G3dResName {
    u8  name[16];
} At1G3dResName;

typedef struct At1G3dResAnmHdr {
    u8  _pad00[8];            /* +0x00..+0x07 */
    At1G3dResDict dict;       /* +0x08 */
} At1G3dResAnmHdr;

typedef struct At1G3dResMatHdr {
    u8  _pad00[4];            /* +0x00..+0x03 */
    At1G3dResDict dict;       /* +0x04 */
} At1G3dResMatHdr;

typedef struct At1G3dResMdlHdr {
    u32 block_size;           /* +0x00 */
    u32 ofs_sbc;              /* +0x04 */
    u32 ofs_mat;              /* +0x08 */
    u32 ofs_shp;              /* +0x0c */
    u8  _pad10[5];            /* +0x10..+0x14 */
    u8  sbc_type;             /* +0x15 */
    u8  scaling_rule;         /* +0x16 */
    u8  tex_mtx_mode;         /* +0x17 */
    u8  num_node;             /* +0x18 */
    u8  num_mat;              /* +0x19 */
    u8  num_shp;              /* +0x1a */
    u8  first_unused_mtx;     /* +0x1b */
    u32 pos_scale;            /* +0x1c */
    u32 inv_pos_scale;        /* +0x20 */
} At1G3dResMdlHdr;

typedef struct At1G3dResMdlSmall {
    u32 _pad00;               /* +0x00 */
    u32 _pad04;               /* +0x04 */
    u32 ofs_mat;              /* +0x08 */
    u8  _pad0c[12];           /* +0x0c..+0x17 */
    u8  num_mat;              /* +0x18 */
} At1G3dResMdlSmall;

typedef struct At1G3dAnmObj {
    u8  _pad00[0x0c];         /* +0x00..+0x0b */
    void *func_anm;           /* +0x0c */
    u8  _pad10[9];            /* +0x10..+0x18 */
    u8  num_map_data;         /* +0x19 */
    u16 map_data[1];          /* +0x1a */
} At1G3dAnmObj;

typedef struct At1G3dTexSrtData {
    u32 scale_s, scale_s_ex;
    u32 scale_t, scale_t_ex;
    u32 rot, rot_ex;
    u32 trans_s, trans_s_ex;
    u32 trans_t, trans_t_ex;
} At1G3dTexSrtData;

typedef struct At1G3dTexSrtResult {
    u32 flag;                 /* +0x00 */
    u32 _pad04[5];            /* +0x04..+0x17 */
    u32 scale_s;              /* +0x18 */
    u32 scale_t;              /* +0x1c */
    u16 cos_r;                /* +0x20 */
    u16 sin_r;                /* +0x22 */
    u32 trans_s;              /* +0x24 */
    u32 trans_t;              /* +0x28 */
} At1G3dTexSrtResult;

typedef struct At1G3dPivotRow {
    u8  idx_a, idx_b, idx_c, idx_d;
} At1G3dPivotRow;

typedef struct At1G3dJntAnmResult {
    u32 flag;                 /* +0x00 */
    u32 _pad04[9];            /* +0x04..+0x27 */
    int rot[9];               /* +0x28..+0x4b */
} At1G3dJntAnmResult;

typedef struct At1G3dResNodeData {
    u16 flag;                 /* +0x00 */
    s16 m00;                  /* +0x02 */
} At1G3dResNodeData;

typedef struct At1G3dRenderObj {
    u32 flag;                 /* +0x00 */
    At1G3dResMdlHdr *res_mdl; /* +0x04 */
    u8  _pad08[0x18];         /* +0x08..+0x1f */
    u32 cb_func;              /* +0x20 */
    u8  cb_cmd;               /* +0x24 */
    u8  cb_timing;            /* +0x25 */
    u8  _pad26[2];            /* +0x26..+0x27 */
    void (*cb_init_func)(void *); /* +0x28 */
    u32 _pad2c;               /* +0x2c */
    void *ptr_user_sbc;       /* +0x30 */
} At1G3dRenderObj;

typedef struct At1G3dRS {
    void *sbc_ptr;            /* +0x00 */
    At1G3dRenderObj *render_obj; /* +0x04 */
    u32 flag;                 /* +0x08 */
    u32 cb_vec_func[0x20];    /* +0x0c..+0x8b */
    u8  cb_vec_timing[0x34];  /* +0x8c..+0xbf */
    u32 is_mat_cached;        /* +0xc0 */
    u32 _padc4;               /* +0xc4 */
    void *res_node_info;      /* +0xc8 */
    void *res_mat;            /* +0xcc */
    void *res_shp;            /* +0xd0 */
    u32 pos_scale;            /* +0xd4 */
    u32 inv_pos_scale;        /* +0xd8 */
    u32 func_jnt_scale;       /* +0xdc */
    u32 func_jnt_mtx;         /* +0xe0 */
    u32 func_tex_mtx;         /* +0xe4 */
} At1G3dRS;

#define g_G3dPivotTable                 DAT_020ec088
#define g_G3dMatColorAnmFunc            DAT_020f670c
#define g_G3dJntMtxFuncTable            DAT_020f676c
#define g_G3dJntScaleFuncTable          DAT_020f6778
#define g_G3dTexMtxFuncTable            DAT_020f6784
#define g_G3dAllocTexVramFn             UNK_020f6934
#define g_G3dFreeTexVramFn              UNK_020f6938
#define g_G3dAllocPlttVramFn            UNK_020f693c
#define g_G3dFreePlttVramFn             UNK_020f6940
#define g_G3dCurrentRS                  DAT_02105980

extern const At1G3dPivotRow DAT_020ec088[];
extern void *DAT_020f670c;
extern u32 DAT_020f676c[];
extern u32 DAT_020f6778[];
extern u32 DAT_020f6784[];
extern u32 (*UNK_020f6934)(u32, u32, u32);
extern int (*UNK_020f6938)(u32);
extern u32 (*UNK_020f693c)(u32, u32, u32);
extern int (*UNK_020f6940)(u32);
extern u8 *DAT_02105980;

static inline const At1G3dResName *At1_G3dGetResNameByIdx(const At1G3dResDict *dict, u32 idx)
{
    if (dict && idx < dict->num_entry) {
        At1G3dDictEntryHdr *hdr = (At1G3dDictEntryHdr *)((u8 *)dict + dict->ofs_entry);
        return (const At1G3dResName *)((u8 *)hdr + hdr->ofs_name) + idx;
    }
    return 0;
}

extern s32 FUN_0201d5fc(const void *dict, const void *name);

static inline s32 At1_G3dGetMatIdxByName(const At1G3dResMatHdr *mat, const At1G3dResName *name)
{
    if (mat)
        return FUN_0201d5fc(&mat->dict, name);
    return -1;
}

static inline const At1G3dTexSrtData *At1_G3dGetTexSrtData(const At1G3dResDict *dict, u32 idx)
{
    if (dict && idx < dict->num_entry) {
        u32 table = (u32)dict + dict->ofs_entry;
        return (const At1G3dTexSrtData *)(table + 4 + *(u16 *)table * idx);
    }
    return 0;
}

static inline u32 At1_G3dGetDictNameAddr(const At1G3dResDict *dict, u32 idx)
{
    if (dict && idx < dict->num_entry) {
        u32 table = (u32)dict + dict->ofs_entry;
        return table + *(u16 *)(table + 2) + idx * 16;
    }
    return 0;
}

static inline void *At1_G3dGetDictDataPtr(const At1G3dResDict *dict, u32 idx)
{
    if (dict && idx < dict->num_entry) {
        u32 table = (u32)dict + dict->ofs_entry;
        return (void *)(table + 4 + *(u16 *)table * idx);
    }
    return 0;
}

static inline void *At1_G3dGetDictDataRaw(u8 *dict, u32 idx)
{
    if (dict && idx < dict[1]) {
        u16 off = *(u16 *)(dict + 6);
        u16 stride = *(u16 *)(dict + off);
        return dict + off + 4 + stride * idx;
    }
    return 0;
}

static inline At1G3dResNodeData *At1_G3dGetJointData(u8 *dict, u32 idx)
{
    if (dict) {
        u32 *off_entry = (u32 *)At1_G3dGetDictDataRaw(dict, idx);
        if (off_entry)
            return (At1G3dResNodeData *)(dict + *off_entry);
    }
    return 0;
}

static inline void *At1_G3dGetSbc(At1G3dResMdlHdr *mdl) { return (u8 *)mdl + mdl->ofs_sbc; }
static inline void *At1_G3dGetNodeInfo(At1G3dResMdlHdr *mdl) { return mdl ? (u8 *)mdl + 0x40 : 0; }
static inline void *At1_G3dGetMat(At1G3dResMdlHdr *mdl) { return (mdl && mdl->ofs_mat) ? (u8 *)mdl + mdl->ofs_mat : 0; }
static inline void *At1_G3dGetShp(At1G3dResMdlHdr *mdl) { return (mdl && mdl->ofs_shp) ? (u8 *)mdl + mdl->ofs_shp : 0; }

#define AT1_G3D_DICT_TREE_ROOT(dict)        ((const At1G3dDictTreeNode *)((u32)(dict) + 8))
#define AT1_G3D_TEX_PLTT_FLAGS(tex)         (*(u16 *)((u8 *)(tex) + 32))
#define AT1_G3D_RS_CUR_NODE_IDX(rs)         ((*(u8 **)(rs))[1])
#define AT1_G3D_RS_NODE_INFO(rs)            (*(u8 **)((rs) + 0xc8))
#define AT1_G3D_JNT_PAYLOAD(jnt)            ((s16 *)((u8 *)(jnt) + 4))
#define AT1_G3D_SKIP_TRANS(ptr)             ((s16 *)((u8 *)(ptr) + 0xc))

#define NNS_G3dTexGetRequiredSize       FUN_02018d40
#define NNS_G3dTex4x4GetRequiredSize    FUN_02018d54
#define NNS_G3dTexSetTexKey             FUN_02018d68
#define NNS_G3dTexLoad                  FUN_02018d7c
#define NNS_G3dPlttGetRequiredSize      FUN_02018e80
#define NNS_G3dPlttSetPlttKey           FUN_02018e94
#define NNS_G3dPlttLoad                 FUN_02018e9c
#define NNS_G3dBindMdlSet               FUN_020194ec
#define NNSi_G3dDrawLoop                FUN_02019f2c
#define NNSi_G3dDraw                    FUN_02019f74
#define NNS_G3dResDefaultSetup          FUN_0201cc18
#define NNS_G3dGetResDataByName         FUN_0201d43c
#define NNS_G3dGetResDictIdxByName      FUN_0201d5fc
#define NNS_G3dGetMdlSet                FUN_0201d764
#define NNS_G3dGetTex                   FUN_0201d774
#define NNSi_G3dGetJointRotMtx          FUN_0201daf0
#define NNSi_G3dInitMatColorAnmObj      FUN_0201f170
#define NNSi_G3dCalcTexSrtLinear        FUN_0201f334
#define NNSi_G3dCalcTexSrtRot           FUN_0201f434
#define NNSi_G3dCalcTexSrtResult        FUN_0201f540

extern u32   FUN_02018d40(void *tex);
extern u32   FUN_02018d54(void *tex);
extern void  FUN_02018d68(void *tex, u32 normal_key, u32 comp_key);
extern void  FUN_02018d7c(void *tex, int exec_begin_end);
extern u32   FUN_02018e80(void *tex);
extern void  FUN_02018e94(void *tex, u32 pltt_key);
extern void  FUN_02018e9c(void *tex, int exec_begin_end);
extern void  FUN_020194ec(void *mdl_set, void *tex);
extern void  FUN_02019f2c(At1G3dRS *rs);
extern void  FUN_02019f74(At1G3dRS *rs, At1G3dRenderObj *render_obj);
extern int   FUN_0201cc18(u32 *res_file);
extern void *FUN_0201d43c(const At1G3dResDict *dict, const u32 *key);
extern void *FUN_0201d764(void *res_file);
extern void *FUN_0201d774(void *res_file);
extern void  FUN_0201daf0(At1G3dJntAnmResult *out);
extern void  FUN_0201f170(At1G3dAnmObj *anm_obj, const At1G3dResAnmHdr *res_anm, const At1G3dResMdlSmall *res_mdl);
extern u32   FUN_0201f334(const At1G3dResAnmHdr *anm, u32 val, u32 ex, u32 frame);
extern u32   FUN_0201f434(const At1G3dResAnmHdr *anm, u32 val, u32 ex, u32 frame);
extern void  FUN_0201f540(const At1G3dResAnmHdr *anm, u32 index, u32 frame, At1G3dTexSrtResult *out);

/* ---- NitroSDK WM / CARD / G2 / MB / OS / PXI / TP / PM Batch 3 ---- */
#define OS_STACK_TOP_MAGIC              0xfddb597du
#define OS_STACK_BOTTOM_MAGIC           0x7bf9dd5bu
#define MB_BEACON_CHUNK_SIZE            0x62u
#define MB_BEACON_PAYLOAD_END_OFF       0x358u
#define MB_BEACON_FRAME_SIZE            0x70
#define MB_BEACON_CRC_LEN               0x68
#define CARD_ROM_CTRL_BASE_MASK         0x07000000u
#define CARD_ROM_CTRL_CMD_BITS          0xa1000000u
#define CARD_ITCM_START                 0x01ff8000u
#define CARD_ITCM_END                   0x02000000u
#define CARD_DTCM_SIZE                  0x4000u
#define CARD_BACKUP_CANCEL_BIT          64u
#define CARD_BACKUP_RESULT_CANCELED     7u

typedef struct At1MbSegRomHdr {
    u8  _pad00[0x28];         /* +0x00..+0x27 */
    u32 arm9_ram_addr;        /* +0x28 */
    u32 arm9_size;            /* +0x2c */
    u8  _pad30[8];            /* +0x30..+0x37 */
    u32 arm7_ram_addr;        /* +0x38 */
    u32 arm7_size;            /* +0x3c */
} At1MbSegRomHdr;

typedef struct At1MbSegInfoOut {
    u32 load_addr;            /* +0x00 */
    u32 ram_addr;             /* +0x04 */
    u32 size;                 /* +0x08 */
    u32 is_arm7 : 1;          /* +0x0c bit 0 */
    u32 reserved : 31;        /* +0x0c bits 1..31 */
} At1MbSegInfoOut;

typedef struct At1MbBeaconData {
    u8  _pad000[0x4b2];       /* +0x000..+0x4b1 */
    u8  seq_flags;            /* +0x4b2 */
    u8  game_info_flags;      /* +0x4b3 */
    u8  _pad4b4;              /* +0x4b4 */
    u8  seq_no;               /* +0x4b5 */
    u16 _pad4b6;              /* +0x4b6 */
    u32 ggid;                 /* +0x4b8 */
} At1MbBeaconData;

typedef struct At1MbBeaconWork {
    u8  _pad00[0x1c];         /* +0x00..+0x1b */
    At1MbBeaconData *data;    /* +0x1c */
    u32 send_ptr;             /* +0x20 */
    u8  state;                /* +0x24 */
    u8  _pad25;               /* +0x25 */
    u8  file_no;              /* +0x26 */
    u8  frag_idx;             /* +0x27 */
    u8  frag_total;           /* +0x28 */
    u8  seq_counter;          /* +0x29 */
    u8  _pad2a[0x16];         /* +0x2a..+0x3f */
    u32 pkt_ggid;             /* +0x40 */
    u8  pkt_seq_flags : 2;    /* +0x44 bits 0..1 */
    u8  pkt_seq_no : 6;       /* +0x44 bits 2..7 */
    u8  pkt_game_flags;       /* +0x45 */
    u8  pkt_file_no;          /* +0x46 */
    u8  pkt_seq_counter;      /* +0x47 */
    u16 pkt_crc;              /* +0x48 */
    u8  pkt_frag_idx;         /* +0x4a */
    u8  pkt_frag_total;       /* +0x4b */
    u8  pkt_frag_len;         /* +0x4c */
    u8  pkt_reserved;         /* +0x4d */
    u8  pkt_payload[0x62];    /* +0x4e..+0xaf */
} At1MbBeaconWork;

typedef struct At1MbTaskItem {
    struct At1MbTaskItem *next; /* +0x00 */
    u32 active : 1;             /* +0x04 bit 0 */
    u32 prio : 31;              /* +0x04 bits 1..31 */
    int task_fn;                /* +0x08 */
    int done_fn;                /* +0x0c */
} At1MbTaskItem;

typedef struct At1MbTaskCtx {
    char _pad00[0xc0];                /* +0x00..+0xbf */
    At1MbTaskItem * volatile head;    /* +0xc0 */
    At1MbTaskItem end_sentinel;       /* +0xc4 */
} At1MbTaskCtx;

typedef struct At1OsThreadQueue {
    void *head;
    void *tail;
} At1OsThreadQueue;

typedef struct At1OsThreadLink {
    void *prev;
    void *next;
} At1OsThreadLink;

struct At1OsThreadFull {
    u32 context[0x19];          /* +0x00..+0x63 */
    int state;                  /* +0x64 */
    struct At1OsThreadFull *next; /* +0x68 */
    u32 id;                     /* +0x6c */
    u32 priority;               /* +0x70 */
    void *profiler;             /* +0x74 */
    At1OsThreadQueue *queue;    /* +0x78 */
    At1OsThreadLink link;       /* +0x7c..+0x83 */
    void *mutex;                /* +0x84 */
    At1OsThreadQueue mutex_queue; /* +0x88..+0x8f */
    u32 stack_bottom;           /* +0x90 */
    u32 stack_top;              /* +0x94 */
    u32 stack_warning_offset;   /* +0x98 */
    At1OsThreadQueue join_queue;/* +0x9c..+0xa3 */
    void *specific[3];          /* +0xa4..+0xaf */
    void *alarm_for_sleep;      /* +0xb0 */
};

typedef struct At1OsThreadInitWork {
    int switch_cb;            /* +0x00 */
    int disable_resched;      /* +0x04 */
    void *cur_thread_ptr;     /* +0x08 */
    int is_initialized;       /* +0x0c */
    u8  _pad10[0x14];         /* +0x10..+0x23 */
    u16 need_resched;         /* +0x24 */
    u16 irq_depth;            /* +0x26 */
    void *current_thread;     /* +0x28 */
    void *thread_list;        /* +0x2c */
    u8  _pad30[0x68];         /* +0x30..+0x97 */
    int idle_state;           /* +0x98 */
    u8  _pad9c[0x08];         /* +0x9c..+0xa3 */
    int idle_priority;        /* +0xa4 */
    u8  _pada8[0xb0];         /* +0xa8..+0x157 */
    int launcher_state;       /* +0x158 */
    int launcher_next;        /* +0x15c */
    int launcher_id;          /* +0x160 */
    int launcher_priority;    /* +0x164 */
    int launcher_profiler;    /* +0x168 */
    u8  _pad16c[0x18];        /* +0x16c..+0x183 */
    u32 *launcher_stack_bot;  /* +0x184 */
    u32 launcher_stack_top;   /* +0x188 */
    int launcher_stack_warn;  /* +0x18c */
    int launcher_join_head;   /* +0x190 */
    int launcher_join_tail;   /* +0x194 */
} At1OsThreadInitWork;

typedef void (*At1PxiFifoCallback)(int tag, u32 data, BOOL err);
typedef union At1PxiFifoMessage {
    struct {
        u32 tag : 5;
        u32 err : 1;
        u32 data : 26;
    } e;
    u32 raw;
} At1PxiFifoMessage;

typedef struct At1TpCalibrateParam {
    s16 x0;                   /* +0x00 */
    s16 y0;                   /* +0x02 */
    s16 x_dot_size;           /* +0x04 */
    s16 y_dot_size;           /* +0x06 */
} At1TpCalibrateParam;

#define g_CardRomHeaderPtr              DAT_020f93ec
#define g_MbBeaconWork                  DAT_02112600
#define g_MbTaskCtxPtr                  DAT_021180e0
#define g_PxiCallbackTable              G_02118524
#define g_PmSleepWorkRaw                UNK_0211a180
#define g_OsMainStackSizeSym            DAT_00000000
#define g_OsIrqStackSizeSym             DAT_00000800
#define g_OsDtcmBaseSym                 DAT_027e0000
#define g_OsThreadCurPtrSym             DAT_021181a4
#define g_OsIdleThreadSym               DAT_021181b0
#define g_OsLauncherThreadSym           DAT_02118270
#define g_OsIdleStackSym                DAT_021183f8
#define g_OsThreadInitWork              (*(At1OsThreadInitWork *)&DAT_0211817c)
#define g_CardResultBufWordsPtr         ((u32 *)DAT_021116a0.result_buf)

extern u8 *DAT_020f93ec;
#ifndef AT1_MB_USE_VOLATILE_BEACON
extern At1MbBeaconWork DAT_02112600;
#endif
extern At1MbTaskCtx *DAT_021180e0;
extern At1PxiFifoCallback G_02118524[];
extern u8 UNK_0211a180[];
extern u8 DAT_00000000[];
extern u8 DAT_00000800[];
extern u8 DAT_027e0000[];
extern u8 DAT_021181a4[];
extern u8 DAT_021181b0[];
extern u8 DAT_02118270[];
extern u8 DAT_021183f8[];

#define AT1_CARD_ROM_LATENCY_WORD()     (*(u32 *)(g_CardRomHeaderPtr + 0x60))
#define AT1_PM_SLEEP_PRE_CB()           (*(void **)(g_PmSleepWorkRaw + 12))
#define AT1_PM_SLEEP_POST_CB()          (*(void **)(g_PmSleepWorkRaw + 24))
#define AT1_OS_INIT_SP_LO_NEG()         (0x027e0080u - (u32)(int)g_OsMainStackSizeSym)
#define AT1_OS_INIT_SP_HI()             ((u32)g_OsDtcmBaseSym + 0x3f80u - (u32)(int)g_OsIrqStackSizeSym)
#define AT1_OS_INIT_SP_LO_POS()         ((u32)g_OsDtcmBaseSym + 0x3f80u - (u32)(int)g_OsIrqStackSizeSym - (u32)(int)g_OsMainStackSizeSym)
#define AT1_TP_CAL_OFFSET(a, b, d, s)   ((s32)(s16)((((s32)((a) + (b)) << 8) - (s32)(d) * ((s))) >> 7))

static inline void At1_CpSetDiv32_32(u32 numer, u32 denom)
{
    AT1_REG_DIVCNT = 0;
    AT1_REG_DIV_NUMER_32 = numer;
    *(u64 *)0x04000298u = denom;
}

static inline s32 At1_CpGetDivResult32(void)
{
    while (AT1_CP_IsDivBusy()) {}
    return AT1_REG_DIV_RESULT_S32;
}

static inline int At1_PxiReadFromFifo(u32 *buf)
{
    u32 irq_state;
    if (AT1_REG_PXI_FIFO_CNT & 0x4000) {
        AT1_REG_PXI_FIFO_CNT |= 0xc000;
        return -3;
    }
    irq_state = AT1_OS_DisableInterrupts();
    if (AT1_REG_PXI_FIFO_CNT & 0x100) {
        AT1_OS_RestoreInterrupts(irq_state);
        return -4;
    }
    *buf = AT1_REG_PXI_RECV_FIFO;
    AT1_OS_RestoreInterrupts(irq_state);
    return 0;
}

static inline int At1_PxiSetToFifo(u32 data)
{
    u32 irq_state;
    if (AT1_REG_PXI_FIFO_CNT & 0x4000) {
        AT1_REG_PXI_FIFO_CNT |= 0xc000;
        return -2;
    }
    irq_state = AT1_OS_DisableInterrupts();
    if (AT1_REG_PXI_FIFO_CNT & 2) {
        AT1_OS_RestoreInterrupts(irq_state);
        return -1;
    }
    AT1_REG_PXI_SEND_FIFO = data;
    AT1_OS_RestoreInterrupts(irq_state);
    return 0;
}

static inline void At1_OsInitThreadQueue(At1OsThreadQueue *q)
{
    q->head = q->tail = 0;
}

#define WM_StartDataSharing             FUN_020549f8
#define WMi_SetGameInfo                 FUN_02055690
#define CARDi_GetBackupPageSize         FUN_020562ac
#define CARDi_TryStartRomDma            FUN_02056620
#define G2_GetBG3ScrPtr                 FUN_0205e1dc
#define MATH_CountPopulation            FUN_0205fc98
#define MBi_ReadSegmentEntry            FUN_02061b20
#define MBi_CalcBeaconCrc               FUN_02061fc8
#define MBi_SendBeaconFixed             FUN_02062450
#define MBi_IsTaskAvailable             FUN_02064840
#define MBi_SetTask                     FUN_02064888
#define OS_SetIrqMask                   FUN_02065dd4
#define OS_AllocThreadId                FUN_020662e8
#define OSi_InsertThreadToList          FUN_02066430
#define OS_InitThread                   FUN_020665a0
#define OS_InitContext                  FUN_02066dd8
#define OS_SetThreadDestructor          FUN_02066dd0
#define OSi_SetIdleThread               FUN_02066d30
#define OSi_IdleThreadProc              FUN_02066d58
#define DC_FlushAll                     FUN_020673a0
#define IC_InvalidateAll                FUN_0206743c
#define IC_InvalidateRange              FUN_02067448
#define OS_GetDtcmAddress               FUN_02067a74
#define OS_IsTickAvailable              FUN_02067d94
#define OS_Halt                         FUN_02068738
#define PXIi_HandlerRecvFifoNotEmpty    FUN_02068948
#define TP_CalcCalibrateParam           FUN_0206af70
#define PMi_SendSleepCommand            FUN_0206b4dc
#define PM_SetLCDPower                  FUN_0206b740
#define PM_SetBackLight                 FUN_0206b7e4
#define PM_ForceToPowerOff              FUN_0206b8b8
#define PM_GetBackLight                 FUN_0206b90c
#define PM_GoSleepMode                  FUN_0206b994
#define PM_SetAmpGain                   FUN_0206bbd4
#define PM_GetLCDPower                  FUN_0206bcec
#define PMi_ExecuteCallbackList         FUN_0206be90

extern int  FUN_020549f8(At1WmDsRing *ring, u32 channel, u32 aid_mask, u32 data_len, int double_mode);
extern void FUN_02055690(int cb, void *info, int len, int ggid, int tgid, int attr);
extern u32  FUN_020562ac(void);
extern int  FUN_02056620(u32 *rom_stat_words);
extern u32  FUN_0205e1dc(void);
extern u32  FUN_0205fc98(u32 x);
extern void FUN_02061b20(At1MbSegRomHdr *rom_hdr, int *seg_type, At1MbSegInfoOut *out_seg, u32 *arm7_buf_ptr);
extern u16  FUN_02061fc8(void *buf, int len);
extern void FUN_02062450(int ggid, int tgid, u8 attr);
extern int  FUN_02064840(void);
extern void FUN_02064888(At1MbTaskItem *task, int task_fn, int done_fn, u32 prio);
extern u32  FUN_02065dd4(u32 mask);
extern u32  FUN_020662e8(void);
extern void FUN_02066430(At1OsThreadFull *thread);
extern void FUN_020665a0(void);
extern u32  FUN_02066d30(int val);
extern void FUN_02066d58(void);
extern void FUN_02066dd0(At1OsThreadFull *thread, void *dtor);
extern void FUN_02066dd8(u32 *ctx, u32 pc, u32 sp);
extern void FUN_020673a0(void);
extern void FUN_0206743c(void);
extern void FUN_02067448(u32 addr, u32 size);
extern u32  FUN_02067a74(void);
extern int  FUN_02067d94(void);
extern void FUN_02068738(void);
extern void FUN_02068948(void);
extern u32  FUN_0206af70(At1TpCalibrateParam *cal, u16 raw_x1, u16 raw_y1, u16 dx1, u16 dy1, u16 raw_x2, u16 raw_y2, u16 dx2, u16 dy2);
extern int  FUN_0206b4dc(u16 trigger, u16 logic_and_key);
extern void FUN_0206b740(int power);
extern void FUN_0206b7e4(int target, int sw);
extern void FUN_0206b8b8(void);
extern void FUN_0206b90c(int *top_out, int *bot_out);
extern void FUN_0206b994(u32 trigger, u32 logic, u16 key_pattern);
extern void FUN_0206bbd4(int a, int b, int c, int d);
extern int  FUN_0206bcec(void);
extern void FUN_0206be90(void *list_head);

/* ============================================================================
 * Batch 4: MSL, NNS_Snd/Fnd/G2d/G3d/Gfd, CPS, NitroSDK WM/CTRDG/FS/MB
 * ========================================================================== */

/* ---- Shared MMIO additions for Batch 4 ---- */
#define AT1_REG_EXMEMCNT                (*(At1Vu16 *)0x04000204u)
#define AT1_CTRDG_GBA_ROM_SRC           ((const void *)0x08000080u)
#define AT1_CTRDG_BIOS_SRC              ((const void *)0xffff0020u)
#define AT1_CTRDG_FLAG_A                (*(At1Vu8 *)0x027fff9au)
#define AT1_CTRDG_FLAG_B                (*(At1Vu8 *)0x027fff9bu)

/* ---- MSL Decimal Power of 2 (0x02007208) ---- */
#define g_MslPow2Neg64                  DAT_020f64cc
#define g_MslPow2Neg53                  DAT_020f64fc
#define g_MslPow2Neg32                  DAT_020f6524
#define g_MslPow2Neg16                  DAT_020f653c
#define g_MslPow2Neg8                   DAT_020f654c
#define g_MslPow2Neg7                   DAT_020f6554
#define g_MslPow2Neg6                   DAT_020f655c
#define g_MslPow2Neg5                   DAT_020f6564
#define g_MslPow2Neg4                   DAT_020f656c
#define g_MslPow2Neg3                   DAT_020f6570
#define g_MslPow2Neg2                   DAT_020f6574
#define g_MslPow2Neg1                   DAT_020f6578
#define g_MslPow2Zero                   DAT_020f657c
#define g_MslPow2Pos1                   DAT_020f6580
#define g_MslPow2Pos2                   DAT_020f6584
#define g_MslPow2Pos3                   DAT_020f6588
#define g_MslPow2Pos4                   DAT_020f658c
#define g_MslPow2Pos5                   DAT_020f6590
#define g_MslPow2Pos6                   DAT_020f6594
#define g_MslPow2Pos7                   DAT_020f6598
#define g_MslPow2Pos8                   DAT_020f659c

extern const char DAT_020f64cc[];
extern const char DAT_020f64fc[];
extern const char DAT_020f6524[];
extern const char DAT_020f653c[];
extern const char DAT_020f654c[];
extern const char DAT_020f6554[];
extern const char DAT_020f655c[];
extern const char DAT_020f6564[];
extern const char DAT_020f656c[];
extern const char DAT_020f6570[];
extern const char DAT_020f6574[];
extern const char DAT_020f6578[];
extern const char DAT_020f657c[];
extern const char DAT_020f6580[];
extern const char DAT_020f6584[];
extern const char DAT_020f6588[];
extern const char DAT_020f658c[];
extern const char DAT_020f6590[];
extern const char DAT_020f6594[];
extern const char DAT_020f6598[];
extern const char DAT_020f659c[];

#define AT1_MSL_DEC_FROM_STR(d, s, e)   (((void (*)(At1MslDigitDecimal *, const char *, s16))FUN_0200716c)((d), (s), (e)))
#define AT1_MSL_HALF_POW(p)             (((p) + (int)((u32)((p) & 0x80000000u) >> 31)) >> 1)

#define MSL_DecimalMul                  FUN_02006fe8
#define MSL_DecimalPow2                 FUN_02007208

extern void FUN_02006fe8(At1MslDigitDecimal *out, const At1MslDigitDecimal *a, const At1MslDigitDecimal *b);
extern void FUN_02007208(At1MslDigitDecimal *out, int power);

/* ---- NNS_Snd / NNS_SndArc / NNS_SndStrm Batch 4 ---- */
typedef struct At1NnsSndStrmObj {
    u8  _pad00[0x24];         /* +0x00..+0x23 */
    s32 active_flag;          /* +0x24 */
    u8  _pad28[0x1c];         /* +0x28..+0x43 */
    u32 ch_bit_flag;          /* +0x44 */
    u32 ch_count;             /* +0x48 */
    u8  ch_no[16];            /* +0x4c..+0x5b */
} At1NnsSndStrmObj;

typedef struct At1NnsSndArcStrmFlags {
    u32 reserved_lo : 6;
    u32 mono : 1;
    u32 reserved_hi : 25;
} At1NnsSndArcStrmFlags;

typedef void (*At1NnsSndStrmCb)(u32, u32, u32, u32, u32, void *);

#define AT1_SND_ARC_STRM_OPEN(p, id)    ((*(int (**)(void *, u32))((p) + 356))((p), (id)))
#define AT1_SND_ARC_STRM_CLOSE(p)       ((*(void (**)(void *))((p) + 360))((p)))
#define AT1_SND_ARC_STRM_FLAGS(p)       ((At1NnsSndArcStrmFlags *)((p) + 272))
#define AT1_SND_ARC_STRM_WORD(p, off)   (*(u32 *)((p) + (off)))
#define AT1_SND_ARC_STRM_HALF(p, off)   (*(u16 *)((p) + (off)))
#define AT1_SND_ARC_STRM_BYTE(p, off)   (*(u8 *)((p) + (off)))
#define AT1_SND_ARC_STRM_CALC_OFFSET(p, ms) ((u32)(((u64)*(u16 *)((p) + 196) * (ms)) / 1000))

#define NNS_SndUnlockChannel            FUN_0200d5b0
#define NNS_SndStrmFreeChannel          FUN_0200e0e4
#define NNS_SndStrmSetup                FUN_0200e10c
#define NNS_SndStrmStopAsync            FUN_0200e300
#define NNSi_SndStrmSetChannelPan       FUN_0200e388
#define NNSi_SndStrmStopInternal        FUN_0200e3b8
#define NNS_SndArcClearAllCache         FUN_0200f3a0
#define NNS_SndHeapIsEmpty              FUN_0200f3c0
#define NNSi_SndHeapCheckEmpty          FUN_0200f430
#define NNS_SndWaveArcTableDispose      FUN_0200fc1c
#define NNSi_SndArcStrmAllocPlayer      FUN_02010504
#define NNSi_SndArcStrmFreePlayer       FUN_02010590
#define NNSi_SndArcStrmPrepareEx        FUN_020105bc
#define NNSi_SndArcStrmAllocChannel     FUN_02010980
#define NNSi_SndArcStrmFreeChannel      FUN_020109b8
#define NNSi_SndArcStrmCallback         FUN_02010c04
#define NNSi_SndArcStrmInitInfo         FUN_020116a8
#define NNSi_SndArcStrmInitFade         FUN_020118d0
#define NNSi_SndArcStrmStartFade        FUN_020118e8
#define SND_SetChannelPan               FUN_02069784
#define SND_WaitForCommandProc          FUN_02069dec
#define SND_GetCurrentCommandTag        FUN_02069e58

extern void  FUN_0200d5b0(u32 ch_bit_flag);
extern void  FUN_0200e0e4(At1NnsSndStrmObj *strm);
extern int   FUN_0200e10c(void *strm, int fmt, u32 buf, u32 buf_size, u32 timer, int interval, At1NnsSndStrmCb cb, void *arg);
extern At1NnsSndStrmObj *FUN_0200e300(At1NnsSndStrmObj *strm);
extern u8   *FUN_0200e388(At1NnsSndStrmObj *strm, s32 ch_idx, s32 pan);
extern At1NnsSndStrmObj *FUN_0200e3b8(At1NnsSndStrmObj *strm);
extern void  FUN_0200f3a0(void);
extern u32   FUN_0200f3c0(void *heap_a, void *heap_b);
extern u32   FUN_0200f430(void *heap_a, void *heap_b);
extern void  FUN_0200fc1c(void *wave_arc, u32 unused_len, void *heap_addr, void *cb_arg);
extern char *FUN_02010504(void *owner, u32 slot, int prio);
extern void  FUN_02010590(void *player);
extern int   FUN_020105bc(void *owner, char *res_info, u32 slot, int prio, u32 strm_no, u32 start_ms, u32 a, u32 b, u32 c, u32 d);
extern int   FUN_02010980(void *player, int num_ch, void *ch_list);
extern void  FUN_020109b8(void *player);
extern void  FUN_02010c04(u32 status, u32 num_ch, u32 buf, u32 len, u32 fmt, void *arg);
extern void  FUN_020116a8(void *player, u32 file_id);
extern void  FUN_020118d0(void *fade);
extern u32   FUN_020118e8(void *fade, u32 target, u32 frames);
extern u8   *FUN_02069784(u32 ch_mask, s32 pan);
extern void  FUN_02069dec(u32 tag);
extern u32   FUN_02069e58(void);

/* ---- NNS_Fnd Archive / NNS_G2d / NNS_G3d / NNS_Gfd Batch 4 ---- */
typedef struct At1G2dManageArea {
    u16 from_idx;
    u16 to_idx;
    u16 current_idx;
} At1G2dManageArea;

typedef struct At1G2dOamManager {
    int engine_type;
    At1G2dManageArea attr_area;
    At1G2dManageArea affine_area;
    int _pad10;
    int fast_apply;
} At1G2dOamManager;

typedef struct At1G2dOamEntry {
    u16 attr0, attr1, attr2, attr3;
} At1G2dOamEntry;

typedef struct At1G2dOamAffineEntry {
    u16 _pad0[3], pa;
    u16 _pad1[3], pb;
    u16 _pad2[3], pc;
    u16 _pad3[3], pd;
} At1G2dOamAffineEntry;

typedef struct At1G2dOamBufferTable {
    u8 _pad00[0x100];
    At1G2dOamEntry entries[0x88];
} At1G2dOamBufferTable;

typedef union At1GxOamAttr {
    struct {
        u32 y : 8;
        u32 rs_mode : 2;
        u32 obj_mode : 2;
        u32 mosaic : 1;
        u32 color_mode : 1;
        u32 shape : 2;
        u32 x : 9;
        u32 rs_param : 3;
        u32 flip_h : 1;
        u32 flip_v : 1;
        u32 size : 2;
    } bits;
    u32 attr01;
} At1GxOamAttr;

typedef struct At1G2dRndInstance {
    u32 _pad00;               /* +0x00 */
    u32 _pad04;               /* +0x04 */
    u8 *img_proxy_raw;        /* +0x08 */
    u32 _pad0c;               /* +0x0c */
    u32 _pad10;               /* +0x10 */
    u32 tex_base_addr;        /* +0x14 */
    u32 pltt_base_addr;       /* +0x18 */
    u32 _pad1c;               /* +0x1c */
    u32 _pad20;               /* +0x20 */
    u32 flip_enabled;         /* +0x24 */
    u32 _pad28[6];            /* +0x28..+0x3f */
    u8  cur_mtx_pos;          /* +0x40 */
} At1G2dRndInstance;

typedef struct At1G2dBitReader {
    const u8 *cursor;
    s8 available;
    u8 cur_byte;
} At1G2dBitReader;

typedef struct At1G2dBlitInfo {
    u32 *destination;
    const u8 *source;
    int x, y, width, height;
    u32 stride_bits, input_bits, output_bits, palette;
} At1G2dBlitInfo;

typedef struct At1G2dPixelPair {
    u32 lo, hi;
} At1G2dPixelPair;

typedef struct At1G2dCanvasHeader {
    u8 *pixels;
    u32 width;
    u32 height;
} At1G2dCanvasHeader;

typedef struct At1G2dCanvas1D {
    At1G2dCanvasHeader hdr;
    u8  depth;
    u8  _pad[3];
    u32 pitch;
} At1G2dCanvas1D;

typedef struct At1G2dCanvasLayout2D {
    u32 base_w : 8;
    u32 base_h : 8;
    u32 _pad : 16;
} At1G2dCanvasLayout2D;

typedef struct At1G2dCanvas2D {
    u8 *pixels;
    u32 width;
    u32 height;
    u8  depth;
    u8  _pad[3];
    At1G2dCanvasLayout2D layout;
} At1G2dCanvas2D;

typedef struct At1G2dFontGlyph {
    const u8 *metrics;
    const u8 *pixels;
} At1G2dFontGlyph;

typedef struct At1G3dResMatFull {
    u16 ofs_tex_pltt_info;
    u16 ofs_dict;
    At1G3dResDict dict;
} At1G3dResMatFull;

typedef struct At1G3dResMatData {
    u16 item_tag;
    u16 size;
    u32 diff_amb;
    u32 spec_emi;
    u32 poly_attr;
    u32 poly_attr_mask;
    u32 tex_image_param;
    u32 tex_image_param_mask;
    u16 tex_pltt_base;
    u16 flag;
    u16 orig_width;
    u16 orig_height;
    fx32 mag_w;
    fx32 mag_h;
} At1G3dResMatData;

typedef struct At1G3dTexToMatBind {
    u16 offset;
    u8  num_idx;
    u8  flag;
} At1G3dTexToMatBind;

typedef struct At1G3dDictTexData {
    u32 tex_image_param;
    u32 extra_param;
} At1G3dDictTexData;

typedef struct At1G3dResTexInfo {
    u32 vram_key;
    u16 size_tex;
    u16 ofs_dict;
    u16 flag;
    u16 _pad;
    u32 ofs_tex;
} At1G3dResTexInfo;

typedef struct At1G3dResTex {
    u32 header[2];
    At1G3dResTexInfo tex_info;
    At1G3dResTexInfo tex4x4_info;
} At1G3dResTex;

typedef struct At1GfdVramSlot {
    u32 sz_free;
    u32 sz_nrm;
    u32 sz_4x4;
} At1GfdVramSlot;

typedef struct At1GfdVramSlotTable {
    At1GfdVramSlot slots[4];
} At1GfdVramSlotTable;

typedef struct At1GfdLnkVramMan {
    void *free_list;
} At1GfdLnkVramMan;

typedef struct At1GfdTexVramMgr {
    At1GfdLnkVramMan mgr_nrm;
    At1GfdLnkVramMan mgr_4x4;
    void *free_list;
    u32 sz_nrm;
    u32 sz_4x4;
    void *work_head;
    u32 sz_work;
} At1GfdTexVramMgr;

#define g_G2dOamWidthTableD             DAT_020ebe34
#define g_G2dOamHeightTableD            DAT_020ebe1c
#define g_G2dOamUploadFuncs             DAT_020f66c0
#define g_G2dOamBufferTables            DAT_02103794
#define g_G2dCurRndInstance             DAT_02105718
#define g_GfdDefaultTexSlotTable        DAT_020ec13c
#define g_GfdTexVramMgr                 DAT_02107024
#define g_GfdTexVramNrmMan              UNK_02107024
#define g_GfdTexVram4x4Man              DAT_02107028
#define g_GfdTexVramFreeList            DAT_0210702c

extern const u16 DAT_020ebe34[4][4];
extern const u16 DAT_020ebe1c[4][4];
extern void (*DAT_020f66c0[])(const void *, u32, u32);
extern At1G2dOamBufferTable DAT_02103794[];
extern At1G2dRndInstance *DAT_02105718;
extern const At1GfdVramSlotTable DAT_020ec13c;
extern At1GfdTexVramMgr DAT_02107024;
extern At1GfdLnkVramMan UNK_02107024;
extern At1GfdLnkVramMan DAT_02107028;
extern void *DAT_0210702c;

#define AT1_G2D_FONT_INFO(font)         (*(const u8 **)((u8 *)(font)[0] + 8))
#define AT1_G2D_PLTT_LOADED_SLOT(b, i)  (*(int *)((u8 *)(b) + (i) * 4 + 8))
#define AT1_G2D_BG_SIZE_W(p)            (*(u16 *)(p))
#define AT1_G2D_BG_SIZE_H(p)            (*(u16 *)((p) + 2))
#define AT1_G2D_PIXEL_PAIR_PTR(p)       ((At1G2dPixelPair *)(p))
#define AT1_G3D_MAT_IDX_ARRAY(m, b)     ((u8 *)(m) + (b)->offset)
#define AT1_G2D_OAM_AFFINE_PTR(mgr)     (&((At1G2dOamAffineEntry *)g_G2dOamBufferTables[(mgr)->engine_type].entries)[(mgr)->affine_area.from_idx])

static inline int At1_G2dIsManageAreaValid(const At1G2dManageArea *area)
{
    return (area->current_idx <= area->to_idx + 1) && (area->from_idx <= area->to_idx);
}

static inline s16 At1_G2dGetOamX(const At1GxOamAttr *oam)
{
    s16 x = (s16)oam->bits.x;
    if (x > 255)
        x |= 0xff00;
    return x;
}

static inline s16 At1_G2dGetOamY(const At1GxOamAttr *oam)
{
    s16 y = (s16)oam->bits.y;
    if (y > 127)
        y |= 0xff00;
    return y;
}

static inline u16 At1_G2dGetOamSizeXD(u32 shape)
{
    return g_G2dOamWidthTableD[(int)(shape & 0xc000) >> 14][(shape & 0xc0000000u) >> 30];
}

static inline u16 At1_G2dGetOamSizeYD(u32 shape)
{
    return g_G2dOamHeightTableD[(int)(shape & 0xc000) >> 14][(shape & 0xc0000000u) >> 30];
}

static inline void *At1_G3dGetDictDataByIdx(const At1G3dResDict *dict, u32 idx)
{
    if (dict && idx < dict->num_entry) {
        const At1G3dDictEntryHdr *hdr = (const At1G3dDictEntryHdr *)((const u8 *)dict + dict->ofs_entry);
        return (void *)((const u8 *)hdr + 4 + hdr->size_unit * idx);
    }
    return 0;
}

static inline At1G3dResMatData *At1_G3dGetMatDataByIdx(const At1G3dResMatFull *mat, u32 idx)
{
    if (mat) {
        u32 *off_ptr = (u32 *)At1_G3dGetDictDataByIdx(&mat->dict, idx);
        if (off_ptr)
            return (At1G3dResMatData *)((u8 *)mat + *off_ptr);
    }
    return 0;
}

#define AT1_NNS_FndUnmountArchive       FUN_02012748
#define NNS_G2dApplyOamManagerToHW      FUN_020130e8
#define NNS_G2dPlttProxyIsLoaded        FUN_020134b4
#define NNSi_G2dBGFindSizeEntry         FUN_02015094
#define NNS_G2dRndCoreAppendOam         FUN_020164d8
#define NNSi_G2dRndIsFlipH              FUN_020168cc
#define NNSi_G2dRndIsFlipV              FUN_020168e0
#define NNSi_G2dCharCanvasCalcTile2D    FUN_02016f34
#define NNSi_G2dCharCanvasBlitGlyph     FUN_02017180
#define NNS_G2dCharCanvasDrawGlyph1D    FUN_020173c0
#define NNS_G2dCharCanvasDrawGlyph2D    FUN_02017558
#define NNSi_G2dBitReaderRead           FUN_02018878
#define NNS_G3dBindMdlTexEntry          FUN_02018f0c
#define NNSi_GfdInitLnkVramMan          FUN_02020728
#define NNSi_GfdInitLnkFreeList         FUN_02020734
#define NNSi_GfdAddNewFreeBlock         FUN_02020780
#define NNSi_GfdMergeAllFreeBlocks      FUN_02020930
#define NNS_GfdResetLnkTexVramState     FUN_02020ba8
#define FS_ReleaseArchiveName           FUN_02059798
#define G3_LoadMtx43                    FUN_0205e550
#define GX_LoadOAM                      FUN_0205ecc0
#define GXS_LoadOAM                     FUN_0205ed14

extern int  FUN_02012748(At1FsArchive *arc);
extern void FUN_020130e8(At1G2dOamManager *mgr);
extern int  FUN_020134b4(u32 *base, int index);
extern u8  *FUN_02015094(u8 *table, int width, int height);
extern void FUN_020164d8(At1GxOamAttr *oam);
extern int  FUN_020168cc(At1G2dRndInstance *rnd);
extern int  FUN_020168e0(At1G2dRndInstance *rnd);
extern u32  FUN_02016f34(u32 tx, u32 ty, u32 cw, u32 ch, u32 bw, u32 bh);
extern void FUN_02017180(At1G2dBlitInfo *blit);
extern void FUN_020173c0(const At1G2dCanvas1D *canvas, void **font, int x, int y, u32 palette, const At1G2dFontGlyph *glyph);
extern void FUN_02017558(const At1G2dCanvas2D *canvas, void **font, int x, int y, u32 palette, const At1G2dFontGlyph *glyph);
extern u32  FUN_02018878(At1G2dBitReader *reader, int nbits);
extern void FUN_02018f0c(At1G3dResMatFull *mat, At1G3dTexToMatBind *bind, const At1G3dResTex *tex, const At1G3dDictTexData *tex_data);
extern void FUN_02020728(At1GfdLnkVramMan *man);
extern void *FUN_02020734(void *work_head, u32 count);
extern int  FUN_02020780(At1GfdLnkVramMan *man, void *free_list, u32 addr, u32 size);
extern void FUN_02020930(At1GfdLnkVramMan *man, void *free_list);
extern void FUN_02020ba8(void);
extern void FUN_02059798(At1FsArchive *arc);
extern void FUN_0205e550(void *mtx);
extern void FUN_0205ecc0(const void *src, u32 offset, u32 size);
extern void FUN_0205ed14(const void *src, u32 offset, u32 size);

static inline void At1_G2dUpdateOamFlip(At1GxOamAttr *oam)
{
    u32 flip_h = oam->bits.flip_h;
    u32 flip_v;
    flip_h ^= NNSi_G2dRndIsFlipH(g_G2dCurRndInstance);
    flip_v = oam->bits.flip_v;
    flip_v ^= NNSi_G2dRndIsFlipV(g_G2dCurRndInstance);
    oam->attr01 &= ~0x10000000u;
    oam->attr01 |= (flip_h << 28);
    oam->attr01 &= ~0x20000000u;
    oam->attr01 |= (flip_v << 29);
}

static inline void At1_GfdInitSlot(At1GfdLnkVramMan *man, void *free_list, u32 addr, u32 size)
{
    if (size)
        NNSi_GfdAddNewFreeBlock(man, free_list, addr, size);
}

/* ---- CPS Startup / TCP / IPv4 Reassembly / DHCP / SSL / SHA-1 Batch 4 ---- */
typedef struct At1CpsRandCtx32 {
    u64 x;
    u64 mul;
    u64 add;
} At1CpsRandCtx32;

typedef struct At1CpsConfig {
    u32 mode;                 /* +0x00 */
    u32 alloc_fn;             /* +0x04 */
    u32 free_fn;              /* +0x08 */
    u32 dhcp_cb;              /* +0x0c */
    u32 link_cb;              /* +0x10 */
    u64 seed;                 /* +0x14 */
    u32 dns0;                 /* +0x1c */
    u32 dns1;                 /* +0x20 */
    u32 mss;                  /* +0x24 */
    u32 max_arp;              /* +0x28 */
    u32 lan_buflen;           /* +0x2c */
} At1CpsConfig;

typedef struct At1CpsState {
    u8  flags;                /* +0x00 */
    u8  shutting_down;        /* +0x01 */
    u16 mss;                  /* +0x02 */
    u32 _pad04;               /* +0x04 */
    u16 ephem_port;           /* +0x08 */
    u16 _pad0a;               /* +0x0a */
    u32 _pad0c;               /* +0x0c */
    u32 mode;                 /* +0x10 */
    u32 alloc_fn;             /* +0x14 */
    u32 dhcp_cb;              /* +0x18 */
    u32 netmask;              /* +0x1c */
    u32 dhcp_server;          /* +0x20 */
    u32 lan_buflen;           /* +0x24 */
    u32 gateway_a;            /* +0x28 */
    u32 gateway_b;            /* +0x2c */
    u32 dhcp_ip;              /* +0x30 */
    u32 max_arp;              /* +0x34 */
    u32 _pad38;               /* +0x38 */
    u32 _pad3c;               /* +0x3c */
    u32 free_fn;              /* +0x40 */
    u32 _pad44;               /* +0x44 */
    u32 link_cb;              /* +0x48 */
    u32 lease_time;           /* +0x4c */
    u32 my_ip;                /* +0x50 */
    u32 _pad54;               /* +0x54 */
    u32 dns0;                 /* +0x58 */
    u32 dns1;                 /* +0x5c */
    u32 _pad60;               /* +0x60 */
    u32 _pad64;               /* +0x64 */
    At1CpsRandCtx32 rng;      /* +0x68..+0x7f */
} At1CpsState;

typedef struct At1CpsFragSlot {
    u32 src_ip;               /* +0x00 */
    u16 frag_count;           /* +0x04 */
    u16 ip_id;                /* +0x06 */
    u16 total_blocks;         /* +0x08 */
    u16 total_len;            /* +0x0a */
    u16 start[8];             /* +0x0c */
    u16 end[8];               /* +0x1c */
    u32 timestamp;            /* +0x2c */
    u8 *payload;              /* +0x30 */
    u8 *buffer;               /* +0x34 */
} At1CpsFragSlot;

#define g_CpsStateRaw                   UNK_02107054
#define g_CpsMacAddrRaw                 UNK_0210753c
#define g_CpsFragTable                  DAT_0210737c
#define g_CpsSslAlertBytes              UNK_020ec16c
#define g_CpsSslAllocFn                 UNK_02107068
#define g_CpsSslFreeFn                  UNK_02107094
#define g_CpsInitToken                  UNK_02000bc4
#define g_CpsThreadPrio                 DAT_020f6944
#define g_CpsMacAddrBuf                 DAT_0210753c
#define g_CpsRxThread                   DAT_021072bc
#define g_CpsTxThread                   DAT_021071fc
#define g_CpsRxStack                    DAT_02108880
#define g_CpsTxStack                    DAT_02108080

#ifdef AT1_CPS_USE_STATE_STRUCT
#define g_CpsState                      DAT_02107054
extern At1CpsState DAT_02107054;
#endif
extern u8 UNK_02107054[];
extern u8 UNK_0210753c[];
extern At1CpsFragSlot DAT_0210737c[];
extern u8 UNK_020ec16c[];
extern void *(*UNK_02107068)(u32);
extern void (*UNK_02107094)(void *);
extern u8 UNK_02000bc4[];
extern u32 DAT_020f6944;
extern u8 DAT_0210753c[];
extern u8 DAT_021072bc[];
extern u8 DAT_021071fc[];
extern u8 DAT_02108880[];
extern u8 DAT_02108080[];
extern u8 FUN_02021098[];
extern u8 FUN_0202109c[];
extern u8 FUN_02023e14[];
extern u8 FUN_02024a78[];

#define AT1_CPS_BE16_U(v)               ((u16)(((u16)(v) >> 8) | ((u16)(v) << 8)))
#define AT1_CPS_BE16_S(v)               ((u16)(((int)(v) >> 8) | ((int)(v) << 8)))
#define AT1_CPS_BE32_U16(p, off)        (((u32)AT1_CPS_BE16_U(AT1_U16_AT((p), (off))) << 16) | AT1_CPS_BE16_U(AT1_U16_AT((p), (off) + 2)))
#define AT1_CPS_BE32_S16(p, off)        (((u32)AT1_CPS_BE16_S(AT1_U16_AT((p), (off))) << 16) | AT1_CPS_BE16_S(AT1_U16_AT((p), (off) + 2)))
#define AT1_CPS_BE32_BYTES(p)           ((((u32)(u16)(((p)[0] << 8) | (p)[1])) << 16) | (u16)(((p)[2] << 8) | (p)[3]))
#define AT1_CPS_TICK()                  ((u32)(OS_GetTick() >> 16))
#define AT1_CPS_RAW_WORD(off)           (*(u32 *)(g_CpsStateRaw + (off)))
#define AT1_CPS_LINK_UP()               (((int (*)(void))AT1_CPS_RAW_WORD(72))())
#define AT1_CPS_RAW_ALLOC(sz)           (((u8 *(*)(u32))AT1_CPS_RAW_WORD(20))(sz))
#define AT1_CPS_RAW_FREE(ptr)           (((void (*)(void *))AT1_CPS_RAW_WORD(64))(ptr))
#define AT1_CPS_TCP_WAKE(soc)           do { AT1_U32_AT((soc), 4) = 0; OS_WakeupThreadDirectSingle(AT1_PTR(AT1_U32_AT((soc), 0))); } while (0)
#define AT1_SHA1_ROL(x, n)              (((x) << (n)) | ((x) >> (32 - (n))))
#define AT1_SHA1_CH(b, c, d)            ((d) ^ ((b) & ((c) ^ (d))))
#define AT1_SHA1_XOR(b, c, d)           ((b) ^ (c) ^ (d))
#define AT1_SHA1_MAJ(b, c, d)           (((b) & ((c) | (d))) | ((c) & (d)))
#define AT1_SHA1_STEP(fn, a, b, c, d, e, w, k) \
    do { (e) += AT1_SHA1_ROL(a, 5) + fn(b, c, d) + (w) + (k); (b) = AT1_SHA1_ROL(b, 30); } while (0)

static inline void At1_CpsInitRand32(At1CpsRandCtx32 *ctx, u64 seed)
{
    ctx->x = seed;
    ctx->mul = (1566083941ULL << 32) + 1812433253ULL;
    ctx->add = 2531011ULL;
}

static inline u32 At1_CpsRand32(At1CpsRandCtx32 *ctx, u32 max)
{
    ctx->x = ctx->mul * ctx->x + ctx->add;
    return (u32)(((ctx->x >> 32) * max) >> 32);
}

#define CPSi_SleepTick                  FUN_02021070
#define CPS_Startup                     FUN_020210a4
#define CPSi_CompareMac                 FUN_02021630
#define CPSi_FindTcpSocket              FUN_02022c18
#define CPSi_SendTcpAck                 FUN_02022d90
#define CPSi_SendTcpFinAck              FUN_02022da4
#define CPSi_SendTcpRst                 FUN_02022db8
#define CPSi_HandleTcpDataAck           FUN_02023238
#define CPSi_ReassembleIpv4             FUN_02023984
#define CPSi_PeekUdpPacket              FUN_02024388
#define CPSi_ConsumeUdpPacket           FUN_0202447c
#define CPSi_SslSendRaw                 FUN_020245b4
#define CPSi_HasUdpPacket               FUN_02024928
#define CPSi_DhcpExchange               FUN_02025174
#define CPSi_LowerThreadPrio            FUN_02028ae4
#define CPSi_RestoreThreadPrio          FUN_02028b30
#define CPSi_SslHashHandshake           FUN_0202a6a0
#define CPSi_SslFillRandomNonZero       FUN_0202aaec
#define CPSi_SslSendClientKeyExchange   FUN_0202af78
#define CPSi_Sha1ExpandWord             FUN_0202bf3c
#define CPSi_Sha1LoadBlock              FUN_0202bfc4
#define CPSi_Sha1Transform              FUN_0202c00c
#define CPSi_BigIntModExp               FUN_0202d0b0
#define CPSi_BigIntFromBytes            FUN_0202d6c4
#define OS_RescheduleThreadDirect       FUN_02066b00

extern void FUN_02021070(void);
extern void FUN_020210a4(const At1CpsConfig *cfg);
extern int  FUN_02021630(const void *a, const void *b);
extern u8  *FUN_02022c18(const void *ip, const void *tcp);
extern void FUN_02022d90(void *soc, u32 flag);
extern void FUN_02022da4(void *soc, u32 flag);
extern void FUN_02022db8(const void *ip, const void *tcp, u32 len, u32 flag);
extern void FUN_02023238(const u8 *ip, const u8 *tcp, u32 len);
extern u8  *FUN_02023984(u8 *ip, u32 *out_allocated);
extern u8  *FUN_02024388(u32 *out_len);
extern void FUN_0202447c(u32 len);
extern void FUN_020245b4(void *buf, int len, int a, int b, void *conn);
extern int  FUN_02024928(void);
extern int  FUN_02025174(u32 xid, int attempt);
extern u32  FUN_02028ae4(void);
extern void FUN_02028b30(u32 old_prio);
extern void FUN_0202a6a0(void *ssl, void *data, int len);
extern void FUN_0202aaec(void *dst, int len);
extern void FUN_0202af78(char *conn);
extern u32  FUN_0202bf3c(u32 idx, u32 *words);
extern void FUN_0202bfc4(u32 *dst, const void *src, u32 len);
extern void FUN_0202c00c(u32 *state, const void *input);
extern void FUN_0202d0b0(void *dst, void *base, void *exp, u32 count, void *mod);
extern void FUN_0202d6c4(void *dst, void *src, int byte_len, u32 limb_count);
extern void FUN_02066b00(void);

/* ---- NitroSDK WM / CTRDG / FS / MB Batch 4 ---- */
typedef struct At1WmArm9Buf {
    u8 *status;               /* +0x00 */
    u8 *fifo7to9;             /* +0x04 */
    u32 _pad08;               /* +0x08 */
    u8 *my_mac_or_buf;        /* +0x0c */
    u8 *port_buf;             /* +0x10 */
    u16 dma_no;               /* +0x14 */
    u8  _pad16[0xb6];         /* +0x16..+0xcb */
    u32 port_cb_table[16];    /* +0xcc..+0x10b */
    u32 port_arg_table[16];   /* +0x10c..+0x14b */
    u32 ind_cb;               /* +0x14c */
    u16 ind_flag;             /* +0x150 */
} At1WmArm9Buf;

typedef struct At1WmGlobalWork {
    u16 initialized;
    At1WmArm9Buf *buf;
} At1WmGlobalWork;

typedef struct At1CtrdgRomCacheHdr {
    u8  _pad00[4];            /* +0x00..+0x03 */
    u8  rom_bytes[0x7c];      /* +0x04..+0x7f */
    u8  dma_buf[0x2c];        /* +0x80..+0xab */
    u32 game_code;            /* +0xac */
    u16 maker_code;           /* +0xb0 */
    u8  _padb2[3];            /* +0xb2..+0xb4 */
    u8  rom_code_bytes[3];    /* +0xb5..+0xb7 */
    u8  _padb8[6];            /* +0xb8..+0xbd */
    u16 option_id;            /* +0xbe */
} At1CtrdgRomCacheHdr;

typedef struct At1CtrdgModOut {
    u16 module_id;            /* +0x00 */
    u8  rom_code_bytes[3];    /* +0x02..+0x04 */
    u8  _pad05;               /* +0x05 */
    u16 maker_code;           /* +0x06 */
    u32 game_code;            /* +0x08 */
} At1CtrdgModOut;

typedef struct At1FsFileQueueNode At1FsFileQueueNode;
typedef struct At1FsArchiveQueue At1FsArchiveQueue;

typedef struct At1FsFileLink {
    At1FsFileQueueNode *prev;
    At1FsFileQueueNode *next;
} At1FsFileLink;

struct At1FsArchiveQueue {
    u32 _pad00[5];
    u32 suspend_queue[2];
    At1Vu32 flag;
    At1FsFileLink list;
    u32 _pad28[11];
    void (*proc)(void *, int);
    u32 proc_flag;
};

struct At1FsFileQueueNode {
    At1FsFileLink link;
    At1FsArchiveQueue *arc;
    At1Vu32 stat;
    u32 command;
    u32 error;
    u32 queue[12];
};

typedef struct At1MbUserRecord {
    u8  lo : 4;
    u8  hi : 4;
    u8  payload[21];
} At1MbUserRecord;

typedef struct At1MbVolatileSource {
    u8  _pad000[0x358];
    u8  parent_state;
    u8  _pad359;
    u16 user_bitmap;
    u16 boot_bitmap;
    At1MbUserRecord recs[15];
    u8  tail_info[8];
    u16 sent_bitmap;
    u8  _pad4b2;
    u8  game_info_flags;
    u8  active_file_no;
    u8  seq_no;
    u8  _pad4b6[2];
    u32 ggid;
} At1MbVolatileSource;

typedef struct At1MbVolatilePacket {
    u32 ggid;
    u8  type : 2;
    u8  seq_no : 6;
    u8  game_flags;
    u8  file_no;
    u8  seq_counter;
    u16 crc;
    u8  parent_state;
    u8  _pad4b;
    u16 user_bitmap;
    u16 boot_bitmap;
    At1MbUserRecord records[4];
    u8  tail[8];
} At1MbVolatilePacket;

typedef struct At1MbVolatileBeaconWork {
    u32 _pad00[4];
    int cb_mode;
    void (*cb)(u32);
    u32 _pad18;
    At1MbVolatileSource *src;
    u32 _pad20;
    u8  state;
    u8  _pad25;
    u8  file_no;
    u8  _pad27[2];
    u8  seq_counter;
    u8  _pad2a[0x16];
    At1MbVolatilePacket pkt;
} At1MbVolatileBeaconWork;

#define g_WmGlobalWork                  DAT_02110b00
#define g_WmCmdMsgQueue                 DAT_02110b08
#define g_WmCmdMsgBuf                   DAT_02110b28
#define g_WmCmdBufPool                  DAT_02110ba0
#define g_CtrdgInitialized              DAT_02111f20
#define g_CtrdgBootFlagReg              DAT_04000300
#define g_CtrdgPxiState                 DAT_02111f0c
#define g_CtrdgRomCacheHdr              DAT_02111f40
#define g_CtrdgRomCacheBytes            DAT_02111f44
#define g_MbBeaconTailBytes             DAT_021126a8
#ifdef AT1_MB_USE_VOLATILE_BEACON
#define g_MbVolatileBeaconWork          DAT_02112600
extern At1MbVolatileBeaconWork DAT_02112600;
#endif

extern At1WmGlobalWork DAT_02110b00;
extern u8 DAT_02110b08[];
extern u8 DAT_02110b28[];
extern u8 DAT_02110ba0[10][0x100];
extern u32 DAT_02111f20;
extern At1Vu16 DAT_04000300;
extern At1Vu16 DAT_02111f0c[];
extern At1CtrdgRomCacheHdr DAT_02111f40;
extern u8 DAT_02111f44[];
extern u8 DAT_021126a8[8];

#define AT1_CTRDG_MOD_OUT_PTR           ((At1CtrdgModOut *)0x027ffc30u)
#define AT1_CTRDG_DMA_DST_PTR           ((void *)((u32)&DAT_02111f40 + 0x80))
#define AT1_CTRDG_PXI_CACHE_ARG()       (((((u32)&DAT_02111f40 - 0x02000000u) >> 5) << 6) | 1)
#define AT1_FS_WAIT_SYNC_READY(req)     do { OS_SleepThread((req)->queue); } while (!((req)->stat & 64))
#define AT1_FS_VOL_LIST_HEAD(arc)       (*(At1FsFileQueueNode * volatile *)&(arc)->list.next)
#define AT1_WM_PXI_TAG                  10
#define AT1_WM_BUF_STATUS_OFF           0x200
#define AT1_WM_BUF_FIFO7_OFF            0x300
#define AT1_WM_BUF_MAC_OFF              0x800
#define AT1_WM_BUF_PORT_OFF             0x100

static inline u16 At1_OsEnableIrq(void)
{
    u16 prev = AT1_REG_IME16;
    AT1_REG_IME16 = 1;
    return prev;
}

static inline u16 At1_OsRestoreIrq(u16 enable)
{
    u16 prev = AT1_REG_IME16;
    AT1_REG_IME16 = enable;
    return prev;
}

static inline int At1_FsArcIsCanceling(const At1FsArchiveQueue *a) { return (a->flag & 0x20) ? 1 : 0; }
static inline int At1_FsArcIsSuspending(const At1FsArchiveQueue *a) { return (a->flag & 0x40) ? 1 : 0; }
static inline int At1_FsArcIsSuspended(const At1FsArchiveQueue *a) { return (a->flag & 0x08) ? 1 : 0; }
static inline int At1_FsArcIsBusy(const At1FsArchiveQueue *a) { return (a->flag & 0x10) ? 1 : 0; }
static inline int At1_FsFileIsCanceling(const At1FsFileQueueNode *f) { return (f->stat & 0x02) ? 1 : 0; }
static inline int At1_FsFileIsSync(const At1FsFileQueueNode *f) { return (f->stat & 0x04) ? 1 : 0; }

static inline void At1_FsCutFromList(At1FsFileLink *trg)
{
    At1FsFileQueueNode *const nx = trg->next;
    At1FsFileQueueNode *const pr = trg->prev;
    if (pr)
        pr->link.next = nx;
    if (nx)
        nx->link.prev = pr;
}

static inline void At1_FsAppendToList(At1FsFileQueueNode *file, At1FsFileLink *list)
{
    At1FsFileLink *trg = &file->link;
    At1_FsCutFromList(trg);
    while (list->next)
        list = &list->next->link;
    list->next = file;
    trg->prev = (At1FsFileQueueNode *)list;
    trg->next = 0;
}

#define WMi_Init                        FUN_02052b90
#define WMi_ReceiveFifoCallback         FUN_02053078
#define WMi_InitFifoStatus              FUN_02053424
#define CTRDGi_SendPxiWord              FUN_0205723c
#define AT1_CTRDGi_InitModuleInfo       FUN_02057388
#define FSi_NextCommand                 FUN_020591e8
#define FSi_ExecuteAsyncCommand         FUN_020593fc
#define FSi_ExecuteSyncCommand          FUN_02059490
#define MBi_ResetVolatileBeacon         FUN_020625b4
#define MBi_SendBeaconVolatile          FUN_020625e4
#define MI_DmaCopy16                    FUN_02064e48
#define OS_InitMessageQueue             FUN_02066f0c
#define OS_SendMessage                  FUN_02066f34
#define OS_WaitVBlankIntrOrInit         FUN_02068744
#define SVC_WaitByLoop                  FUN_020004fa

extern int  FUN_02052b90(At1WmArm9Buf *buffer, u16 dma_no, u32 size);
extern void FUN_02053078(void);
extern void FUN_02053424(void);
extern void FUN_0205723c(u32 word);
extern void FUN_02057388(void);
extern At1FsFileQueueNode *FUN_020591e8(At1FsArchiveQueue *archive);
extern void FUN_020593fc(void *file);
extern int  FUN_02059490(void *file);
extern void FUN_020625b4(void);
extern void FUN_020625e4(int ggid, int tgid, u8 attr);
extern void FUN_02064e48(u32 dma_no, const void *src, void *dst, u32 size);
extern void FUN_02066f0c(void *mq, void *msg_array, int msg_count);
extern int  FUN_02066f34(void *mq, void *msg, int flags);
extern void FUN_02068744(void);
extern void FUN_020004fa(u32 count);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_ARM_TAIL_V1_H */
