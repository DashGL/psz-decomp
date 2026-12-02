// FUN_0208e774 - readable. matched: src/arm9/FUN_0208e774.c
/* Allocate and construct an 88-byte StageDoor object with the supplied initialization record. */
#include <psz_net.h>

StageDoor *StageDoor_Create(void *init_rec)
{
    StageDoor *door = psz_new(STAGE_DOOR_OBJ_SIZE);

    if (door)
        door = StageDoor_Ctor(door, init_rec);
    return door;
}
