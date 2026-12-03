/* Clean-room structs, constants, hardware register helpers, and symbol bridges
 * for Phantasy Star Zero Batch 17A ARM-mode NitroSDK 4.2 subsystems
 * (0x02052de4..0x0206b968): WM (Wireless Manager), CARD, CTRDG, FS (File System
 * & Overlays), GX/G2/G3 (2D/3D Graphics & VRAM Loaders), MATH (CRC8/16/32),
 * MB (Multiboot), MI (DMA0 Check), OS (Thread/Mutex/Init), SND/TP, and PM.
 */
#ifndef PSZ_NITRO_ARM_V4_H
#define PSZ_NITRO_ARM_V4_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Volatile primitive typedefs (keeps .c bodies W7-free) ---- */
typedef volatile u8  Vu8;
typedef volatile u16 Vu16;
typedef volatile u32 Vu32;
typedef volatile s32 Vs32;

/* ---- Codegen-neutral helpers (keeps .c bodies E1/E2/E4/W7-free) ---- */
#define N4_U8(v)                        ((u8)(v))
#define N4_U16(v)                       ((u16)(v))
#define N4_U32(v)                       ((u32)(v))
#define N4_S32(v)                       ((s32)(v))
#define N4_PTR(addr)                    ((void *)(addr))
#define N4_BYTE_PTR(p)                  ((u8 *)(p))
#define N4_CONST_BYTE_PTR(p)            ((const u8 *)(p))
#define N4_BOOL(expr)                   ((expr) ? 1 : 0)
#define N4_BIT_CLEAR_U32(v, mask)       ((v) & ~(u32)(mask))
#define N4_NEG_U32(v)                   (0u - (u32)(v))
#define N4_ALIGN32(n)                   (((n) + 31u) & ~31u)
#define N4_ADDR_ADD(base, off)          ((void *)((u32)(base) + (u32)(off)))

/* ---- Shared Hardware MMIO Registers ---- */
#define HW_REG_DISPCNT_MAIN             (*(Vu32 *)0x04000000u)
#define HW_REG_DISPCNT_SUB              (*(Vu32 *)0x04001000u)
#define HW_REG_DISP3DCNT_VOL            (*(Vu16 *)0x04000060u)
#define HW_REG_CARD_AUX_BASE            ((Vu8 *)0x040001a1u)
#define HW_REG_ROMCTRL_VOL              (*(Vu32 *)0x040001a4u)
#define HW_REG_EXMEMCNT_VOL             (*(Vu16 *)0x04000204u)
#define HW_REG_VRAMCNT_BASE             ((Vu8 *)0x04000240u)
#define HW_REG_VRAMCNT_A_D_U32          (*(Vu32 *)0x04000240u)
#define HW_REG_VRAMCNT_H_I_U16          (*(Vu16 *)0x04000248u)
#define HW_REG_GXFIFO_MTX_MULT_3X3      ((Vu32 *)0x04000468u)
#define HW_REG_G3_POLYGON_ATTR          (*(Vu32 *)0x040004a4u)
#define HW_REG_G3_TEXIMAGE_PARAM        (*(Vu32 *)0x040004a8u)
#define HW_REG_G3_PLTT_BASE             (*(Vu32 *)0x040004acu)
#define HW_REG_GXSTAT_VOL               (*(Vu32 *)0x04000600u)
#define HW_REG_CLIPMTX_RESULT_PTR       ((const void *)0x04000640u)
#define HW_REG_VECMTX_RESULT_PTR        ((const void *)0x04000680u)
#define HW_REG_CARDDATA_VOL             (*(Vu32 *)0x04100010u)
#define HW_REG_EMULATOR_SND_STATUS      (*(Vu32 *)0x04fff200u)
#define HW_CTRDG_LOCK_OWNER_ADDR        ((void *)0x027fffe8u)

#define HW_BG_PLTT_MAIN_BASE            0x05000000u
#define HW_OBJ_PLTT_MAIN_BASE           0x05000200u
#define HW_BG_PLTT_SUB_BASE             0x05000400u
#define HW_OBJ_PLTT_SUB_BASE            0x05000600u
#define HW_OAM_MAIN_BASE                0x07000000u
#define HW_OAM_SUB_BASE                 0x07000400u

/* ---- Common BIOS / OS / MI / PXI External Bridges ---- */
#define SVC_WaitByLoop                  FUN_020004fa
#define MI_DmaCopy32                    FUN_02064dd8
#define MI_DmaCopy16                    FUN_02064e48
#define MI_WaitDma                      FUN_02065010
#define OS_UnlockCartridge              FUN_020660f8
#define OS_TryLockCartridge             FUN_02066104
#define OS_LockCard                     FUN_02066154
#define OS_UnlockCard                   FUN_02066170
#define OS_ReadOwnerOfLockWord          FUN_020661bc
#define OS_SleepThread                  FUN_020669dc
#define OS_WakeupThread                 FUN_02066a2c
#define OS_SetThreadPriority            FUN_02066bb8
#define OS_DisableScheduler             FUN_02066d68
#define OS_EnableScheduler              FUN_02066d9c
#define OS_InitContext                  FUN_02066dd8
#define OS_LoadContext                  FUN_02066ea8
#define OS_IsRunOnEmulator              FUN_02066eec
#define OS_ReceiveMessage               FUN_02066fc8
#define OS_JamMessage                   FUN_0206706c
#define DC_InvalidateRange              FUN_020673d4
#define DC_StoreRange                   FUN_020673f0
#define DC_WaitWriteBufferEmpty         FUN_02067430
#define IC_InvalidateRange              FUN_02067448
#define OSi_SetCartridgeRegionAccess    FUN_02067aa8
#define OS_Terminate                    FUN_02068728
#define PXI_SendWordByFifo              FUN_020688c0

extern void FUN_020004fa(u32 count);
extern void FUN_02064dd8(u32 dma_no, const void *src, void *dest, u32 size);
extern void FUN_02064e48(u32 dma_no, const void *src, void *dest, u32 size);
extern void FUN_02065010(u32 dma_no);
extern void FUN_020660f8(void *lock_id);
extern s32  FUN_02066104(u32 lock_id);
extern u32  FUN_02066154(void *lock_id);
extern void FUN_02066170(u32 lock_id);
extern u32  FUN_020661bc(void *lock_addr);
extern void FUN_020669dc(void *queue);
extern void FUN_02066a2c(void *queue);
extern void FUN_02066bb8(void *thread, u32 priority);
extern void FUN_02066d68(void);
extern void FUN_02066d9c(void);
extern void FUN_02066dd8(void *context, void *pc_func, u32 stack_top);
extern void FUN_02066ea8(void *context, s32 unused_flag);
extern u32  FUN_02066eec(void);
extern s32  FUN_02066fc8(void *queue, void **msg_out, s32 flags);
extern void FUN_0206706c(void *queue, void *msg, s32 flags);
extern void FUN_020673d4(void *start_addr, u32 nbytes);
extern void FUN_020673f0(const void *start_addr, u32 nbytes);
extern void FUN_02067430(void);
extern void FUN_02067448(void *start_addr, u32 nbytes);
extern void FUN_02067aa8(u32 mask, u32 value);
extern void FUN_02068728();
extern s32  FUN_020688c0(u32 fifotag, u32 data, u32 err);

