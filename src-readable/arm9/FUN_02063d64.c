// FUN_02063d64 - readable. matched: src/arm9/FUN_02063d64.c
/* Send a Multiboot MP packet over port 8 if wireless is active, recording destination and length. */
#include "psz_nitro_arm_v5.h"

s32 MBi_SendMP(u16 aid_bitmap, u16 size)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    if (g_MbWirelessGlobal.work->is_started) {
        OS_RestoreInterrupts(prev_irq);
        return 0;
    }
    if (!MBi_CommSendMP(aid_bitmap, MB_MP_PORT, size)) {
        OS_RestoreInterrupts(prev_irq);
        return 0;
    }
    g_MbWirelessGlobal.work->send_len = size;
    g_MbWirelessGlobal.work->send_aid_bitmap = aid_bitmap;
    g_MbWirelessGlobal.work->send_port = MB_MP_PORT;
    OS_RestoreInterrupts(prev_irq);
    return 1;
}
