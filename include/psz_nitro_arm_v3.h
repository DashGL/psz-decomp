/* Clean-room structs, constants, hardware register helpers, and symbol bridges
 * for Phantasy Star Zero Batch 16C ARM-mode NitroSDK 4.2 subsystems
 * (0x02052b64..0x0206c7e4): WM (Wireless Manager), CARD, CTRDG, MATH (MD5/SHA-1),
 * FS (File System & Overlays), GX (OBJ VRAM loaders), MB (Multiboot / Download
 * Play), RTC, TP (Touch Panel), and STD (string/stream/bitset runtime).
 */
#ifndef PSZ_NITRO_ARM_V3_H
#define PSZ_NITRO_ARM_V3_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Volatile primitive typedefs (keeps .c bodies W7-free) ---- */
typedef volatile u8  Vu8;
typedef volatile u16 Vu16;
typedef volatile u32 Vu32;
typedef volatile s32 Vs32;

/* ---- Variadic argument helper for ARM9 EABI stack layout ---- */
typedef char *NitroVaList;
#define NITRO_VA_START(parm)                    ((NitroVaList)(((u32)(&(parm)) & ~3u) + 4u))

/* ---- Codegen-neutral helpers (keeps .c bodies E1/E2/E4/W7-free) ---- */
#define N3_U8(v)                                ((u8)(v))
#define N3_U16(v)                               ((u16)(v))
#define N3_U32(v)                               ((u32)(v))
#define N3_S32(v)                               ((s32)(v))
#define N3_PTR(addr)                            ((void *)(addr))
#define N3_U32_ADDR(p)                          ((u32)(p))
#define N3_BOOL(expr)                           ((expr) ? 1 : 0)
typedef enum NitroTriBool { NITRO_FALSE_ENUM = 0, NITRO_TRUE_ENUM = 1 } NitroTriBool;
#define N3_ENUM_BOOL(expr)                      ((expr) ? NITRO_TRUE_ENUM : NITRO_FALSE_ENUM)
#define N3_SEL_FLAG(expr, bit)                  ((expr) ? (bit) : 0u)
#define N3_MIN_U32(a, b)                        (((a) > (b)) ? (b) : (a))
#define N3_BYTE_PTR(p)                          ((u8 *)(p))
#define N3_CHAR_PTR(p)                          ((char *)(p))

/* ---- Shared Hardware MMIO & System Work RAM Addresses ---- */
#define HW_REG_CARDDATA_ADDR                    0x04100010u
#define HW_REG_CARDDATA_PTR                     ((void *)HW_REG_CARDDATA_ADDR)
#define HW_REG_EXMEMCNT_VOL                     (*(Vu16 *)0x04000204u)
#define HW_REG_ROMCTRL_VOL                      (*(Vu32 *)0x040001a4u)

#define HW_MAIN_MEM_BASE                        0x02000000u
#define HW_MB_ARM9_LIMIT                        0x022c0000u
#define HW_MB_ARM7_LIMIT                        0x02300000u
#define HW_MB_HEADER_MIN                        0x027ffe00u
#define HW_MB_HEADER_MAX                        0x027fff60u

#define HW_OBJ_VRAM_MAIN_BASE                   0x06400000u
#define HW_OBJ_VRAM_SUB_BASE                    0x06600000u
#define HW_VRAM_OFFSET_PTR(base, off)           ((void *)((base) + (off)))

#define HW_CARD_ROM_HEADER_FLAG_ADDR            0x027ffc10u
#define HW_CARD_BOOT_ROM_ID_ALT_ADDR            0x027ff800u
#define HW_CARD_BOOT_ROM_ID_MAIN_ADDR           0x027ffc00u
#define HW_WIRELESS_ALLOWED_CHANNEL_ADDR        0x027ffcfau
#define HW_WM_VALARM_SHARED_FLAG_ADDR           0x027fff96u

#define HW_CARD_BOOT_ROM_ID()                   (*(*(u16 *)HW_CARD_ROM_HEADER_FLAG_ADDR == 0 ? (s32 *)HW_CARD_BOOT_ROM_ID_ALT_ADDR : (s32 *)HW_CARD_BOOT_ROM_ID_MAIN_ADDR))
#define HW_WIRELESS_ALLOWED_CHANNEL             (*(u16 *)HW_WIRELESS_ALLOWED_CHANNEL_ADDR)
#define HW_WM_VALARM_SHARED_FLAG_PTR            ((Vu16 *)HW_WM_VALARM_SHARED_FLAG_ADDR)

/* Shared 16-bit/32-bit random seed / system work registers */
extern u32 DAT_027ffc3c;
#define g_OsSystemRandomSeed                    DAT_027ffc3c

typedef struct CtrdgHeaderFlag {
    u8 _pad_00[5];            /* +0x00..+0x04 */
    u8 bit_id_flag : 1;       /* +0x05 bit 0 */
} CtrdgHeaderFlag;

extern CtrdgHeaderFlag DAT_027ffc30;
#define g_CtrdgSharedHeaderFlag                 DAT_027ffc30

/* ---- Common NitroSDK / BIOS / OS / MI / PXI / RTC External Bridges ---- */
#define SVC_WaitByLoop                          FUN_020004fa
#define SVC_CpuSet                              FUN_02000740
#define MATH_CountPopulation                    FUN_0205fc98
#define MI_DmaCopy32                            FUN_02064dd8
#define MI_CardDmaCopy32                        FUN_02065a0c
#define OS_GetLockID                            FUN_020661c4
#define OS_SleepThread                          FUN_020669dc
#define OS_WakeupThreadDirect                   FUN_02066a94
#define DC_InvalidateRange                      FUN_020673d4
#define DC_StoreRange                           FUN_020673f0
#define OS_GetMacAddress                        FUN_020684f4
#define OS_Terminate                            FUN_02068728
#define PXI_Init                                FUN_02068744
#define PXI_SetFifoRecvCallback                 FUN_02068850
#define PXI_SendWordByFifo                      FUN_020688c0
#define RTC_Init                                FUN_02068a60
#define RTC_GetTime                             FUN_02068be8

