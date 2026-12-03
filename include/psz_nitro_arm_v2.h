/* Clean-room structs, constants, hardware register helpers, and symbol bridges
 * for Phantasy Star Zero Batch 15C ARM-mode NitroSDK 4.2 subsystems
 * (0x02064d48..0x0206bf00): MI (DMA/WRAM/init), OS (IRQ, spin-lock, printf,
 * thread, message queue, mutex, arena, exception, timer/tick/alarm/valarm,
 * reset, VRAM exclusive, system), PXI, RTC, and PM (power management).
 */
#ifndef PSZ_NITRO_ARM_V2_H
#define PSZ_NITRO_ARM_V2_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Volatile primitive typedefs (keeps .c bodies W7-free) ---- */
typedef volatile u8  Vu8;
typedef volatile u16 Vu16;
typedef volatile u32 Vu32;
typedef volatile s32 Vs32;
typedef volatile u64 Vu64;

/* ---- Variadic argument helper for ARM9 EABI stack layout ---- */
typedef char *OSVaList;
#define OS_VA_START(parm)                       ((OSVaList)(((u32)(&(parm)) & ~3u) + 4u))

/* ---- Hardware MMIO registers & shared system work regions ---- */
#define HW_REG_DMA_BASE                         0x040000b0u
#define HW_REG_TM0CNT_L_ADDR                    0x04000100u
#define HW_REG_IME_ADDR                         0x04000208u
#define HW_REG_IE_ADDR                          0x04000210u
#define HW_REG_IF_ADDR                          0x04000214u
#define HW_REG_WRAMCNT_ADDR                     0x04000247u
#define HW_REG_POWCNT1_ADDR                     0x04000304u
#define HW_REG_GXSTAT_ADDR                      0x04000600u

#define HW_REG_WRAMCNT                          (*(u8 *)HW_REG_WRAMCNT_ADDR)
#define HW_REG_TM0CNT_L                         (*(u16 *)HW_REG_TM0CNT_L_ADDR)
#define HW_REG_TM0CNT_L_VOL                     (*(Vu16 *)HW_REG_TM0CNT_L_ADDR)
#define HW_REG_IME                              (*(Vu16 *)HW_REG_IME_ADDR)
#define HW_REG_IE                               (*(Vu32 *)HW_REG_IE_ADDR)
#define HW_REG_IF                               (*(Vu32 *)HW_REG_IF_ADDR)
#define HW_REG_POWCNT1                          (*(Vu16 *)HW_REG_POWCNT1_ADDR)
#define HW_REG_GXSTAT                           (*(Vu32 *)HW_REG_GXSTAT_ADDR)

#define HW_DMA_CNT_PTR(ch)                      ((Vu32 *)(((ch) * 3 + 2) * 4u + HW_REG_DMA_BASE))
#define HW_DMA_CNT_SIGNED_PTR(ch)               ((Vs32 *)(HW_REG_DMA_BASE + (((ch) * 3 + 2) << 2)))
#define HW_DMA_CNT_HI_PTR(ch)                   ((Vu16 *)(HW_REG_DMA_BASE + (((ch) * 6 + 5) << 1)))
#define HW_DMA_REG_WORDS(ch)                    ((Vs32 *)(HW_REG_DMA_BASE + (ch) * 0xcu))

#define HW_DTCM_IRQ_QUEUE_ADDR                  0x027e0060u
#define HW_SHARED_BASE_ADDR                     0x027ffc00u
#define HW_MAC_ADDRESS_ADDR                     0x027ffcf4u
#define HW_EXCP_VECTOR_ADDR                     0x027ffd9cu
#define HW_ARENA_LO_TABLE_ADDR                  0x027ffda0u
#define HW_ARENA_HI_TABLE_ADDR                  0x027ffdc4u
#define HW_CARD_LOCK_BUF_ADDR                   0x027fffe0u
#define HW_CTRDG_LOCK_BUF_ADDR                  0x027fffe8u

/* ---- Codegen-neutral macro helpers (keeps .c bodies E1/E2/E4/W7/W15-free) ---- */
#define NITRO_BOOL(expr)                        ((expr) != 0)
#define NITRO_SEL_BIT(val, mask)                (((val) & (mask)) ? 1 : 0)
#define NITRO_SEL_ONE_OR_ZERO(cond)             ((cond) ? 1 : 0)
#define NITRO_PTR(addr)                         ((void *)(addr))
#define NITRO_U32(val)                          ((u32)(val))
#define NITRO_S32(val)                          ((s32)(val))
#define NITRO_U16(val)                          ((u16)(val))
#define NITRO_S64(val)                          ((s64)(val))
#define NITRO_VOL_U32_PTR(addr)                 ((Vu32 *)(addr))
#define NITRO_U32_PTR(addr)                     ((u32 *)(addr))
#define NITRO_S32_PTR(addr)                     ((s32 *)(addr))

/* MI DMA helpers */
#define MI_DMA_ENABLE_BIT                       0x80000000u
#define MI_DMA_32BIT_MODE                       0x84000000u
#define MI_DMA_CARD_MODE                        0xaf000001u
#define MI_DMA_WORKAROUND_CTRL                  0x81400001u
#define MI_DMA_STOP_TIMING_MASK                 0x3a00u
#define MI_DMA_STOP_ENABLE_MASK                 0x8000u
#define MI_DMA_GXFIFO_IRQ_MASK                  0x00200000u
#define MI_DMA_GXFIFO_MODE_MASK                 0xc0000000u
#define MI_DMA_CARD_DIR_FLAG                    0x01000000u
#define MI_WRAM_ARM7_ALL                        3u

#define MI_IS_DMA_BUSY(reg_ptr)                 ((*(reg_ptr) & MI_DMA_ENABLE_BIT) != 0)
#define MI_DMA_STOP_SYNC_READ(reg_ptr)          do { u16 _d1 = *(reg_ptr); u16 _d2 = *(reg_ptr); } while (0)
#define MI_DMA0_WORKAROUND(ch)                  do { \
        Vs32 *_dm0 = HW_DMA_REG_WORDS(ch); \
        *HW_DMA_REG_WORDS(ch) = 0; \
        _dm0[1] = 0; \
        _dm0[2] = (s32)MI_DMA_WORKAROUND_CTRL; \
    } while (0)

