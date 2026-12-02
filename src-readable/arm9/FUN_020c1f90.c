// FUN_020c1f90 - readable. matched: src/arm9/FUN_020c1f90.c
/* Default transport readiness query returning 0 (not ready). */
#include <psz_engine_ext.h>

s32 NetTransport_IsReadyFalse(void)
{
    return 0;
}
