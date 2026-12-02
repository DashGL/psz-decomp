// FUN_02046c94 - readable. matched: src/arm9/FUN_02046c94.c
/* Unregister and release a field effect node from the global aura effect manager. */
#include <psz_stage_v3.h>

void FieldFxNode_Unregister(AuraFxBaseV3 *fx_node, u32 unused_flags)
{
    AuraFxMgrV3 *fx_mgr = AuraFxMgr_GetInstanceV3();
    AuraFxMgr_RemoveAndRelease(fx_mgr, fx_node);
}
