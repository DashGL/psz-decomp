// FUN_02052de4 - readable. matched: src/arm9/FUN_02052de4.c
/* Register an asynchronous Wireless Manager callback in the ARM9 callback table. */
#include "psz_nitro_arm_v4.h"

void WMi_SetCallbackTable(u32 api_id, void *callback)
{
    WMArm9Buf *arm9_buf = g_WmGlobal.arm9_buf;
    arm9_buf->callback_table[api_id] = callback;
}
