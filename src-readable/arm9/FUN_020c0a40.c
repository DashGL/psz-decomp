// FUN_020c0a40 - readable. matched: src/arm9/FUN_020c0a40.c
/* Find a 64-bit key in the pair table and shift preceding entries right to move it to index 0. */
#include <psz_engine_v3.h>

s32 FriendKey_MoveToFront(u64 key, FriendKeyPair *table, s32 count)
{
    s32 found_idx = ENG3_FIND_KEY_PAIR(key, table, count);

    if (found_idx >= 0) {
        FriendKeyPair *write_ptr = table + found_idx;
        FriendKeyPair *read_ptr = write_ptr - 1;

        if (read_ptr >= table) {
            while (read_ptr >= table) {
                u32 prev_lo = read_ptr->lo;
                u32 prev_hi = read_ptr->hi;
                read_ptr--;
                write_ptr->lo = prev_lo;
                write_ptr->hi = prev_hi;
                write_ptr--;
            }
        }
        table[0].lo = ENG3_U64_LO(key);
        table[0].hi = ENG3_U64_HI(key);
        return 1;
    }
    return 0;
}
