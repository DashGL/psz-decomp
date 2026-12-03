// FUN_02028200 - readable. matched: src/arm9/FUN_02028200.c
/* Forward a BSD-style socket close request to SOCL_Close. */
#include <psz_nns_arm_v2.h>

s32 SOC_Close(SoclSocket *sock)
{
    return SOCL_Close(sock);
}
