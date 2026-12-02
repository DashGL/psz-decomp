// FUN_02084cc0 - readable. matched: src/arm9/FUN_02084cc0.c
/* Query the active local party slot index through PartyMgr. */
#include <psz_save.h>

u32 GameConfig_GetActivePartySlot(GameConfig *cfg)
{
    return PartyMgr_GetLocalSlotIndex();
}