extern void FUN_020004fa(u32 count);
extern void FUN_02000740(const void *src, void *dst, u32 control);
extern u32  FUN_0205fc98(u32 bits);
extern void FUN_02064dd8(u32 dma_no, const void *src, void *dest, u32 size);
extern void FUN_02065a0c(u32 dma_no, const void *src, void *dest, u32 size);
extern u32  FUN_020661c4(void);
extern void FUN_020669dc(void *queue);
extern void FUN_02066a94(void *thread);
extern void FUN_020673d4(void *start_addr, u32 nbytes);
extern void FUN_020673f0(const void *start_addr, u32 nbytes);
extern void FUN_020684f4(u8 *mac_out);
extern void FUN_02068728(void);
extern void FUN_02068744(void);
extern void FUN_02068850(s32 fifotag, void *callback);
extern s32  FUN_020688c0(s32 fifotag, u32 data, s32 err);
extern void FUN_02068a60(void);
extern s32  FUN_02068be8(void *time_out);

#define PXI_FIFO_TAG_CARD_TASK                  11
#define PXI_FIFO_TAG_CTRDG                      13
#define PXI_FIFO_TAG_CARD_PULLOUT               14

/* ============================================================================
 * 1. WM (Wireless Manager): 0x02052b64..0x02055798
 * ============================================================================ */

#define WM_ERRCODE_SUCCESS                      0
#define WM_ERRCODE_OPERATING                    2
#define WM_ERRCODE_ILLEGAL_STATE                3
#define WM_ERRCODE_INVALID_PARAM                6

#define WM_STATE_PARENT                         9
#define WM_STATE_MP_PARENT                      10

#define WM_APIID_END_PARENT                     0x10
#define WM_APIID_SET_WEPKEY                     0x14
#define WM_APIID_SET_LIFETIME                   29

#define WM_SYSTEM_BUF_SIZE                      0xf00u
#define WM_WEP_MODE_MAX                         3u
#define WM_WEP_KEY_SIZE                         0x50u
#define WM_ALLOWED_CHANNEL_UNINIT               0x8000u
#define WM_TGID_UNINIT                          0x10000
#define WM_VALARM_ACTIVE_BIT                    1u
#define WM_DISPERSION_BEACON_MULT               7
#define WM_DISPERSION_BEACON_MOD                20
#define WM_DISPERSION_BEACON_BASE               200
#define WM_DISPERSION_SCAN_MULT                 13
#define WM_DISPERSION_SCAN_MOD                  10
#define WM_DISPERSION_SCAN_BASE                 30
#define WM_USER_GAME_INFO_MAX_LEN               112
#define WM_BEACON_PERIOD_MIN                    10
#define WM_BEACON_PERIOD_MAX                    1000
#define WM_CHANNEL_MIN                          1
#define WM_CHANNEL_MAX                          14

typedef void (*WMCallbackFunc)(void *arg);

typedef struct WMStatus {
    u32 _pad_00;              /* +0x00 */
    u32 state;                /* +0x04 */
    u32 _pad_08;              /* +0x08 */
    s32 mp_flag;              /* +0x0c */
    u8 _pad_10[6];            /* +0x10..+0x15 */
    u16 scan_count;           /* +0x16 */
} WMStatus;

typedef struct WMArm9Buf {
    u32 _pad_00;              /* +0x00 */
    WMStatus *status;         /* +0x04 */
    u8 _pad_08[0xc0];         /* +0x08..+0xc7 */
    WMCallbackFunc ind_cb;    /* +0xc8 */
    u8 _pad_cc[0x84];         /* +0xcc..+0x14f */
    u16 mp_ready_bitmap;      /* +0x150 (336) */
} WMArm9Buf;

typedef struct WMSystemWork {
    u32 initialized;          /* +0x00 */
    WMArm9Buf *arm9_buf;      /* +0x04 */
} WMSystemWork;

typedef struct WMSystemStatusWork {
    u32 initialized;          /* +0x00 */
    WMStatus *status;         /* +0x04 */
} WMSystemStatusWork;

typedef struct WMParentParam {
    u16 _pad_00[2];           /* +0x00..+0x03 */
    u16 user_game_info_len;   /* +0x04 ([2]) */
    u16 _pad_06[9];           /* +0x06..+0x17 */
    u16 beacon_period;        /* +0x18 ([12]) */
    u16 _pad_1a[12];          /* +0x1a..+0x31 */
    u16 channel;              /* +0x32 ([25]) */
} WMParentParam;

typedef struct WMDataSharingInfo {
    u8 _pad_00[0x80e];        /* +0x000..+0x80d */
    u16 state;                /* +0x80e */
    u16 data_length;          /* +0x810 */
    u16 _pad_812[2];          /* +0x812..+0x815 */
    u16 port;                 /* +0x816 */
    u16 _pad_818[2];          /* +0x818..+0x81b */
    u16 send_flag;            /* +0x81c */
} WMDataSharingInfo;

typedef struct WMLifeTimeParams {
    u16 frame_lifetime;       /* +0x00 */
    u16 cam_lifetime;         /* +0x02 */
    u16 mp_lifetime;          /* +0x04 */
    u16 table_number;         /* +0x06 */
} WMLifeTimeParams;

typedef struct RTCTime {
    u32 hour;                 /* +0x00 */
    u32 minute;               /* +0x04 */
    u32 second;               /* +0x08 */
} RTCTime;

/* WM globals (exact twin relocation symbols) */
extern WMSystemStatusWork DAT_02110b00;
extern WMArm9Buf *G_02110B00[];
extern WMArm9Buf *data_02110b00[];
extern s32 DAT_020f93e8[];

#define g_WmInitWork                            DAT_02110b00
#define g_WmBufPtrs                             G_02110B00
#define g_WmArm9BufPtrs                         data_02110b00
#define g_WmTgidCounter                         DAT_020f93e8[0]