/* ============================================================================
 * 1. WM (Wireless Manager): 0x02052de4..0x02055870
 * ============================================================================ */

#define WM_ERRCODE_SUCCESS              0
#define WM_ERRCODE_OPERATING            2
#define WM_ERRCODE_ILLEGAL_STATE        3
#define WM_ERRCODE_INVALID_PARAM        6

#define WM_STATE_STOP                   1
#define WM_STATE_IDLE                   2
#define WM_STATE_SCAN                   5
#define WM_STATE_PARENT                 7
#define WM_STATE_MP_PARENT              9

#define WM_APIID_RESET                  1
#define WM_APIID_END                    2
#define WM_APIID_DISABLE                4
#define WM_APIID_POWER_ON               5
#define WM_APIID_POWER_OFF              6
#define WM_APIID_START_PARENT           8
#define WM_APIID_END_PARENT             9
#define WM_APIID_END_SCAN               11
#define WM_APIID_SET_BEACON_IND         25
#define WM_APIID_SET_ENTRY              33

#define WM_STATUS_BUF_SIZE              2000u
#define WM_STATUS_STATE_BYTES           2u
#define WM_CMD_HEADER_BYTES             2u
#define WM_CMD_BUF_FREE_BIT             0x8000u
#define WM_CMD_HEADER(buf)              (*(u16 *)(buf))
#define WM_KEYSHARING_AID_MASK          0xffffu
#define WM_KEYSHARING_DATA_LEN          2u
#define WM_KEYSHARING_DOUBLE_MODE       1u
#define WM_MSG_NOBLOCK                  0
#define WM_MSG_BLOCK                    1

typedef struct WMStatusBuf {
    u16 state;                          /* +0x00 */
} WMStatusBuf;

typedef struct WMArm9Buf {
    u32 _pad_00;                        /* +0x00 */
    WMStatusBuf *status;                /* +0x04 */
    u32 _pad_08[4];                     /* +0x08..+0x14 */
    void *callback_table[36];           /* +0x18..+0xa4 */
    u8  _pad_a8[0xa4];                  /* +0xa8..+0x14b */
    u32 connected_aid_bitmap;           /* +0x14c */
    u16 mp_ready_bitmap;                /* +0x150 */
} WMArm9Buf;

typedef struct WMGlobalState {
    u16 initialized;                    /* +0x00 */
    u16 _pad_02;                        /* +0x02 */
    WMArm9Buf *arm9_buf;                /* +0x04 */
} WMGlobalState;

extern WMGlobalState DAT_02110b00;
extern u8 DAT_02110b08[];

#define g_WmGlobal                      DAT_02110b00
#define g_WmCmdQueue                    DAT_02110b08

#define WMi_SetCallbackTable            FUN_02052de4
#define WMi_GetSystemCommandBuf         FUN_02052dfc
#define WMi_SendCommand                 FUN_02052e54
#define WM_GetSystemWork                FUN_02052f70
#define WMi_CheckInitialized            FUN_02052f80
#define WMi_CheckIdle                   FUN_02052f9c
#define WMi_CheckStateEx                FUN_02052fe4
#define WM_GetConnectedAIDs             FUN_02053494
#define WM_ReadStatus                   FUN_020535e0
#define WM_Disable                      FUN_02053c54
#define WM_PowerOn                      FUN_02053c94
#define WM_PowerOff                     FUN_02053cd4
#define WM_Initialize                   FUN_02053d14
#define WM_InitializeForListening       FUN_02053d24
#define WM_Reset                        FUN_02053d84
#define WM_End                          FUN_02053dbc
#define WM_StartParentEx                FUN_02053f28
#define WM_EndParent                    FUN_02053f94
#define WM_EndScan                      FUN_02054210
#define WM_StartDataSharing             FUN_020549f8
#define WM_StartKeySharing              FUN_02055578
#define WM_SetBeaconIndication          FUN_02055748
#define WM_SetEntry                     FUN_02055870

extern void FUN_02052de4(u32 api_id, void *callback);
extern void *FUN_02052dfc(void);
extern s32  FUN_02052e54(u32 api_id, u32 param_num, ...);
extern WMArm9Buf *FUN_02052f70(void);
extern s32  FUN_02052f80(void);
extern s32  FUN_02052f9c(void);
extern s32  FUN_02052fe4(u32 state_count, ...);
extern u32  FUN_02053494(void);
extern s32  FUN_020535e0(void *status_out);
extern s32  FUN_02053c54(void *callback);
extern s32  FUN_02053c94(void *callback);
extern s32  FUN_02053cd4(void *callback);
extern s32  FUN_02053d14(u32 wm_sys_buf, u32 callback, u32 dma_no);
extern s32  FUN_02053d24(u32 wm_sys_buf, u32 callback, u32 dma_no, u32 power_flag);
extern s32  FUN_02053d84(void *callback);
extern s32  FUN_02053dbc(void *callback);
extern s32  FUN_02053f28(void *callback, u32 power_save);
extern s32  FUN_02053f94(void *callback);
extern s32  FUN_02054210(void *callback);
extern u32  FUN_020549f8(u32 ds_info, u32 port, u32 aid_bitmap, u32 data_len, u32 double_mode);
extern u32  FUN_02055578(u32 ds_info, u32 port);
extern s32  FUN_02055748(void *callback, u32 mode);
extern s32  FUN_02055870(void *callback, u32 enabled);

/* ============================================================================
 * 2. CARD (Game Card / Backup / Pullout): 0x020558bc..0x02056d08
 * ============================================================================ */

#define CARD_STAT_INIT                  0x00000001u
#define CARD_STAT_BUSY                  0x00000004u
#define CARD_STAT_TASK                  0x00000008u
#define CARD_TARGET_ROM                 1
#define CARD_TARGET_BACKUP              2

