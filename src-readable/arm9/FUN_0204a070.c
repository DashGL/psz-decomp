// FUN_0204a070 - readable. matched: src/arm9/FUN_0204a070.c
/* Deleting destructor for aura effect node variant C. */
#include <psz_stage_ext.h>

void *AuraFxNodeC_Delete(void *aura_node)
{
    StageExt_AuraFxBaseDtor(aura_node);
    psz_delete(aura_node);
    return aura_node;
}