/* WM internal & public bridges */
#define WM_Init                                 FUN_02052b64
#define WMi_Init                                FUN_02052b90
#define WMi_SetCallbackTable                    FUN_02052de4
#define WMi_SendCommand                         FUN_02052e54
#define WM_GetSystemWork                        FUN_02052f70
#define WMi_CheckInitialized                    FUN_02052f80
#define WMi_CheckIdle                           FUN_02052f9c
#define WMi_CheckStateEx                        FUN_02052fe4
#define WMi_ClearSharedVAlarmFlag               FUN_02053424
#define WM_GetState                             FUN_02053440
#define WM_GetMPReadyBitmap                     FUN_02053464
#define WM_SetIndCallback                       FUN_020534c4
#define WM_SetPortCallback                      FUN_02053508
#define WM_GetAllowedChannel                    FUN_02053840
#define WM_GetDispersionBeaconPeriod            FUN_020538f0
#define WM_GetDispersionScanPeriod              FUN_02053980
#define WM_GetNextTgid                          FUN_02053b6c
#define WM_Enable                               FUN_02053be0
#define WM_EnableForListening                   func_02053bf0
#define WMi_CheckParentParam                    FUN_02053ed8
#define WMi_PowerOnEx                           FUN_02053f28
#define WM_PowerOn                              FUN_02053f84
#define WM_Disable                              FUN_02053d84
#define WM_SetMPDataToPort                      FUN_02054680
#define WM_EndParent                            FUN_020547b0
#define WMi_EndDataSharing                      FUN_02054c4c
#define WM_GetSharedDataAddress                 FUN_02055548
#define WM_EndDataSharing                       FUN_02055594
#define WM_SetWEPKey                            FUN_020555a0
#define WM_SetLifeTime                          FUN_02055798

extern s32  FUN_02052b90(void *wm_sys_buf, void *dma_no_or_cb, u32 buf_size);
extern void FUN_02052de4(s32 api_id, void *callback);
extern s32  FUN_02052e54(s32 api_id, s32 param_num, ...);
extern WMArm9Buf *FUN_02052f70(void);
extern s32  FUN_02052f80(void);
extern s32  FUN_02052f9c(void);
extern s32  FUN_02052fe4(s32 count, s32 state0, s32 state1);
extern s32  FUN_020534c4(WMCallbackFunc callback);
extern void FUN_02053508(u16 port, void *callback, void *arg);
extern u32  FUN_02053840(void);
extern s32  func_02053bf0(WMCallbackFunc callback, s32 power_save);
extern s32  FUN_02053d84(s32 callback);
extern s32  FUN_02053f28(WMCallbackFunc callback, s32 mode);
extern s32  FUN_02054680(s32 callback, s32 zero_arg, s32 send_data, s32 send_size, s32 dest_bitmap, s32 port, s32 prio);
extern s32  FUN_02054c4c(WMDataSharingInfo *ds_info);
extern s32  FUN_02055798(void *callback, u32 table_no, u32 cam_life, u32 frame_life, u16 mp_life);

/* ============================================================================
 * 2. CARD & CTRDG (Game Card, Backup, Pullout, Option Cartridge): 0x02055b18..0x02057604
 * ============================================================================ */

#define CARD_LOCK_MODE_BACKUP                   2
#define CARD_ROM_PAGE_SIZE                      0x200u
#define CARD_ROM_CMD_READ_PAGE                  0xb7000000u
#define CARD_STAT_TASK_READY                    0x00000008u
#define CARD_STAT_PXI_BUSY                      0x00000020u
#define CARD_PULLOUT_PXI_EVENT                  0x11
#define CARD_LOCK_CPUSET_FILL32_1               0x05000001u

#define CTRDG_EXMEM_ROM1_MASK                   0x000cu
#define CTRDG_EXMEM_ROM1_SHIFT                  2
#define CTRDG_EXMEM_ROM2_MASK                   0x0010u
#define CTRDG_EXMEM_ROM2_SHIFT                  4
#define CTRDG_PXI_EVENT_MASK                    0x3fu
#define CTRDG_PXI_EVENT_INIT_DONE               1u
#define CTRDG_PXI_EVENT_PULLED_OUT              0x11u
#define CTRDG_PXI_CMD_TERMINATE                 2u

typedef struct CardCommon {
    s32 *info_words;                              /* +0x00: active card/backup info array */
    u32 _pad_04[6];                               /* +0x04..+0x1b */
    u32 rom_page_addr;                            /* +0x1c ([7]) */
    void *dma_dst;                                /* +0x20 ([8]) */
    u32 _pad_24;                                  /* +0x24 ([9]) */
    u32 dma_channel;                              /* +0x28 ([10]) */
    u32 _pad_2c[5];                               /* +0x2c..+0x3f */
    void (*task_func)(struct CardCommon *);       /* +0x40 */
    u32 _pad_44[48];                              /* +0x44..+0x103 */
    void *task_thread;                            /* +0x104 (260) */
    u32 _pad_108[3];                              /* +0x108..+0x113 */
    u32 stat_flags;                               /* +0x114 (276) */
} CardCommon;

typedef struct CardRomCtrlWork {
    u32 _pad_00;                                  /* +0x00 */
    u32 rom_ctrl_val;                             /* +0x04 ([1]) */
} CardRomCtrlWork;

typedef struct CtrdgRomCycle {
    u32 cycle1;                                   /* +0x00 */
    u32 cycle2;                                   /* +0x04 */
} CtrdgRomCycle;

typedef struct CtrdgPulloutWork {
    s32 _pad_00[3];                               /* +0x00..+0x0b */
    s32 is_pulled_out;                            /* +0x0c */
    s32 _pad_10[2];                               /* +0x10..+0x17 */
    s32 (*user_callback)(s32);                    /* +0x18 */
} CtrdgPulloutWork;

