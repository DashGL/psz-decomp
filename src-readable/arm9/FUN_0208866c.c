// FUN_0208866c - readable. matched: src/arm9/FUN_0208866c.c
/* Clear both words of the stage object global state pair. */
#include <psz_net_ext.h>

extern u32 g_StageGlobalPair[];

void StageObjGlobal_ClearPair(void)
{
    g_StageGlobalPair[0] = 0;
    g_StageGlobalPair[1] = 0;
}
