// FUN_02047420 - readable. matched: src/arm9/FUN_02047420.c
/* Deleting destructor for technique effect node variant A. */
#include <psz_stage_ext.h>

void *TechFxNodeA_Delete(void *fx_node)
{
    StageExt_AuraFxBaseDtor(fx_node);
    psz_delete(fx_node);
    return fx_node;
}
