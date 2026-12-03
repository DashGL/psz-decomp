// FUN_02027a14 - readable. matched: src/arm9/FUN_02027a14.c
/* Atomically reap all closed sockets currently queued in the SOCL trash list. */
#include <psz_nns_arm_v2.h>

void SOCL_ClearTrashList(void)
{
    OSIntrMode saved_irq = OS_DisableInterrupts();

    while (g_SoclTrashSocketHead)
        SOCLi_FreeSocket(g_SoclTrashSocketHead);
    OS_RestoreInterrupts(saved_irq);
}
