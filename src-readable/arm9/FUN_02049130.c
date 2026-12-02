// FUN_02049130 - readable. matched: src/arm9/FUN_02049130.c
/* Forward a technique aura update call to the base aura update routine. */
#include <psz_stage_ext.h>

s32 TechAura_ForwardUpdate(void *aura_obj)
{
    return StageExt_TechAuraUpdate(aura_obj);
}
