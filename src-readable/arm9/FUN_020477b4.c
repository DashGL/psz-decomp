// FUN_020477b4 - readable. matched: src/arm9/FUN_020477b4.c
/* Destructor for a sound effect node: stop active audio handle and destroy base node. */
#include <psz_stage_v2.h>

FxNodeBaseV2 *FxSoundNode_Dtor(FxNodeBaseV2 *node)
{
    node->vtable = g_FxSoundNodeVtable;
    FxSoundNode_StopHandle(node);
    FxNode_DtorBase(node);
    return node;
}
