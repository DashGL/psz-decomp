// FUN_0204a338 - readable. matched: src/arm9/FUN_0204a338.c
/* Deleting destructor for aura effect node variant D. */
#include <psz_stage_ext.h>

void *AuraFxNodeD_Delete(void *aura_node)
{
    StageExt_AuraFxBaseDtor(aura_node);
    psz_delete(aura_node);
    return aura_node;
}
