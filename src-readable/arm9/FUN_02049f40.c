// FUN_02049f40 - readable. matched: src/arm9/FUN_02049f40.c
/* Construct a sound-and-color effect node with cleared trigger and color fields. */
#include <psz_stage_v3.h>

FxSoundColorNodeV3 *FxSoundColorNode_Ctor(FxSoundColorNodeV3 *node)
{
    FxSoundNode_CtorV3(node);
    STAGE_V3_ASSIGN_VTABLE(node->base.vtable, g_FxSoundColorNodeVtableV3);
    node->trigger_done = 0;
    node->elem_color = 0;
    return node;
}
