// FUN_0204a32c - readable. matched: src/arm9/FUN_0204a32c.c
/* Base destructor for aura effect node variant D, delegating to AuraFx base teardown. */
#include <psz_stage_ext.h>

void *AuraFxNodeD_Dtor(void *aura_node)
{
    StageExt_AuraFxBaseDtor(aura_node);
    return aura_node;
}
