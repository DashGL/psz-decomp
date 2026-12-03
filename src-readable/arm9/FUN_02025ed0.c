// FUN_02025ed0 - readable. matched: src/arm9/FUN_02025ed0.c
/* Free the SOCL command packet pool once all packets have been returned to the free queue. */
#include "psz_nns_arm_v3.h"

s32 SOCLi_CleanupCommandPacketPool(void)
{
    if (g_SoclCmdPoolState.available < g_SoclCmdPoolState.capacity)
        return -1;
    g_SoclConfigUnk->free_fn(g_SoclCmdPoolState.buffer);
    g_SoclCmdPoolState.buffer = 0;
    return 0;
}
