// FUN_0204a424 - readable. matched: src/arm9/FUN_0204a424.c
/* Deleting destructor for aura effect node variant E. */
#include <psz_stage_ext.h>

void *AuraFxNodeE_Delete(void *aura_node)
{
    StageExt_AuraFxBaseDtor(aura_node);
    psz_delete(aura_node);
    return aura_node;
}
