// FUN_02096958 - readable. matched: src/arm9/FUN_02096958.c
/* Collect up to 3 active bit indices from the 5-bit seen mask into out_ids. */
#include <psz_world_fx.h>

s32 FieldChatMgr_CollectActiveBits(FieldChatMgr *mgr, s32 *out_ids)
{
    s32 active_cnt = 0;
    s32 bit_idx;

    for (bit_idx = 0; bit_idx < FIELD_CHAT_ACTIVE_BIT_SLOTS; bit_idx++) {
        if (mgr->seen_mask & (1u << bit_idx)) {
            if (out_ids)
                out_ids[active_cnt] = bit_idx;
            active_cnt++;
            if (active_cnt >= FIELD_CHAT_COLLECT_LIMIT)
                break;
        }
    }
    return active_cnt;
}
