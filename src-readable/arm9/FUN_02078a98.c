// FUN_02078a98 - readable. matched: src/arm9/FUN_02078a98.c
/* Return 1 if every active party member has valid info and is not currently busy. */
#include <psz_quest_data.h>

int QuestSession_ArePartyReady(void)
{
    int slot_idx;

    for (slot_idx = 0; slot_idx < QUEST_PARTY_MAX; slot_idx++) {
        if (QuestParty_IsSlotActive(PartyMgr_GetSlotState(slot_idx))) {
            QuestPartyMemberInfo *member = PartyMgr_GetMemberInfo(PartyMgr_GetMemberId(slot_idx));
            if (member) {
                if (QuestPartyMember_IsBusy(member))
                    return 0;
            } else
                return 0;
        }
    }
    return 1;
}