/* OS IRQ & DTCM helpers */
#define OS_IRQ_TABLE_COUNT                      22
#define OS_IRQ_DMA_FIRST                        8
#define OS_IRQ_DMA_LAST                         11
#define OS_IRQ_TIMER_FIRST                      3
#define OS_IRQ_TIMER_LAST                       6
#define OS_IRQ_VBLANK_BIT                       0x00000001u
#define OS_IRQ_VCOUNT_BIT                       0x00000004u
#define OS_IRQ_TIMER0_BIT                       0x00000008u
#define OS_IRQ_TIMER1_BIT                       0x00000010u
#define OS_IRQ_CHECK_OFFSET                     0x3ff8u
#define OS_IRQ_STACK_TOP_OFFSET                 0x3f80u
#define OS_IRQ_STACK_TOP_MAGIC                  0xfddb597du
#define OS_IRQ_STACK_BOT_MAGIC                  0x7bf9dd5bu

#define OS_DTCM_IRQ_CHECK()                     (*(Vs32 *)((u32)g_OSDtcmBase + OS_IRQ_CHECK_OFFSET))
#define OS_DTCM_IRQ_QUEUE_WORDS()               ((Vu32 *)HW_DTCM_IRQ_QUEUE_ADDR)
#define OS_IRQ_STACK_SET_CHECKERS()             do { \
        u32 _dtcm_base = (u32)g_OSDtcmBase; \
        *(Vu32 *)(_dtcm_base + OS_IRQ_STACK_TOP_OFFSET - 4u) = OS_IRQ_STACK_TOP_MAGIC; \
        *(Vu32 *)(_dtcm_base + OS_IRQ_STACK_TOP_OFFSET - (u32)g_OSIrqStackSize) = OS_IRQ_STACK_BOT_MAGIC; \
    } while (0)
#define OS_IME_BARRIER(ime_ptr)                 ((void)*(ime_ptr))

/* OS Console / Arena / Exception / Tick / Alarm constants & helpers */
#define OS_CONSOLE_NITRO_RETAIL_4MB             0x82000001u
#define OS_CONSOLE_SIZE_MASK                    3u
#define OS_CONSOLE_SIZE_4MB                     1u
#define OS_ARENA_MAIN                           0u
#define OS_ARENA_MAINEX                         2u
#define OS_ARENA_ITCM                           3u
#define OS_ARENA_DTCM                           4u
#define OS_ARENA_SHARED                         5u
#define OS_ARENA_WRAM_MAIN                      6u
#define OS_ARENA_MAINEX_LO_DEFAULT              0x023e0000u
#define OS_ARENA_MAINEX_PROT_ADDR               0x023e0021u
#define OS_ARENA_ITCM_LO_DEFAULT                0x01ff83c0u
#define OS_ARENA_DTCM_LO_DEFAULT                0x027e0080u
#define OS_ARENA_SHARED_LO_DEFAULT              0x027ff000u
#define OS_ARENA_WRAM_MAIN_LO_DEFAULT           0x037f8000u

#define OS_ARENA_HI_SLOT(id)                    (*(Vu32 *)(HW_ARENA_HI_TABLE_ADDR + (id) * 4u))
#define OS_ARENA_LO_SLOT(id)                    (*(Vu32 *)(HW_ARENA_LO_TABLE_ADDR + (id) * 4u))
#define OS_ARENA_HI_READ(id)                    (*(u32 *)((id) * 4u + HW_ARENA_HI_TABLE_ADDR))
#define OS_ARENA_LO_READ(id)                    (*(u32 *)((id) * 4u + HW_ARENA_LO_TABLE_ADDR))

#define OS_EXCP_RANGE_LO                        0x02600000u
#define OS_EXCP_RANGE_HI                        0x02800000u
#define OS_EXCP_VECTOR_WORD                     (*(u32 *)HW_EXCP_VECTOR_ADDR)
#define OS_DTCM_EXCP_HANDLER_INDEX              0x3f7
#define OS_EXCP_HANDLER_ADDR                    ((u32)OSi_ExceptionHandler)
#define OS_MAIN_ARENA_EX_LO_ADDR                ((u32)g_OSMainArenaExLoSym)
#define OS_MAIN_ARENA_LO_ADDR                   ((u32)g_OSMainArenaLoSym)
#define OS_IRQ_FN_FROM_WORD(w)                  ((OSIrqFunction)(w))
#define OS_IRQ_FN_FROM_CB(cb)                   ((OSIrqFunction)(cb))
#define OS_LOCK_WORD_PTR(addr)                  ((OSLockWord *)(addr))
#define OS_RESET_PXI_TAG_VAL                    12
#define PXI_PROC_ARM7                           1
#define PXI_PROC_ARM9                           0
#define PM_SLEEP_LED_BLINK_LOW                  2
#define PM_SLEEP_LCD_OFF                        0
#define PM_WAIT_SYNC                            1
#define PM_NO_SKIP_WAIT                         0

#define OS_THREAD_STATE_WAITING                 0u
#define OS_THREAD_STATE_READY                   1u
#define OS_THREAD_STATE_TERMINATED              2u
#define OS_MESSAGE_BLOCK                        1
#define OS_SCHEDULER_LOCK_MAX                   0xffffffffu
#define OS_SPRINTF_MAX_LEN                      0x7fffffffu
#define OS_TICK_HI_MASK                         0x0000ffffffffffffULL
#define OS_TICK_OVERFLOW_SIGN_BIT               0x8000u
#define OS_ALARM_TIMER_INDEX                    1
#define OS_RESET_PXI_TAG                        12
#define OS_RESET_PXI_CMD_MASK                   0x7f00
#define OS_RESET_PXI_CMD_SHIFT                  8
#define OS_RESET_PXI_CMD_RESET                  0x10
#define OS_MAC_ADDRESS_LEN                      6u
#define OS_VRAM_BANK_COUNT                      9
#define OS_VRAM_BANK_MASK                       0x1ffu
#define OS_CLZ_TOP_BIT                          0x1f

#define OS_ALARM_SET_PERIOD(alarm_p, val)       (*(s64 *)&(alarm_p)->period_lo = (val))

/* PXI helpers */
#define PXI_SHARED_CALLBACK_READY               ((PXISharedWork *)HW_SHARED_BASE_ADDR)
#define PXI_CALLBACK_READY_WORDS                ((u32 *)HW_SHARED_BASE_ADDR)
#define PXI_CALLBACK_READY_WORD_IDX             (0x388 / 4)

