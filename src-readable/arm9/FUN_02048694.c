// FUN_02048694 - readable. matched: src/arm9/FUN_02048694.c
/* Base destructor for aura effect node variant A, delegating to AuraFx base teardown. */
#include <psz_stage_ext.h>

void *AuraFxNodeA_Dtor(void *aura_node)
{
    StageExt_AuraFxBaseDtor(aura_node);
    return aura_node;
}