#define CARD_AUX_ENABLE_ROM             192u
#define CARD_ROMCTRL_BUSY_BIT           0x80000000u
#define CARD_ROMCTRL_DATA_READY_BIT     0x00800000u
#define CARD_ROMCTRL_PAGE_SIZE_MASK     0x07000000u
#define CARD_ROMCTRL_READ_ID_BITS       0xa7000000u
#define CARD_ROMCTRL_LATENCY_MASK       0xffffe000u
#define CARD_CMD_READ_ID_HI             0xb8000000u
#define CARD_PULLOUT_PXI_MASK           0x3f
#define CARD_PULLOUT_PXI_EVENT          0x11

typedef struct CardCommonWork {
    s32 *result_ptr;                    /* +0x00 */
    u32 _pad_04[6];                     /* +0x04..+0x18 */
    s32 cmd_len;                        /* +0x1c */
    s32 cmd_arg;                        /* +0x20 */
    s32 cmd_result;                     /* +0x24 */
    s32 lock_owner;                     /* +0x28 */
    u32 _pad_2c[3];                     /* +0x2c..+0x34 */
    void *callback;                     /* +0x38 */
    void *callback_arg;                 /* +0x3c */
    u32 task_func;                      /* +0x40 */
    u8  task_thread[0xc0];              /* +0x44..+0x103 */
    void *cur_thread;                   /* +0x104 */
    u32 task_priority;                  /* +0x108 */
    u32 busy_queue[2];                  /* +0x10c..+0x113 */
    u32 flag;                           /* +0x114 */
} CardCommonWork;

typedef struct CardRomWork {
    u32 status;                         /* +0x00 */
    u32 _pad_04[7];                     /* +0x04..+0x1c */
    u32 worker_entry;                   /* +0x20 */
} CardRomWork;

typedef struct CardRomHeaderInfo {
    u8  _pad_00[0x60];                  /* +0x00..+0x5f */
    u32 rom_ctrl_param;                 /* +0x60 */
} CardRomHeaderInfo;

typedef struct CardPulloutState {
    s32 is_pulled_out;                  /* +0x00 */
    s32 (*user_callback)(void);         /* +0x04 */
} CardPulloutState;

extern CardCommonWork DAT_021116a0;
extern CardRomWork DAT_02111cc0;
extern CardRomHeaderInfo *DAT_020f93ec;
extern CardPulloutState D_02111f00;

#define g_CardCommon                    DAT_021116a0
#define g_CardRomWork                   DAT_02111cc0
#define g_CardRomHeader                 DAT_020f93ec
#define g_CardPullout                   D_02111f00

#define CARDi_IsRomBusy()               (HW_REG_ROMCTRL_VOL & CARD_ROMCTRL_BUSY_BIT)
#define CARDi_IsRomDataWaiting()        (!(HW_REG_ROMCTRL_VOL & CARD_ROMCTRL_DATA_READY_BIT))
#define CARD_COMMON_WORK_PTR()          ((CardCommonWork *)((u32)&DAT_021116a0 + 0u))
#define CARD_WORK_THREAD_PTR(w)         ((OSThread *)(w)->task_thread)

#define CARDi_SetTask                   FUN_020558bc
#define CARDi_LockResource              FUN_020558f8
#define CARDi_UnlockResource            FUN_0205597c
#define CARDi_InitCommon                FUN_02055a08
#define CARDi_WaitAsync                 FUN_02055b50
#define CARDi_TryWaitAsync              FUN_02055b9c
#define CARD_SetThreadPriority          FUN_02055bcc
#define CARD_LockRom                    FUN_02055c08
#define CARD_UnlockRom                  FUN_02055c24
#define CARD_UnlockBackup               FUN_02055c50
#define CARD_WaitRomAsync               FUN_020563f8
#define CARD_TryWaitRomAsync            FUN_02056404
#define CARDi_WriteRomCommand           FUN_0205649c
#define CARDi_ReadRomIDCore             FUN_0205689c
#define CARD_ReadRomAsyncCore           FUN_02056990
#define CARD_Init                       FUN_02056a88
#define CARDi_GetTaskThreadEntryAddr    FUN_02056af8
#define CARDi_InitPulledOutCallback     FUN_02056cdc
#define CARDi_OnPulledOutPxi            FUN_02056d08
#define CARD_TerminateForPulledOut      FUN_02056d6c

extern void FUN_020558bc(u32 task_func);
extern void FUN_020558f8(void *lock_id, s32 target);
extern void FUN_0205597c(u32 lock_id, s32 target);
extern void FUN_02055a08(void);
extern s32  FUN_02055b50(void);
extern s32  FUN_02055b9c(void);
extern u32  FUN_02055bcc(u32 priority);
extern u32  FUN_02055c08(void *lock_id);
extern void FUN_02055c24(u32 *lock_id);
extern void FUN_02055c50(u32 lock_id);
extern void FUN_020563f8(void);
extern s32  FUN_02056404(void);
extern void FUN_0205649c(u32 cmd_hi, u32 cmd_lo);
extern u32  FUN_0205689c(void);
extern void FUN_02056990(u32 dma_no, u32 src_offset, u32 dst_addr, u32 len, u32 callback, void *arg, s32 is_async);
extern void FUN_02056a88(void);
extern u32  FUN_02056af8(void);
extern void FUN_02056cdc(void);
extern void FUN_02056d08(s32 tag, s32 data, s32 err);
extern void FUN_02056d6c(void);

/* ============================================================================
 * 3. CTRDG (GBA Slot Cartridge): 0x02057140..0x0205728c
 * ============================================================================ */

#define CTRDG_EXMEM_ROM1_MASK           0x000c
#define CTRDG_EXMEM_ROM1_CLEAR_MASK     (~0x000cu)
#define CTRDG_EXMEM_ROM1_SHIFT          2
#define CTRDG_EXMEM_ROM2_MASK           0x0010
#define CTRDG_EXMEM_ROM2_CLEAR_MASK     (~0x0010u)
#define CTRDG_EXMEM_ROM2_SHIFT          4
#define CTRDG_LOCK_ARM9_BIT             0x40u
#define CTRDG_MPU_REGION_MASK           0xf000u
#define CTRDG_MPU_ACCESS_RW             0x1000u
#define CTRDG_MPU_ACCESS_NONE           0x5000u

typedef struct CtrdgAccessCycle {
    u32 rom_1st;                        /* +0x00 */
    u32 rom_2nd;                        /* +0x04 */
} CtrdgAccessCycle;

typedef struct CtrdgLockByProc {
    u32 locked_flag;                    /* +0x00 */
    OSIntrMode saved_irq;               /* +0x04 */
} CtrdgLockByProc;

extern u32 DAT_02111f08;
#define g_CtrdgEnabled                  DAT_02111f08

