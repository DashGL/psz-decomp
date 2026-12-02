// FUN_020bb318 - readable. matched: src/arm9/FUN_020bb318.c
/* Return the local wireless association ID (AID) assigned to this DS. */
#include <psz_engine.h>

s32 Wireless_GetLocalAid(void)
{
    return g_WirelessMgr_G.local_aid;
}
