// FUN_020a00c8 - readable. matched: src/arm9/FUN_020a00c8.c
/* Destroy the stage door sub-object and base object, then release the door allocation. */
#include <psz_ui_v2.h>

StageDoorObj *StageDoorObj_Delete(StageDoorObj *door)
{
    StageSubObj_Dtor(door->sub_obj);
    StageObjBase_Dtor(door);
    psz_delete(door);
    return door;
}
