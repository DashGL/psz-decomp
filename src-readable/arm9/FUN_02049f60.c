// FUN_02049f60 - readable. matched: src/arm9/FUN_02049f60.c
/* Stop the sound handle on a sound effect node and run base aura destruction. */
#include <psz_stage_v3.h>

FxSoundColorNodeV3 *FxSoundNode_DtorAlt(FxSoundColorNodeV3 *node)
{
    STAGE_V3_ASSIGN_VTABLE(node->base.vtable, g_FxSoundNodeVtableV3);
    FxSoundNode_StopHandleV3(node);
    AuraFxBase_Dtor(&node->base);
    return node;
}
