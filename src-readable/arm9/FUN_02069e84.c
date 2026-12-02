// FUN_02069e84 - readable. matched: src/arm9/FUN_02069e84.c
/* Test whether ARM7 has completed requested_tag using modular 32-bit wrap-safe comparison. */
#include <psz_nns_g3d.h>

u32 SND_IsFinishedCommandTag(u32 requested_tag)
{
    OSIntrMode saved_irq = OS_DisableInterrupts();
    u32 completed_tag = g_SndCmdQueue.finished_tag;
    u32 is_done;

    if (requested_tag > completed_tag) {
        if (requested_tag - completed_tag < SND_TAG_HALF_RANGE)
            is_done = 0;
        else
            is_done = 1;
    } else
        is_done = completed_tag - requested_tag < SND_TAG_HALF_RANGE;
    OS_RestoreInterrupts(saved_irq);
    return is_done;
}
