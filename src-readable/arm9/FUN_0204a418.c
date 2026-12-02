// FUN_0204a418 - readable. matched: src/arm9/FUN_0204a418.c
/* Base destructor for aura effect node variant E, delegating to AuraFx base teardown. */
#include <psz_stage_ext.h>

void *AuraFxNodeE_Dtor(void *aura_node)
{
    StageExt_AuraFxBaseDtor(aura_node);
    return aura_node;
}
