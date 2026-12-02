// FUN_0206992c - readable. matched: src/arm9/FUN_0206992c.c
/* Initialize the NitroSDK sound subsystem once: mutex, command queue, and alarm table. */
#include <psz_nns_g3d.h>

void SND_Init(void)
{
    if (g_SndInitialized)
        return;
    g_SndInitialized = 1;
    OS_InitMutex(&g_SndMutex);
    SND_CommandModuleInit();
    SND_AlarmInit();
}