/* RTC constants & helpers */
#define RTC_RESULT_SUCCESS                      0
#define RTC_RESULT_BUSY                         1
#define RTC_RESULT_SEND_ERROR                   3
#define RTC_OP_GET_DATE                         0
#define RTC_OP_GET_TIME                         1
#define RTC_PXI_CMD_READ_DATETIME               16
#define RTC_PXI_CMD_READ_DATE                   17
#define RTC_PXI_CMD_READ_TIME                   18
#define RTC_PXI_CMD_READ_STATUS2                39
#define RTC_SECONDS_PER_DAY                     86400LL
#define RTC_BCD_NIBBLE_COUNT                    8
#define RTC_EPOCH_YEAR_BASE                     2000
#define RTC_RES_FROM_SEND(sent)                 ((sent) != 0 ? RTC_RESULT_SUCCESS : RTC_RESULT_SEND_ERROR)

/* PM constants & helpers */
#define PM_RESULT_SUCCESS                       0u
#define PM_RESULT_BUSY                          1u
#define PM_RESULT_ERROR                         65535u
#define PM_PXI_CMD_SLEEP_PRE                    0x03006000u
#define PM_PXI_CMD_SLEEP_TRIGGER_BASE           0x02006100u
#define PM_PXI_CMD_READ_REG_BASE                0x03006500u
#define PM_PXI_CMD_LED_PATTERN_BASE             0x03006600u
#define PM_PXI_CMD_PARAM_BASE                   0x01010000u
#define PM_IRQ_DISABLED_CPSR_FLAG               128u
#define PM_PMIC_REG_CONTROL                     0
#define PM_PMIC_REG_OP_AMP                      2u
#define PM_PMIC_CTRL_BACKLIGHT_TOP              8u
#define PM_PMIC_CTRL_BACKLIGHT_BOTTOM           4u
#define PM_LCD_POWER_BIT                        1u
#define PM_LED_ON_MODE                          1u
#define PM_LED_BLINK_LOW_MODE                   2u
#define PM_LED_BLINK_HIGH_MODE                  3u
#define PM_UTIL_LED_ON                          1u
#define PM_UTIL_LED_BLINK_HIGH                  2u
#define PM_UTIL_LED_BLINK_LOW                   3u
#define PM_LCD_SWITCH_ON                        1
#define PM_LCD_POWER_ARG_SELECT(sw)             ((sw) == PM_LCD_SWITCH_ON ? (sw) : 0)
#define PM_IS_WAITING_SLEEP_ACK(work)           ((work).sleep_ack == 0)

/* ============================================================================
 * NitroSDK 4.2 Types
 * ========================================================================== */

typedef void (*MIDmaCallback)(void *);
typedef void (*OSIrqFunction)(void);
typedef void (*OSIrqCallback)(void *);
typedef void (*OSLockCallback)(void);
typedef void (*OSThreadDestructor)(void *);
typedef void (*OSAlarmHandler)(void *);
typedef void (*PXIFifoCallback)(int tag, u32 data, int err);
typedef void (*RTCCallback)(int result, void *arg);
typedef void (*PMCallback)(u32 result, void *arg);
typedef void (*PMSleepCallback)(void *arg);

/* MI GX FIFO DMA state (0x021180f8) */
typedef struct MiGxDmaState {
    s32 busy;                           /* +0x00 */
    s32 _pad04[3];                      /* +0x04..+0x0f */
    MIDmaCallback callback;             /* +0x10 */
    void *callback_arg;                 /* +0x14 */
    u32 saved_fifo_mode;                /* +0x18 */
    OSIrqFunction saved_irq_handler;    /* +0x1c */
} MiGxDmaState;

/* OS IRQ callback table entry (0x02118118 DMA[4], 0x02118148 Timer[4]) */
typedef struct OSIrqCallbackInfo {
    OSIrqCallback func;                 /* +0x00 */
    u32 enable;                         /* +0x04 */
    void *arg;                          /* +0x08 */
} OSIrqCallbackInfo;

/* OS spin-lock word (8 bytes) */
typedef struct OSLockWord {
    u32 lock_flag;                      /* +0x00 */
    u16 owner_id;                       /* +0x04 */
    u16 extension;                      /* +0x06 */
} OSLockWord;

/* Forward declarations for OS thread / queue / mutex */
typedef struct OSThread OSThread;
typedef struct OSMutex OSMutex;

typedef struct OSThreadQueue {
    OSThread *head;                     /* +0x00 */
    OSThread *tail;                     /* +0x04 */
} OSThreadQueue;

typedef struct OSThreadLink {
    OSThread *prev;                     /* +0x00 */
    OSThread *next;                     /* +0x04 */
} OSThreadLink;

typedef struct OSMutexLink {
    OSMutex *next;                      /* +0x00 */
    OSMutex *prev;                      /* +0x04 */
} OSMutexLink;

typedef struct OSMutexQueue {
    OSMutex *head;                      /* +0x00 */
    OSMutex *tail;                      /* +0x04 */
} OSMutexQueue;

struct OSMutex {
    OSThreadQueue queue;                /* +0x00 */
    OSThread *thread;                   /* +0x08 */
    s32 count;                          /* +0x0c */
    OSMutexLink link;                   /* +0x10 */
};

struct OSThread {
    u32 context[25];                    /* +0x00..+0x63 */
    u32 state;                          /* +0x64 (OS_THREAD_STATE_*) */
    OSThread *next;                     /* +0x68 */
    u32 id;                             /* +0x6c */
    u32 priority;                       /* +0x70 */
    void *profiler;                     /* +0x74 */
    OSThreadQueue *queue;               /* +0x78 */
    OSThreadLink link;                  /* +0x7c (+0x7c prev, +0x80 next) */
    OSMutex *mutex;                     /* +0x84 */
    OSMutexQueue mutex_queue;           /* +0x88 (+0x88 head, +0x8c tail) */
    u32 _pad90[3];                      /* +0x90..+0x9b */
    OSThreadQueue join_queue;           /* +0x9c */
    u32 _pada4[3];                      /* +0xa4..+0xaf */
    void *alarm_for_sleep;              /* +0xb0 */
    OSThreadDestructor destructor;      /* +0xb4 */
};

/* OS global thread scheduler table (0x0211817c) */
typedef struct OSThreadInfo {
    u32 is_need_rescheduling;           /* +0x00 */
    u32 scheduler_lock;                 /* +0x04 */
    OSThread **current_ptr;             /* +0x08 */
    s32 thread_available;               /* +0x0c (0x02118188) */
    u32 _pad10[4];                      /* +0x10..+0x1f */
    u32 max_seq_id;                     /* +0x20 */
    u32 _pad24;                         /* +0x24 */
    OSThread *current;                  /* +0x28 (0x021181a4) */
    OSThread *list;                     /* +0x2c */
} OSThreadInfo;

