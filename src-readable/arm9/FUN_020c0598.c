// FUN_020c0598 - readable. matched: src/arm9/FUN_020c0598.c
/* Allocate the next unused 16-bit friend record UID across all 64 active roster slots. */
#include <psz_engine_v5.h>

u32 FriendRoster_AllocUniqueId(void)
{
    FriendSaveState *save_state = &g_FriendSaveState;
    s32 try_idx;
    u32 chosen_uid;

    for (try_idx = 0; try_idx < FRIEND_UID_MAX_ATTEMPTS; ++try_idx) {
        s32 slot_free = 1;
        s32 slot_idx;

        for (slot_idx = 0; slot_idx < FRIEND_ROSTER_CAPACITY; ++slot_idx) {
            if (DwcFriendKey_IsValid(&g_FriendKeyTable[slot_idx]) == 1) {
                u16 existing_uid = save_state->records[slot_idx].uid;

                if (existing_uid == save_state->next_uid) {
                    slot_free = 0;
                    break;
                }
            }
        }
        if (slot_free == 1)
            break;
        ++save_state->next_uid;
    }
    chosen_uid = save_state->next_uid;
    save_state->next_uid = chosen_uid + 1;
    return chosen_uid;
}
