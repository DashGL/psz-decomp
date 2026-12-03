// FUN_020301ac - readable. matched: src/arm9/FUN_020301ac.c
/* Record an encoded wireless link-level sample into the 16-entry WCM link-level history ring. */
#include "psz_arm_tail_v1.h"

void WCMi_UpdateLinkLevel(int link_flags)
{
    u8 encoded;

    if (link_flags & 2)
        encoded = AT1_U8(link_flags >> 2);
    else
        encoded = AT1_U8((link_flags >> 2) + WCM_LINK_LEVEL_INACTIVE_OFFSET);
    g_WcmLinkLevelRing[g_WcmLinkLevelCount % WCM_LINK_LEVEL_RING_SIZE] = encoded;
    if (g_WcmLinkLevelCount < WCM_LINK_LEVEL_RING_SIZE)
        g_WcmLinkLevelCount++;
    else
        g_WcmLinkLevelCount = AT1_U8((g_WcmLinkLevelCount + 1) % WCM_LINK_LEVEL_RING_SIZE + WCM_LINK_LEVEL_RING_SIZE);
}
