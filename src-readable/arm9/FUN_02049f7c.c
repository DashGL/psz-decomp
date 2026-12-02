// FUN_02049f7c - readable. matched: src/arm9/FUN_02049f7c.c
/* Stop the sound handle on a sound effect node, run base destruction, and free it. */
#include <psz_stage_v3.h>

FxSoundColorNodeV3 *FxSoundNode_DeleteAlt(FxSoundColorNodeV3 *node)
{
    STAGE_V3_ASSIGN_VTABLE(node->base.vtable, g_FxSoundNodeVtableV3);
    FxSoundNode_StopHandleV3(node);
    AuraFxBase_Dtor(&node->base);
    psz_delete(node);
    return node;
}
