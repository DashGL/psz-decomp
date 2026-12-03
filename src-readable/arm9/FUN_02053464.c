// FUN_02053464 - readable. matched: src/arm9/FUN_02053464.c
/* Read the Wireless Manager MP-ready child AID bitmap with interrupts disabled. */
#include "psz_nitro_arm_v3.h"

u32 WM_GetMPReadyBitmap(void)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    u32 bitmap;
    WMArm9Buf *wm_buf = g_WmArm9BufPtrs[1];
    if (wm_buf)
        bitmap = wm_buf->mp_ready_bitmap;
    else
        bitmap = 0;
    OS_RestoreInterrupts(prev_irq);
    return bitmap;
}
