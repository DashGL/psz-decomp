// FUN_020506bc - readable. matched: src/arm9/FUN_020506bc.c
/* Reset the 5 special handles at +0x48 to 0xffff and unload StageObjectBank 0. */
#include <psz_object.h>

void StageObjectManager_ClearBank0(StageObjectManager *mgr)
{
    int i;

    for (i = 0; i < 5; i++)
        mgr->special_handles[i] = STAGE_OBJ_HANDLE_NONE;
    StageObjectBank_Unload(&mgr->banks[0]);
}
