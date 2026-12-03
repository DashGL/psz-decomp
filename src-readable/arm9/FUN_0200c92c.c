// FUN_0200c92c - readable. matched: src/arm9/FUN_0200c92c.c
/* Forwarding veneer into runtime subsystem initialization. */
#include <psz_sdk_arm_v3.h>

void MW_RuntimeInitVeneer(void)
{
    MSL_RuntimeSubInit();
}