/* CARD / CTRDG globals */
extern s32 DAT_02111620[];
extern CardCommon DAT_021116a0;
extern CardRomCtrlWork DAT_02111ce0;
extern s32 DAT_02111f00[];
extern u32 data_02111f00[];
extern u16 data_02111f08[];
extern u16 DAT_02111f0c;
extern CtrdgPulloutWork DAT_02111f20;

#define g_CardEnabled                           DAT_02111620[0]
#define g_CardCommon                            DAT_021116a0
#define CARD_WORK_BYTES()                       ((char *)&DAT_021116a0)
#define CARD_THREAD_AT(base)                    (*(void **)((base) + 260))
#define CARD_STAT_FLAGS_AT(base)                (*(u32 *)((base) + 276))
#define g_CardRomCtrl                           DAT_02111ce0
#define g_CardPulledOutFlag                     DAT_02111f00[0]
#define g_CardPulloutPxiState                   data_02111f00[1]
#define g_CardLockWords                         data_02111f08
#define g_CtrdgModuleInitDone                   DAT_02111f0c
#define g_CtrdgPulloutWork                      DAT_02111f20

#define CARD_TASK_THREAD_ADDR_CONST             33908652

/* CARD / CTRDG bridges */
#define CARDi_LockResource                      FUN_020558f8
#define CARD_IsEnabled                          FUN_02055b18
#define CARD_CheckEnabled                       FUN_02055b28
#define CARD_Enable                             FUN_02055b40
#define CARDi_WaitAsync                         FUN_02055b50
#define CARDi_TryWaitAsync                      FUN_02055b9c
#define CARD_GetResultCode                      FUN_02055bb8
#define CARD_LockBackup                         FUN_02055c40
#define CARD_GetBackupType                      FUN_02056298
#define CARD_GetBackupTotalSize                 FUN_020562ac
#define CARD_WaitRomAsync                       FUN_020563f8
#define CARD_TryWaitRomAsync                    FUN_02056404
#define CARDi_WriteRomCommand                   FUN_0205649c
#define CARDi_OnReadRomPage                     FUN_020564fc
#define CARD_WaitBackupAsync                    FUN_02056aec
#define CARDi_GetTaskThreadEntryAddr            FUN_02056af8
#define CARDi_OnPxiCallback                     FUN_02056b04
#define CARDi_TaskThread                        FUN_02056b38
#define CARDi_InitPulledOutCallback             FUN_02056cdc
#define CARDi_OnPulledOutPxi                    FUN_02056d08
#define CARD_IsPulledOut                        FUN_02056d5c
#define CARD_CheckPulledOut                     FUN_02056df8
#define CARDi_SendPxi                           FUN_02056e58
#define CARDi_InitLockId                        FUN_02056fbc
#define CTRDG_IsExisting                        FUN_02056ff4
#define CTRDG_IsBitIDSet                        FUN_0205701c
#define CTRDG_IsOptionCartridge                 FUN_02057034
#define CTRDGi_RestoreRomCycle                  FUN_02057188
#define CTRDGi_SendtoPxi                        FUN_0205723c
#define CTRDGi_CallbackForInitModule            FUN_0205757c
#define CTRDGi_CallbackForPulledOut             FUN_020575a8
#define CTRDG_TerminateForPulledOut             FUN_02057604

extern void FUN_020558f8(void *lock_id, s32 mode);
extern s32  FUN_02055b18(void);
extern s32  FUN_02055b50(void);
extern s32  FUN_02055b9c(void);
extern void FUN_0205649c(u32 cmd_hi, u32 cmd_lo);
extern void FUN_02056d08(s32 tag, s32 event, s32 err);
extern s32  FUN_02057034(void);
extern u32  FUN_0205701c(void);
extern void FUN_0205723c(u32 value);
extern void FUN_02057604(void);

/* ============================================================================
 * 3. MATH (MD5, SHA-1, Hash Context Init): 0x020576b8..0x02057d30
 * ============================================================================ */

#define MATH_WORK_CLEAR_SIZE                    36u
#define MATH_HASH_IV_A                          0x67452301u
#define MATH_HASH_IV_B                          0xefcdab89u
#define MATH_HASH_IV_C                          0x98badcfeu
#define MATH_HASH_IV_D                          0x10325476u
#define MATH_SHA1_IV_E                          0xc3d2e1f0u

typedef struct MATHMD5Context {
    u32 state[4];             /* +0x00..+0x0f: A, B, C, D */
    u32 count_lo;             /* +0x10 */
    u32 count_hi;             /* +0x14 */
} MATHMD5Context;

typedef struct MATHSHA1State {
    u32 h[5];                 /* +0x00..+0x13: H0..H4 */
    u32 len_hi;               /* +0x14 */
    u32 len_lo;               /* +0x18 */
    u32 block_pos;            /* +0x1c */
} MATHSHA1State;

#define MATH_SHA1_STATE(ctx)                    ((MATHSHA1State *)(ctx))

#define MATH_ClearContext36                     FUN_020576b8
#define MATH_MD5Init                            FUN_020577bc

/* ============================================================================
 * 4. FS (File System & Overlays): 0x0205879c..0x0205aa24
 * ============================================================================ */

#define FS_ARCHIVE_NAME_MAX_LEN                 3
#define FS_ASCII_UPPER_A                        65u
#define FS_ASCII_LOWER_A                        97u
#define FS_ASCII_ALPHA_SPAN                     25u
#define FS_ASCII_CASE_DIFF                      32u

#define FS_ARCHIVE_FLAG_SUSPENDING              0x00000008u
#define FS_ARCHIVE_FLAG_RUNNING                 0x00000010u
#define FS_ARCHIVE_FLAG_CANCELING               0x00000020u
#define FS_ARCHIVE_FLAG_SUSPEND_WAIT            0x00000040u

#define FS_FILE_STATUS_CANCEL                   0x00000002u
#define FS_FILE_STATUS_IS_FILE                  0x00000010u
#define FS_FILE_STATUS_IS_DIR                   0x00000020u