#define CTRDG_IsExisting                FUN_02056ff4
#define CTRDGi_ChangeLatestAccessCycle  FUN_02057140
#define CTRDGi_LockByProcessor          FUN_020571bc
#define CTRDGi_UnlockByProcessor        FUN_02057218
#define CTRDG_Enable                    FUN_0205728c
#define CTRDG_Init                      FUN_020572d4

extern s32  FUN_02056ff4(void);
extern void FUN_02057140(CtrdgAccessCycle *prev_cycle);
extern void FUN_020571bc(u32 lock_id, CtrdgLockByProc *lock_info);
extern void FUN_02057218(void *lock_id, CtrdgLockByProc *lock_info);
extern void FUN_0205728c(u32 enable);
extern void FUN_020572d4(void);

/* ============================================================================
 * 4. FS (File System & Overlays): 0x020585b0..0x0205a4c8
 * ============================================================================ */

#define FS_FILE_STAT_SYNC               0x00000004u
#define FS_FILE_STAT_OPEN_MASK          0x00000030u
#define FS_FILE_STAT_CMD_CLEAR_MASK     0x0000004fu
#define FS_COMMAND_OPENFILEFAST         2
#define FS_COMMAND_CLOSEFILE            8
#define FS_RESULT_PROC_ASYNC            6
#define FS_RESULT_ERROR_CLOSED          14
#define FS_ARCHIVE_STRUCT_SIZE          92u

typedef s32 (*FSArchiveTransferFn)(void *arc, void *buf, u32 pos, u32 len);

typedef struct FSArchiveDetail {
    u32 packed_name;                    /* +0x00 */
    struct FSArchiveDetail *next;       /* +0x04 */
    struct FSArchiveDetail *prev;       /* +0x08 */
    u32 list_head;                      /* +0x0c */
    u32 list_tail;                      /* +0x10 */
    u32 sync_queue_head;                /* +0x14 */
    u32 sync_queue_tail;                /* +0x18 */
    u32 _pad_1c[3];                     /* +0x1c..+0x24 */
    u32 base;                           /* +0x28 */
    u32 _pad_2c[7];                     /* +0x2c..+0x44 */
    FSArchiveTransferFn read_func;      /* +0x48 */
    FSArchiveTransferFn write_func;     /* +0x4c */
    u32 _pad_50[3];                     /* +0x50..+0x58 */
} FSArchiveDetail;

typedef struct FSFileDetail {
    struct FSFileDetail *link_prev;     /* +0x00 */
    struct FSFileDetail *link_next;     /* +0x04 */
    FSArchiveDetail *arc;               /* +0x08 */
    u32 stat;                           /* +0x0c */
    s32 command;                        /* +0x10 */
    s32 error;                          /* +0x14 */
    u32 queue[2];                       /* +0x18..+0x1c */
    u32 _pad_20[3];                     /* +0x20..+0x28 */
    u32 arg_pos;                        /* +0x2c */
    void *arg_buf;                      /* +0x30 */
    u16 arg_file_id;                    /* +0x34 */
    u16 arg_dir_pos;                    /* +0x36 */
    u32 arg_len;                        /* +0x38 */
} FSFileDetail;

typedef struct FSOverlayInfoDetail {
    u32 id;                             /* +0x00 */
    u8  *ram_address;                   /* +0x04 */
    u32 ram_size;                       /* +0x08 */
    u32 bss_size;                       /* +0x0c */
} FSOverlayInfoDetail;

typedef struct FSRomWork {
    u32 _pad_00;                        /* +0x00 */
    u32 dma_channel;                    /* +0x04 */
} FSRomWork;

#define FS_FILE_DETAIL(f)               ((FSFileDetail *)(f))

extern FSArchiveDetail *DAT_02112510;
extern FSRomWork DAT_02112524;
extern u8 DAT_0211253c[];
extern u8 DAT_0205a224[];

#define g_FsArchiveListHead             DAT_02112510
#define g_FsRomWork                     DAT_02112524
#define g_FsRomArchive                  DAT_0211253c
#define FSi_OnRomReadDoneAddr           N4_U32(DAT_0205a224)

#define FSi_ReleaseCommand              FUN_020585b0
#define FSi_TranslateCommand            FUN_0205860c
#define FSi_OpenFileFastCmd             FUN_020588ac
#define FSi_ReadFileCommand             FUN_020588e0
#define FSi_WriteFileCommand            FUN_0205890c
#define FSi_StrToPackedName             FUN_0205913c
#define FSi_ReadMemoryCore              FUN_02059194
#define FSi_WriteMemoryCore             FUN_020591b0
#define FSi_CopyMemoryCore              FUN_020591d0
#define FSi_NextCommand                 FUN_020591e8
#define FSi_ExecuteAsyncCommand         FUN_020593fc
#define FSi_ExecuteSyncCommand          FUN_02059490
#define FSi_SendCommand                 FUN_020594d4
#define FS_InitArchive                  FUN_02059678
#define FS_FindArchive                  FUN_020596a4
#define FS_SuspendArchive               FUN_02059afc
#define FS_ResumeArchive                FUN_02059b98
#define FSi_FindPath                    FUN_02059cfc
#define FS_ConvertPathToFileID          FUN_02059ebc
#define FSi_ReadRomCallback             FUN_0205a248
#define FS_SetDefaultDMA                FUN_0205a45c
#define FSi_ClearOverlayBss             FUN_0205a4c8

extern void FUN_020585b0(FSFileDetail *file, s32 result);
extern s32  FUN_0205860c(FSFileDetail *file, s32 command);
extern s32  FUN_020588ac(FSFileDetail *file, u32 file_id);
extern s32  FUN_020588e0(FSFileDetail *file);
extern s32  FUN_0205890c(FSFileDetail *file);
extern u32  FUN_0205913c(const char *name, s32 name_len);
extern s32  FUN_02059194(FSArchiveDetail *arc, void *dst, u32 pos, u32 len);
extern s32  FUN_020591b0(FSArchiveDetail *arc, const void *src, u32 pos, u32 len);
extern s32  FUN_020591d0(void *unused_arc, void *dst, const void *src, u32 len);
extern FSFileDetail *FUN_020591e8(FSArchiveDetail *arc);
extern void FUN_020593fc(FSFileDetail *file);
extern s32  FUN_02059490(FSFileDetail *file);
extern s32  FUN_020594d4(FSFile *file, s32 command);
extern void FUN_02059678(FSArchiveDetail *arc);
extern FSArchiveDetail *FUN_020596a4(const char *name, s32 name_len);
extern s32  FUN_02059afc(void *arc);
extern s32  FUN_02059b98(void *arc);
extern s32  FUN_02059cfc(FSFile *file, void *path, void *file_id_out, void *unused_arg);
extern s32  FUN_02059ebc(void *file_id_out, void *path);
extern s32  FUN_0205a248(void *file_arg, u32 dst_addr, u32 rom_offset, u32 len);
extern u32  FUN_0205a45c(u32 dma_channel);
extern void FUN_0205a4c8(FSOverlayInfoDetail *ov_info);

