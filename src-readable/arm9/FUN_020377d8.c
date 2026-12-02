// FUN_020377d8 - readable. matched: src/arm9/FUN_020377d8.c
/* Initialize a stage state child with its base and derived vtables and null owner/host links. */
#include <psz_stage_v4.h>

StageStateChildV4 *StageStateChild_Ctor(StageStateChildV4 *child)
{
    STAGE_V4_ASSIGN_VTABLE(child->vtable, g_StageStateBaseVtableV4);
    child->owner = 0;
    child->host = 0;
    STAGE_V4_ASSIGN_VTABLE(child->vtable, g_StageStateDerivedVtableV4);
    return child;
}
