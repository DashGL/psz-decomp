// FUN_020c0abc - readable. matched: src/arm9/FUN_020c0abc.c
/* Prepend new_key to a 64-bit key list if not already present, shifting existing entries right. */
#include <psz_engine_ext.h>

s32 WifiKeyList_Prepend(u64 new_key, WifiKey64Entry *entries, s32 entry_count)
{
    if (WifiKeyList_FindIndex(new_key, entries, entry_count) < 0) {
        WifiKey64Entry *write_cur = entries + entry_count - 1;
        WifiKey64Entry *read_cur = write_cur - 1;

        if (read_cur >= entries) {
            while (read_cur >= entries) {
                u32 lo_word = read_cur->lo;
                u32 hi_word = read_cur->hi;

                read_cur--;
                write_cur->lo = lo_word;
                write_cur->hi = hi_word;
                write_cur--;
            }
        }
        entries[0].lo = EXT_U64_LO(new_key);
        entries[0].hi = EXT_U64_HI(new_key);
    }
    return 1;
}