/* ============================================================================
 * 5. GX / G2 / G3 (Graphics & VRAM Loaders): 0x0205ce8c..0x0205fc14
 * ============================================================================ */

#define GX_DISPCNT_MODE_BG_MASK         0xfff0fff0u
#define GX_DISPCNT_DISPMODE_SHIFT       16
#define GX_DISPCNT_BG0_3D_SHIFT         3
#define GX_DISPCNT_BG_EXTPLTT_BIT       0x40000000u
#define GX_DISPCNT_OBJ_EXTPLTT_BIT      0x80000000u

#define GX_MASTER_BRIGHT_UP_BIT         0x4000u
#define GX_MASTER_BRIGHT_DOWN_BIT       0x8000u
#define GX_VRAM_STATE_ENTRY_COUNT       13

#define G2_BLDCNT_EFFECT_MASK           0x00c0u
#define G2_BLDCNT_EFFECT_BRIGHT_INC     0x0080u
#define G2_BLDCNT_EFFECT_BRIGHT_DEC     0x00c0u

#define G3X_GXSTAT_BUSY_BIT             0x08000000u
#define G3X_GXSTAT_MTX_ERR_BIT          0x00008000u
#define G3X_DISP3DCNT_LIST_RAM_OVF_BIT  0x2000u
#define G3X_DISP3DCNT_LINE_BUF_OVF_BIT  0x1000u
#define G3X_DEFAULT_POLYGON_ATTR        0x001f0080u

#define GX_DMA_NOT_USE                  (~0u)
#define GX_DMA16_THRESHOLD              28u
#define GX_DMA32_THRESHOLD              48u

#define G3X_IsGeometryBusy()            (HW_REG_GXSTAT_VOL & G3X_GXSTAT_BUSY_BIT)

typedef struct G2BlendRegs {
    Vu16 bldcnt;                        /* +0x00 */
    Vu16 bldalpha;                      /* +0x02 */
    Vu16 bldy;                          /* +0x04 */
} G2BlendRegs;

typedef struct GxExtPlttLoadWork {
    u32 sub_bg_bank;                    /* +0x00 */
    u32 obj_size;                       /* +0x04 */
    u32 obj_bank;                       /* +0x08 */
    u32 bg_size;                        /* +0x0c */
    u32 bg_offset;                      /* +0x10 */
    u32 bg_bank;                        /* +0x14 */
    u32 sub_obj_bank;                   /* +0x18 */
} GxExtPlttLoadWork;

typedef struct GxTexLoadWork {
    u32 clear_img_bank;                 /* +0x00 */
    u32 tex_size;                       /* +0x04 */
    u32 tex_pltt_size;                  /* +0x08 */
    u32 tex_pltt_bank;                  /* +0x0c */
    u32 clear_img_size;                 /* +0x10 */
    u32 tex_bank;                       /* +0x14 */
    u32 tex_offset;                     /* +0x18 */
    u32 tex_dst_offset;                 /* +0x1c */
} GxTexLoadWork;

extern u16 D_020f96e0[];
extern u16 D_02112598[];
extern u16 data_0211259c[];
extern u16 DAT_021125aa[];
extern u16 DAT_021125ac[];
extern u16 DAT_021125b2[];
extern u16 DAT_021125b4[];
extern u32 DAT_020f96e4;
extern u32 data_020f96e4[];
extern GxExtPlttLoadWork DAT_021125b8;
extern GxTexLoadWork DAT_021125d4;
extern GxTexLoadWork data_021125d4;

#define g_GxDispOn                      D_020f96e0[0]
#define g_GxDispMode                    D_02112598[0]
#define g_GxVramBankTable               data_0211259c
#define g_GxVramBgExtPltt               DAT_021125aa
#define g_GxVramObjExtPltt              DAT_021125ac
#define g_GxVramSubBgExtPltt            DAT_021125b2
#define g_GxVramSubObjExtPltt           DAT_021125b4
#define g_GxDefaultDmaNo                DAT_020f96e4
#define g_GxDefaultDmaNoArr             data_020f96e4
#define g_GxExtPlttLoad                 DAT_021125b8
#define g_GxTexLoad                     DAT_021125d4
#define g_GxTexLoadMain                 data_021125d4

