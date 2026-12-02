// FUN_020486a0 - readable. matched: src/arm9/FUN_020486a0.c
/* Deleting destructor for aura effect node variant A. */
#include <psz_stage_ext.h>

void *AuraFxNodeA_Delete(void *aura_node)
{
    StageExt_AuraFxBaseDtor(aura_node);
    psz_delete(aura_node);
    return aura_node;
}