#define FS_COMMAND_OPENFILEFAST                 6
#define FS_COMMAND_OPENFILEDIRECT               7
#define FS_COMMAND_INVALID                      14

#define FS_SEEK_CUR                             1
#define FS_SEEK_END                             2

typedef struct FSArchive {
    u32 _pad_00[5];           /* +0x00..+0x13 */
    u32 sync_q[2];            /* +0x14..+0x1b: OSThreadQueue */
    u32 flag;                 /* +0x1c ([7]) */
    u32 _pad_20[13];          /* +0x20..+0x53 */
    u32 proc_func;            /* +0x54 ([21]) */
    u32 proc_flag;            /* +0x58 ([22]) */
} FSArchive;

typedef struct FSFileImpl {
    void *link_prev;          /* +0x00 */
    void *link_next;          /* +0x04 */
    FSArchive *arc;           /* +0x08 */
    u32 stat;                 /* +0x0c */
    u32 command;              /* +0x10 */
    u32 error;                /* +0x14 */
    void *queue_prev;         /* +0x18 */
    void *queue_next;         /* +0x1c */
    u32 _pad_20;              /* +0x20 */
    s32 prop_top;             /* +0x24 (36) */
    s32 prop_bottom;          /* +0x28 (40) */
    s32 prop_pos;             /* +0x2c (44) */
    u32 arg_0;                /* +0x30 (48) */
    u32 arg_1;                /* +0x34 (52) */
    u32 arg_2;                /* +0x38 (56) */
    u32 _pad_3c[3];           /* +0x3c..+0x47 */
} FSFileImpl;

typedef struct FSFileID {
    void *arc;                /* +0x00 */
    u32 file_id;              /* +0x04 */
} FSFileID;

typedef struct FSDirPos {
    s32 arc;                  /* +0x00 */
    s32 own_id;               /* +0x04 */
    s32 index;                /* +0x08 */
} FSDirPos;

typedef struct FSOverlayInfoImpl {
    u32 id;                   /* +0x00 */
    u32 ram_address;          /* +0x04 */
    u32 ram_size;             /* +0x08 */
    u32 bss_size;             /* +0x0c */
    void *sinit_init;         /* +0x10 */
    void *sinit_init_end;     /* +0x14 */
    u32 file_id;              /* +0x18 ([6]) */
    u32 compressed : 24;      /* +0x1c bits 0..23 */
    u32 flag : 8;             /* +0x1c bits 24..31 */
    u32 _pad_20[3];           /* +0x20..+0x2b */
} FSOverlayInfoImpl;

#define FS_FILE_IMPL(f)                         ((FSFileImpl *)(f))
#define FS_OV_IMPL(ov)                          ((FSOverlayInfoImpl *)(ov))
#define FS_FILE_ID_VOL_ID(id_val)               (((volatile FSFileID *)&(id_val))->file_id)
#define FS_ARCHIVE_FLAG_VOL(arc)                (*(Vu32 *)(&(arc)->flag))
#define FS_OVERLAY_FLAG_COMPRESSED              1u

/* FS globals */
extern FSDirPos D_02112514;
extern u32 G_02112520[];
extern u8 DAT_0211253c[];

#define g_FsCurrentDirPos                       D_02112514
#define g_FsInitialized                         G_02112520[0]
#define g_FsRomArchive                          DAT_0211253c

/* FS bridges (note: FS_InitFile, FS_OpenFileFast, FS_OpenFile, FS_ReadFileAsync,
 * FS_ReadFile, FS_SeekFile, FS_UnloadOverlayImage are already bridged in nitro_sdk.h) */
#define FSi_StrNICmp                            FUN_0205879c
#define FSi_StrToPackedName                     FUN_0205913c
#define FSi_NextCommand                         FUN_020591e8
#define FSi_ExecuteAsyncCommand                 FUN_020593fc
#define FSi_SendCommand                         FUN_020594d4
#define FS_SuspendArchive                       FUN_02059afc
#define FS_ResumeArchive                        FUN_02059b98
#define FS_SetArchiveProc                       FUN_02059c08
#define FS_Init                                 FUN_02059cac
#define FSi_FindPath                            FUN_02059cfc
#define FSi_ReadWriteFile                       FUN_02059e40
#define FS_ConvertPathToFileID                  FUN_02059ebc
#define FS_OpenFileDirect                       FUN_02059efc
#define FS_CancelFile                           FUN_0205a0f8
#define FS_ChangeDir                            FUN_0205a1cc
#define FSi_InitRom                             FUN_0205a314
#define FS_GetOverlayImageSize                  FUN_0205a4ac
#define FS_GetOverlayFileID                     FUN_0205a504
#define FSi_EndOverlay                          FUN_0205a934

extern void *FUN_020591e8(FSArchive *arc);
extern void  FUN_020593fc(void *file);
extern s32   FUN_020594d4(void *file, s32 command);
extern s32   FUN_02059cfc(void *file, const char *path, void *file_id_out, FSDirPos *dir_pos_out);
extern s32   FUN_02059e40(FSFile *file, void *buf, s32 len, s32 async);
extern s32   FUN_02059ebc(FSFileID *id_out, const char *path);
extern s32   FUN_02059f44(FSFile *file, FSFileID file_id);
extern void  FUN_0205a314(u32 default_dma_no);
extern void  FUN_0205a934(FSOverlayInfo *ov);

/* ============================================================================
 * 5. GX (2D OBJ VRAM Loaders & Stub): 0x0205cb8c..0x0205edc4
 * ============================================================================ */

#define GX_DMA_NOT_USE                          (~0u)
#define GX_DMA_THRESHOLD_BYTES                  48u

extern u32 DAT_020f96e4;
#define g_GxDefaultDmaNo                        DAT_020f96e4

#define GXi_NoopStub                            FUN_0205cb8c
#define GX_LoadOBJ                              FUN_0205ed6c
#define GXS_LoadOBJ                             FUN_0205edc4

