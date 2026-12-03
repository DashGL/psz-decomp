// FUN_0202e424 - readable. matched: src/arm9/FUN_0202e424.c
/* Return the global WCM system work structure pointer. */
#include <psz_nns_arm_v2.h>

WcmWork *WCMi_GetSystemWork(void)
{
    return g_WcmWork;
}
