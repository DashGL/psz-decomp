// FUN_02047518 - readable. matched: src/arm9/FUN_02047518.c
/* Base destructor for technique effect node variant C, delegating to AuraFx base teardown. */
#include <psz_stage_ext.h>

void *TechFxNodeC_Dtor(void *fx_node)
{
    StageExt_AuraFxBaseDtor(fx_node);
    return fx_node;
}
