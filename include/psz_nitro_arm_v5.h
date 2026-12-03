/* Clean-room structs, constants, hardware register helpers, and symbol bridges
 * for Phantasy Star Zero Batch 18A ARM-mode NitroSDK 4.2 subsystems
 * (0x02052d74..0x0206bbd4): WM (Wireless Manager), CARD, CTRDG, MATH (MD5/SHA1/HMAC),
 * FS (File System & Overlays), FX/GX/G2/G3, MB (Multiboot), MI (DMA/GXFIFO),
 * OS (IRQ/Lock/Thread/Message/Mutex/Arena/Heap/Tick/Alarm), PXI, RTC, SND, TP, and PM.
 */
#ifndef PSZ_NITRO_ARM_V5_H
#define PSZ_NITRO_ARM_V5_H

/* Override nitro_sdk.h's swapped MI_CpuFill16/MI_CpuFill32/MI_CpuFillFast prototypes
 * so calls use the true NitroSDK (data, dest, size) ABI without editing nitro_sdk.h. */
#define FUN_020654b4 _n5_swapped_FUN_020654b4
#define FUN_02065510 _n5_swapped_FUN_02065510
#define FUN_0206557c _n5_swapped_FUN_0206557c
#include <psz_core.h>
#undef FUN_020654b4
#undef FUN_02065510
#undef FUN_0206557c

