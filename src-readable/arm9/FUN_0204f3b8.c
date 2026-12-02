// FUN_0204f3b8 - readable. matched: src/arm9/FUN_0204f3b8.c
/* Return the global MagMgr singleton pointer. */
#include <psz_combat.h>

void *MagMgr_GetInstance(void)
{
    return g_MagMgr;
}
