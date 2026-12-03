// FUN_0200c564 - readable. matched: src/arm9/FUN_0200c564.c
/* Default C++ terminate handler forwarding directly to process abort. */
#include <psz_sdk_arm_v3.h>

void MW_DefaultTerminateHandler(void)
{
    MSL_Abort();
}
