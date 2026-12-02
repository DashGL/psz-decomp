// FUN_0204a064 - readable. matched: src/arm9/FUN_0204a064.c
/* Base destructor for aura effect node variant C, delegating to AuraFx base teardown. */
#include <psz_stage_ext.h>

void *AuraFxNodeC_Dtor(void *aura_node)
{
    StageExt_AuraFxBaseDtor(aura_node);
    return aura_node;
}
