// FUN_02047524 - readable. matched: src/arm9/FUN_02047524.c
/* Deleting destructor for technique effect node variant C. */
#include <psz_stage_ext.h>

void *TechFxNodeC_Delete(void *fx_node)
{
    StageExt_AuraFxBaseDtor(fx_node);
    psz_delete(fx_node);
    return fx_node;
}
