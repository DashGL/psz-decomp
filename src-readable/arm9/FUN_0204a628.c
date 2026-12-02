// FUN_0204a628 - readable. matched: src/arm9/FUN_0204a628.c
/* Unlink an effect node from the aura effect manager list and release it if non-null. */
#include <psz_stage_v3.h>

void AuraFxMgr_RemoveAndRelease(AuraFxMgrV3 *mgr, AuraFxBaseV3 *fx_node)
{
    AuraFxBaseV3 *target = fx_node;
    AuraFxMgr_RemoveNodeV3(mgr, target);
    if (target)
        AuraFx_ReleaseNodeV3(target);
}
