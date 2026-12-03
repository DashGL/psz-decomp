// FUN_020eb5e0 - readable. matched: src/arm9/FUN_020eb5e0.c
/* Static initializer: construct the global game config object and register its destructor. */
#include "psz_upper_v4.h"

void *StaticInit_GameConfigAtExit(void)
{
    Upper4_GameConfig_Ctor(g_StaticGameConfigObj);
    return Upper4_RegisterAtExit(g_StaticGameConfigObj, Upper4_GameConfig_Dtor, g_StaticGameConfigAtExitNode);
}
