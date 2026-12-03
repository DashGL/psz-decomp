// FUN_0200c57c - readable. matched: src/arm9/FUN_0200c57c.c
/* Invoke the installed C++ runtime terminate handler (std::terminate). */
#include <psz_sdk_arm_v3.h>

void MW_Terminate(void)
{
    g_MwTerminateHandler();
}
