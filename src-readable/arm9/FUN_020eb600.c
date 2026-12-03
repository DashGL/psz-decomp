// FUN_020eb600 - readable. matched: src/arm9/FUN_020eb600.c
/* Static initializer: compute and store the static save slot identifier. */
#include "psz_upper_v4.h"

u32 StaticInit_SaveSlotId(void)
{
    u32 slot_id = Upper4_SaveSlotView_Identity(STATIC_SAVE_SLOT_INIT_ID, 0);
    g_StaticSaveSlotId = slot_id;
    return slot_id;
}
