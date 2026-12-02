// FUN_020472bc - readable. matched: src/arm9/FUN_020472bc.c
/* Unregister and release an actor effect node from the global aura effect manager. */
#include <psz_stage_v3.h>

void ActorFxNode_Unregister(AuraFxBaseV3 *fx_node, u32 unused_flags)
{
    AuraFxMgrV3 *fx_mgr = AuraFxMgr_GetInstanceV3();
    AuraFxMgr_RemoveAndRelease(fx_mgr, fx_node);
}
