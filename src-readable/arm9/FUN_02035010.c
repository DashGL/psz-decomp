// FUN_02035010 - readable. matched: src/arm9/FUN_02035010.c
/* Clear activity flags and bounding coordinates of a stage ground cache slot. */
#include <psz_stage_v2.h>

StageGroundSlot *StageGroundEntry_Reset(StageGroundSlot *slot)
{
    slot->active = 0;
    slot->sub_flag = 0;
    slot->bound_z0 = 0;
    slot->bound_x0 = 0;
    slot->bound_z1 = 0;
    slot->bound_x1 = 0;
    return slot;
}