#ifdef __cplusplus
extern "C" {
#endif

extern void FUN_020654b4(u32 data, void *dest, u32 size);
extern void FUN_02065510(u32 data, void *dest, u32 size);
extern void FUN_0206557c(u32 data, void *dest, u32 size);

/* ---- Volatile primitive typedefs (keeps .c bodies W7-free) ---- */
typedef volatile u8  N5Vu8;
typedef volatile u16 N5Vu16;
typedef volatile u32 N5Vu32;
typedef volatile s32 N5Vs32;

/* ---- Codegen-neutral helpers (keeps .c bodies E1/E2/E4/W7-free) ---- */
#define N5_U8(v)                        ((u8)(v))
#define N5_S16(v)                       ((s16)(v))
#define N5_U16(v)                       ((u16)(v))
#define N5_S32(v)                       ((s32)(v))
#define N5_U32(v)                       ((u32)(v))
#define N5_S64(v)                       ((s64)(v))
#define N5_PTR(addr)                    ((void *)(addr))
#define N5_CONST_PTR(addr)              ((const void *)(addr))
#define N5_BYTE_PTR(p)                  ((u8 *)(p))
#define N5_CONST_BYTE_PTR(p)            ((const u8 *)(p))
#define N5_U32_PTR(p)                   ((u32 *)(p))
#define N5_BOOL(expr)                   ((expr) ? 1 : 0)
#define N5_ALIGN32(n)                   (((n) + 31u) & ~31u)
#define N5_ALIGN4_DOWN(n)               ((n) & ~3u)
#define N5_PTR_ADD(base, off)           ((void *)((u8 *)(base) + (off)))
#define N5_PTR_SUB(base, off)           ((void *)((u8 *)(base) - (off)))
#define N5_ADDR_ADD(base, off)          ((void *)((u32)(base) + (u32)(off)))
#define N5_FN_PTR(fn)                   ((void *)(fn))

/* ---- Variadic argument helpers (NitroSDK ARM EABI stack layout) ---- */
typedef char *N5VaList;
#define N5_VA_START(parm)               ((N5VaList)(((u32)(&(parm)) & ~3u) + 4u))
#define N5_VA_ARG(ap, type)             (*(type *)(((ap) += sizeof(type)) - sizeof(type)))

/* ---- Shared Hardware MMIO & Boot-Area Registers ---- */
#define N5_REG_DISPCNT                  (*(N5Vu32 *)0x04000000u)
#define N5_REG_BG2CNT                   (*(N5Vu16 *)0x0400000cu)
#define N5_REG_DISP3DCNT                (*(N5Vu16 *)0x04000060u)
#define N5_REG_DMA_CNT(chan)            ((N5Vu32 *)(0x040000b0u + (((chan) * 3 + 2) << 2)))
#define N5_REG_DMA_CNT_STRIDE(chan)     (*(N5Vu32 *)(0x040000b8 + (chan) * 0xc))
#define N5_DMA_IS_BUSY(cnt_reg)         (*(cnt_reg) & MI_DMA_ENABLE_BIT)
#define N5_REG_DMA_FILL(chan)           (*(N5Vs32 *)(0x040000e0u + ((chan) << 2)))
#define N5_REG_DMA_FILL_ADDR(chan)      ((N5Vu32 *)(0x040000e0u + ((chan) << 2)))
#define N5_REG_DMA_FILL_U32(chan)       (0x040000e0u + ((chan) << 2))
#define N5_REG_TM0CNT_L                 (*(N5Vu16 *)0x04000100u)
#define N5_REG_TM0CNT_H                 (*(N5Vu16 *)0x04000102u)
#define N5_REG_TM1CNT_L                 (*(N5Vu16 *)0x04000104u)
#define N5_REG_TM1CNT_H                 (*(N5Vu16 *)0x04000106u)
#define N5_REG_EXMEMCNT                 (*(N5Vu16 *)0x04000204u)
#define N5_REG_VRAMCNT_A                (*(N5Vu8  *)0x04000240u)
#define N5_REG_VRAMCNT_B                (*(N5Vu8  *)0x04000241u)
#define N5_REG_VRAMCNT_C                (*(N5Vu8  *)0x04000242u)
#define N5_REG_VRAMCNT_D                (*(N5Vu8  *)0x04000243u)
#define N5_REG_VRAMCNT_E                (*(N5Vu8  *)0x04000244u)
#define N5_REG_VRAMCNT_F                (*(N5Vu8  *)0x04000245u)
#define N5_REG_VRAMCNT_G                (*(N5Vu8  *)0x04000246u)
#define N5_REG_VRAMCNT_H                (*(N5Vu8  *)0x04000248u)
#define N5_REG_VRAMCNT_I                (*(N5Vu8  *)0x04000249u)
#define N5_REG_POWCNT1                  (*(N5Vu16 *)0x04000304u)
#define N5_REG_GXFIFO_ADDR              0x04000400u
#define N5_REG_G3_MTX_MODE              (*(N5Vu32 *)0x04000440u)
#define N5_REG_G3_MTX_POP               (*(N5Vs32 *)0x04000448u)
#define N5_REG_G3_MTX_IDENTITY          (*(N5Vu32 *)0x04000454u)
#define N5_REG_GXSTAT                   (*(N5Vu32 *)0x04000600u)

#define N5_HW_ROM_HEADER_BUF            ((u32 *)0x027ffe00u)
#define N5_HW_BOOT_CHECK_INFO_FLAGS     (*(N5Vu16 *)0x027fffa8u)
#define N5_HW_LOCK_ID_FLAG_MAIN         (*(u32 *)0x027fffb0u)
#define N5_HW_LOCK_ID_FLAG_SUB          (*(u32 *)0x027fffb4u)
#define N5_HW_LOCK_WORD_AREA            ((void *)0x027fffc0u)
#define N5_HW_VBLANK_COUNT              (*(N5Vu32 *)0x027ffc3cu)
#define N5_HW_BOOT_TYPE                 (*(u16 *)0x027ffc40u)

/* ---- Common External SDK Bridges ---- */
#define SVC_WaitByLoop                  FUN_020004fa
#define MIi_UncompressBackward          FUN_02000970
#define udiv_mod_helper                 FUN_0200a5ac

#define MIi_DmaSetParams_src32          FUN_01ff8000
#define MIi_DmaSetParams_noInt_src32    FUN_01ff80b0
#define MIi_DmaSetParams_wait_src32     FUN_01ff80d4

#define MI_DmaCopy32                    FUN_02064dd8
#define MI_WaitDma                      FUN_02065010
#define MI_StopDma                      FUN_02065078
#define MIi_CheckDma0SourceAddress      FUN_02065178
#define OSi_SetDmaCallback              FUN_02065d44
#define OSi_SetTimerCallback            FUN_02065d8c
#define OS_EnableIrqMask                FUN_02065e00
#define OS_ResetRequestIrqMask          FUN_02065e60
#define OSi_LockByWord                  FUN_02065fd8
#define OSi_UnlockByWord                FUN_0206605c
#define OSi_PopThreadQueue              FUN_02066378
#define OSi_RemoveThreadFromQueue       FUN_020663ac
#define OSi_InsertThreadToList          FUN_02066430
#define OSi_RemoveThreadFromList        FUN_02066490
#define OS_RescheduleThread             FUN_020664d8
#define OS_CreateThread                 FUN_020666f8
#define OS_ExitThread                   FUN_020667f4
#define OSi_ExitThreadInternal          FUN_020668a8
#define OSi_CancelThreadAlarm           FUN_02066980
#define OS_SleepThread                  FUN_020669dc
#define OS_WakeupThreadDirect           FUN_02066a94
#define OS_CheckStackAndReschedule      FUN_02066ae4
#define OSi_SleepAlarmHandler           FUN_02066d10
#define OS_DisableScheduler             FUN_02066d68
#define OS_EnableScheduler              FUN_02066d9c
#define OS_GetConsoleType               FUN_02066ef4
#define OS_InitMutex                    FUN_02067184
#define OSi_UnlockAllMutex              FUN_0206727c
#define OSi_EnqueueMutex                FUN_0206732c
#define DC_InvalidateRange              FUN_020673d4
#define DC_StoreRange                   FUN_020673f0
#define OS_GetInitArenaLo               FUN_02067748
#define OS_SetArenaHi                   FUN_020677f0
#define OS_SetArenaLo                   FUN_02067804
#define OSi_ExtractCellFromList         FUN_02067834
#define OSi_SetTickCount                FUN_02067ce0
#define OSi_TickCountIntr               FUN_02067da4
#define OS_GetTick                      FUN_02067e0c
#define OS_CreateAlarm                  FUN_02067fd8
#define OS_SetAlarm                     FUN_02068114
#define OSi_AlarmHandler                FUN_02068278
#define OS_Terminate                    FUN_02068728
#define PXI_Init                        FUN_02068744
#define PXI_SetFifoRecvCallback         FUN_02068850
#define PXI_IsCallbackReady             FUN_0206889c

extern void FUN_020004fa(u32 count);
extern void FUN_02000970(u32 end_addr);
extern s32  FUN_0200a5ac(s32 numer, s32 denom);
extern void FUN_01ff8000(s32 chan, const void *src, void *dst, u32 ctrl);
extern void FUN_01ff80b0(s32 chan, u32 src, u32 dst, u32 ctrl);
extern void FUN_01ff80d4(s32 chan, N5Vu32 *src, s32 dst, u32 ctrl);
extern void FUN_02064dd8(u32 dma_no, const void *src, void *dest, u32 size);
extern void FUN_02065010(s32 dma_no);
extern void FUN_02065078(s32 dma_no);
extern void FUN_02065178(s32 dma_no, const void *src, u32 size, s32 dir);
extern void FUN_02065d44(s32 dma_no, void *callback, void *arg);
extern void FUN_02065d8c(s32 timer_no, void (*callback)(void), u32 arg);
extern void FUN_02065e00(u32 intr_mask);
extern void FUN_02065e60(u32 intr_mask);
extern void FUN_02065fd8(s32 lock_id, volatile void *lock_word, void *ctrl);
extern void FUN_0206605c(s32 lock_id, volatile void *lock_word, void *ctrl);
extern void *FUN_02066378(void *queue);
extern void FUN_020663ac(void *queue, void *thread);
extern void FUN_02066430(void *thread);
extern void FUN_02066490(void *thread);
extern void FUN_020664d8(void);
extern void FUN_020666f8(void *thread, void (*func)(void *), void *arg, void *stack_top, u32 stack_size, u32 prio);
extern void FUN_020667f4(void);
extern void FUN_020668a8(void);
extern void FUN_02066980(void *thread);
extern void FUN_020669dc(void *queue);
extern void FUN_02066a94(void *thread);
extern void FUN_02066ae4(void);
extern void FUN_02066d10(void *arg);
extern void FUN_02066d68(void);
extern void FUN_02066d9c(void);
extern u32  FUN_02066ef4(s32 param);
extern void FUN_02067184(void *mutex);
extern void FUN_0206727c(void *thread);
extern void FUN_0206732c(void *thread, void *mutex);
extern void FUN_020673d4(void *start_addr, u32 nbytes);
extern void FUN_020673f0(const void *start_addr, u32 nbytes);
extern u32  FUN_02067748(s32 arena_id);
extern void FUN_020677f0(s32 arena_id, u32 addr);
extern void FUN_02067804(s32 arena_id, u32 addr);
extern void *FUN_02067834(void *list, void *cell);
extern void FUN_02067ce0(s32 tick);
extern void FUN_02067da4(void);
extern s64  FUN_02067e0c(void);
extern void FUN_02067fd8(void *alarm);
extern void FUN_02068114(void *alarm, u64 tick, void (*handler)(void *), void *arg);
extern void FUN_02068278(void);
extern void FUN_02068728(void);
extern void FUN_02068744(void);
extern void FUN_02068850(s32 fifotag, void *callback);
extern s32  FUN_0206889c(s32 fifotag, s32 proc);

/* ============================================================================
 * 1. WM (Wireless Manager): 0x02052d74..0x020557f8
 * ============================================================================ */

#define WM_PXI_TAG                      10
#define WM_CMD_BUF_BYTES                256
#define WM_MSG_BLOCK                    1

#define WM_ERRCODE_SUCCESS              0
#define WM_ERRCODE_OPERATING            2
#define WM_ERRCODE_ILLEGAL_STATE        3
#define WM_ERRCODE_INVALID_PARAM        6
#define WM_ERRCODE_NO_CHILD             7
#define WM_ERRCODE_FIFO_ERROR           8

#define WM_STATE_READY                  0
#define WM_STATE_STOP                   1
#define WM_STATE_IDLE                   2
#define WM_STATE_PARENT                 7
#define WM_STATE_CHILD                  8
#define WM_STATE_MP_PARENT              9
#define WM_STATE_MP_CHILD               10
#define WM_STATE_DCF_CHILD              11

#define WM_APIID_SET_P_PARAM            7
#define WM_APIID_START_CONNECT          12
#define WM_APIID_DISCONNECT             13
#define WM_APIID_SET_MP_DATA            15
#define WM_APIID_START_DCF              17
#define WM_APIID_SET_DCF_DATA           18
#define WM_APIID_END_DCF                19
#define WM_APIID_SET_GAMEINFO           24
#define WM_APIID_SET_LIFETIME           30
#define WM_APIID_SET_WEPKEY_EX          39

#define WM_MP_MAX_DATA_SIZE             0x200u
#define WM_MP_RECV_HDR_OVERHEAD         0x0cu
#define WM_MP_PARENT_RECV_PAD           0x29u
#define WM_MP_CHILD_RECV_PAD            0x51u
#define WM_DCF_MIN_BUF_SIZE             0x10u
#define WM_DCF_MAX_DATA_SIZE            0x5e4u
#define WM_MAC_ADDR_BYTES               6u
#define WM_WEP_MAX_MODE                 3u
#define WM_WEP_KEY_BYTES                0x50u
#define WM_GAMEINFO_MAX_BYTES           0x70u
#define WM_AID_MIN                      1u
#define WM_AID_MAX                      15u
#define WM_SSID_BYTES                   0x18u
#define WM_PARENT_PARAM_BYTES           0x40u
#define WM_PARENT_MAX_DATA_BYTES        0x200
#define WM_PARENT_BEACON_OVERHEAD       0x2a
#define WM_PARENT_CHILD_OVERHEAD        6
#define WM_MP_START_FLAGS_EX            0x1e03u
#define WM_MP_START_FLAGS_DEFAULT       3u
#define WM_MP_START_FLAG_CONT_SEND      4u

#define WM_PORT_STATE_PORT_SEND         7
#define WM_PORT_STATE_DISCONNECTED      9
#define WM_PORT_STATE_PORT_RECV         21
#define WM_PORT_STATE_CONNECTED         25
#define WM_PORT_STATE_DISCONNECTED_SELF 26
#define WM_DS_STATE_ERROR               5

typedef struct WMStatus {
    u16 state;                          /* +0x00 */
    u16 _pad_02[5];                     /* +0x02..+0x0b */
    s32 mp_flag;                        /* +0x0c */
    s32 dcf_flag;                       /* +0x10 */
    u8  _pad_14[0x28];                  /* +0x14..+0x3b */
    u16 mp_max_send_size;               /* +0x3c */
    u16 mp_max_recv_size;               /* +0x3e */
    u8  _pad_40[0x3c];                  /* +0x40..+0x7b */
    void *mp_send_buf;                  /* +0x7c */
    u8  _pad_80[0x06];                  /* +0x80..+0x85 */
    u16 mp_send_buf_size;               /* +0x86 */
    u8  _pad_88[0x34];                  /* +0x88..+0xbb */
    u16 aid;                            /* +0xbc */
    u8  _pad_be[0x3a];                  /* +0xbe..+0xf7 */
    u16 mp_max_entry;                   /* +0xf8 */
    u8  _pad_fa[0x88];                  /* +0xfa..+0x181 */
    u16 mp_child_bitmap;                /* +0x182 */
    u8  _pad_184[0x04];                 /* +0x184..+0x187 */
    u16 mp_role_aid;                    /* +0x188 */
} WMStatus;

typedef struct WMArm9Work {
    u32 _pad_00;                        /* +0x00 */
    WMStatus *status;                   /* +0x04 */
    u8  _pad_08[0x144];                 /* +0x08..+0x14b */
    s32 connected_aid_bitmap;           /* +0x14c */
    u16 mp_ready_bitmap;                /* +0x150 */
} WMArm9Work;

typedef struct WMGlobalWork {
    u16 initialized;                    /* +0x00 */
    u16 _pad_02;                        /* +0x02 */
    WMArm9Work *arm9_work;              /* +0x04 */
} WMGlobalWork;

typedef struct WMCommandPacket {
    u16 api_id;                         /* +0x00 */
    u16 _pad_02;                        /* +0x02 */
    u32 args[63];                       /* +0x04..+0xff */
} WMCommandPacket;

typedef struct WMMpRecvHeader {
    u16 bitmap;                         /* +0x00 */
    u16 err_bitmap;                     /* +0x02 */
    N5Vu16 count;                       /* +0x04 */
    u16 length;                         /* +0x06 */
    u16 tx_count;                       /* +0x08 */
    u16 data[1];                        /* +0x0a: first child entry */
} WMMpRecvHeader;

typedef struct WMParentParam {
    void *user_game_info;               /* +0x00 */
    u16 user_game_info_length;          /* +0x04 */
    u8  _pad_06[0x0e];                  /* +0x06..+0x13 */
    u16 cs_flag;                        /* +0x14 */
    u8  _pad_16[0x1e];                  /* +0x16..+0x33 */
    u16 parent_max_size;                /* +0x34 */
    u16 child_max_size;                 /* +0x36 */
} WMParentParam;

typedef struct WMConnectCmd {
    u16 api_id;                         /* +0x00 */
    u16 _pad_02;                        /* +0x02 */
    u16 *bss_desc;                      /* +0x04 */
    u8  ssid[WM_SSID_BYTES];            /* +0x08..+0x1f */
    s32 power_save;                     /* +0x20 */
    u16 _pad_24;                        /* +0x24 */
    u16 auth_mode;                      /* +0x26 */
} WMConnectCmd;

typedef struct WMMpStartParam {
    u32 mask;                           /* +0x00 */
    u16 min_poll_bmp_mode;              /* +0x04 */
    u16 single_packet_mode;             /* +0x06 */
    u16 ignore_fatal_error_mode;        /* +0x08 */
    u16 max_frequency;                  /* +0x0a */
    u8  default_retry_count;            /* +0x0c */
    u8  min_poll_bmp_mode_flag;         /* +0x0d */
    u8  ignore_size_precheck;           /* +0x0e */
    u8  _pad_0f;                        /* +0x0f */
} WMMpStartParam;

typedef struct WMDataSharingSlot {
    u16 aid_bitmap;                     /* +0x00 */
    u8  _pad_02[0x1fe];                 /* +0x02..+0x1ff */
} WMDataSharingSlot;                    /* 512 bytes */

typedef struct WMDataSharingInfo {
    WMDataSharingSlot ds[4];            /* +0x000..+0x7ff (2048 bytes) */
    u8  _pad_800[8];                    /* +0x800..+0x807 */
    u16 write_index;                    /* +0x808 (2056) */
    u8  _pad_80a[14];                   /* +0x80a..+0x817 */
    u16 double_mode;                    /* +0x818 (2072) */
    u16 _pad_81a;                       /* +0x81a */
    u16 state;                          /* +0x81c (2076) */
} WMDataSharingInfo;

typedef struct WMPortRecvCallback {
    u16 api_id;                         /* +0x00 */
    u16 errcode;                        /* +0x02 */
    u16 state;                          /* +0x04 */
    u16 port;                           /* +0x06 */
    u32 _pad_08;                        /* +0x08 */
    void *data;                         /* +0x0c */
    u16 length;                         /* +0x10 */
    u16 aid;                            /* +0x12 */
    u32 _pad_14[2];                     /* +0x14..+0x1b */
    WMDataSharingInfo *ds_info;         /* +0x1c (28) */
} WMPortRecvCallback;

#define WM_MP_RECV_NEXT_ENTRY(cur, stride) \
    ((u16 *)((s32)(stride) + (s32)(cur)))

#define WM_OTHER_ELEMENTS_MAX           16
#define WM_BSS_DESC_FIXED_BYTES         0x40u

typedef struct WMOtherElement {
    u8 id;                              /* +0x00 */
    u8 length;                          /* +0x01 */
    const u8 *body;                     /* +0x04 */
} WMOtherElement;

typedef struct WMOtherElements {
    u8 count;                           /* +0x00 */
    WMOtherElement element[WM_OTHER_ELEMENTS_MAX]; /* +0x04 */
} WMOtherElements;

typedef struct WMBssDescHdr {
    u16 length;                         /* +0x00 (in halfwords) */
    u8  _pad_02[0x3a];                  /* +0x02..+0x3b */
    u16 game_info_length;               /* +0x3c */
    u16 other_element_count;            /* +0x3e */
} WMBssDescHdr;

#define WM_BSS_DESC_TAIL(desc)          ((const u8 *)((desc) + 1))

extern WMGlobalWork DAT_02110b00;
extern u8 DAT_02110b08[];
extern u8 DAT_021115a0[];

#define g_WmGlobal                      DAT_02110b00
#define g_WmCmdQueue                    DAT_02110b08
#define g_WmUserGameInfoBuf             DAT_021115a0

#define WM_Finish                       FUN_02052d74
#define WMi_SetCallbackTable            FUN_02052de4
#define WMi_GetSystemCommandBuf         FUN_02052dfc
#define WMi_SendCommand                 FUN_02052e54
#define WMi_SendCommandDirect           FUN_02052f00
#define WM_GetSystemWork                FUN_02052f70
#define WMi_CheckInitialized            FUN_02052f80
#define WMi_CheckIdle                   FUN_02052f9c
#define WMi_CheckStateEx                FUN_02052fe4
#define WMi_EndInternal                 FUN_02053424
#define WM_GetMPSendBufferSize          FUN_0205362c
#define WM_GetMPReceiveBufferSize       FUN_02053698
#define WM_ReadMPData                   FUN_0205375c
#define WM_GetAID                       FUN_02053860
#define WM_GetOtherElements             FUN_02053a14
#define WM_SetParentParameter           FUN_02053dfc
#define WMi_AdjustParentParam           FUN_02053ed8
#define WM_StartConnectEx               FUN_02054250
#define WM_Disconnect                   FUN_0205431c
#define WMi_StartMP                     FUN_02054404
#define WM_StartMPEx                    FUN_02054574
#define WM_StartMP                      FUN_02054618
#define WM_SetMPDataToPortEx            FUN_02054680
#define WM_StartDCF                     FUN_02054820
#define WM_SetDCFData                   FUN_020548c0
#define WM_EndDCF                       FUN_0205498c
#define WMi_DataSharingReceiveCallback  FUN_020550b4
#define WMi_DataSharingReceiveData      FUN_020552d4
#define WMi_DataSharingAdvance          FUN_020553a0
#define WM_SetWEPKeyEx                  FUN_02055614
#define WM_SetGameInfo                  FUN_02055690
#define WM_SetLifeTime                  FUN_020557f8

extern s32  FUN_02052d74(void);
extern void FUN_02052de4(s32 api_id, void *callback);
extern void *FUN_02052dfc(void);
extern s32  FUN_02052e54(u16 api_id, u16 param_num, ...);
extern s32  FUN_02052f00(void *cmd_data, u32 cmd_size);
extern WMArm9Work *FUN_02052f70(void);
extern s32  FUN_02052f80(void);
extern s32  FUN_02052f9c(void);
extern s32  FUN_02052fe4(u32 state_count, ...);
extern void FUN_02053424(void);
extern u32  FUN_0205362c(void);
extern s32  FUN_02053698(void);
extern void *FUN_0205375c(WMMpRecvHeader *header, u32 aid);
extern u16  FUN_02053860(void);
extern WMOtherElements FUN_02053a14(const WMBssDescHdr *bss_desc);
extern s32  FUN_02053dfc(void *callback, WMParentParam *parent_param);
extern void FUN_02053ed8(WMParentParam *param);
extern s32  FUN_02054250(void *callback, u16 *bss_desc, const void *ssid, s32 power_save, u16 auth_mode);
extern s32  FUN_0205431c(void *callback, u32 aid);
extern s32  FUN_02054404(void *callback, void *recv_buf, u32 recv_size, void *send_buf, u16 send_size, WMMpStartParam *param);
extern s32  FUN_02054574(void *callback, void *recv_buf, u32 recv_size, void *send_buf, u16 send_size, u16 mp_freq, u16 default_retry, s32 min_poll, s32 single_pkt, s32 cont_send, s32 ignore_size);
extern s32  FUN_02054618(void *callback, void *recv_buf, u32 recv_size, void *send_buf, u16 send_size, u16 mp_freq);
extern s32  FUN_02054680(void *callback, void *arg, void *send_data, u32 send_size, u16 dest_bitmap, u16 port, u16 prio);
extern s32  FUN_02054820(void *callback, void *recv_buf, u32 recv_size);
extern s32  FUN_020548c0(void *callback, const void *mac_addr, void *send_data, u32 send_size);
extern s32  FUN_0205498c(void *callback);
extern void FUN_020550b4(WMPortRecvCallback *event);
extern void FUN_020552d4(WMDataSharingInfo *ds_info, u16 aid, void *data);
extern void FUN_020553a0(WMDataSharingInfo *ds_info, s32 flag);
extern s32  FUN_02055614(void *callback, u32 wep_mode, u32 wep_key_id, void *wep_key);
extern s32  FUN_02055690(void *callback, const void *user_game_info, u32 length, u32 ggid, u16 tgid, u8 attr);
extern s32  FUN_020557f8(void *callback, u16 table_num, u16 cam_life, u16 frame_life, u16 mp_life);

/* ============================================================================
 * 2. CARD (Game Card / Cache / Pullout): 0x020558f8..0x02056d6c
 * ============================================================================ */

#define CARD_LOCK_OWNER_NONE            (-3)
#define CARD_ROM_PAGE_SIZE              0x200u
#define CARD_ROM_PAGE_MASK              (~0x1ffu)
#define CARD_PULLOUT_POWER_DELAY_CYCLES 0x000a3a47u
#define CARD_BOOT_FLAG_CLONEBOOT_BIT    0x8000

typedef struct CardCommonState {
    s32 *cmd_result_ptr;                /* +0x00 */
    s32 _unk_04;                        /* +0x04 */
    s32 lock_owner;                     /* +0x08 */
    s32 lock_ref;                       /* +0x0c */
    s32 lock_queue[2];                  /* +0x10..+0x17 */
    s32 lock_target;                    /* +0x18 */
    u32 src_offset;                     /* +0x1c */
    u32 dst_addr;                       /* +0x20 */
    u32 remaining_len;                  /* +0x24 */
} CardCommonState;

typedef struct CardRomCacheReq {
    s32 _unk_00;                        /* +0x00 */
    s32 _unk_04;                        /* +0x04 */
    u32 page_offset;                    /* +0x08 */
    u8  _pad_0c[0x14];                  /* +0x0c..+0x1f */
    u8  page_buf[1];                    /* +0x20 */
} CardRomCacheReq;

extern CardCommonState DAT_021116a0;
#define g_CardCommon                    DAT_021116a0
#define N5_CARD_COMMON_PTR              ((CardCommonState *)((u32)&DAT_021116a0 + 0u))

#define CARDi_LockResource              FUN_020558f8
#define CARDi_UnlockResource            FUN_0205597c
#define CARD_LockRom                    FUN_02055c08
#define CARD_UnlockRom                  FUN_02055c24
#define CARDi_ReadFromCache             FUN_02056410
#define CARD_TerminateForPulledOut      FUN_02056d6c
#define CARDi_SendPxiPullout            FUN_02056e58

extern void FUN_020558f8(s32 owner_id, s32 target);
extern void FUN_0205597c(s32 owner_id, s32 target);
extern void FUN_02055c08(u16 lock_id);
extern void FUN_02055c24(u16 lock_id);
extern s32  FUN_02056410(CardRomCacheReq *cache_req);
extern void FUN_02056d6c(void);
extern void FUN_02056e58(s32 cmd, s32 arg);

/* ============================================================================
 * 3. CTRDG (Game Pak / Cartridge Task Thread): 0x020572d4..0x020576cc
 * ============================================================================ */

#define CTRDG_PXI_TAG_COMMON            0x0d
#define CTRDG_PXI_TAG_PULLED_OUT        0x11
#define CTRDG_TASK_STACK_BYTES          0x400u
#define CTRDG_TASK_THREAD_PRIO          0x14u

typedef struct CTRDGCommonState {
    s32 _unk_00;                        /* +0x00 */
    s32 _unk_04;                        /* +0x04 */
    s32 initialized;                    /* +0x08 */
    s32 pullout_flag;                   /* +0x0c */
    s32 _unk_10;                        /* +0x10 */
    s32 _unk_14;                        /* +0x14 */
    s32 pullout_callback;               /* +0x18 */
} CTRDGCommonState;

typedef struct CTRDGTaskInfo {
    s32  (*task_func)(struct CTRDGTaskInfo *); /* +0x00 */
    void (*callback)(struct CTRDGTaskInfo *);  /* +0x04 */
    s32  result;                        /* +0x08 */
    s32  _user_data[6];                 /* +0x0c..+0x23 */
} CTRDGTaskInfo;

typedef struct CTRDGTaskWork {
    u8  thread_storage[0xc0];           /* +0x00..+0xbf */
    CTRDGTaskInfo * volatile current_task; /* +0xc0 */
    u8  end_task[0x24];                 /* +0xc4 */
} CTRDGTaskWork;

typedef struct CTRDGTaskGlobal {
    CTRDGTaskWork *work;                /* +0x00 (0x021120e8) */
    u8  _pad_04[0x22];                  /* +0x04..+0x25 */
    u8  busy;                           /* +0x26 (0x0211210e) */
} CTRDGTaskGlobal;

extern CTRDGCommonState DAT_02111f20;
extern CTRDGTaskWork DAT_02112000;
extern s32 DAT_021120e8[];
extern s32 DAT_021120ec;

#define g_CtrdgCommon                   DAT_02111f20
#define g_CtrdgTaskWork                 DAT_02112000
#define g_CtrdgTaskWorkPtr              (*(CTRDGTaskWork **)&DAT_021120e8[0])
#define N5_CTRDG_TASK_BUSY              (*((u8 *)DAT_021120e8 + 0x26))
#define g_CtrdgEndTaskInfo              DAT_021120ec

#define CTRDGi_InitCommon               FUN_02056fbc
#define CTRDG_Enable                    FUN_0205728c
#define CTRDG_Init                      FUN_020572d4
#define CTRDGi_CallbackForInitModule    FUN_0205757c
#define CTRDGi_CallbackForCommon        FUN_020575a8
#define CTRDGi_CallbackForPulledOut     FUN_02057618
#define CTRDGi_InitTaskThread           FUN_0205762c
#define CTRDGi_InitTaskInfo             FUN_020576b8
#define CTRDGi_TaskThread               FUN_020576cc

extern void FUN_02056fbc(void);
extern void FUN_0205728c(s32 enable);
extern void FUN_020572d4(void);
extern void FUN_02057388(void);
extern void FUN_0205757c(void);
extern void FUN_020575a8(void);
extern void FUN_02057618(void);
extern void FUN_0205762c(CTRDGTaskWork *work);
extern void FUN_020576b8(void *task_info);
extern void FUN_020576cc(CTRDGTaskWork *work);

/* ============================================================================
 * 4. MATH / DGT (MD5, SHA-1, HMAC-SHA1): 0x020577fc..0x020580d0
 * ============================================================================ */

#define MATH_MD5_BLOCK_SIZE             0x40u
#define MATH_MD5_BLOCK_MASK             0x3fu
#define MATH_MD5_DIGEST_SIZE            0x10u
#define MATH_MD5_CTX_SIZE               0x58u
#define MATH_MD5_PAD_LEN_OFF            0x38u
#define MATH_MD5_LEN_TAIL_BYTES         8u

#define MATH_SHA1_DIGEST_SIZE           0x14
#define MATH_SHA1_BLOCK_SIZE            0x40
#define MATH_SHA1_CTX_BYTES             0x68
#define MATH_SHA1_PAD_BYTE              0x80u
#define MATH_SHA1_PAD_THRESHOLD         56

typedef struct MATHMD5Context {
    u32 state[4];                       /* +0x00..+0x0f */
    u64 count;                          /* +0x10..+0x17 */
    u8  buf[MATH_MD5_BLOCK_SIZE];       /* +0x18..+0x57 */
} MATHMD5Context;

typedef struct MATHSHA1ContextFull {
    u32 h[5];                           /* +0x00..+0x13 */
    u32 len_lo;                         /* +0x14 */
    u32 len_hi;                         /* +0x18 */
    u32 block_bytes;                    /* +0x1c */
    u32 block[16];                      /* +0x20..+0x5f */
    u32 _pad_60[2];                     /* +0x60..+0x67 */
} MATHSHA1ContextFull;

typedef struct MATHHmacDesc {
    s32 digest_size;                    /* +0x00 */
    s32 block_size;                     /* +0x04 */
    void *hash_ctx;                     /* +0x08 */
    void *digest_buf;                   /* +0x0c */
    void *init_fn;                      /* +0x10 */
    void *update_fn;                    /* +0x14 */
    void *get_hash_fn;                  /* +0x18 */
} MATHHmacDesc;

#define N5_MD5_BUF_U32(ctx, byte_off)   (*(u32 *)((ctx)->buf + (byte_off)))
#define N5_SHA1_VIEW(ctx)               ((MATHSHA1ContextFull *)(ctx))
#define N5_SHA1_WORDS(ctx)              ((u32 *)(ctx))
#define N5_SHA1_EMIT_BE32(out, idx, val) \
    do { \
        (out)[4 * (idx)]     = (u8)((val) >> 24); \
        (out)[4 * (idx) + 1] = (u8)((val) >> 16); \
        (out)[4 * (idx) + 2] = (u8)((val) >> 8);  \
        (out)[4 * (idx) + 3] = (u8)(val);         \
    } while (0)

extern const u8 DAT_020f93f0[];
extern void (*DAT_020f95b8)(void *, void *, u32);

#define g_MathMd5PadByte                DAT_020f93f0
#define g_MathSha1ProcessBlock          DAT_020f95b8

#define MATH_MD5Update                  FUN_020577fc
#define MATH_MD5GetHash                 FUN_020578c4
#define MATHi_MD5Transform              FUN_0205797c
#define MATH_CalcHMACSHA1               FUN_020580d0
#define MATHi_CalcHMAC                  FUN_02058164

extern void FUN_020577fc(MATHMD5Context *ctx, const u8 *input, u32 length);
extern void FUN_020578c4(void *digest, MATHMD5Context *ctx);
extern void FUN_0205797c(MATHMD5Context *ctx);
extern s32  FUN_020580d0(void *digest, const void *data, u32 data_len, const void *key, u32 key_len);
extern s32  FUN_02058164(void *digest, const void *data, u32 data_len, const void *key, u32 key_len, MATHHmacDesc *desc);

/* ============================================================================
 * 5. FS (File System & Overlays): 0x020587ec..0x0205a840
 * ============================================================================ */

#define FS_RESULT_SUCCESS               0
#define FS_RESULT_FAILURE               1
#define FS_RESULT_UNSUPPORTED           4
#define FS_RESULT_PROC_ASYNC            6
#define FS_RESULT_PROC_UNKNOWN          8

#define FS_COMMAND_WRITEFILE            1
#define FS_COMMAND_OPENFILEDIRECT       7
#define FS_COMMAND_ACTIVATE             9
#define FS_COMMAND_IDLE                 10

#define FS_ARCHIVE_FLAG_REGISTER        0x001u
#define FS_ARCHIVE_FLAG_LOADED          0x002u
#define FS_ARCHIVE_FLAG_TABLE_LOAD      0x004u
#define FS_ARCHIVE_FLAG_IS_ASYNC        0x100u
#define FS_ARCHIVE_FLAG_IS_SYNC         0x200u

#define FS_FILE_STATUS_SYNC             0x04u
#define FS_FILE_STATUS_ASYNC            0x08u
#define FS_FILE_STATUS_OPERATING        0x40u

#define FS_DIR_ID_MASK                  0x0fffu
#define FS_OVERLAY_HDR_BYTES            0x20
#define FS_OVERLAY_BOOT_CLONEBOOT       2u
#define FS_OVERLAY_FLAG_COMPRESSED      1u
#define FS_OVERLAY_FLAG_AUTHENTICATED   2u

typedef struct FSArchive {
    u32 name_packed;                    /* +0x00 */
    struct FSArchive *next;             /* +0x04 */
    struct FSArchive *prev;             /* +0x08 */
    u8  sync_queue[0x08];               /* +0x0c..+0x13 */
    u8  stat_queue[0x08];               /* +0x14..+0x1b */
    N5Vu32 flag;                        /* +0x1c */
    s32 _unk_20;                        /* +0x20 */
    struct FSFileRec *current_file;     /* +0x24 */
    u32 base;                           /* +0x28 */
    u32 fat;                            /* +0x2c */
    u32 fat_size;                       /* +0x30 */
    u32 fnt;                            /* +0x34 */
    u32 fnt_size;                       /* +0x38 */
    u32 fat_bak;                        /* +0x3c */
    u32 fnt_bak;                        /* +0x40 */
    void *load_mem;                     /* +0x44 */
    s32 (*read_func)(struct FSArchive *, void *, u32, u32);  /* +0x48 */
    s32 (*write_func)(struct FSArchive *, const void *, u32, u32); /* +0x4c */
    s32 (*table_func)(struct FSArchive *, void *, u32, u32); /* +0x50 */
} FSArchive;

typedef struct FSArchiveReadPos {
    FSArchive *arc;                     /* +0x00 */
    u32 pos;                            /* +0x04 */
} FSArchiveReadPos;

typedef struct FSDirPos {
    FSArchive *arc;                     /* +0x00 */
    u16 own_id;                         /* +0x04 */
    u16 index;                          /* +0x06 */
    u32 pos;                            /* +0x08 */
} FSDirPos;

typedef struct FSFileId {
    FSArchive *arc;                     /* +0x00 */
    u32 file_id;                        /* +0x04 */
} FSFileId;

typedef struct FSFileRec {
    struct FSFileRec *link_prev;        /* +0x00 */
    struct FSFileRec *link_next;        /* +0x04 */
    FSArchive *arc;                     /* +0x08 */
    N5Vu32 stat;                        /* +0x0c */
    s32 command;                        /* +0x10 */
    s32 error;                          /* +0x14 */
    u8  wait_queue[0x08];               /* +0x18..+0x1f */
    union {
        struct {
            u32 _unk_20;                /* +0x20 */
            u32 top;                    /* +0x24 */
            u32 bottom;                 /* +0x28 */
            u32 pos;                    /* +0x2c */
        } file;
        struct {
            FSDirPos pos;               /* +0x20..+0x2b */
            u32 parent;                 /* +0x2c */
        } dir;
    } prop;
    union {
        struct {
            u32 top;                    /* +0x30 */
            u32 bottom;                 /* +0x34 */
            u32 index;                  /* +0x38 */
        } open_direct;
        struct {
            FSDirPos pos;               /* +0x30..+0x3b */
        } seek_dir;
    } arg;
    u32 _pad_3c[3];                     /* +0x3c..+0x47 */
} FSFileRec;                            /* 0x48 (72) bytes */

typedef struct FSFntDirEntry {
    u32 subtable_offset;                /* +0x00 */
    u16 first_file_id;                  /* +0x04 */
    u16 parent_or_count;                /* +0x06 */
} FSFntDirEntry;

typedef struct FSFatEntry {
    u32 top;                            /* +0x00 */
    u32 bottom;                         /* +0x04 */
} FSFatEntry;

typedef struct FSArchiveList {
    FSArchive *head;                    /* +0x00 */
    FSArchive *current_dir_arc;         /* +0x04 */
    u16 current_dir_id;                 /* +0x08 */
    u16 current_dir_index;              /* +0x0a */
    u32 current_dir_pos;                /* +0x0c */
} FSArchiveList;

typedef void (*FSStaticInitFn)(void);

typedef struct FSOverlayInfoFull {
    u32 id;                             /* +0x00 */
    u32 ram_address;                    /* +0x04 */
    u32 ram_size;                       /* +0x08 */
    u32 bss_size;                       /* +0x0c */
    FSStaticInitFn *sinit_init;         /* +0x10 */
    FSStaticInitFn *sinit_init_end;     /* +0x14 */
    u32 file_id;                        /* +0x18 */
    u32 compressed_and_flag;            /* +0x1c */
    u32 target;                         /* +0x20 */
    u32 file_pos;                       /* +0x24 */
    u32 file_len;                       /* +0x28 */
} FSOverlayInfoFull;

typedef struct FSDigestKey {
    const void *key_ptr;                /* +0x00 */
    u32 key_len;                        /* +0x04 */
} FSDigestKey;

typedef struct FSDigestEntry {
    u32 words[5];                       /* 20-byte SHA-1 digest */
} FSDigestEntry;

#define N5_OV_INFO(ov)                  ((FSOverlayInfoFull *)(ov))
#define N5_FS_FILE_REC(f)               ((FSFileRec *)(f))
#define N5_FS_DIGEST_COUNT              ((u32)(END_02101874 - DAT_02101874))
#define N5_FS_U32_AT(base, off)         (*(const u32 *)((base) + (off)))

extern FSArchiveList DAT_02112510;
extern u32 DAT_02112524;
extern FSDigestKey DAT_020f96d8;
extern FSDigestEntry DAT_02101874[];
extern FSDigestEntry END_02101874[];

#define g_FsArchiveList                 DAT_02112510
#define g_FsRomLockId                   DAT_02112524
#define g_FsOverlayDigestKey            DAT_020f96d8
#define g_FsOverlayDigestTable          DAT_02101874
#define g_CtrdgTaskStackTop             ((void *)&DAT_02112510)

#define FSi_NotifyCommandDone           FUN_020585b0
#define FSi_ExecuteCommand              FUN_0205860c
#define FSi_ReadFromArchive             FUN_020587ec
#define FSi_SeekDirCommand              FUN_02058938
#define FSi_OpenFileFastCommand         FUN_0205908c
#define FSi_PackArchiveName             FUN_0205913c
#define FSi_DefaultReadFunc             FUN_02059194
#define FSi_DefaultWriteFunc            FUN_020591b0
#define FSi_NextCommand                 FUN_020591e8
#define FSi_ExecuteAsyncCommand         FUN_020593fc
#define FSi_ExecuteSyncCommand          FUN_02059490
#define FS_FindArchive                  FUN_020596a4
#define FS_RegisterArchiveName          FUN_020596e4
#define FS_ReleaseArchiveName           FUN_02059798
#define FS_LoadArchive                  FUN_0205981c
#define FS_UnloadArchiveTables          FUN_02059a70
#define FS_SuspendArchive               FUN_02059afc
#define FS_ResumeArchive                FUN_02059b98
#define FS_NotifyArchiveAsyncEnd        FUN_02059c28
#define FS_OpenFileDirect               FUN_02059efc
#define FS_WaitAsync                    FUN_0205a038
#define FSi_RomArchiveProc              FUN_0205a298
#define FSi_GetOverlayBinarySize        FUN_0205a4ac
#define FSi_ClearOverlayBss             FUN_0205a4c8
#define FS_GetOverlayFileID             FUN_0205a504
#define FSi_LoadOverlayInfoCore         FUN_0205a52c
#define FSi_CompareOverlayDigest        FUN_0205a7ac

extern void FUN_020585b0(FSFileRec *file, s32 result);
extern s32  FUN_0205860c(FSFileRec *file, s32 command);
extern s32  FUN_020587ec(FSArchiveReadPos *pos, void *buf, u32 len);
extern s32  FUN_02058938(FSFileRec *file);
extern s32  FUN_0205908c(FSFileRec *file);
extern u32  FUN_0205913c(const char *name, u32 name_len);
extern s32  FUN_02059194(FSArchive *arc, void *dst, u32 pos, u32 size);
extern s32  FUN_020591b0(FSArchive *arc, const void *src, u32 pos, u32 size);
extern FSFileRec *FUN_020591e8(FSArchive *arc);
extern void FUN_020593fc(FSFileRec *file);
extern s32  FUN_02059490(FSFileRec *file);
extern FSArchive *FUN_020596a4(const char *name, u32 name_len);
extern s32  FUN_020596e4(FSArchive *arc, const char *name, u32 name_len);
extern void FUN_02059798(FSArchive *arc);
extern s32  FUN_0205981c(FSArchive *arc, u32 base, u32 fat, u32 fat_size, u32 fnt, u32 fnt_size,
                         s32 (*read_func)(FSArchive *, void *, u32, u32),
                         s32 (*write_func)(FSArchive *, const void *, u32, u32));
extern void *FUN_02059a70(FSArchive *arc);
extern s32  FUN_02059afc(FSArchive *arc);
extern void FUN_02059b98(FSArchive *arc);
extern void FUN_02059c28(FSArchive *arc, s32 result);
extern s32  FUN_02059efc(FSFile *file, FSArchive *arc, u32 image_top, u32 image_bottom, u32 file_index);
extern s32  FUN_02059f44(FSFile *file, FSFileId file_id);
extern s32  FUN_0205a038(FSFileRec *file);
extern s32  FUN_0205a140(FSFile *file, void *dst, s32 len);
extern s32  FUN_0205a298(FSFile *unused_file, s32 command);
extern s32  FUN_0205a4ac(FSOverlayInfo *ov);
extern void FUN_0205a4c8(FSOverlayInfo *ov);
extern FSFileId FUN_0205a504(FSOverlayInfo *ov);
extern s32  FUN_0205a52c(FSOverlayInfo *ov, u32 target, u32 id, FSArchive *arc,
                         u32 ov9_base, u32 ov9_size, u32 ov7_base, u32 ov7_size);
extern s32  FUN_0205a7ac(const u8 *expected, const void *data, u32 size);

/* ============================================================================
 * 6. FX / GX / G2 / G3 (Math Table, VRAM Banks, 2D/3D): 0x0205cb90..0x0205f3bc
 * ============================================================================ */

typedef struct FXSinCosEntry {
    s16 sin_val;                        /* +0x00 */
    s16 cos_val;                        /* +0x02 */
} FXSinCosEntry;

extern FXSinCosEntry DAT_020ed83c[];
#define g_FxSinCosTable                 DAT_020ed83c

#define FX_ASIN_POS_LO                  0
#define FX_ASIN_POS_HI                  0x400
#define FX_ASIN_NEG_LO                  0xc00
#define FX_ASIN_NEG_HI                  0x1000

#define GX_VRAM_LCDC_ENABLE             0x80u
#define GX_VRAM_BIT_A                   0x001u
#define GX_VRAM_BIT_B                   0x002u
#define GX_VRAM_BIT_C                   0x004u
#define GX_VRAM_BIT_D                   0x008u
#define GX_VRAM_BIT_E                   0x010u
#define GX_VRAM_BIT_F                   0x020u
#define GX_VRAM_BIT_G                   0x040u
#define GX_VRAM_BIT_H                   0x080u
#define GX_VRAM_BIT_I                   0x100u

#define GX_DISPCNT_BG_MODE_MASK         0x00000007u
#define GX_DISPCNT_SCREEN_BASE_MASK     0x38000000u
#define GX_DISPCNT_SCREEN_BASE_SHIFT    27
#define GX_DISPCNT_BG_EXT_PLTT_BIT      0x40000000u
#define GX_DISPCNT_OBJ_EXT_PLTT_BIT     0x80000000u
#define GX_DISP3DCNT_CLEAR_IMG_BIT      0x4000u
#define GX_BGCNT_SCREEN_BASE_MASK       0x1f00u
#define GX_BGCNT_SCREEN_BASE_SHIFT      8
#define GX_BGCNT_COLORMODE_256_BIT      0x0080u
#define GX_MAIN_BG_VRAM_BASE            0x06000000u
#define GX_GXSTAT_MTX_OVERFLOW_BIT      0x8000u
#define GX_DMA_NOT_USE                  (~0u)
#define GX_DMA_MIN_COPY_BYTES           48u

#define G3_MTXMODE_PROJECTION           0u
#define G3_MTXMODE_POSITION_VECTOR      2u
#define G3_MTXMODE_TEXTURE              3u

typedef struct GXVramBankState {
    u16 lcdc;                           /* +0x00 [0] */
    u16 bg;                             /* +0x02 [1] */
    u16 obj;                            /* +0x04 [2] */
    u16 arm7;                           /* +0x06 [3] */
    u16 tex;                            /* +0x08 [4] */
    u16 tex_pltt;                       /* +0x0a [5] */
    u16 clear_image;                    /* +0x0c [6] */
    u16 bg_ext_pltt;                    /* +0x0e [7] */
    u16 obj_ext_pltt;                   /* +0x10 [8] */
    u16 sub_bg;                         /* +0x12 [9] */
    u16 sub_obj;                        /* +0x14 [10] */
    u16 sub_bg_ext_pltt;                /* +0x16 [11] */
    u16 sub_obj_ext_pltt;               /* +0x18 [12] */
} GXVramBankState;

extern GXVramBankState DAT_0211259c;
extern u32 DAT_020f96e4;

#define g_GxVramState                   DAT_0211259c
#define g_GxDefaultDmaNo                DAT_020f96e4

#define FX_AsinIdx                      FUN_0205cb90
#define GXi_EnableBanksForLCDC          FUN_0205cfdc
#define GX_SetBankForOBJ                FUN_0205d324
#define GX_SetBankForBGExtPltt          FUN_0205d474
#define GX_SetBankForOBJExtPltt         FUN_0205d574
#define GX_SetBankForTexPltt            FUN_0205d7f8
#define GX_SetBankForClearImage         FUN_0205d8e0
#define GX_SetBankForARM7               FUN_0205da14
#define GX_SetBankForSubBG              FUN_0205dae0
#define GXi_ResetBankCore               FUN_0205de00
#define GX_ResetBankForLCDC             FUN_0205dfa0
#define G2_GetBG2ScrPtr                 FUN_0205e0e4
#define GXS_GetBGPlttPtr                FUN_0205e464
#define G3X_ResetMtxStack               FUN_0205e744
#define G3X_GetMtxStackLevelPV          FUN_0205e9d8
#define G3X_GetMtxStackLevelPJ          FUN_0205ea08
#define GXS_LoadBGPltt                  FUN_0205f3bc

extern u16  FUN_0205cb90(s32 x);
extern void FUN_0205cfdc(u32 banks);
extern void FUN_0205d324(s32 bank);
extern void FUN_0205d474(s32 bank);
extern void FUN_0205d574(s32 bank);
extern void FUN_0205d7f8(u16 bank);
extern void FUN_0205d8e0(s32 bank);
extern void FUN_0205da14(s32 bank);
extern void FUN_0205dae0(s32 bank);
extern u32  FUN_0205de00(void *vram_slot);
extern u32  FUN_0205dfa0(void);
extern u32  FUN_0205e0e4(void);
extern u32  FUN_0205e464(void);
extern void FUN_0205e744(void);
extern s32  FUN_0205e9d8(s32 *level_out);
extern s32  FUN_0205ea08(s32 *level_out);
extern void FUN_0205f3bc(const void *src, u32 offset, u32 size);

/* ============================================================================
 * 7. MB (NitroSDK Multiboot): 0x0205ffd0..0x02064c68
 * ============================================================================ */

#define MB_MAX_CHILD                    15
#define MB_MAX_SLOTS                    16
#define MB_SEGMENT_COUNT                3
#define MB_ROM_HEADER_BYTES             96
#define MB_MIN_SEGMENT_BUF_BYTES        65536u
#define MB_SEGMENT_HDR_OVERHEAD         616u
#define MB_CLONEBOOT_RANGE_START        0x4000u
#define MB_CLONEBOOT_RANGE_END          0x8000u

#define MB_MAIN_RAM_START               0x02000000u
#define MB_MAIN_RAM_BOUNDARY            0x02300000u
#define MB_MAIN_RAM_END                 0x023fe800u
#define MB_MAIN_RAM_HIGH_MAX_SIZE       0x00040000u
#define MB_ARM7_WRAM_START              0x037f8000u
#define MB_ARM7_WRAM_END                0x0380f000u

#define MB_GAMEINFO_BYTES               0x4c0u
#define MB_ICON_TOTAL_BYTES             0x220u
#define MB_ICON_CHAR_BYTES              0x200
#define MB_ICON_PLTT_BYTES              0x20
#define MB_USER_INFO_BYTES              0x16u
#define MB_GAME_DESC_BYTES              0xc0u
#define MB_MEMBER_LIST_BYTES            330u
#define MB_MP_PORT                      8

#define MB_COMM_PSTATE_INIT_COMPLETE    2
#define MB_COMM_PSTATE_CONNECTED        4
#define MB_COMM_PSTATE_DISCONNECTED     5
#define MB_COMM_PSTATE_REQUESTED        7
#define MB_COMM_PSTATE_REQ_COMPLETE     8
#define MB_COMM_PSTATE_BOOT_STARTABLE   10
#define MB_COMM_PSTATE_BOOT_REQUEST     11
#define MB_COMM_PSTATE_MEMBER_FULL      14

#define MB_COMM_RESPONSE_ACCEPT         2
#define MB_COMM_RESPONSE_KICK           3
#define MB_COMM_RESPONSE_PROCEED        4
#define MB_COMM_RESPONSE_BOOT           5

#define MB_SEND_CMD_RESET_ALL           0
#define MB_SEND_CMD_INIT_COMPLETE       1
#define MB_SEND_CMD_CONNECTED           2
#define MB_SEND_CMD_REQ_COMPLETE        5
#define MB_SEND_CMD_BOOT_REQUEST        6
#define MB_SEND_RESULT_RETRY_ALL        0x15

#define MB_BEACON_STATE_IDLE            0
#define MB_BEACON_STATE_NEXT            1
#define MB_BEACON_STATE_READY           2
#define MB_BEACON_STATE_SEND_FIXED      3
#define MB_BEACON_STATE_ADVANCE         4
#define MB_BEACON_STATE_SEND_VOLATILE   5
#define MB_BEACON_STATE_WAIT            6

#define MB_CACHE_STATE_READY            2u
#define MB_CACHE_ENTRY_COUNT            4
#define MB_TASK_WORK_HDR_BYTES          0xe4u

typedef struct MBChildRecvSlotView {
    u8  _pad_00[0x1d4a];                /* +0x0000..+0x1d49 */
    u16 recv_len;                       /* +0x1d4a */
    u8  _pad_1d4c[0x06];                /* +0x1d4c..+0x1d51 */
    u8  active;                         /* +0x1d52 */
} MBChildRecvSlotView;

#define MB_CHILD_SLOT_STRIDE            0x5d4
#define MB_CHILD_SLOT_AT(work, idx)     ((MBChildRecvSlotView *)((u8 *)(work) + (idx) * MB_CHILD_SLOT_STRIDE))

typedef struct MBParentWork {
    u8  _pad_0000[0x1318];              /* +0x0000..+0x1317 */
    u32 block_size;                     /* +0x1318 */
    u8  _pad_131c[0x1cc];               /* +0x131c..+0x14e7 */
    s32 child_state[0x9b];              /* +0x14e8..+0x1753 (indexed by aid - 1) */
    s16 child_response[0x100];          /* +0x1754..+0x1953 (indexed by aid - 1) */
} MBParentWork;

typedef struct MBClonebootRange {
    u32 base;                           /* +0x00 */
    u32 dst;                            /* +0x04 */
    u32 src;                            /* +0x08 */
    u32 size;                           /* +0x0c */
} MBClonebootRange;

typedef struct MBBlockInfo {
    u32 segment_src_offset;             /* +0x00 */
    u32 size;                           /* +0x04 */
    u32 load_addr;                      /* +0x08 */
    s8  segment_no;                     /* +0x0c */
} MBBlockInfo;

typedef struct MBBlockInfoTable {
    u32 seg_src_offset[MB_SEGMENT_COUNT]; /* +0x00..+0x0b */
    u16 seg_head_no[MB_SEGMENT_COUNT];    /* +0x0c..+0x11 */
    u16 total_block_num;                  /* +0x12 */
} MBBlockInfoTable;

typedef struct MBSegmentDesc {
    u32 rom_offset;                     /* +0x00 */
    u32 load_addr;                      /* +0x04 */
    u32 size;                           /* +0x08 */
    u32 _unk_0c;                        /* +0x0c */
} MBSegmentDesc;

typedef struct MBSegmentHeader {
    u32 _pad_00[3];                     /* +0x00..+0x0b */
    MBSegmentDesc segs[MB_SEGMENT_COUNT]; /* +0x0c..+0x3b */
} MBSegmentHeader;

typedef struct MBGameRegistry {
    const char *rom_path;               /* +0x00 */
    const u16  *game_name;              /* +0x04 */
    const u16  *game_intro;             /* +0x08 */
    const char *icon_char_path;         /* +0x0c */
    const char *icon_pltt_path;         /* +0x10 */
    u32 ggid;                           /* +0x14 */
    u8  max_player_num;                 /* +0x18 */
} MBGameRegistry;

typedef struct MBGameInfo {
    u8  icon_pltt[0x20];                /* +0x000..+0x01f */
    u8  icon_char[0x200];               /* +0x020..+0x21f */
    u8  parent_user[0x16];              /* +0x220..+0x235 */
    u8  max_player_num;                 /* +0x236 */
    u8  _pad_237;                       /* +0x237 */
    u8  game_name[0x60];                /* +0x238..+0x297 */
    u8  game_intro[0xc0];               /* +0x298..+0x357 */
    u8  now_player_num;                 /* +0x358 */
    u8  _pad_359;                       /* +0x359 */
    u16 now_player_flag;                /* +0x35a */
    u16 change_player_flag;             /* +0x35c */
    u8  member_info[330];               /* +0x35e..+0x4a7 */
    u8  _pad_4a8[8];                    /* +0x4a8..+0x4af */
    u16 game_info_version;              /* +0x4b0 */
    u8  icon_load_failed;               /* +0x4b2 */
    u8  _pad_4b3;                       /* +0x4b3 */
    u8  seq_no_volat;                   /* +0x4b4 */
    u8  _pad_4b5[3];                    /* +0x4b5..+0x4b7 */
    u32 ggid;                           /* +0x4b8 */
    struct MBGameInfo *next;            /* +0x4bc */
} MBGameInfo;

typedef struct MBBeaconWork {
    u32 _pad_00[6];                     /* +0x00..+0x17 */
    MBGameInfo * volatile list_head;    /* +0x18 [6] */
    MBGameInfo * volatile current;      /* +0x1c [7] */
    u32 _pad_20;                        /* +0x20 */
    u8  state;                          /* +0x24 */
    u8  _pad_25;                        /* +0x25 */
    u8  last_seq;                       /* +0x26 */
} MBBeaconWork;

typedef struct MBFileLoadRec {
    u32 offset;                         /* +0x00 */
    s32 size;                           /* +0x04 */
    void *dst;                          /* +0x08 */
    u32 state;                          /* +0x0c */
} MBFileLoadRec;

typedef struct MBFileLoadOwner {
    u32 _pad_00[4];                     /* +0x00..+0x0f */
    char arc_name[4];                   /* +0x10 */
    u32 arc_name_len;                   /* +0x14 */
    FSArchive *default_arc;             /* +0x18 */
} MBFileLoadOwner;

typedef struct MBFileLoadTask {
    u32 _pad_00[4];                     /* +0x00..+0x0f */
    MBFileLoadRec *rec;                 /* +0x10 */
    MBFileLoadOwner *owner;             /* +0x14 */
} MBFileLoadTask;

typedef struct MBWirelessWork {
    u8  _pad_000[0x10];                 /* +0x000..+0x00f */
    u16 send_len;                       /* +0x010 */
    u8  _pad_012[0x4ee];                /* +0x012..+0x4ff */
    u16 send_aid_bitmap;                /* +0x500 */
    u16 send_port;                      /* +0x502 */
    u32 _unk_504;                       /* +0x504 */
    u32 parent_mp_callback;             /* +0x508 */
    u8  is_sending;                     /* +0x50c */
    u8  is_started;                     /* +0x50d */
    u8  _pad_50e[0x16];                 /* +0x50e..+0x523 */
    u16 mode;                           /* +0x524 (1=parent, 2=child) */
    u16 is_ending;                      /* +0x526 */
    u16 mp_ready;                       /* +0x528 */
    u16 _unk_52a;                       /* +0x52a */
    u16 cont_send;                      /* +0x52c */
    u8  _pad_52e[0xb6];                 /* +0x52e..+0x5e3 */
    s32 end_flag;                       /* +0x5e4 */
} MBWirelessWork;

typedef struct MBWirelessGlobal {
    s32 _unk_00;                        /* +0x00 */
    s32 _unk_04;                        /* +0x04 */
    MBWirelessWork *work;               /* +0x08 */
} MBWirelessGlobal;

typedef struct MBCacheEntry {
    u32 src_addr;                       /* +0x00 */
    u32 size;                           /* +0x04 */
    u8 *ptr;                            /* +0x08 */
    u32 state;                          /* +0x0c */
} MBCacheEntry;

typedef struct MBCacheList {
    s32 lifetime;                       /* +0x00 */
    u8  _pad_04[0x2c];                  /* +0x04..+0x2f */
    MBCacheEntry entries[MB_CACHE_ENTRY_COUNT]; /* +0x30..+0x6f */
} MBCacheList;

typedef struct MBTaskWork {
    u8  thread_storage[0xc0];           /* +0x00..+0xbf */
    void *current_task;                 /* +0xc0 */
    u8  end_task[0x20];                 /* +0xc4..+0xe3 */
} MBTaskWork;

typedef struct MBReqPieceTable {
    u8  piece_bufs[15][32];             /* +0x000..+0x1df */
    u32 received_mask[15];              /* +0x1e0..+0x21b */
} MBReqPieceTable;

typedef struct MBReqPieceWork {
    s32 _unk_00;                        /* +0x00 */
    MBReqPieceTable *table;             /* +0x04 */
    s32 piece_size;                     /* +0x08 */
    s32 max_piece_idx;                  /* +0x0c */
} MBReqPieceWork;

#define MB_REQ_PIECE_DEST(table, child_idx, piece_idx, piece_size) \
    ((u8 *)(table) + ((child_idx) << 5) + (piece_idx) * (piece_size))
#define MB_REQ_PIECE_BUF(table, child_idx) \
    ((void *)((u8 *)(table) + ((child_idx) << 5)))

extern MBParentWork *DAT_021180ac;
extern s32 DAT_021125f4;
extern MBBeaconWork DAT_02112600;
extern const u8 DAT_02112640[];
extern const s32 DAT_020f19b0[];
extern MBWirelessGlobal DAT_021180a0;
extern MBTaskWork *DAT_021180e0;
extern MBReqPieceWork DAT_021180e4;

#define g_MbParentWork                  DAT_021180ac
#define g_MbRecvChildCount              DAT_021125f4
#define g_MbBeaconWork                  DAT_02112600
#define g_MbEmptyGameInfo               DAT_02112640
#define g_MbSegmentTypeTable            DAT_020f19b0
#define g_MbWirelessGlobal              DAT_021180a0
#define g_MbTaskWork                    DAT_021180e0
#define g_MbReqPieceWork                DAT_021180e4

#define MB_CommResponseRequest          FUN_0205ffd0
#define MBi_CommParentRecvData          FUN_020605c4
#define MBi_CommParentRecvDataPerChild  FUN_02060aa8
#define MBi_CommParentSendCmd           FUN_02060b54
#define MBi_CommParentSendKick          FUN_02060b94
#define MBi_TaskLoadFile                FUN_02060d2c
#define MBi_CommParentSendBlock         FUN_02060dd0
#define MBi_CommParentSendData          FUN_0206106c
#define MBi_IsValidChildAid             FUN_02061278
#define MB_GetSegmentLength             FUN_020612ac
#define MBi_ProcessSegmentRange         FUN_020617a4
#define MBi_MakeBlockInfoTable          FUN_02061c98
#define MBi_GetBlockInfo                FUN_02061d64
#define MBi_CheckSegmentAddrPrimary     FUN_02061e18
#define MBi_CheckSegmentAddr            FUN_02061ec4
#define MB_InitSendGameInfo             FUN_02062014
#define MBi_LoadIconFile                FUN_02062104
#define MB_UpdateGameInfoMember         FUN_020621a4
#define MBi_WStrLen                     FUN_02062214
#define MBi_ResetBeaconCursor           FUN_020622ac
#define MBi_SendGameInfoBeacon          FUN_020622d0
#define MBi_SelectNextGameInfo          FUN_0206235c
#define MBi_PrepareBeaconFragment       FUN_020623fc
#define MBi_SendBeaconFixed             FUN_02062450
#define MBi_AdvanceBeaconFragment       FUN_020625b4
#define MBi_SendBeaconVolatile          FUN_020625e4
#define MBi_NotifyEndComplete           FUN_02062970
#define MBi_ChildMpCallback             FUN_0206327c
#define MBi_CommSendMP                  FUN_02063cf4
#define MBi_SendMP                      FUN_02063d64
#define MBi_EndWirelessDirect           FUN_020640d8
#define MBi_EndWirelessTaskCb           FUN_02064110
#define MBi_EndWireless                 FUN_0206411c
#define MBi_SetMpDataRaw                FUN_02064388
#define MBi_SendMPData                  FUN_020643d4
#define MBi_GetGgid                     FUN_020644b4
#define MBi_GetTgid                     FUN_020644c8
#define MBi_RegisterCache               FUN_020645a8
#define MBi_ReadFromCache               FUN_02064610
#define MBi_TaskThread                  FUN_020646a8
#define MBi_InitTaskThread              FUN_020647c0
#define MBi_IsTaskThreadActive          FUN_02064840
#define MBi_InitTaskInfo                FUN_0206485c
#define MBi_EndTaskThread               FUN_020649ec
#define MBi_ReceiveRequestDataPiece     FUN_02064c68
#define MBi_IsRequestDataComplete       FUN_02064cf4

extern s32  FUN_0205ffd0(s32 aid, u32 req_type);
extern void FUN_020605c4(u16 *recv_data, u16 aid);
extern void FUN_02060aa8(WMMpRecvHeader *recv_header);
extern s32  FUN_02060b54(u8 cmd_type, s32 aid_bitmap);
extern s32  FUN_02060b94(void);
extern void FUN_02060d2c(MBFileLoadTask *task);
extern s32  FUN_02060dd0(void);
extern void FUN_0206106c(void);
extern s32  FUN_02061278(s32 aid);
extern u32  FUN_020612ac(FSFile *file);
extern void FUN_020617a4(MBClonebootRange *range, u32 start, u32 end, s32 zero_fill);
extern s32  FUN_02061c98(MBBlockInfoTable *table, const MBSegmentHeader *hdr);
extern s32  FUN_02061d64(MBBlockInfo *out, const MBBlockInfoTable *table, u32 block_index, const MBSegmentHeader *hdr);
extern s32  FUN_02061e18(s32 seg_idx, u32 addr, u32 size);
extern s32  FUN_02061ec4(s32 seg_idx, u32 addr, u32 size);
extern void FUN_02062014(MBGameInfo *game_info, const MBGameRegistry *reg, const void *parent_user);
extern s32  FUN_02062104(const char *path, u8 *dst_base, s32 is_char_data);
extern u32  FUN_020621a4(MBGameInfo *game_info, const void *member_data, u32 player_bitmap, u32 change_flag);
extern u32  FUN_02062214(const u16 *wstr);
extern void FUN_020622ac(void);
extern s32  FUN_020622d0(s32 arg0, s32 arg1, s32 arg2);
extern s32  FUN_0206235c(void);
extern void FUN_020623fc(void);
extern s32  FUN_02062450(s32 arg0, s32 arg1, s32 arg2);
extern void FUN_020625b4(void);
extern s32  FUN_020625e4(s32 arg0, s32 arg1, s32 arg2);
extern void FUN_02062970(s32 status);
extern void FUN_0206327c(void);
extern s32  FUN_02063cf4(u16 aid_bitmap, s32 port, u16 size);
extern s32  FUN_02063d64(u16 aid_bitmap, u16 size);
extern s32  FUN_020640d8(void);
extern void FUN_02064110(void);
extern s32  FUN_0206411c(void);
extern u32  FUN_02064388(u32 callback, u32 data, u32 length, u32 poll_delay, u32 dest_bmp);
extern u32  FUN_020643d4(u32 data, u32 length, u32 dest_bmp);
extern u32  FUN_020644b4(void);
extern u16  FUN_020644c8(void);
extern OSIntrMode FUN_020645a8(MBCacheList *cache, u32 src_addr, u32 size, u8 *ptr, u32 state);
extern s32  FUN_02064610(MBCacheList *cache, u32 src_addr, void *dst, u32 size);
extern void FUN_020646a8(void *arg);
extern void FUN_020647c0(MBTaskWork *work, u32 work_size);
extern s32  FUN_02064840(void);
extern void FUN_0206485c(void *task_info);
extern void FUN_020649ec(void *callback);
extern void *FUN_02064c68(const u8 *packet, s32 aid);
extern s32  FUN_02064cf4(s32 aid);

/* ============================================================================
 * 8. MI (Memory Interface / DMA / GXFIFO): 0x02064d58..0x020653d0
 * ============================================================================ */

#define MI_DMA_ENABLE_BIT               0x80000000u
#define MI_DMA_TIMING_MASK              0x38000000u
#define MI_DMA_TIMING_V_BLANK           0x08000000u
#define MI_DMA_TIMING_H_BLANK           0x10000000u
#define MI_DMA_TIMING_DISP              0x18000000u
#define MI_DMA_TIMING_DISP_MMEM         0x20000000u
#define MI_DMA_TIMING_CARD              0x28000000u
#define MI_DMA_TIMING_CARTRIDGE         0x30000000u
#define MI_DMA_TIMING_GXFIFO            0x38000000u

#define MI_DMA_FILL32_CTRL              0x85000000u
#define MI_DMA_FILL32_IRQ_CTRL          0xc5000000u
#define MI_DMA_COPY32_CTRL              0x84000000u
#define MI_DMA_COPY32_IRQ_CTRL          0xc4000000u
#define MI_DMA_GX_CHUNK_CTRL            0x84400000u
#define MI_DMA_GX_CHUNK_IRQ_CTRL        0xc4400000u
#define MI_DMA_GX_FAST_IRQ_CTRL         0xfc400000u
#define MI_GX_DMA_MAX_CHUNK_BYTES       0x1d8u
#define OS_IE_GXFIFO                    0x00200000u

typedef struct MIGxDmaState {
    N5Vs32 busy;                        /* +0x00 */
    s32 dma_no;                         /* +0x04 */
    u32 src_addr;                       /* +0x08 */
    u32 remaining;                      /* +0x0c */
    void (*callback)(void *);           /* +0x10 */
    void *arg;                          /* +0x14 */
} MIGxDmaState;

extern MIGxDmaState DAT_021180f8;
#define g_MiGxDmaState                  DAT_021180f8
#define MIi_IsGxDmaBusy()               (g_MiGxDmaState.busy)

#define MI_DmaFill32                    FUN_02064d58
#define MI_DmaFill32Async               FUN_02064eb4
#define MI_DmaCopy32Async               FUN_02064f78
#define MIi_CheckAnotherAutoDMA         FUN_020650f4
#define MIi_SendGXCommandAsyncContinue  FUN_020652c4
#define MIi_SendGXCommandAsyncDone      FUN_02065370
#define MI_SendGXCommandAsyncFast       FUN_020653d0
#define MIi_SendGXCommandFastDone       FUN_02065488

extern void FUN_02064d58(s32 dma_no, s32 dest, s32 fill_val, u32 size);
extern void FUN_02064eb4(s32 dma_no, u32 dest, s32 fill_val, u32 size, void (*callback)(void *), void *arg);
extern void FUN_02064f78(s32 dma_no, const void *src, void *dest, u32 size, void (*callback)(void *), void *arg);
extern void FUN_020650f4(s32 skip_chan, u32 timing_mode);
extern void FUN_020652c4(void);
extern void FUN_02065370(void);
extern void FUN_020653d0(s32 dma_no, const void *src, u32 size, void (*callback)(void *), void *arg);
extern void FUN_02065488(void);

/* ============================================================================
 * 9. OS (IRQ, Lock, Thread, Message, Mutex, Arena, Heap, Tick, Alarm): 0x02065c30..0x020681f0
 * ============================================================================ */

#define OS_IRQ_TABLE_MAX                22
#define OS_IRQ_TIMER0_BIT               3
#define OS_IRQ_TIMER3_BIT               6
#define OS_IRQ_DMA0_BIT                 8
#define OS_IRQ_DMA3_BIT                 11
#define OS_IE_TIMER0                    0x00000008u
#define OS_IE_TIMER1                    0x00000010u

#define OS_LOCK_INIT_ID_STAGE1          0x7e
#define OS_LOCK_INIT_ID_STAGE2          0x7f
#define OS_LOCK_SPIN_CYCLES             0x400u
#define OS_LOCK_WORD_AREA_BYTES         0x28u
#define OS_EXMEMCNT_CARD_ARM7           0x0800u
#define OS_EXMEMCNT_CTRDG_ARM7          0x0080u

#define OS_THREAD_STATE_READY           1
#define OS_THREAD_STATE_TERMINATED      2
#define OS_MESSAGE_BLOCK                1

#define OS_ARENA_MAIN                   0
#define OS_ARENA_MAINEX                 2
#define OS_ARENA_ITCM                   3
#define OS_ARENA_DTCM                   4
#define OS_ARENA_SHARED                 5
#define OS_ARENA_WRAM_MAIN              6
#define OS_ARENA_MAIN_HI_INIT           0x023e0000u
#define OS_ARENA_MAINEX_HI_INIT         0x02700000u
#define OS_ARENA_ITCM_HI_INIT           0x02000000u
#define OS_ARENA_DTCM_STACK_OFFSET      0x3f80u
#define OS_ARENA_SHARED_HI_INIT         0x027ff680u
#define OS_ARENA_WRAM_MAIN_HI_INIT      0x037f8000u

#define OS_HEAP_CELL_HDR_BYTES          0x20u
#define OS_TIMER_CTRL_ENABLE_IRQ_DIV64  0x00c1u
#define OS_ALARM_EXPIRED_RELOAD         0xfffeu
#define OS_MSEC_TO_TICK_MUL             0x82eaULL
#define OS_MSEC_TO_TICK_SHIFT           6

typedef struct OSIrqCallbackInfo {
    u32 func;                           /* +0x00 */
    u32 enable;                         /* +0x04 */
    u32 arg;                            /* +0x08 */
} OSIrqCallbackInfo;

typedef struct OSLockWordShared {
    u32 lock_flag;                      /* +0x00 */
    u16 owner_id;                       /* +0x04 */
    u16 extension;                      /* +0x06 */
} OSLockWordShared;

typedef volatile OSLockWordShared *N5VLockWordPtr;
#define N5_HW_LOCK_SHARED_WORD          ((N5VLockWordPtr)0x027ffff0u)

typedef struct OSThreadQueue {
    struct OSThread *head;              /* +0x00 */
    struct OSThread *tail;              /* +0x04 */
} OSThreadQueue;

typedef struct OSThread {
    u8  context[0x64];                  /* +0x00..+0x63 */
    s32 state;                          /* +0x64 */
    struct OSThread *next;              /* +0x68 */
    u32 id;                             /* +0x6c */
    s32 priority;                       /* +0x70 */
    void *profiler;                     /* +0x74 */
    OSThreadQueue *queue;               /* +0x78 */
    struct OSThread *queue_prev;        /* +0x7c */
    struct OSThread *queue_next;        /* +0x80 */
    struct OSMutex *mutex;              /* +0x84 */
    void *mutex_queue_head;             /* +0x88 */
    void *mutex_queue_tail;             /* +0x8c */
    u32 stack_top;                      /* +0x90 */
    u32 stack_bottom;                   /* +0x94 */
    u32 stack_warning_offset;           /* +0x98 */
    OSThreadQueue join_queue;           /* +0x9c..+0xa3 */
    void *specific[3];                  /* +0xa4..+0xaf */
    void *alarm_for_sleep;              /* +0xb0 ([0x2c]) */
} OSThread;

typedef OSThread * volatile N5VOsThreadPtr;

typedef struct OSThreadSysState {
    u32 _unk_00;                        /* +0x00 */
    u32 _unk_04;                        /* +0x04 */
    OSThread **current_slot;            /* +0x08 */
    u8  _pad_0c[0x1c];                  /* +0x0c..+0x27 */
    OSThread *current;                  /* +0x28 */
    OSThread *list;                     /* +0x2c */
} OSThreadSysState;

typedef struct OSThreadInfoCompact {
    u32 irq_and_resched;                /* +0x00 */
    OSThread *current;                  /* +0x04 */
} OSThreadInfoCompact;

typedef struct OSMessageQueue {
    OSThreadQueue queue_send;           /* +0x00..+0x07 */
    OSThreadQueue queue_receive;        /* +0x08..+0x0f */
    s32 *msg_array;                     /* +0x10 */
    s32 msg_count;                      /* +0x14 */
    s32 first_index;                    /* +0x18 */
    s32 used_count;                     /* +0x1c */
} OSMessageQueue;

typedef struct OSMutex {
    OSThreadQueue queue;                /* +0x00..+0x07 */
    OSThread *thread;                   /* +0x08 */
    s32 count;                          /* +0x0c */
    struct OSMutex *prev;               /* +0x10 */
    struct OSMutex *next;               /* +0x14 */
} OSMutex;

typedef struct OSArenaInitState {
    s32 initialized;                    /* +0x00 */
    s32 ext_arena_flag;                 /* +0x04 */
} OSArenaInitState;

typedef struct OSHeapCell {
    struct OSHeapCell *prev;            /* +0x00 */
    struct OSHeapCell *next;            /* +0x04 */
    long size;                          /* +0x08 */
} OSHeapCell;

typedef struct OSHeapDescriptor {
    s32 size;                           /* +0x00 */
    OSHeapCell *free_list;              /* +0x04 */
    OSHeapCell *allocated_list;         /* +0x08 */
} OSHeapDescriptor;

typedef struct OSHeapInfo {
    s32 current_heap;                   /* +0x00 */
    s32 _pad_04[3];                     /* +0x04..+0x0f */
    OSHeapDescriptor *heap_array;       /* +0x10 */
} OSHeapInfo;

typedef struct OSTickWork {
    u16 initialized;                    /* +0x00 */
    u16 _pad_02;                        /* +0x02 */
    s32 tick_use;                       /* +0x04 */
    s32 count_lo;                       /* +0x08 */
    s32 count_hi;                       /* +0x0c */
} OSTickWork;

typedef struct OSAlarm {
    void (*handler)(void *);            /* +0x00 */
    void *arg;                          /* +0x04 */
    u32 tag;                            /* +0x08 */
    s64 fire;                           /* +0x0c..+0x13 */
    struct OSAlarm *prev;               /* +0x14 */
    struct OSAlarm *next;               /* +0x18 */
    s32 period_lo;                      /* +0x1c */
    s32 period_hi;                      /* +0x20 */
    u8  _pad_24[8];                     /* +0x24..+0x2b */
} OSAlarm;

typedef struct OSAlarmQueue {
    s32 _unk_00;                        /* +0x00 */
    OSAlarm *head;                      /* +0x04 */
    OSAlarm *tail;                      /* +0x08 */
} OSAlarmQueue;

extern u32 DAT_027e0000[];
extern u8 DAT_027e0080[];
extern u8 DAT_00000000[];
extern u8 DAT_00000800[];
extern OSIrqCallbackInfo DAT_02118118[];
extern OSThreadSysState DAT_0211817c;
extern OSThreadInfoCompact DAT_021181a0;
extern OSThread DAT_021181b0;
extern OSArenaInitState DAT_021183f8;
extern OSHeapInfo *DAT_02118400[];
extern OSTickWork DAT_021184d4;
extern OSAlarmQueue DAT_021184e4;

#define g_OsIrqTable                    DAT_027e0000
#define g_OsDtcmBase                    ((u32)DAT_027e0000)
#define g_OsDtcmBssEnd                  ((u32)DAT_027e0080)
#define g_OsMainStackSizeSym            ((s32)DAT_00000000)
#define g_OsIrqStackSizeSym             ((u32)DAT_00000800)
#define g_OsIrqCallbackInfo             DAT_02118118
#define g_OsThreadSys                   DAT_0211817c
#define g_OsThreadInfo                  DAT_021181a0
#define g_OsIdleThread                  DAT_021181b0
#define g_OsArenaInit                   DAT_021183f8
#define g_OsHeapInfoTable               DAT_02118400
#define g_OsTickWork                    DAT_021184d4
#define g_OsAlarmQueue                  DAT_021184e4
#define s_os_lock_initialized           DAT_02118178

#define OS_SetIrqFunction               FUN_02065c30
#define OS_InitLock                     FUN_02065ec0
#define OS_DestroyThread                FUN_02066904
#define OS_WakeupThread                 FUN_02066a2c
#define OS_YieldThread                  FUN_02066b00
#define OS_SetThreadPriority            FUN_02066bb8
#define OS_Sleep                        FUN_02066c68
#define OS_SendMessage                  FUN_02066f34
#define OS_ReceiveMessage               FUN_02066fc8
#define OS_JamMessage                   FUN_0206706c
#define OS_LockMutex                    FUN_0206719c
#define OS_InitArena                    FUN_020674cc
#define OS_GetInitArenaHi               FUN_02067664
#define OSi_InsertCellToFreeList        FUN_0206785c
#define OS_FreeToHeap                   FUN_02067a0c
#define OS_InitTick                     FUN_02067d1c
#define OSi_SetTimer                    FUN_02067ebc
#define OS_CancelAlarm                  FUN_020681f0
#define OS_GetOwnerInfo                 FUN_02068510

typedef struct OSUserInfoNvramOwner {
    u8  _pad_00[2];                     /* +0x00..+0x01 */
    u8  favorite_color : 4;             /* +0x02 lo */
    u8  _unk_02_hi     : 4;             /* +0x02 hi */
    u8  birthday_month;                 /* +0x03 */
    u8  birthday_day;                   /* +0x04 */
    u8  _pad_05;                        /* +0x05 */
    u8  nick_name[0x14];                /* +0x06..+0x19 */
    u8  nick_name_length;               /* +0x1a */
    u8  _pad_1b;                        /* +0x1b */
    u8  comment[0x34];                  /* +0x1c..+0x4f */
    u8  comment_length;                 /* +0x50 */
    u8  _pad_51[0x13];                  /* +0x51..+0x63 */
    u16 language       : 3;             /* +0x64 bits 0..2 */
    u16 _unk_64_hi     : 13;            /* +0x64 bits 3..15 */
} OSUserInfoNvramOwner;

typedef struct OSOwnerInfo {
    u8  language;                       /* +0x00 */
    u8  favorite_color;                 /* +0x01 */
    u8  birthday_month;                 /* +0x02 */
    u8  birthday_day;                   /* +0x03 */
    u8  nick_name[0x14];                /* +0x04..+0x17 */
    u16 _pad_18;                        /* +0x18 */
    u16 nick_name_length;               /* +0x1a */
    u8  comment[0x34];                  /* +0x1c..+0x4f */
    u16 _pad_50;                        /* +0x50 */
    u16 comment_length;                 /* +0x52 */
} OSOwnerInfo;

#define N5_HW_OWNER_INFO_NVRAM          ((OSUserInfoNvramOwner *)0x027ffc80u)
#define OS_OWNER_NICKNAME_BYTES         0x14
#define OS_OWNER_COMMENT_BYTES          0x34
#define N5_CELL_END(c)                  ((char *)(c) + (c)->size)
#define N5_CHAR_PTR(p)                  ((char *)(p))

extern void FUN_02065c30(u32 intr_bit, u32 function);
extern void FUN_02065ec0(void);
extern void FUN_02066904(OSThread *thread);
extern void FUN_02066a2c(OSThreadQueue *queue);
extern void FUN_02066b00(void);
extern s32  FUN_02066bb8(OSThread *thread, s32 priority);
extern void FUN_02066c68(u32 msec);
extern s32  FUN_02066f34(OSMessageQueue *mq, s32 msg, s32 flags);
extern s32  FUN_02066fc8(OSMessageQueue *mq, s32 *msg_out, s32 flags);
extern s32  FUN_0206706c(OSMessageQueue *mq, s32 msg, s32 flags);
extern void FUN_0206719c(OSMutex *mutex);
extern void FUN_020674cc(void);
extern u32  FUN_02067664(u32 arena_id);
extern OSHeapCell *FUN_0206785c(OSHeapCell *list, OSHeapCell *cell);
extern void FUN_02067a0c(s32 arena_id, s32 heap_handle, void *ptr);
extern void FUN_02067d1c(void);
extern void FUN_02067ebc(OSAlarm *alarm);
extern void FUN_020681f0(OSAlarm *alarm);
extern void FUN_02068510(OSOwnerInfo *info);

/* ============================================================================
 * 10. PXI & RTC: 0x020688c0..0x02068c20
 * ============================================================================ */

#define PXI_FIFO_CNT_SEND_FULL          0x0002u
#define PXI_FIFO_CNT_ERR_FLAG           0x4000u
#define PXI_FIFO_CNT_ERR_CLEAR_ENABLE   0xc000u
#define PXI_FIFO_ERR_ERROR              (-1)
#define PXI_FIFO_ERR_BUSY               (-2)
#define PXI_FIFO_SUCCESS                0

typedef union PXIFifoMessage {
    struct {
        u32 tag  : 5;
        u32 err  : 1;
        u32 data : 26;
    } e;
    u32 raw;
} PXIFifoMessage;

typedef struct PXIRegs {
    N5Vu16 cnt;                         /* +0x00 (0x04000184) */
    N5Vu16 _pad_02;                     /* +0x02 */
    N5Vu32 send;                        /* +0x04 (0x04000188) */
} PXIRegs;

#define N5_PXI_REGS                     ((PXIRegs *)0x04000184u)

#define RTC_PXI_TAG                     5
#define RTC_RESULT_SUCCESS              0
#define RTC_RESULT_BUSY                 1
#define RTC_RESULT_SEND_ERROR           3
#define RTC_SEQ_GET_DATETIME            2

typedef struct RTCWork {
    u16 initialized;                    /* +0x00 */
    u16 _pad_02;                        /* +0x02 */
    s32 _unk_04[2];                     /* +0x04..+0x0b */
    s32 locked;                         /* +0x0c */
    void *callback;                     /* +0x10 */
    void *date_out;                     /* +0x14 */
    void *time_out;                     /* +0x18 */
    void *cb_arg;                       /* +0x1c */
    s32 sequence;                       /* +0x20 */
    s32 index;                          /* +0x24 */
    void *alarm_callback;               /* +0x28 */
} RTCWork;

extern RTCWork DAT_021185a4;
#define g_RtcWork                       DAT_021185a4

#define PXI_SendWordByFifo              FUN_020688c0
#define RTC_Init                        FUN_02068a60
#define RTC_GetDateTimeAsync            FUN_02068c20
#define RTCi_CommonCallback             FUN_02068cd4
#define RTCi_ReadRawDateTimeAsync       FUN_020692bc

extern s32  FUN_020688c0(s32 fifotag, u32 data, s32 err);
extern void FUN_02068a60(void);
extern s32  FUN_02068c20(void *date, void *time, void *callback, void *arg);
extern void FUN_02068cd4(void);
extern s32  FUN_020692bc(void);

/* ============================================================================
 * 11. SND (Sound Driver): 0x02069a60..0x0206a3f0
 * ============================================================================ */

#define SND_COMMAND_BLOCK               1u
#define SND_REPLY_SPIN_CYCLES           100u
#define SND_CMD_LIST_RING_MAX           8
#define SND_PLAYER_COUNT                16
#define SND_TRACK_COUNT                 16
#define SND_BANK_WAVEARC_SLOTS          4
#define SND_WAVEARC_CACHE_BYTES         60u
#define SND_WAVEARC_LINK_CACHE_BYTES    8u

typedef struct SNDCommand {
    struct SNDCommand *next;            /* +0x00 */
} SNDCommand;

typedef struct SNDCommandWork {
    SNDCommand *free_head;              /* +0x00 [0] */
    u32 finished_tag;                   /* +0x04 [1] */
    u32 _unk_08;                        /* +0x08 [2] */
    u32 _unk_0c;                        /* +0x0c [3] */
    SNDCommand *free_tail;              /* +0x10 [4] */
    u32 read_index;                     /* +0x14 [5] */
    u32 _unk_18;                        /* +0x18 [6] */
    u32 pending_count;                  /* +0x1c [7] */
} SNDCommandWork;

typedef struct SNDPlayerInfo {
    s16 track_no[SND_TRACK_COUNT];      /* +0x00..+0x1f */
    u32 active_flag;                    /* +0x20 */
} SNDPlayerInfo;

typedef struct SNDSharedWork {
    u32 finish_cmd_tag;                 /* +0x00 */
    u32 player_status;                  /* +0x04 */
    u16 channel_status;                 /* +0x08 */
    u16 capture_status;                 /* +0x0a */
    u8  _pad_0c[0x14];                  /* +0x0c..+0x1f */
    SNDPlayerInfo players[SND_PLAYER_COUNT]; /* +0x20..+0x25f */
    s16 global_vars[16];                /* +0x260..+0x27f */
} SNDSharedWork;

typedef struct SNDWaveArcLink {
    struct SNDWaveArc *wave_arc;        /* +0x00 */
    struct SNDWaveArcLink *next;        /* +0x04 */
} SNDWaveArcLink;

typedef struct SNDWaveArc {
    u8  _pad_00[0x18];                  /* +0x00..+0x17 */
    SNDWaveArcLink *top_link;           /* +0x18 */
} SNDWaveArc;

typedef struct SNDBankData {
    u8  _pad_00[0x18];                  /* +0x00..+0x17 */
    SNDWaveArcLink wave_arc_link[SND_BANK_WAVEARC_SLOTS]; /* +0x18..+0x37 */
} SNDBankData;

extern u32 DAT_02118600[];
extern SNDCommand *DAT_02118624[];

#define g_SndCmdFreeHead                DAT_02118600[0]
#define g_SndCmdFinishedTag             DAT_02118600[1]
#define g_SndCmdFreeTail                DAT_02118600[4]
#define g_SndCmdReadIndex               DAT_02118600[5]
#define g_SndCmdPendingCount            DAT_02118600[7]
#define SND_CMD_PTR(raw)                ((SNDCommand *)(raw))
#define g_SndCmdListRing                DAT_02118624

#define SND_BeginSleep                  FUN_02069964
#define SND_EndSleep                    FUN_02069978
#define SND_RecvCommandReply            FUN_02069a60
#define SND_GetFinishedCommandTag       FUN_0206a210
#define SND_InitSharedWork              FUN_0206a238
#define SND_DestroyBank                 FUN_0206a3f0

extern void FUN_02069964(void);
extern u32  FUN_02069978(void);
extern SNDCommand *FUN_02069a60(u32 flags);
extern u32  FUN_0206a210(void);
extern void FUN_0206a238(SNDSharedWork *work);
extern u32  FUN_0206a3f0(SNDBankData *bank);

/* ============================================================================
 * 12. TP (Touch Panel): 0x0206a998..0x0206b15c
 * ============================================================================ */

#define TP_PXI_TAG                      6
#define TP_PXI_CMD_SAMPLING             0x03000200u
#define TP_PXI_CMD_AUTO_START_BASE      0x03000300u
#define TP_REQUEST_COMMAND_SAMPLING     2
#define TP_REQUEST_COMMAND_AUTO_START   3
#define TP_RESULT_PXI_BUSY              4
#define TP_FLAG_SAMPLING                4u
#define TP_FLAG_AUTO_START              8u
#define TP_SCREEN_MAX_X                 255
#define TP_SCREEN_MAX_Y                 191

typedef struct TPData {
    u16 x;                              /* +0x00 */
    u16 y;                              /* +0x02 */
    u16 touch;                          /* +0x04 */
    u16 validity;                       /* +0x06 */
} TPData;

typedef struct TPCalibrateParam {
    u16 x0;                             /* +0x00 */
    u16 y0;                             /* +0x02 */
    u16 x_dot_size;                     /* +0x04 */
    u16 y_dot_size;                     /* +0x06 */
} TPCalibrateParam;

typedef struct TPCalibrateWork {
    s32 x0;                             /* +0x00 */
    s32 x_dot_size;                     /* +0x04 */
    s32 x_dot_size_inv;                 /* +0x08 */
    s32 y0;                             /* +0x0c */
    s32 y_dot_size;                     /* +0x10 */
    s32 y_dot_size_inv;                 /* +0x14 */
} TPCalibrateWork;

typedef struct TPWork {
    u16 initialized;                    /* +0x00 */
    u16 _pad_02;                        /* +0x02 */
    void (*callback)(s32, s32, s32);    /* +0x04 */
    u32 _unk_08;                        /* +0x08 */
    u32 _unk_0c;                        /* +0x0c */
    u16 sample_state;                   /* +0x10 */
    u16 _pad_12;                        /* +0x12 */
    u32 auto_buf;                       /* +0x14 */
    u8  _pad_18[0x1c];                  /* +0x18..+0x33 */
    u16 calibrate_flg;                  /* +0x34 */
    u16 _pad_36;                        /* +0x36 */
    u16 err_flg;                        /* +0x38 */
    u16 busy_flg;                       /* +0x3a */
} TPWork;

typedef struct OSUserInfoNvram {
    u8  _pad_00[0x58];                  /* +0x00..+0x57 */
    u16 tp_raw_x1;                      /* +0x58 */
    u16 tp_raw_y1;                      /* +0x5a */
    u8  tp_dx1;                         /* +0x5c */
    u8  tp_dy1;                         /* +0x5d */
    u16 tp_raw_x2;                      /* +0x5e */
    u16 tp_raw_y2;                      /* +0x60 */
    u8  tp_dx2;                         /* +0x62 */
    u8  tp_dy2;                         /* +0x63 */
} OSUserInfoNvram;

#define N5_HW_USER_INFO_NVRAM           ((const OSUserInfoNvram *)0x027ffc80u)

extern TPWork DAT_0211a144;
extern TPCalibrateWork DAT_0211a160;

#define g_TpWork                        DAT_0211a144
#define g_TpCalibrate                   DAT_0211a160

#define TPi_PxiCallback                 FUN_0206a718
#define TP_Init                         FUN_0206a998
#define TP_GetUserInfo                  FUN_0206aa10
#define TP_RequestSamplingAsync         FUN_0206accc
#define TP_RequestAutoSamplingStartAsync FUN_0206ad64
#define TP_CalcCalibrateParam           FUN_0206af70
#define TP_GetCalibratedPoint           FUN_0206b15c

extern void FUN_0206a718(void);
extern void FUN_0206a998(void);
extern s32  FUN_0206aa10(TPCalibrateParam *param);
extern void FUN_0206accc(void);
extern void FUN_0206ad64(s32 vcount, s32 freq);
extern s32  FUN_0206af70(TPCalibrateParam *param, s32 raw_x1, s32 raw_y1, s32 dx1, s32 dy1,
                         s32 raw_x2, s32 raw_y2, s32 dx2, s32 dy2);
extern void FUN_0206b15c(TPData *disp, const TPData *raw);

/* ============================================================================
 * 13. PM (Power Management): 0x0206b370..0x0206bbd4
 * ============================================================================ */

#define PM_PXI_TAG                      8
#define PM_REG_SLOT_COUNT               5
#define PM_RESULT_ERROR                 2u
#define PM_RESULT_INVALID_PARAM         0xffffu

#define PM_PXI_CMD_MASK                 0x7f00u
#define PM_PXI_CMD_SHIFT                8
#define PM_PXI_VAL_MASK                 0x00ffu
#define PM_PXI_CMD_READ_REG_MIN         0x70u
#define PM_PXI_CMD_READ_REG_MAX         0x74u
#define PM_PXI_CMD_BACKLIGHT_ACK        0x60u
#define PM_PXI_CMD_LED_ACK              0x62u
#define PM_PXI_CMD_BATTERY_ACK          0x67u

#define PM_TARGET_TOP                   0u
#define PM_TARGET_BOTTOM                1u
#define PM_TARGET_ALL                   2u

#define PM_CMD_BL_BOTTOM_ON             4u
#define PM_CMD_BL_BOTTOM_OFF            5u
#define PM_CMD_BL_TOP_ON                6u
#define PM_CMD_BL_TOP_OFF               7u
#define PM_CMD_BL_ALL_ON                8u
#define PM_CMD_BL_ALL_OFF               9u
#define PM_CMD_FORCE_POWER_OFF          0x0eu

#define PM_POWER_OFF_SPIN_CYCLES        0x00996a00u
#define PM_LCD_COOLDOWN_FRAMES          7u
#define PM_POWCNT1_LCD_BIT              0x0001u

typedef struct PMRegReadSlot {
    u16 done;                           /* +0x00 */
    u16 _pad_02;                        /* +0x02 */
    u16 *out_ptr;                       /* +0x04 */
} PMRegReadSlot;

typedef struct PMWork {
    u16 initialized;                    /* +0x00 */
    u16 _pad_02;                        /* +0x02 */
    s32 backlight_ack;                  /* +0x04 */
    s32 led_ack;                        /* +0x08 */
    s32 _unk_0c;                        /* +0x0c */
    u32 lcd_off_vcount;                 /* +0x10 */
    s32 saved_amp_gain;                 /* +0x14 */
    s32 _unk_18;                        /* +0x18 */
    s32 callback_ptr;                   /* +0x1c */
    s32 callback_arg;                   /* +0x20 */
    s32 _unk_24;                        /* +0x24 */
    u32 *battery_out;                   /* +0x28 */
} PMWork;

extern PMWork DAT_0211a180;
extern s32 DAT_0211a1ac;
extern PMRegReadSlot DAT_0211a1c4[];

#define g_PmWork                        DAT_0211a180
#define g_PmMutex                       DAT_0211a1ac
#define g_PmRegSlots                    DAT_0211a1c4

#define PMi_InvokeCallback              FUN_0206b330
#define PM_Init                         FUN_0206b370
#define PMi_CommonCallback              FUN_0206b414
#define PMi_SendPxiCommand              FUN_0206b570
#define PM_SetLEDPatternAsync           FUN_0206b6ec
#define PM_SetLEDPattern                FUN_0206b740
#define PM_SetBackLightAsync            FUN_0206b768
#define PM_SetBackLight                 FUN_0206b7e4
#define PM_ForceToPowerOffAsync         FUN_0206b80c
#define PM_ForceToPowerOff              FUN_0206b8b8
#define PMi_SetAmpGain                  FUN_0206b8e0
#define PM_GetBackLight                 FUN_0206b90c
#define PMi_SetLCDPower                 FUN_0206bbd4
#define PM_SetLCDPower                  FUN_0206bccc
#define PM_GetLCDPower                  FUN_0206bcec

extern void FUN_0206b330(u32 result);
extern void FUN_0206b370(void);
extern void FUN_0206b414(s32 tag, u32 data, s32 err);
extern u32  FUN_0206b570(u32 command, u32 callback, u32 arg);
extern void FUN_0206b6ec(s32 pattern, s32 callback, s32 arg);
extern void FUN_0206b740(s32 pattern);
extern u32  FUN_0206b768(u32 target, u32 enabled, u32 callback, u32 arg);
extern void FUN_0206b7e4(s32 target, s32 enabled);
extern s32  FUN_0206b80c(s32 callback, s32 arg);
extern s32  FUN_0206b8b8(void);
extern void FUN_0206b8e0(s32 gain);
extern void FUN_0206b90c(s32 *top_out, s32 *bottom_out);
extern s32  FUN_0206bbd4(s32 power_on, s32 led_pattern, s32 skip_wait, s32 sync_led);
extern s32  FUN_0206bccc(s32 power_on);
extern s32  FUN_0206bcec(void);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_NITRO_ARM_V5_H */