/* Sub-view anchored at 0x021181a0 (used by OS_UnlockMutex / OS_TryLockMutex) */
typedef struct OSCurrentThreadSlot {
    u32 _pad00;                         /* +0x00 */
    OSThread *current;                  /* +0x04 (0x021181a4) */
} OSCurrentThreadSlot;

/* OS message queue (0x20 bytes) */
typedef struct OSMessageQueue {
    OSThreadQueue queue_send;           /* +0x00 */
    OSThreadQueue queue_receive;        /* +0x08 */
    void **msg_array;                   /* +0x10 */
    s32 msg_count;                      /* +0x14 */
    s32 first_index;                    /* +0x18 */
    s32 used_count;                     /* +0x1c */
} OSMessageQueue;

/* OS arena configuration flags (0x021183f8) */
typedef struct OSArenaConfig {
    s32 main_arena_ready;               /* +0x00 */
    s32 extended_main_enabled;          /* +0x04 */
} OSArenaConfig;

/* OS heap doubly-linked cell header */
typedef struct OSHeapCell {
    struct OSHeapCell *next;            /* +0x00 */
    struct OSHeapCell *prev;            /* +0x04 */
} OSHeapCell;

/* OS exception handler work (0x02118424) */
typedef struct OSExceptionState {
    u32 saved_vector;                   /* +0x00 */
    u32 user_handler;                   /* +0x04 */
    u32 user_arg;                       /* +0x08 */
} OSExceptionState;

/* OS tick state (0x021184d4) */
typedef struct OSTickState {
    u16 initialized;                    /* +0x00 */
    u16 _pad02;                         /* +0x02 */
    u32 _pad04;                         /* +0x04 */
    Vu64 upper_count;                   /* +0x08 */
} OSTickState;

/* OS alarm subsystem state (0x021184e4) */
typedef struct OSAlarmWork {
    u16 initialized;                    /* +0x00 */
    u16 _pad02;                         /* +0x02 */
    void *head;                         /* +0x04 */
    void *tail;                         /* +0x08 */
} OSAlarmWork;

/* OS alarm instance (0x2c bytes) */
typedef struct OSAlarm {
    OSAlarmHandler handler;             /* +0x00 */
    void *arg;                          /* +0x04 */
    u32 tag;                            /* +0x08 */
    u32 fire_lo;                        /* +0x0c */
    u32 fire_hi;                        /* +0x10 */
    struct OSAlarm *prev;               /* +0x14 */
    struct OSAlarm *next;               /* +0x18 */
    u32 period_lo;                      /* +0x1c */
    u32 period_hi;                      /* +0x20 */
    u32 start_lo;                       /* +0x24 */
    u32 start_hi;                       /* +0x28 */
} OSAlarm;

/* OS V-Count alarm subsystem state (0x021184f0) */
typedef struct OSVAlarmWork {
    u16 initialized;                    /* +0x00 */
    u16 _pad02;                         /* +0x02 */
    void *head;                         /* +0x04 */
    void *tail;                         /* +0x08 */
    s32 prev_vcount;                    /* +0x0c */
    s32 prev_frame;                     /* +0x10 */
} OSVAlarmWork;

/* OS PXI reset state (0x02118504) */
typedef struct OSResetState {
    u16 reset_received;                 /* +0x00 */
    u16 initialized;                    /* +0x02 */
} OSResetState;

/* PXI shared callback-ready bitmap at 0x027ffc00 */
typedef struct PXISharedWork {
    u8 _pad00[0x388];                   /* +0x000..+0x387 */
    u32 callback_ready_bits[4];         /* +0x388..+0x397 */
} PXISharedWork;

/* RTC calendar date & time structures */
typedef struct RTCDate {
    u32 year;                           /* +0x00 (0..99, offset from 2000) */
    u32 month;                          /* +0x04 (1..12) */
    u32 day;                            /* +0x08 (1..31) */
    u32 week;                           /* +0x0c (0..6, Sunday=0) */
} RTCDate;

typedef struct RTCTime {
    u32 hour;                           /* +0x00 (0..23) */
    u32 minute;                         /* +0x04 (0..59) */
    u32 second;                         /* +0x08 (0..59) */
} RTCTime;

/* RTC driver work block (0x021185a4) */
typedef struct RTCWork {
    u32 _pad00[3];                      /* +0x00..+0x0b */
    s32 lock_state;                     /* +0x0c */
    RTCCallback callback;               /* +0x10 */
    void *buffer_ptr;                   /* +0x14 */
    void *buffer_ptr2;                  /* +0x18 */
    void *callback_arg;                 /* +0x1c */
    s32 sequence_kind;                  /* +0x20 */
    s32 sequence_step;                  /* +0x24 */
    u32 _pad28;                         /* +0x28 */
    s32 sync_result;                    /* +0x2c */
} RTCWork;

/* PM sleep callback node */
typedef struct PMSleepCallbackInfo {
    PMSleepCallback callback;           /* +0x00 */
    void *arg;                          /* +0x04 */
    struct PMSleepCallbackInfo *next;   /* +0x08 */
} PMSleepCallbackInfo;

/* PM driver work block (0x0211a180) */
typedef struct PMWork {
    u16 initialized;                    /* +0x00 */
    u16 _pad02;                         /* +0x02 */
    Vs32 sleep_ack;                     /* +0x04 */
    s32 wakeup_ack;                     /* +0x08 */
    PMSleepCallbackInfo *pre_sleep;     /* +0x0c (0x0211a18c) */
    u32 lcd_off_vcount;                 /* +0x10 */
    u32 saved_op_amp;                   /* +0x14 */
    PMSleepCallbackInfo *post_sleep;    /* +0x18 (0x0211a198) */
    Vu32 lock_busy;                     /* +0x1c (0x0211a19c) */
    PMCallback callback;                /* +0x20 */
    void *callback_arg;                 /* +0x24 */
} PMWork;

/* PMIC register async read slot (0x0211a1c4) */
typedef struct PMRegReadSlot {
    u16 ready;                          /* +0x00 */
    u16 _pad02;                         /* +0x02 */
    u16 *out_ptr;                       /* +0x04 */
} PMRegReadSlot;

/* ============================================================================
 * Global Symbol Bridges (exact twin relocation symbol names preserved)
 * ========================================================================== */

