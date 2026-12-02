// FUN_020a00b4 - readable. matched: src/arm9/FUN_020a00b4.c
/* Destroy the embedded stage door sub-object and base object without freeing memory. */
#include <psz_ui_v2.h>

StageDoorObj *StageDoorObj_Dtor(StageDoorObj *door)
{
    StageSubObj_Dtor(door->sub_obj);
    StageObjBase_Dtor(door);
    return door;
}
