// FUN_0204adbc - readable. matched: src/arm9/FUN_0204adbc.c
/* Invoke virtual slot 2 (node teardown) on an aura effect node through a triple null guard. */
#include <psz_stage_v4.h>

void AuraFxNode_VirtualDestroy(StageV4VtableObj *node)
{
    STAGE_V4_TRIPLE_GUARD_VT(node, 2);
}
