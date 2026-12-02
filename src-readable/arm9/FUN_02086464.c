// FUN_02086464 - readable. matched: src/arm9/FUN_02086464.c
/* Return 1 when bonus_key is present in bonus_entries with its active flag set. */
#include <psz_save.h>

extern PartyMgr *g_PartyMgr;

s32 PartyMgr_IsBonusActive(void *ctx, s32 bonus_key)
{
    s32 entry_idx;
    PartyMgr *mgr = g_PartyMgr;

    if (mgr) {
        for (entry_idx = 0; entry_idx < PARTY_BONUS_COUNT; entry_idx++) {
            u8 *slot_base = PARTY_BONUS_BASE(mgr, entry_idx);

            if (bonus_key == PARTY_BONUS_KEY(slot_base) &&
                PARTY_BONUS_ACTIVE_AT(slot_base) == PARTY_BONUS_ACTIVE)
                return 1;
        }
    }
    return 0;
}
