// FUN_0203c2a8 - readable. matched: src/arm9/FUN_0203c2a8.c
/* Destroy the global active player instance via virtual slot 1 and clear the pointer. */
#include <psz_stage_v4.h>

void ActivePlayer_DestroyGlobal(void)
{
    STAGE_V4_DELETE_GLOBAL_VT1(g_ActivePlayerV4);
}
