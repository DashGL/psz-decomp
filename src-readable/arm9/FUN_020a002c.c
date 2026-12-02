// FUN_020a002c - readable. matched: src/arm9/FUN_020a002c.c
/* Allocate and construct a stage door object using the supplied spawn descriptor. */
#include <psz_ui_v2.h>

void *StageDoorObj_Create(void *spawn_desc)
{
    void *door = psz_new(STAGE_DOOR_OBJ_BYTES);

    if (door)
        door = StageDoorObj_Ctor(door, spawn_desc);
    return door;
}
