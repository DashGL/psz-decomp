// FUN_02047684 - readable. matched: src/arm9/FUN_02047684.c
/* Base destructor for technique aura node variant B, delegating to AuraFx base teardown. */
#include <psz_stage_ext.h>

void *TechAuraNodeB_Dtor(void *aura_node)
{
    StageExt_AuraFxBaseDtor(aura_node);
    return aura_node;
}
