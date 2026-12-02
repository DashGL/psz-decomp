// FUN_0208641c - readable. matched: src/arm9/FUN_0208641c.c
/* Return the remaining headroom (150 - value) for bonus_key when within [1, 150]. */
#include <psz_save.h>

extern PartyMgr *g_PartyMgr;

u32 PartyMgr_GetBonusRemaining(s32 bonus_key)
{
    s32 entry_idx;
    PartyMgr *mgr = g_PartyMgr;

    if (mgr) {
        for (entry_idx = 0; entry_idx < PARTY_BONUS_COUNT; entry_idx++) {
            u8 *slot_base = PARTY_BONUS_BASE(mgr, entry_idx);

            if (bonus_key == PARTY_BONUS_KEY(slot_base)) {
                s32 remain = PARTY_BONUS_MAX_VALUE - PARTY_BONUS_VALUE(slot_base);

                if (remain > 0 && remain <= PARTY_BONUS_MAX_VALUE) {
                    u16 narrowed = remain;

                    return narrowed;
                }
            }
        }
    }
    return 0;
}
