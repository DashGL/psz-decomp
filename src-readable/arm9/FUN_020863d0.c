// FUN_020863d0 - readable. matched: src/arm9/FUN_020863d0.c
/* Compute the fx32 bonus multiplier (1.0 + value / bonus_denom) for bonus_key. */
#include <psz_save.h>

extern PartyMgr *g_PartyMgr;

fx32 PartyMgr_CalcBonusScale(s32 bonus_key)
{
    fx32 scale = 0;

    if (g_PartyMgr) {
        s32 denom = g_PartyMgr->bonus_denom;

        if (denom > 0) {
            s32 entry_idx;

            for (entry_idx = 0; entry_idx < PARTY_BONUS_COUNT; entry_idx++) {
                PartyBonusEntry *entry = &g_PartyMgr->bonus_entries[entry_idx];

                if (entry->key == bonus_key)
                    scale = ((entry->value << PARTY_BONUS_FX_SHIFT) / denom) + PARTY_BONUS_FX_ONE;
            }
        }
    }
    return scale;
}
