// FUN_02047664 - readable. matched: src/arm9/FUN_02047664.c
/* Base destructor for technique aura node variant A, delegating to AuraFx base teardown. */
#include <psz_stage_ext.h>

void *TechAuraNodeA_Dtor(void *aura_node)
{
    StageExt_AuraFxBaseDtor(aura_node);
    return aura_node;
}