#define GX_SetGraphicsMode              FUN_0205ce8c
#define GXx_SetMasterBrightness_        FUN_0205cf10
#define GX_InitVramState                FUN_0205cf7c
#define GX_SetBankForBGExtPltt          FUN_0205d474
#define GX_SetBankForOBJExtPltt         FUN_0205d574
#define GX_SetBankForTex                FUN_0205d620
#define GX_SetBankForTexPltt            FUN_0205d7f8
#define GX_SetBankForClearImage         FUN_0205d8e0
#define GX_SetBankForSubBGExtPltt       FUN_0205dbf8
#define GX_SetBankForSubOBJExtPltt      FUN_0205dc78
#define GXi_DisableBank                 FUN_0205dcf8
#define GX_DisableBankForBGExtPltt      FUN_0205dd2c
#define GX_DisableBankForOBJExtPltt     FUN_0205dd50
#define GX_DisableBankForSubBGExtPltt   FUN_0205ddb0
#define GX_DisableBankForSubOBJExtPltt  FUN_0205ddd8
#define GXi_ResetBank                   FUN_0205de00
#define GX_ResetBankForBGExtPltt        FUN_0205df08
#define GX_ResetBankForOBJExtPltt       FUN_0205df2c
#define GX_ResetBankForSubBGExtPltt     FUN_0205dfdc
#define GX_ResetBankForSubOBJExtPltt    FUN_0205e004
#define G2_GetBG0ScrPtr                 FUN_0205e03c
#define G2S_GetBG0ScrPtr                FUN_0205e070
#define G2_GetBG1ScrPtr                 FUN_0205e090
#define G2S_GetBG1ScrPtr                FUN_0205e0c4
#define G2_GetBG2ScrPtr                 FUN_0205e0e4
#define G2S_GetBG2ScrPtr                FUN_0205e168
#define G2_GetBG3ScrPtr                 FUN_0205e1dc
#define G2S_GetBG3ScrPtr                FUN_0205e260
#define G2_GetBG0CharPtr                FUN_0205e2d4
#define G2S_GetBG0CharPtr               FUN_0205e308
#define G2_GetBG1CharPtr                FUN_0205e328
#define G2S_GetBG1CharPtr               FUN_0205e35c
#define G2_GetBG2CharPtr                FUN_0205e37c
#define G2S_GetBG2CharPtr               FUN_0205e3cc
#define G2_GetBG3CharPtr                FUN_0205e40c
#define G2x_ChangeBlendBrightness_      FUN_0205e4f0
#define G3X_Reset                       FUN_0205e6b0
#define G3X_ResetMtxStack               FUN_0205e7dc
#define G3X_GetClipMtx                  FUN_0205e8c4
#define G3X_GetVectorMtx                FUN_0205e8f4
#define G3_RotY                         FUN_0205eb28
#define GX_LoadBGPltt                   FUN_0205eb64
#define GXS_LoadBGPltt                  FUN_0205ebb8
#define GX_LoadOBJPltt                  FUN_0205ec10
#define GXS_LoadOBJPltt                 FUN_0205ec68
#define GX_LoadOAM                      FUN_0205ecc0
#define GXS_LoadOAM                     FUN_0205ed14
#define GX_LoadBG0Scr                   FUN_0205ee1c
#define GXS_LoadBG0Scr                  FUN_0205ee7c
#define GX_LoadBG1Scr                   FUN_0205eedc
#define GXS_LoadBG1Scr                  FUN_0205ef3c
#define GX_LoadBG2Scr                   FUN_0205ef9c
#define GXS_LoadBG2Scr                  FUN_0205effc
#define GX_LoadBG3Scr                   FUN_0205f05c
#define GXS_LoadBG3Scr                  FUN_0205f0bc
#define GX_LoadBG0Char                  FUN_0205f11c
#define GXS_LoadBG0Char                 FUN_0205f17c
#define GX_LoadBG1Char                  FUN_0205f1dc
#define GXS_LoadBG1Char                 FUN_0205f23c
#define GX_LoadBG2Char                  FUN_0205f29c
#define GXS_LoadBG2Char                 FUN_0205f2fc
#define GX_LoadBG3Char                  FUN_0205f35c
#define GX_EndLoadBGExtPltt             FUN_0205f52c
#define GX_EndLoadOBJExtPltt            FUN_0205f628
#define GXS_EndLoadBGExtPltt            FUN_0205f6e8
#define GXS_EndLoadOBJExtPltt           FUN_0205f7a4
#define GX_EndLoadTex                   FUN_0205f980
#define GX_EndLoadTexPltt               FUN_0205fa6c
#define GX_EndLoadClearImage            FUN_0205fc14

extern void FUN_0205ce8c(u32 disp_mode, u32 bg_mode, u32 bg0_2d_3d);
extern void FUN_0205cf10(u16 *reg, s32 brightness);
extern void FUN_0205cf7c(void);
extern void FUN_0205d474(u32 bank_mask);
extern void FUN_0205d574(u32 bank_mask);
extern void FUN_0205d620(u32 bank_mask);
extern void FUN_0205d7f8(u32 bank_mask);
extern void FUN_0205d8e0(u32 bank_mask);
extern void FUN_0205dbf8(u32 bank_mask);
extern void FUN_0205dc78(u32 bank_mask);
extern u32  FUN_0205dcf8(void *vram_slot);
extern u32  FUN_0205dd2c(void);
extern u32  FUN_0205dd50(void);
extern u32  FUN_0205ddb0(void);
extern u32  FUN_0205ddd8(void);
extern u32  FUN_0205de00(void *vram_slot);
extern u32  FUN_0205df08(void);
extern u32  FUN_0205df2c(void);
extern u32  FUN_0205dfdc(void);
extern u32  FUN_0205e004(void);
extern u32  FUN_0205e03c(void);
extern u32  FUN_0205e070(void);
extern u32  FUN_0205e090(void);
extern u32  FUN_0205e0c4(void);
extern u32  FUN_0205e0e4(void);
extern u32  FUN_0205e168(void);
extern u32  FUN_0205e1dc(void);
extern u32  FUN_0205e260(void);
extern u32  FUN_0205e2d4(void);
extern u32  FUN_0205e308(void);
extern u32  FUN_0205e328(void);
extern u32  FUN_0205e35c(void);
extern u32  FUN_0205e37c(void);
extern u32  FUN_0205e3cc(void);
extern u32  FUN_0205e40c(void);
extern void FUN_0205e4f0(G2BlendRegs *regs, s32 brightness);
extern void FUN_0205e6b0(void);
extern void FUN_0205e7dc(void);
extern s32  FUN_0205e8c4(void *mtx_out);
extern s32  FUN_0205e8f4(void *mtx_out);
extern void FUN_0205eb28(u32 sin_val, u32 cos_val);
extern void FUN_0205eb64(const void *src, u32 offset, u32 size);
extern void FUN_0205ebb8(const void *src, u32 offset, u32 size);
extern void FUN_0205ec10(const void *src, u32 offset, u32 size);
extern void FUN_0205ec68(const void *src, u32 offset, u32 size);
extern void FUN_0205ecc0(const void *src, u32 offset, u32 size);
extern void FUN_0205ed14(const void *src, u32 offset, u32 size);
extern void FUN_0205ee1c(const void *src, u32 offset, u32 size);
extern void FUN_0205ee7c(const void *src, u32 offset, u32 size);
extern void FUN_0205eedc(const void *src, u32 offset, u32 size);
extern void FUN_0205ef3c(const void *src, u32 offset, u32 size);
extern void FUN_0205ef9c(const void *src, u32 offset, u32 size);
extern void FUN_0205effc(const void *src, u32 offset, u32 size);
extern void FUN_0205f05c(const void *src, u32 offset, u32 size);
extern void FUN_0205f0bc(const void *src, u32 offset, u32 size);
extern void FUN_0205f11c(const void *src, u32 offset, u32 size);
extern void FUN_0205f17c(const void *src, u32 offset, u32 size);
extern void FUN_0205f1dc(const void *src, u32 offset, u32 size);
extern void FUN_0205f23c(const void *src, u32 offset, u32 size);
extern void FUN_0205f29c(const void *src, u32 offset, u32 size);
extern void FUN_0205f2fc(const void *src, u32 offset, u32 size);
extern void FUN_0205f35c(const void *src, u32 offset, u32 size);
extern void FUN_0205f52c(void);
extern void FUN_0205f628(void);
extern void FUN_0205f6e8(void);
extern void FUN_0205f7a4(void);
extern void FUN_0205f980(void);
extern void FUN_0205fa6c(void);
extern void FUN_0205fc14(void);

/* ============================================================================
 * 6. MATH (CRC8 / CRC16 / CRC32): 0x0205fe18..0x0205fea4
 * ============================================================================ */

#define MATH_CRC32_INIT_VALUE           (~0u)
#define MATH_CRC_BYTE_MASK              0xffu
#define MATH_CRC_BYTE_SHIFT             8

