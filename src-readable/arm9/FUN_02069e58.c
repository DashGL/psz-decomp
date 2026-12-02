// FUN_02069e58 - readable. matched: src/arm9/FUN_02069e58.c
/* Return the latest issued sound command tag, or the finished tag if no commands are waiting. */
#include <psz_nns_g3d.h>

u32 SND_GetCurrentCommandTag(void)
{
    OSIntrMode saved_irq = OS_DisableInterrupts();
    u32 active_tag;

    if (g_SndCmdQueue.waiting_head == 0)
        active_tag = g_SndCmdQueue.finished_tag;
    else
        active_tag = g_SndCmdQueue.current_tag;
    OS_RestoreInterrupts(saved_irq);
    return active_tag;
}
