// FUN_0209d09c - readable. matched: src/arm9/FUN_0209d09c.c
/* Allocate and construct a stage door object from its spawn descriptor. */
#include <psz_ui_v5.h>

StageDoorObj *StageDoorObj_Create(void *spawn_desc)
{
    StageDoorObj *door = psz_new(STAGE_DOOR_ALLOC_BYTES);

    if (door)
        door = StageDoorObj_Ctor(door, spawn_desc);
    return door;
}
