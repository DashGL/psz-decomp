// FUN_020507e0 - readable. matched: src/arm9/FUN_020507e0.c
/* Tear down the stage-object aux manager and unload StageObjectBank 1. */
#include <psz_object.h>

extern void FUN_02095e44(StageObjectManager *mgr);

void StageObjectManager_ClearBank1(StageObjectManager *mgr)
{
    FUN_02095e44(mgr);
    StageObjectBank_Unload(&mgr->banks[1]);
}
