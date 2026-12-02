// FUN_02079f10 - readable. matched: src/arm9/FUN_02079f10.c
/* Clear the overlay party HUD when the quest party HUD overlay bit is enabled. */
#include <psz_quest_data.h>

void QuestPartyHud_ClearOverlay(QuestPartyHud *hud)
{
    if (hud->flags & QUEST_PARTY_HUD_ENABLED_BIT)
        if (PartyHudOverlay_GetInstance())
            PartyHudOverlay_Clear();
}
