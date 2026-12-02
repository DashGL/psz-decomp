// FUN_02091694 - readable. matched: src/arm9/FUN_02091694.c
/* Tally active party members' race groups (0..2) and resolve the majority group's voice table entry. */
#include <psz_ui_v6.h>

s32 PartyRace_SelectMajorityVoice(void)
{
    s32 race_counts[PARTY_RACE_GROUP_COUNT];
    s32 slot_idx;
    s32 best_race;

    UiV6_MemZero(race_counts, PARTY_RACE_COUNTS_BYTES);
    for (slot_idx = 0; slot_idx < PARTY_RACE_SLOT_COUNT; slot_idx++) {
        PartyMemberRec *member = UiV6_GetPartyMember(slot_idx);
        if (member && member->slot_state != PARTY_RACE_INACTIVE_STATE) {
            switch (member->race_id) {
            case 0:
                race_counts[0]++;
                break;
            case 1:
                race_counts[1]++;
                break;
            case 2:
                race_counts[2]++;
                break;
            }
        }
    }
    best_race = 0;
    if (race_counts[0] < race_counts[1])
        best_race = 1;
    if (race_counts[best_race] < race_counts[2])
        best_race = 2;
    return UiV6_LookupVoiceTable(PARTY_RACE_VOICE_TABLE_ID, best_race);
}