/* ============================================================================
 * 6. MB (Multiboot / DS Download Play): 0x0205fef8..0x02064cf4
 * ============================================================================ */

#define MB_MAX_CHILD                            15
#define MB_AID_MIN                              1u
#define MB_AID_MAX                              15u
#define MB_USER_INFO_SIZE                       0x16u
#define MB_SEGMENT_COUNT                        3
#define MB_ROM_HEADER_COPY_SIZE                 0x88u

#define MB_COMM_PSTATE_ERROR                    255
#define MB_COMM_PSTATE_INIT_COMPLETE            1
#define MB_COMM_PSTATE_CONNECTED                6
#define MB_COMM_PSTATE_DISCONNECTED             9
#define MB_COMM_PSTATE_REQ_COMPLETE             13
#define MB_COMM_PSTATE_END                      17

#define MB_BEACON_STATE_READY                   2
#define MB_BEACON_STATE_SENDING                 3
#define MB_BEACON_STATE_DONE                    5
#define MB_BEACON_MODE_FIXED                    9
#define MB_BEACON_MODE_VOLATILE                 4

#define MB_SEG_TYPE_ARM9                        0u
#define MB_SEG_TYPE_ARM7                        1u
#define MB_SEG_TYPE_HEADER                      2u

#define MB_MP_PARENT_SIZE_MIN                   228u
#define MB_MP_PARENT_SIZE_MAX                   510u
#define MB_MP_CHILD_SIZE_MIN                    8u
#define MB_MP_CHILD_SIZE_MAX                    16u
#define MB_MP_FRAME_BUDGET_LIMIT                5600

#define MB_TASK_INFO_SIZE                       32u
#define MB_WORK_CLEAR_SIZE                      112u
#define MB_BLOCK_ENTRY_CLEAR_SIZE               0x1eu

#define MB_WM_ERR_CALLBACK_ID_DISABLE           1
#define MB_WM_ERR_CALLBACK_ID_SET_MP            0xf
#define MB_WM_ERR_CALLBACK_ID_SET_LIFETIME      0x1d
#define MB_WM_ERR_CALLBACK_ID_SET_IND           0x80

typedef void (*MBCommCallback)(s32 event, void *arg);
typedef void (*MBCommPStateCallback)(s32 child_aid, s32 status, void *arg);

typedef struct MBUserInfo {
    u8 raw[0x16];             /* +0x00..+0x15 */
} MBUserInfo;

typedef struct MBParentChildSlot {
    u16 cur_block;            /* +0x00 (at work + 0x1d48) */
    u16 target_block;         /* +0x02 (at work + 0x1d4a) */
    u16 block_count;          /* +0x04 (at work + 0x1d4c) */
    u8 _pad_06[4];            /* +0x06..+0x09 */
    u8 active;                /* +0x0a (at work + 0x1d52) */
    u8 _pad_0b[0x5d4 - 0x0b]; /* +0x0b..+0x5d3 */
} MBParentChildSlot;

typedef struct MBParentWork {
    u8 send_buf[0x1340];                    /* +0x0000..+0x133f */
    MBUserInfo user_info[15];               /* +0x1340..+0x1489 */
    u8 _pad_148a[0x5a];                     /* +0x148a..+0x14e3 */
    MBCommPStateCallback pstate_callback;   /* +0x14e4 */
    s32 child_state[15];                    /* +0x14e8..+0x1523 */
    u8 _pad_1524[0x24e];                    /* +0x1524..+0x1771 */
    MBUserInfo user_info_copy;              /* +0x1772..+0x1787 */
    u8 _pad_1788[0x5c0];                    /* +0x1788..+0x1d47 */
    MBParentChildSlot child_slots[16];      /* +0x1d48.. */
} MBParentWork;

typedef struct MBSegmentDesc {
    u32 words[4];             /* 0x10 bytes per segment */
} MBSegmentDesc;

typedef struct MBSegmentBuffer {
    u32 rom_arm9_entry;       /* +0x00 */
    u32 rom_arm7_entry;       /* +0x04 */
    u32 _pad_08;              /* +0x08 */
    MBSegmentDesc segs[3];    /* +0x0c..+0x3b */
    u8 rom_header_copy[0x88]; /* +0x3c..+0xc3 */
} MBSegmentBuffer;

typedef struct MBRomHeaderSrc {
    u8 _pad_00[0x24];         /* +0x00..+0x23 */
    u32 arm9_entry;           /* +0x24 */
    u8 _pad_28[0x0c];         /* +0x28..+0x33 */
    u32 arm7_entry;           /* +0x34 */
    u8 _pad_38[0x128];        /* +0x38..+0x15f */
    u8 rom_header_ext[0x88];  /* +0x160..+0x1e7 */
} MBRomHeaderSrc;

typedef struct MBGameInfoNode {
    u8 _pad_000[0x220];       /* +0x000..+0x21f */
    u8 vol_data[0x290];       /* +0x220..+0x4af */
    Vu16 fixed_flag;          /* +0x4b0 */
    u8 data_attr;             /* +0x4b2 */
    u8 _pad_4b3;              /* +0x4b3 */
    Vu8 seq_no_fixed;         /* +0x4b4 */
    u8 _pad_4b5[7];           /* +0x4b5..+0x4bb */
    struct MBGameInfoNode *next; /* +0x4bc */
} MBGameInfoNode;

typedef struct MBGameInfoWork {
    u32 _pad_00[6];                       /* +0x00..+0x17 */
    MBGameInfoNode *list_head;            /* +0x18 */
    MBGameInfoNode *volatile cur_game;    /* +0x1c */
    u8 *send_buf_ptr;                     /* +0x20 */
    u8 send_state;                        /* +0x24 */
    u8 beacon_flag_0;                     /* +0x25 */
    u8 beacon_seq_no;                     /* +0x26 */
    u8 beacon_flag_2;                     /* +0x27 */
    u8 beacon_flag_3;                     /* +0x28 */
    u8 beacon_flag_4;                     /* +0x29 */
} MBGameInfoWork;

