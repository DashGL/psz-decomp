// FUN_020281f4 - readable. matched: src/arm9/FUN_020281f4.c
/* Forward a BSD-style socket shutdown request to SOCL_Shutdown. */
#include <psz_nns_arm_v2.h>

s32 SOC_Shutdown(SoclSocket *sock)
{
    return SOCL_Shutdown(sock);
}
