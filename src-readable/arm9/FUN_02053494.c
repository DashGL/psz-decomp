// FUN_02053494 - readable. matched: src/arm9/FUN_02053494.c
/* Read the Wireless Manager connected child AID bitmap with interrupts disabled. */
#include "psz_nitro_arm_v4.h"

u32 WM_GetConnectedAIDs(void)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    WMArm9Buf *arm9_buf = g_WmGlobal.arm9_buf;
    u32 aid_bitmap = arm9_buf ? arm9_buf->connected_aid_bitmap : 0;
    OS_RestoreInterrupts(prev_irq);
    return N4_U16(aid_bitmap);
}