typedef struct MBCommCommon {
    u32 _pad_00[2];           /* +0x00..+0x07 */
    u32 state_word;           /* +0x08 */
    u16 channel;              /* +0x0c */
    u16 child_bmp_0;          /* +0x0e (14) */
    u16 _pad_10;              /* +0x10 (16) */
    u16 child_bmp_1;          /* +0x12 (18) */
    u16 child_bmp_2;          /* +0x14 (20) */
    u16 child_bmp_3;          /* +0x16 (22) */
    u8 _pad_18[0x4f0];        /* +0x18..+0x507 */
    s32 wm_disable_arg;       /* +0x508 ([0x142]) */
    u8 is_parent_flag;        /* +0x50c */
    u8 is_started;            /* +0x50d */
    u8 _pad_50e[0xe];         /* +0x50e..+0x51b */
    MBCommCallback callback;  /* +0x51c */
    u8 _pad_520[6];           /* +0x520..+0x525 */
    u16 conn_flag_a;          /* +0x526 */
    u16 conn_flag_b;          /* +0x528 */
    u16 conn_flag_c;          /* +0x52a */
} MBCommCommon;

typedef struct MBCommWmWork {
    u8 _pad_0000[0x1316];     /* +0x0000..+0x1315 */
    u16 parent_state;         /* +0x1316 */
    u8 _pad_1318[8];          /* +0x1318..+0x131f */
    s32 wm_initialized;       /* +0x1320 */
} MBCommWmWork;

typedef struct MBCommWork {
    u32 _pad_00[2];           /* +0x00..+0x07 */
    MBCommCommon *common;     /* +0x08 ([2]) */
    MBCommWmWork *wm_work;    /* +0x0c ([3]) */
} MBCommWork;

typedef struct MBChannelWork {
    u16 _pad_00[2];           /* +0x00..+0x03 */
    u16 current_channel;      /* +0x04 */
} MBChannelWork;

typedef struct MBWmCallbackMsg {
    u16 api_id;               /* +0x00 */
    u16 errcode;              /* +0x02 ([1]) */
    u16 state;                /* +0x04 ([2]) */
} MBWmCallbackMsg;

typedef struct MBTaskInfo {
    u32 _pad_00;              /* +0x00 */
    u32 busy : 1;             /* +0x04 bit 0 */
} MBTaskInfo;

typedef struct MBTaskWork {
    u8 _pad_00[0xc4];         /* +0x00..+0xc3 */
    MBTaskInfo end_task;      /* +0xc4 */
} MBTaskWork;

typedef struct MBFileBlockTable {
    u8 entries[15][0x20];     /* +0x000..+0x1df */
    u32 recv_flags[15];       /* +0x1e0..+0x21b */
} MBFileBlockTable;

typedef struct MBFileInfoWork {
    u32 _pad_00;              /* +0x00 */
    MBFileBlockTable *table;  /* +0x04 */
    u32 _pad_08;              /* +0x08 */
    s32 block_count;          /* +0x0c */
} MBFileInfoWork;

typedef struct MBCommHeader {
    u8 type;                  /* +0x00 */
    u8 _pad_01;               /* +0x01 */
    u16 param_a;              /* +0x02 */
    u16 param_b;              /* +0x04 */
} MBCommHeader;

/* MB globals (exact twin relocation symbols) */
extern const u32 DAT_020f19b0[];
extern WMLifeTimeParams D_020f96f4;
extern s32 D_020629b4;
extern u32 DAT_021125f4;
extern MBGameInfoWork DAT_02112600;
extern char *DAT_021180a0[];
extern MBCommWork D_021180a0;
extern MBCommWork data_021180a0;
extern MBParentWork *DAT_021180ac;
extern MBParentWork *D_021180ac;
extern MBTaskWork *DAT_021180e0;
extern MBTaskWork *D_021180e0;
extern MBFileInfoWork DAT_021180e4;

#define g_MbSegmentTypes                        DAT_020f19b0
#define g_MbLifeTimeDefaults                    D_020f96f4
#define g_MbWmIndCallbackSym                    D_020629b4
#define g_MbActiveChildBitmap                   DAT_021125f4
#define g_MbGameInfoWork                        DAT_02112600
#define g_MbCommCommon                          ((MBCommCommon *)DAT_021180a0[2])
#define g_MbCommCommonVol                       (((MBCommCommon *volatile *)DAT_021180a0)[2])
#define g_MbCommWmWork                          ((MBCommWmWork *)DAT_021180a0[3])
#define g_MbCommWorkD                           D_021180a0
#define g_MbCommWorkData                        data_021180a0
#define g_MbParentWork                          DAT_021180ac
#define g_MbParentWorkD                         D_021180ac
#define MB_PARENT_SHIFTED(idx)                  ((MBParentWork *)(N3_BYTE_PTR(g_MbParentWork) + (idx) * sizeof(MBParentChildSlot)))
#define MB_COMM_INVOKE_CB(ev, arg)              ((*(MBCommCallback *)(DAT_021180a0[2] + 0x51c))((ev), (arg)))
#define g_MbTaskWork                            DAT_021180e0
#define g_MbTaskWorkD                           D_021180e0
#define g_MbFileInfoWork                        DAT_021180e4

