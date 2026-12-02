// FUN_0209ede8 - readable. matched: src/arm9/FUN_0209ede8.c
/* Clear both halfword fields of a WorldFxSlot descriptor. */
#include <psz_world_fx.h>

void WorldFxSlot_Clear(WorldFxSlot *slot)
{
    slot->type_id = 0;
    slot->sub_id = 0;
}