#define g_MiGxDmaState                          DAT_021180f8
#define g_OSDtcmBase                            DAT_027e0000
#define g_OSIrqThreadQueue                      DAT_027e0060
#define g_OSIrqCallbackTable                    DAT_02118118
#define g_OSTimerCallbackTable                  DAT_02118148
#define g_OSIrqStackSize                        DAT_00000800
#define g_OSCartridgeUnlockCb                   DAT_0206613c
#define g_OSCardLockCb                          DAT_0206618c
#define g_OSCardUnlockCb                        DAT_020661a4
#define g_OSThreadInfo                          DAT_0211817c
#define g_OSThreadInfoRef                       D_0211817c
#define g_OSThreadAvailable                     DAT_02118188
#define g_OSConsoleType                         DAT_020f9728
#define g_OSCurrentThreadSlot                   DAT_021181a0
#define g_OSMainArenaExLoSym                    DAT_0200002b
#define g_OSMainArenaLoSym                      DAT_021a1aa0
#define g_OSArenaConfig                         DAT_021183f8
#define g_OSExceptionState                      DAT_02118424
#define g_OSDtcmExceptionTable                  DAT_027e3000
#define g_OSTimerReservedMask                   DAT_021184d0
#define g_OSTickState                           DAT_021184d4
#define g_OSAlarmWork                           DAT_021184e4
#define g_OSAlarmWorkRef                        D_021184e4
#define g_OSVAlarmWork                          D_021184f0
#define g_OSResetState                          D_02118504
#define g_OSVramExclusiveMaskInit               G_02118508
#define g_OSVramExclusiveOwnersInit             G_0211850C
#define g_OSVramExclusiveMask                   DAT_02118508
#define g_OSVramExclusiveOwners                 DAT_0211850c
#define g_PXIFifoCallbacks                      DAT_02118524
#define g_RTCWork                               DAT_021185a4
#define g_RTCWorkRef                            D_021185a4
#define g_PMWork                                DAT_0211a180
#define g_PMWorkRef                             data_0211a180
#define g_PMLockBusy                            DAT_0211a19c
#define g_PMRegReadSlots                        DAT_0211a1c4
#define g_PMPreSleepList                        DAT_0211a18c
#define g_PMPostSleepList                       DAT_0211a198

extern MiGxDmaState DAT_021180f8;
extern Vu32 DAT_027e0000[];
extern OSThreadQueue DAT_027e0060;
extern OSIrqCallbackInfo DAT_02118118[];
extern OSIrqCallbackInfo DAT_02118148[];
extern u8 DAT_00000800[];
extern void DAT_0206613c(void);
extern void DAT_0206618c(void);
extern void DAT_020661a4(void);
extern OSThreadInfo DAT_0211817c;
extern OSThreadInfo D_0211817c;
extern s32 DAT_02118188[];
extern u32 DAT_020f9728;
extern OSCurrentThreadSlot DAT_021181a0;
extern u8 DAT_0200002b[];
extern u8 DAT_021a1aa0[];
extern OSArenaConfig DAT_021183f8;
extern OSExceptionState DAT_02118424;
extern u32 DAT_027e3000[];
extern u16 DAT_021184d0;
extern OSTickState DAT_021184d4;
extern OSAlarmWork DAT_021184e4;
extern OSAlarmWork D_021184e4;
extern OSVAlarmWork D_021184f0;
extern OSResetState D_02118504;
extern u32 G_02118508[];
extern u16 G_0211850C[];
extern u32 DAT_02118508;
extern u16 DAT_0211850c[];
extern PXIFifoCallback DAT_02118524[];
extern RTCWork DAT_021185a4;
extern RTCWork D_021185a4;
extern PMWork DAT_0211a180;
extern PMWork data_0211a180;
extern Vu32 DAT_0211a19c;
extern PMRegReadSlot DAT_0211a1c4[];
extern PMSleepCallbackInfo *DAT_0211a18c[];
extern PMSleepCallbackInfo *DAT_0211a198[];

/* ============================================================================
 * Function Bridges & Prototypes — Batch 15C Targets + Direct Callees
 * ========================================================================== */

/* ---- MI: Memory Interface ---- */
#define MIi_DmaSetParams_wait_noInt             FUN_01ff8000
#define MIi_DmaSetParams                        FUN_01ff8040
#define MI_SetWramBank                          FUN_02064d48
#define MI_DmaCopy32                            FUN_02064dd8
#define MI_DmaCopy16                            FUN_02064e48
#define MI_WaitDma                              FUN_02065010
#define MI_StopDma                              FUN_02065078
#define MIi_CheckAnotherAutoDMA                 FUN_020650f4
#define MIi_CheckDma0SourceAddress              FUN_02065178
#define MIi_DmaCallbackForSendGXCommand         FUN_02065370
#define MIi_DmaCallbackForSendGXCommandFast     FUN_02065488
#define MI_CardDmaCopy32                        FUN_02065a0c
#define MI_Init                                 FUN_02065a80

extern void FUN_01ff8000(u32 dma_no, const void *src, void *dest, u32 ctrl);
extern void FUN_01ff8040(u32 dma_no, const void *src, void *dest, u32 ctrl);
extern void FUN_02064d48(u32 bank);
extern void FUN_02064dd8(u32 dma_no, const void *src, void *dest, u32 size);
extern void FUN_02064e48(u32 dma_no, const void *src, void *dest, u32 size);
extern void FUN_02065010(u32 dma_no);
extern void FUN_02065078(u32 dma_no);
extern void FUN_020650f4(u32 dma_no, u32 mode);
extern void FUN_02065178(u32 dma_no, const void *src, u32 size, u32 dir);
extern void FUN_02065370(void);
extern void FUN_02065488(void);
extern s32 FUN_02065904(u32 data, OSLockWord *dest);
extern void FUN_02065a0c(u32 dma_no, const void *src, void *dest, u32 size);
extern void FUN_02065a80(void);

/* ---- OS: IRQ ---- */
#define OS_WaitIrq                              FUN_02065a98
#define OSi_InitIrqQueue                        FUN_02065c18
#define OS_SetIrqFunction                       FUN_02065c30
#define OS_GetIrqFunction                       FUN_02065cb8
#define OSi_EnterDmaCallback                    FUN_02065d44
#define OSi_EnterTimerCallback                  FUN_02065d8c
#define OS_SetIrqMask                           FUN_02065dd4
#define OS_EnableIrqMask                        FUN_02065e00
#define OS_DisableIrqMask                       FUN_02065e30
#define OS_ResetRequestIrqMask                  FUN_02065e60
#define OS_SetIrqStackChecker                   FUN_02065e8c