/* MB bridges */
#define MB_CommGetChildUser                     FUN_0205fef8
#define MBi_ChangeParentState                   FUN_020600b0
#define MBi_InvokeParentStateCallback           FUN_020600fc
#define MBi_SendParentHeader                    FUN_02060b54
#define MBi_AdvanceChildBlockIndex              FUN_020611ec
#define MBi_MaxU32                              FUN_02061268
#define MBi_IsValidAid                          FUN_02061278
#define MBi_NotifyParentReqComplete             FUN_02061294
#define MBi_BuildSegmentTable                   FUN_02061aac
#define MBi_ReadSegmentEntry                    FUN_02061b20
#define MBi_CheckSegmentAddressRange            FUN_02061e18
#define MBi_SendMPData                          FUN_02061f90
#define MBi_CalcChecksum16                      FUN_02061fc8
#define MBi_StrLen16                            FUN_02062214
#define MBi_AppendGameInfoNode                  FUN_0206223c
#define MBi_ClearBeaconFlags                    FUN_020622ac
#define MBi_PrepareBeaconPayload                FUN_020623fc
#define MBi_MarkBeaconFixedSent                 FUN_020625b4
#define MBi_SelectNextChannel                   FUN_02062850
#define MBi_CanAcceptChild                      FUN_020628c0
#define MBi_SetupLifeTimeAndInd                 FUN_02062920
#define MBi_OnEndComplete                       FUN_02062970
#define MBi_OnWmIndCallback                     FUN_0206320c
#define MBi_CalcDispersionOffset                FUN_02063aa8
#define MBi_CheckMpPacketBudget                 FUN_02063cf4
#define MBi_DisableWireless                     FUN_020640d8
#define MBi_ResetWirelessInternal               FUN_0206411c
#define MBi_EndWirelessLocked                   FUN_020641b0
#define MBi_SendMpPortData                      FUN_02064388
#define MBi_GetCommStateWord                    FUN_020644b4
#define MBi_GetCommChannel                      FUN_020644c8
#define MBi_GetChildBitmapMask                  FUN_020644dc
#define MBi_IsCommStarted                       FUN_0206453c
#define MBi_ReportWmError                       FUN_0206455c
#define MBi_ClearWork112                        FUN_02064594
#define MBi_IsTaskAvailable                     FUN_02064840
#define MBi_InitTaskInfo                        FUN_0206485c
#define MBi_IsTaskBusy                          FUN_02064870
#define MBi_SetTask                             FUN_02064888
#define MBi_EndTaskThread                       FUN_020649ec
#define MBi_ClearChildBlockEntry                FUN_02064a84
#define MBi_PackCommHeader                      FUN_02064ac8
#define MBi_IsAllBlocksReceived                 FUN_02064cf4

extern void FUN_020600fc(s32 aid, s32 status, void *arg);
extern s32  FUN_02061278(u32 aid);
extern void FUN_02061b20(const void *rom_hdr, const u32 *seg_type, void *dst_seg, s32 *load_addr);
extern void FUN_02061f90(s32 cmd, s32 aid_bitmap, void *parent_work);
extern void FUN_0206411c(void);
extern void FUN_0206455c(s32 api_id, s32 errcode);
extern s32  FUN_02064840(void);
extern void FUN_02064888(MBTaskInfo *task, void *func, s32 param, s32 prio);
extern u8  *FUN_02064ac8(const MBCommHeader *src, u8 *dst);

/* ============================================================================
 * 7. RTC, TP (Touch Panel), and STD (String / Printf / Stream / Bitset)
 *    0x02069324..0x0206c7e4
 * ============================================================================ */

#define RTC_YEAR_MAX                            100u
#define RTC_MONTH_MIN                           1u
#define RTC_MONTH_MAX                           12u
#define RTC_DAY_MIN                             1u
#define RTC_DAY_MAX                             31u
#define RTC_WEEK_MAX                            7
#define RTC_INVALID_DAY                         (~0u)

typedef struct RTCDate {
    u32 year;                 /* +0x00: 0..99 (2000..2099) */
    u32 month;                /* +0x04: 1..12 */
    u32 day;                  /* +0x08: 1..31 */
    s32 week;                 /* +0x0c: 0..6 */
} RTCDate;

extern const u32 DAT_020f9728[];
#define g_RtcMonthStartDays                     DAT_020f9728

#define RTC_ConvertDateToDay                    FUN_02069324

/* TP (Touch Panel) work */
typedef struct TPWorkBusy {
    u8 _pad_00[0x3a];         /* +0x00..+0x39 */
    Vu16 command_flg;         /* +0x3a */
} TPWorkBusy;

extern u16 G_0211A144[];
extern Vu16 data_0211a144[];
extern TPWorkBusy DAT_0211a144;

#define g_TpSamplingState                       G_0211A144[8]
#define g_TpErrorFlag                           data_0211a144[28]
#define g_TpWorkBusy                            DAT_0211a144
#define TP_IS_COMMAND_BUSY(mask)                ((g_TpWorkBusy.command_flg & (mask)) != 0)

#define TP_GetSamplingState                     FUN_0206af60
#define TP_WaitBusy                             FUN_0206b280
#define TP_CheckError                           FUN_0206b298

/* STD (String / Printf / Bitset / Output Stream) */
#define STD_ISSPACE_BASE_CHAR                   9u
#define STD_ISSPACE_MAX_SPAN                    23u
#define STD_ISSPACE_BITMASK                     0x0080001fu

typedef struct STDOutStream {
    s32 remaining;            /* +0x00 */
    char *cursor;             /* +0x04 */
} STDOutStream;

typedef struct STDByteOutStream {
    u32 remaining;            /* +0x00 */
    u8 *cursor;               /* +0x04 */
} STDByteOutStream;

#define STD_CopyLString                         FUN_0206bf18
#define STD_GetStringLength                     FUN_0206bf78
#define STD_TSPrintf                            FUN_0206bfa0
#define STD_IsSpace                             FUN_0206bfc8
#define STD_SetBitRange                         FUN_0206bff0
#define STD_TVSPrintf                           FUN_0206c044
#define STDi_PutCharToStream                    FUN_0206c760
#define STDi_PutRepeatCharToStream              FUN_0206c790
#define STDi_PutStringToStream                  FUN_0206c7e4

extern u32 FUN_0206bf78(const s8 *str);
extern s32 FUN_0206c044(s32 dst_buf, const char *fmt, NitroVaList vlist);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_NITRO_ARM_V3_H */
