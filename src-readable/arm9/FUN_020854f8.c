// FUN_020854f8 - readable. matched: src/arm9/FUN_020854f8.c
/* Return slot_idx when within [0, 3], otherwise default to slot 0. */
#include <psz_save.h>

s32 PartyMgr_ValidateSlotIndex(s32 slot_idx)
{
    if (slot_idx < 0 || slot_idx > PARTY_SLOT_COUNT - 1)
        return 0;
    return slot_idx;
}
