// FUN_02047670 - readable. matched: src/arm9/FUN_02047670.c
/* Deleting destructor for technique aura node variant A. */
#include <psz_stage_ext.h>

void *TechAuraNodeA_Delete(void *aura_node)
{
    StageExt_AuraFxBaseDtor(aura_node);
    psz_delete(aura_node);
    return aura_node;
}