extern void FUN_02065a98(s32 clear, u32 irq_flags);
extern void FUN_02065c18(void);
extern void FUN_02065c30(u32 irq_mask, OSIrqFunction handler);
extern OSIrqFunction FUN_02065cb8(u32 irq_mask);
extern void FUN_02065d44(u32 dma_no, OSIrqCallback callback, void *arg);
extern void FUN_02065d8c(u32 timer_no, OSIrqCallback callback, void *arg);
extern u32 FUN_02065dd4(u32 mask);
extern u32 FUN_02065e00(u32 mask);
extern u32 FUN_02065e30(u32 mask);
extern u32 FUN_02065e60(u32 mask);
extern void FUN_02065e8c(void);

/* ---- OS: SpinLock ---- */
#define OSi_DoLockByWord                        FUN_02065f8c
#define OS_LockByWord                           FUN_02065fd8
#define OSi_DoUnlockByWord                      FUN_02065fe8
#define OS_UnlockByWord                         FUN_0206605c
#define OSi_DoTryLockByWord                     FUN_0206606c
#define OS_UnlockCartridge                      FUN_020660d8
#define OS_TryLockCartridge                     FUN_02066104
#define OSi_CartridgeLockCallback               FUN_02066124
#define OS_LockCard                             FUN_02066154
#define OS_UnlockCard                           FUN_02066170
#define OS_ReadOwnerOfLockWord                  FUN_020661bc

extern s32 FUN_02065f8c(u32 lock_id, OSLockWord *lockp, OSLockCallback ctrl_fn, s32 disable_fiq);
extern s32 FUN_02065fd8(u32 lock_id, OSLockWord *lockp, OSLockCallback ctrl_fn);
extern s32 FUN_02065fe8(u32 lock_id, OSLockWord *lockp, OSLockCallback ctrl_fn, s32 disable_fiq);
extern s32 FUN_0206605c(u32 lock_id, OSLockWord *lockp, OSLockCallback ctrl_fn);
extern s32 FUN_0206606c(u32 lock_id, OSLockWord *lockp, OSLockCallback ctrl_fn, s32 disable_fiq);
extern s32 FUN_020660d8(u32 lock_id);
extern s32 FUN_02066104(u32 lock_id);
extern void FUN_02066124(void);
extern s32 FUN_02066154(u32 lock_id);
extern s32 FUN_02066170(u32 lock_id);
extern u16 FUN_020661bc(const OSLockWord *lockp);

/* ---- OS: Printf (OS_SNPrintf is already bridged in nitro_sdk.h) ---- */
#define OS_SPrintf                              FUN_02066274
#define OS_VSPrintf                             FUN_0206629c
#define OS_VSNPrintf                            FUN_020662dc
#define STD_TVSNPrintf                          FUN_0206c83c

extern int FUN_02066274(char *dst, const char *fmt, ...);
extern int FUN_0206629c(char *dst, const char *fmt, OSVaList vlist);
extern int FUN_020662dc(char *dst, u32 len, const char *fmt, OSVaList vlist);
extern int FUN_0206c83c(char *dst, u32 len, const char *fmt, OSVaList vlist);

/* ---- OS: Thread ---- */
#define OSi_GetUnusedThreadId                   FUN_020662e8
#define OSi_InsertLinkToQueue                   FUN_02066300
#define OSi_RemoveSpecifiedThreadFromQueue      FUN_020663ac
#define OSi_RemoveMutexLinkFromQueue            FUN_02066400
#define OSi_InsertThreadToList                  FUN_02066430
#define OSi_RemoveThreadFromList                FUN_02066490
#define OSi_RescheduleThread                    FUN_020664d8
#define OS_IsThreadAvailable                    FUN_020666e8
#define OS_ExitThread                           FUN_020667f4
#define OSi_KillThreadWithPriority              FUN_02066814
#define OSi_ExitThread_ArgSpecified             FUN_02066870
#define OSi_ExitThread_Destroy                  FUN_020668a8
#define OS_CancelThreadAlarm                    FUN_02066980
#define OS_JoinThread                           FUN_02066998
#define OS_IsThreadTerminated                   FUN_020669c8
#define OS_SleepThread                          FUN_020669dc
#define OS_WakeupThread                         FUN_02066a2c
#define OS_SelectThread                         FUN_02066abc
#define OS_GetThreadPriority                    FUN_02066c60
#define OS_DisableScheduler                     FUN_02066d68
#define OS_EnableScheduler                      FUN_02066d9c
#define OS_SetThreadDestructor                  FUN_02066dd0

extern u32 FUN_020662e8(void);
extern void FUN_02066300(OSThreadQueue *queue, OSThread *thread);
extern OSThread *FUN_020663ac(OSThreadQueue *queue, OSThread *target);
extern OSMutex *FUN_02066400(OSMutexQueue *queue);
extern void FUN_02066430(OSThread *thread);
extern void FUN_02066490(OSThread *thread);
extern void FUN_020664d8(void);
extern s32 FUN_020666e8(void);
extern void FUN_020667f4(void);
extern void FUN_02066814(OSThread *thread, void *arg);
extern void FUN_02066870(void *arg);
extern void FUN_020668a8(void);
extern void FUN_02066980(OSThread *thread);
extern void FUN_02066998(OSThread *thread);
extern s32 FUN_020669c8(const OSThread *thread);
extern void FUN_020669dc(OSThreadQueue *queue);
extern void FUN_02066a2c(OSThreadQueue *queue);
extern OSThread *FUN_02066abc(void);
extern u32 FUN_02066c60(const OSThread *thread);
extern u32 FUN_02066d68(void);
extern u32 FUN_02066d9c(void);
extern void FUN_02066dd0(OSThread *thread, OSThreadDestructor dtor);

/* ---- OS: Console / MessageQueue / Mutex ---- */
#define OS_IsRunOnEmulator                      FUN_02066eec
#define OS_GetConsoleType                       FUN_02066ef4
#define OS_InitMessageQueue                     FUN_02066f0c
#define OS_ReadMessage                          FUN_02067108
#define OS_InitMutex                            FUN_02067184
#define OS_UnlockMutex                          FUN_02067220
#define OS_TryLockMutex                         FUN_020672b8
#define OSi_EnqueueTail                         FUN_0206732c
#define OSi_DequeueItem                         FUN_02067350

