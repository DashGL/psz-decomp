// FUN_020477d0 - readable. matched: src/arm9/FUN_020477d0.c
/* Deleting destructor for a sound effect node. */
#include <psz_stage_v2.h>

FxNodeBaseV2 *FxSoundNode_Delete(FxNodeBaseV2 *node)
{
    node->vtable = g_FxSoundNodeVtable;
    FxSoundNode_StopHandle(node);
    FxNode_DtorBase(node);
    psz_delete(node);
    return node;
}
