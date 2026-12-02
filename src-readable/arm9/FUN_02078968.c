// FUN_02078968 - readable. matched: src/arm9/FUN_02078968.c
/* Return 1 if no active party member has the quest busy flag bit set. */
#include <psz_quest_data.h>

#ifdef __cplusplus
extern "C" {
#endif

int QuestSession_ArePartyFlagsClear(void)
{
    int slot_idx;

    for (slot_idx = 0; slot_idx < QUEST_PARTY_MAX; slot_idx++) {
        if (QuestParty_IsSlotActive(PartyMgr_GetSlotState(slot_idx))) {
            int is_busy = QuestParty_HasBusyFlag(slot_idx);
            if (is_busy)
                return 0;
        }
    }
    return 1;
}

#ifdef __cplusplus
}
#endif
