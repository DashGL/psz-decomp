// FUN_020665a0 - readable. matched: src/arm9/FUN_020665a0.c
/* Initialize the NitroSDK OS thread scheduler, main launcher thread stack guards, and idle thread. */
#include "psz_arm_tail_v1.h"

void OS_InitThread(void)
{
    u32 sp_hi;
    u32 sp_lo;

    if (g_OsThreadInitWork.is_initialized)
        return;
    g_OsThreadInitWork.is_initialized = 1;
    g_OsThreadInitWork.cur_thread_ptr = g_OsThreadCurPtrSym;
    g_OsThreadInitWork.launcher_priority = 0x10;
    g_OsThreadInitWork.launcher_id = 0;
    g_OsThreadInitWork.launcher_state = 1;
    g_OsThreadInitWork.launcher_next = 0;
    g_OsThreadInitWork.launcher_profiler = 0;
    g_OsThreadInitWork.thread_list = g_OsLauncherThreadSym;
    g_OsThreadInitWork.current_thread = g_OsLauncherThreadSym;
    if (AT1_INT(g_OsMainStackSizeSym) <= 0)
        sp_lo = AT1_OS_INIT_SP_LO_NEG();
    else
        sp_lo = AT1_OS_INIT_SP_LO_POS();
    sp_hi = AT1_OS_INIT_SP_HI();
    g_OsThreadInitWork.launcher_stack_top = sp_hi;
    g_OsThreadInitWork.launcher_stack_bot = AT1_U32_PTR(sp_lo);
    g_OsThreadInitWork.launcher_stack_warn = 0;
    *AT1_U32_PTR(sp_hi - 4) = OS_STACK_TOP_MAGIC;
    *g_OsThreadInitWork.launcher_stack_bot = OS_STACK_BOTTOM_MAGIC;
    g_OsThreadInitWork.launcher_join_tail = 0;
    g_OsThreadInitWork.launcher_join_head = 0;
    g_OsThreadInitWork.need_resched = 0;
    g_OsThreadInitWork.irq_depth = 0;
    AT1_REG_OS_THREAD_INFO_PTR = &g_OsThreadGlobal;
    OSi_SetIdleThread(0);
    AT1_OS_CREATE_THREAD_FULL(g_OsIdleThreadSym, OSi_IdleThreadProc, 0, g_OsIdleStackSym, 0xc8, 0x1f);
    g_OsThreadInitWork.idle_priority = 0x20;
    g_OsThreadInitWork.idle_state = 1;
}
