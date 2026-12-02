// FUN_0209f170 - readable. matched: src/arm9/FUN_0209f170.c
/* Return the global FieldEffectMgr singleton pointer. */
#include <psz_world_fx.h>

FieldEffectMgr *FieldEffectMgr_GetInstance(void)
{
    return g_FieldEffectMgrSlot[0];
}