#define MATH_CRC8Update                 FUN_0205fd1c
#define MATH_CRC16Update                FUN_0205fd98
#define MATH_CRC32Update                FUN_0205fe18
#define MATH_CalcCRC8                   FUN_0205fe54
#define MATH_CalcCRC16                  FUN_0205fe7c
#define MATH_CalcCRC32                  FUN_0205fea4

extern void FUN_0205fd1c(const void *table, u8 *crc_ctx, const void *data, u32 data_len);
extern void FUN_0205fd98(const void *table, u16 *crc_ctx, const void *data, u32 data_len);
extern void FUN_0205fe18(const u32 *table, u32 *crc_ctx, const u8 *data, u32 data_len);
extern u32  FUN_0205fe54(const void *table, const void *data, u32 data_len);
extern u32  FUN_0205fe7c(const void *table, const void *data, u32 data_len);
extern u32  FUN_0205fea4(const u32 *table, const u8 *data, u32 data_len);

/* ============================================================================
 * 7. MB (Multiboot / Download Play): 0x0205fed0..0x020640b4
 * ============================================================================ */

#define MB_COMM_PSTATE_WAIT_TO_SEND     7u

typedef struct MbParentWork {
    u8  _pad_00[0x14e4];                /* +0x0000..+0x14e3 */
    u32 parent_callback;                /* +0x14e4 (5348) */
    u32 comm_state[15];                 /* +0x14e8 (5352) */
} MbParentWork;

typedef struct MbCommSendWork {
    u8  _pad_00[0x1320];                /* +0x0000..+0x131f */
    s32 is_sending;                     /* +0x1320 */
} MbCommSendWork;

extern MbParentWork *DAT_021180ac;
extern MbCommSendWork *D_021180a0[];

#define g_MbParentWork                  DAT_021180ac
#define g_MbCommRoot                    D_021180a0

#define MB_CommSetParentStateCallback   FUN_0205fed0
#define MB_CommIsBootable               FUN_0205ff7c
#define MBi_IsValidAid                  FUN_02061278
#define MBi_SendMPData                  FUN_02061f90
#define MBi_CommChangeState             FUN_02063ed0
#define MB_CommStartSending             FUN_020640b4
#define MBi_SendMPFifo                  FUN_020643d4

extern void FUN_0205fed0(u32 callback);
extern s32  FUN_0205ff7c(u32 aid);
extern s32  FUN_02061278(u32 aid);
extern u32  FUN_02061f90(u32 length, u32 dest_bitmap, u32 src_addr);
extern s32  FUN_02063ed0(s32 child_aid);
extern s32  FUN_020640b4(s32 child_aid);
extern u32  FUN_020643d4(u32 src_addr, u32 length, u32 dest_bitmap);

/* ============================================================================
 * 8. MI (Memory Interface / DMA0 Guard): 0x02065178
 * ============================================================================ */

#define MI_DMA_ADDR_BANK_MASK           0xff000000u
#define MI_DMA_BANK_MMIO                0x04000000u
#define MI_DMA_BANK_GBA_ROM             0x08000000u
#define MI_DMA_SRC_INC                  0u
#define MI_DMA_SRC_DEC                  0x00800000u

#define MIi_CheckDma0SourceAddress      FUN_02065178
#define OSi_TerminateDma0Fault          FUN_02068728

extern void FUN_02065178(u32 channel, u32 src_addr, u32 count, u32 src_dir);

/* ============================================================================
 * 9. OS (Threads, Mutexes, System Init): 0x02066378..0x02067484
 * ============================================================================ */

#define OS_THREAD_STATE_READY           1u
#define OS_THREAD_STATE_TERMINATED      2u
#define OS_CPSR_IRQ_DISABLE_BIT         0x80u

typedef struct OSThread OSThread;
typedef struct OSMutex OSMutex;

typedef struct OSThreadQueue {
    OSThread *head;                     /* +0x00 */
    OSThread *tail;                     /* +0x04 */
} OSThreadQueue;

typedef struct OSMutex {
    OSThreadQueue queue;                /* +0x00..+0x07 */
    OSThread *thread;                   /* +0x08 */
    s32 count;                          /* +0x0c */
    OSMutex *link_next;                 /* +0x10 */
    OSMutex *link_prev;                 /* +0x14 */
} OSMutex;

typedef struct OSThread {
    u32 cpsr;                           /* +0x00 */
    s32 exit_arg;                       /* +0x04 */
    u8  _ctx_pad[0x5c];                 /* +0x08..+0x63 */
    u32 state;                          /* +0x64 */
    u32 _pad_68[4];                     /* +0x68..+0x74 */
    OSThreadQueue *queue;               /* +0x78 */
    OSThread *link_prev;                /* +0x7c */
    OSThread *link_next;                /* +0x80 */
    u32 _pad_84;                        /* +0x84 */
    OSMutex *mutex_head;                /* +0x88 */
    OSMutex *mutex_tail;                /* +0x8c */
    u32 _pad_90[3];                     /* +0x90..+0x98 */
    OSThreadQueue join_queue;           /* +0x9c..+0xa3 */
} OSThread;

typedef struct OSThreadSystem {
    u32 _pad_00[2];                     /* +0x00..+0x04 */
    OSThread **current_thread_ptr;      /* +0x08 */
    u32 _pad_0c[4];                     /* +0x0c..+0x18 */
    u32 idle_stack_top;                 /* +0x1c */
    u32 _pad_20[4];                     /* +0x20..+0x2c */
    u32 switch_callback;                /* +0x30 */
} OSThreadSystem;

extern OSThreadSystem DAT_0211817c;
extern OSThreadSystem D_0211817c;

#define g_OsThreadSys                   DAT_0211817c
#define g_OsThreadSysKill               D_0211817c

#define MI_Init                         FUN_02065a80
#define OSi_InitIrqQueue                FUN_02065c18
#define OS_SetIrqStackChecker           FUN_02065e8c
#define OS_InitLock                     FUN_02065ec0
#define OSi_PopThreadQueue              FUN_02066378
#define OSi_RemoveSpecifiedThreadFromQueue FUN_020663ac
#define OSi_RemoveMutexLinkFromQueue    FUN_02066400
#define OSi_RemoveThreadFromList        FUN_02066490
#define OSi_RescheduleThread            FUN_020664d8
#define OS_InitThread                   FUN_020665a0
#define OSi_KillThreadWithPriority      FUN_02066814
#define OSi_ExitThread_ArgSpecified     FUN_02066870
#define OSi_ExitThread_Destroy          FUN_020668a8
#define OS_WakeupThreadDirect           FUN_02066a94
#define OS_RescheduleThread             FUN_02066ae4
#define OS_SetSwitchThreadCallback      FUN_02066d30
#define OSi_UnlockAllMutex              FUN_0206727c
#define OSi_RemoveMutexFromQueue        FUN_02067350
#define OSi_InitPrevPanic               FUN_02067464
#define OS_Init                         FUN_02067484
#define OS_InitArena                    FUN_020674cc
#define OS_InitArenaEx                  FUN_020675d0
#define OS_InitException                FUN_02067acc
#define OS_InitVAlarm                   FUN_02068378
#define OS_InitReset                    FUN_0206846c
#define OSi_InitVramExclusive           FUN_0206859c
#define PXI_Init                        FUN_02068744
#define PM_Init                         FUN_0206b370

