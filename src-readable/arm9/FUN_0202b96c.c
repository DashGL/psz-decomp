// FUN_0202b96c - readable. matched: src/arm9/FUN_0202b96c.c
/* Zero-fill the global 4-entry SSL session cache table. */
#include <psz_nns_arm_v2.h>

void CPS_ClearSslSessionCache(void)
{
    MI_CpuFill8(CPS_SSL_SESSION_CACHE_PTR, 0, CPS_SSL_SESSION_CACHE_BYTES);
}
