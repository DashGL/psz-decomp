// FUN_02047414 - readable. matched: src/arm9/FUN_02047414.c
/* Base destructor for technique effect node variant A, delegating to AuraFx base teardown. */
#include <psz_stage_ext.h>

void *TechFxNodeA_Dtor(void *fx_node)
{
    StageExt_AuraFxBaseDtor(fx_node);
    return fx_node;
}
