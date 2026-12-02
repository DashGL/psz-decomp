// FUN_020c0a7c - readable. matched: src/arm9/FUN_020c0a7c.c
/* Remove target_key from a 64-bit key list, compacting trailing entries left and zeroing the tail. */
#include <psz_engine_ext.h>

s32 WifiKeyList_Remove(u64 target_key, WifiKey64Entry *entries, s32 entry_count)
{
    s32 found_idx = WifiKeyList_FindIndex(target_key, entries, entry_count);

    if (found_idx >= 0) {
        WifiKey64Entry *write_cur = &entries[found_idx];
        WifiKey64Entry *read_cur = write_cur + 1;
        WifiKey64Entry *last_slot = &entries[entry_count] - 1;

        if (read_cur <= last_slot) {
            while (read_cur <= last_slot) {
                u32 lo_word = read_cur->lo;
                u32 hi_word = read_cur->hi;

                read_cur++;
                write_cur->lo = lo_word;
                write_cur->hi = hi_word;
                write_cur++;
            }
        }
        last_slot->lo = 0;
        last_slot->hi = 0;
        return 1;
    }
    return 0;
}