extern s32 FUN_02066eec(void);
extern u32 FUN_02066ef4(void);
extern void FUN_02066f0c(OSMessageQueue *mq, void **msg_array, s32 msg_count);
extern s32 FUN_02067108(OSMessageQueue *mq, void **msg_out, s32 flags);
extern void FUN_02067184(OSMutex *mutex);
extern void FUN_02067220(OSMutex *mutex);
extern s32 FUN_020672b8(OSMutex *mutex);
extern void FUN_0206732c(OSThread *thread, OSMutex *mutex);
extern void FUN_02067350(OSThread *thread, OSMutex *mutex);

/* ---- OS: Arena / Heap Cell / Exception ---- */
#define OS_InitArenaEx                          FUN_020675d0
#define OS_GetArenaHi                           FUN_0206763c
#define OS_GetArenaLo                           FUN_02067650
#define OS_GetInitArenaHi                       FUN_02067664
#define OS_GetInitArenaLo                       FUN_02067748
#define OS_SetArenaHi                           FUN_020677f0
#define OS_SetArenaLo                           FUN_02067804
#define OSi_AppendCell                          FUN_02067818
#define OSi_RemoveCell                          FUN_02067834
#define OS_SetProtectionRegion1                 FUN_02067abc
#define OS_SetProtectionRegion2                 FUN_02067ac4
#define OS_InitException                        FUN_02067acc
#define OSi_ExceptionHandler                    FUN_02067b3c

extern void FUN_020675d0(void);
extern u32 FUN_0206763c(u32 arena_id);
extern u32 FUN_02067650(u32 arena_id);
extern u32 FUN_02067664(u32 arena_id);
extern u32 FUN_02067748(u32 arena_id);
extern void FUN_020677f0(u32 arena_id, u32 hi_addr);
extern void FUN_02067804(u32 arena_id, u32 lo_addr);
extern OSHeapCell *FUN_02067818(OSHeapCell *prev_cell, OSHeapCell *new_cell);
extern OSHeapCell *FUN_02067834(OSHeapCell *head_cell, OSHeapCell *target_cell);
extern void FUN_02067abc(u32 param);
extern void FUN_02067ac4(u32 param);
extern void FUN_02067acc(void);
extern void FUN_02067b3c(void);

/* ---- OS: Timer / Tick / Alarm / VAlarm / Reset / System ---- */
#define OSi_SetTimerReserved                    FUN_02067ce0
#define OSi_UnsetTimerReserved                  FUN_02067cfc
#define OS_IsTickAvailable                      FUN_02067d94
#define OS_GetTick                              FUN_02067e0c
#define OS_GetTickLo                            FUN_02067eac
#define OS_InitAlarm                            FUN_02067f48
#define OS_EndAlarm                             FUN_02067f88
#define OS_IsAlarmAvailable                     FUN_02067fc8
#define OS_CreateAlarm                          FUN_02067fd8
#define OSi_InsertAlarm                         FUN_02067fe8
#define OS_SetAlarm                             FUN_02068114
#define OS_SetPeriodicAlarm                     FUN_02068180
#define OS_CancelAlarm                          FUN_020681f0
#define OS_InitVAlarm                           FUN_02068378
#define OS_DisableInterrupts_IrqAndFiq          FUN_02068400
#define OS_RestoreInterrupts_IrqAndFiq          FUN_02068414
#define OS_GetProcModeIrqBit                    FUN_0206842c
#define OS_WaitVBlankIntr                       FUN_02068450
#define OS_InitReset                            FUN_0206846c
#define OSi_CommonCallback                      FUN_020684c0
#define OS_GetMacAddress                        FUN_020684f4
#define OSi_InitVramExclusive                   FUN_0206859c
#define OS_UnlockVram                           FUN_020685d0
#define OS_Terminate                            FUN_02068728
#define OS_Halt                                 FUN_02068738
#define OS_NotifyVBlankWait                     FUN_020004fa

extern void FUN_02067ce0(s32 timer_id);
extern void FUN_02067cfc(s32 timer_id);
extern s32 FUN_02067d94(void);
extern u64 FUN_02067e0c(void);
extern s32 FUN_02067eac(void);
extern void FUN_02067f48(void);
extern void FUN_02067f88(void);
extern s32 FUN_02067fc8(void);
extern void FUN_02067fd8(OSAlarm *alarm);
extern void FUN_02067fe8(OSAlarm *alarm, s64 fire_tick);
extern void FUN_02068114(OSAlarm *alarm, s64 tick, OSAlarmHandler handler, void *arg);
extern void FUN_02068180(OSAlarm *alarm, u32 start_lo, u32 start_hi, s64 period,
                         OSAlarmHandler handler, void *arg);
extern void FUN_020681f0(void *alarm);
extern void FUN_02068378(void);
extern OSIntrMode FUN_02068400(void);
extern OSIntrMode FUN_02068414(OSIntrMode enable);
extern u32 FUN_0206842c(void);
extern void FUN_02068450(void);
extern void FUN_0206846c(void);
extern void FUN_020684c0(int tag, u32 data, int err);
extern void FUN_020684f4(void *mac_out);
extern void FUN_0206859c(void);
extern void FUN_020685d0(u32 bank_mask, s32 lock_id);
extern void FUN_02068728(void);
extern void FUN_02068738(void);
extern void FUN_020004fa(s32 mode);

/* ---- PXI: Processor Exchange Interface ---- */
#define PXI_Init                                FUN_02068744
#define PXI_InitFifo                            FUN_02068750
#define PXI_SetFifoRecvCallback                 FUN_02068850
#define PXI_IsCallbackReady                     FUN_0206889c
#define PXIi_HandlerRecvFifoNotEmpty            FUN_02068948

extern void FUN_02068744(void);
extern void FUN_02068750(void);
extern void FUN_02068850(s32 fifotag, PXIFifoCallback callback);
extern s32 FUN_0206889c(s32 fifotag, s32 proc);
extern void FUN_02068948(void);

