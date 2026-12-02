// FUN_0204893c - readable. matched: src/arm9/FUN_0204893c.c
/* Deleting destructor for aura effect node variant B. */
#include <psz_stage_ext.h>

void *AuraFxNodeB_Delete(void *aura_node)
{
    StageExt_AuraFxBaseDtor(aura_node);
    psz_delete(aura_node);
    return aura_node;
}