extern void FUN_02065a80(void);
extern void FUN_02065c18(void);
extern void FUN_02065e8c(void);
extern void FUN_02065ec0(void);
extern OSThread *FUN_02066378(OSThreadQueue *queue);
extern void FUN_020663ac(OSThreadQueue *queue, OSThread *thread);
extern OSMutex *FUN_02066400(OSMutex **mutex_list);
extern void FUN_02066490(OSThread *thread);
extern void FUN_020664d8(void);
extern void FUN_020665a0(void);
extern void FUN_02066814(OSThread *thread, s32 exit_arg);
extern void FUN_02066870(s32 exit_arg);
extern void FUN_020668a8(void);
extern void FUN_02066a94(OSThread *thread);
extern void FUN_02066ae4(void);
extern u32  FUN_02066d30(u32 callback);
extern void FUN_0206727c(OSThread *thread);
extern void FUN_02067350(OSThread *thread, OSMutex *mutex);
extern void FUN_02067464(void);
extern void FUN_02067484(void);
extern void FUN_020674cc(void);
extern void FUN_020675d0(void);
extern void FUN_02067acc(void);
extern void FUN_02068378(void);
extern void FUN_0206846c(void);
extern void FUN_0206859c(void);
extern void FUN_02068744(void);
extern void FUN_0206b370(void);

/* ============================================================================
 * 10. SND (Sound) & TP (Touch Panel): 0x020697a4..0x0206af44
 * ============================================================================ */

#define SND_COMMAND_SETUP_CHANNEL_PCM   14
#define SND_COMMAND_POOL_CAPACITY       0x100
#define SND_EMU_CMD_POLL_VALUE          16u
#define SND_WAVEARC_SLOT_BYTES          4u

#define SND_PCM_TIMER_SHIFT             16
#define SND_PCM_VOL_SHIFT               24
#define SND_PCM_VOLSHIFT_SHIFT          22
#define SND_PCM_LOOP_SHIFT              26
#define SND_PCM_FORMAT_SHIFT            24
#define SND_PCM_PAN_SHIFT               16

typedef struct SNDWaveArcTable {
    u32 _pad_00[15];                    /* +0x00..+0x38 */
    u32 wave_arcs[1];                   /* +0x3c */
} SNDWaveArcTable;

typedef struct TPData {
    u16 x;                              /* +0x00 */
    u16 y;                              /* +0x02 */
    u16 touch;                          /* +0x04 */
    u16 validity;                       /* +0x06 */
} TPData;

#define SND_SetupChannelPcm             FUN_020697a4
#define SND_PushCommand                 FUN_020698e8
#define SND_LockMutex                   FUN_02069964
#define SND_UnlockMutex                 FUN_02069978
#define SND_CountFreeCommand            FUN_02069ed4
#define SND_CountWaitingCommand         FUN_02069f10
#define SND_CountReservedCommand        FUN_02069f4c
#define SND_PxiRecvCallback             FUN_02069f68
#define SND_IsCommandReady              FUN_0206a05c
#define SND_AlarmDispatch               FUN_0206a11c
#define SND_AssignWaveArc               FUN_0206a6a8
#define TP_GetLatestRawPointInAuto      FUN_0206ae00
#define TP_GetLatestCalibratedPointInAuto FUN_0206af44
#define TP_GetCalibratedPoint           FUN_0206b15c

extern s32  FUN_020697a4(u32 channel_no, u32 format, u32 data_addr, u32 loop_mode, u32 loop_start, u32 data_len, u32 volume, u32 vol_shift, u32 timer, u32 pan);
extern s32  FUN_020698e8(s32 cmd_id, void *arg0, void *arg1, s32 arg2, s32 arg3);
extern void FUN_02069964(void);
extern void FUN_02069978(void);
extern s32  FUN_02069ed4(void);
extern s32  FUN_02069f10(void);
extern s32  FUN_02069f4c(void);
extern void FUN_02069f68(void *unused_tag, u32 alarm_msg);
extern u32  FUN_0206a05c(void);
extern void FUN_0206a11c(u32 alarm_msg);
extern void FUN_0206a6a8(SNDWaveArcTable *bank_data, u32 index, u32 wave_arc_addr);
extern void FUN_0206ae00(TPData *result);
extern void FUN_0206af44(TPData *result);
extern void FUN_0206b15c(TPData *disp_out, TPData *raw_in);

/* ============================================================================
 * 11. PM (Power Management): 0x0206b2ac..0x0206b968
 * ============================================================================ */

#define PXI_FIFO_TAG_PM                 8u
#define PM_RESULT_SUCCESS               0u
#define PM_RESULT_BUSY                  1u
#define PM_PXI_UTILITY_CMD_BASE         0x02006300u
#define PM_PXI_WRITE_REG_CMD_BASE       0x02006400u
#define PM_PXI_DATA_PACKET_BASE         0x01010000u
#define PM_PXI_BYTE_MASK                0xffu
#define PM_PXI_HALF_MASK                0xffffu
#define PM_PXI_HI_SHIFT                 16

typedef struct PmWork {
    u32 _pad_00[7];                     /* +0x00..+0x18 */
    u32 lock;                           /* +0x1c */
    u32 callback;                       /* +0x20 */
    u32 callback_arg;                   /* +0x24 */
} PmWork;

extern PmWork DAT_0211a180;
#define g_PmWork                        DAT_0211a180

#define PMi_TryLock                     FUN_0206b2ac
#define PMi_SendUtilityCommandAsync     FUN_0206b570
#define PMi_WriteRegisterAsync          FUN_0206b664
#define PMi_SendPxiData                 FUN_0206b968

extern u32  FUN_0206b2ac(void);
extern u32  FUN_0206b570(u32 util_cmd, u32 callback, u32 callback_arg);
extern u32  FUN_0206b664(u32 reg_addr, u32 reg_val, u32 callback, u32 callback_arg);
extern void FUN_0206b968(u32 pxi_word);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_NITRO_ARM_V4_H */