/* ---- RTC: Real-Time Clock ---- */
#define RTC_GetDateAsync                        FUN_02068acc
#define RTC_GetDate                             FUN_02068b3c
#define RTC_GetTimeAsync                        FUN_02068b74
#define RTC_GetTime                             FUN_02068be8
#define RTC_GetDateTimeAsync                    FUN_02068c20
#define RTC_GetDateTime                         FUN_02068c9c
#define RTCi_BcdToHex                           FUN_02069224
#define RTCi_SyncCallback                       FUN_02069294
#define RTCi_WaitBusy                           FUN_020692a4
#define RTCi_ReadRawDateTimeAsync               FUN_020692bc
#define RTCi_ReadRawDateAsync                   FUN_020692cc
#define RTCi_ReadRawTimeAsync                   FUN_020692dc
#define RTCi_ReadRawStatus2Async                FUN_020692ec
#define RTCi_SendPxiCmd                         func_020692fc
#define RTCi_SendPxiStatusCmd                   FUN_020692fc
#define RTC_ConvertDateToDay                    FUN_02069324
#define RTC_ConvertTimeToSecond                 FUN_020693b8
#define RTC_ConvertDateTimeToSecond             FUN_020693d0
#define RTC_GetDayOfWeek                        FUN_02069434

extern s32 FUN_02068acc(RTCDate *date, RTCCallback callback, void *arg);
extern s32 FUN_02068b3c(RTCDate *date);
extern s32 FUN_02068b74(RTCTime *time, RTCCallback callback, void *arg);
extern s32 FUN_02068be8(RTCTime *time);
extern s32 FUN_02068c20(RTCDate *date, RTCTime *time, RTCCallback callback, void *arg);
extern s32 FUN_02068c9c(RTCDate *date, RTCTime *time);
extern u32 FUN_02069224(u32 bcd);
extern void FUN_02069294(s32 result, void *arg);
extern void FUN_020692a4(s32 status);
extern s32 FUN_020692bc(void);
extern s32 FUN_020692cc(void);
extern s32 FUN_020692dc(void);
extern s32 FUN_020692ec(void);
extern s32 func_020692fc(s32 cmd);
extern s32 FUN_020692fc(s32 cmd);
extern s32 FUN_02069324(const RTCDate *date);
extern s32 FUN_020693b8(const RTCTime *time);
extern s64 FUN_020693d0(const RTCDate *date, const RTCTime *time);
extern s32 FUN_02069434(const RTCDate *date);

/* ---- PM: Power Management ---- */
#define PMi_TryLock                             FUN_0206b2ac
#define PMi_WaitBusy                            FUN_0206b2e8
#define PMi_SyncCallback                        FUN_0206b328
#define PMi_ExecuteCommandCallback              FUN_0206b330
#define PM_GoSleepMode                          FUN_0206b4dc
#define PMi_SendUtilityCommandAsync             FUN_0206b570
#define PMi_ReadRegisterAsync                   FUN_0206b5d0
#define PMi_ReadRegister                        FUN_0206b63c
#define PMi_WriteRegisterAsync                  FUN_0206b664
#define PMi_WriteRegister                       FUN_0206b6c4
#define PMi_SetLEDAsync                         FUN_0206b6ec
#define PMi_SetLED                              FUN_0206b740
#define PM_SetBackLightAsync                    FUN_0206b768
#define PM_SetBackLight                         FUN_0206b7e4
#define PM_ForceToPowerOffAsync                 FUN_0206b80c
#define PM_ForceToPowerOff                      FUN_0206b8b8
#define PMi_SetOpAmpControl                     FUN_0206b8e0
#define PM_GetBackLight                         FUN_0206b90c
#define PMi_SendPxiData                         FUN_0206b968
#define PMi_SetLCDPower                         FUN_0206bbd4
#define PM_SetLCDPower                          FUN_0206bccc
#define PM_GetLCDPower                          FUN_0206bcec
#define PMi_SendLEDPatternCommandAsync          FUN_0206bd08
#define PMi_PrependCallbackToList               FUN_0206bde8
#define PMi_AppendCallbackToList                FUN_0206bdfc
#define PMi_DeleteCallbackFromList              FUN_0206be48
#define PMi_ExecuteCallbackList                 FUN_0206be90
#define PM_PrependPreSleepCallback              FUN_0206beb8
#define PM_AppendPostSleepCallback              FUN_0206bed0
#define PM_DeletePreSleepCallback               FUN_0206bee8
#define PM_DeletePostSleepCallback              FUN_0206bf00

extern u32 FUN_0206b2ac(void);
extern u32 FUN_0206b2e8(void);
extern void FUN_0206b328(u32 result, void *arg);
extern void FUN_0206b330(u32 result);
extern s32 FUN_0206b4dc(s32 trigger, s32 logic);
extern u32 FUN_0206b570(u32 command, PMCallback callback, void *arg);
extern u32 FUN_0206b5d0(u32 reg_id, u16 *out_val, PMCallback callback, void *arg);
extern u32 FUN_0206b63c(u32 reg_id, u16 *out_val);
extern u32 FUN_0206b664(u32 reg_id, u32 value, PMCallback callback, void *arg);
extern u32 FUN_0206b6c4(u32 reg_id, u32 value);
extern u32 FUN_0206b6ec(u32 led_mode, PMCallback callback, void *arg);
extern u32 FUN_0206b740(u32 led_mode);
extern u32 FUN_0206b768(u32 target, u32 sw, PMCallback callback, void *arg);
extern u32 FUN_0206b7e4(u32 target, u32 sw);
extern u32 FUN_0206b80c(PMCallback callback, void *arg);
extern u32 FUN_0206b8b8(void);
extern u32 FUN_0206b8e0(u32 value);
extern s32 FUN_0206b90c(s32 *top_out, s32 *bottom_out);
extern u32 FUN_0206b968(u32 data);
extern s32 FUN_0206bbd4(s32 sw, s32 led_mode, s32 skip_wait, s32 wait_sync);
extern s32 FUN_0206bccc(s32 sw);
extern s32 FUN_0206bcec(void);
extern u32 FUN_0206bd08(u32 pattern, PMCallback callback, void *arg);
extern u32 FUN_0206bde8(PMSleepCallbackInfo **list_head, PMSleepCallbackInfo *info);
extern u32 FUN_0206bdfc(PMSleepCallbackInfo **list_head, PMSleepCallbackInfo *info);
extern void FUN_0206be48(PMSleepCallbackInfo **list_head, PMSleepCallbackInfo *info);
extern void FUN_0206be90(PMSleepCallbackInfo *info);
extern u32 FUN_0206beb8(PMSleepCallbackInfo *info);
extern u32 FUN_0206bed0(PMSleepCallbackInfo *info);
extern void FUN_0206bee8(PMSleepCallbackInfo *info);
extern void FUN_0206bf00(PMSleepCallbackInfo *info);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_NITRO_ARM_V2_H */
