// FUN_020c0904 - readable. matched: src/arm9/FUN_020c0904.c
/* Shift the 32-byte signal history buffer right by sample_count (1..3) and fill the front with sample_val. */
#include <psz_engine_ext.h>

s32 WifiSignalHistory_Push(s32 sample_count, s8 sample_val)
{
    if (sample_count >= WIFI_SIGNAL_BATCH_MIN && sample_count <= WIFI_SIGNAL_BATCH_MAX) {
        s8 *write_ptr = &g_WifiSignalHistory[WIFI_SIGNAL_HISTORY_LEN - 1];
        s8 *read_ptr = write_ptr - sample_count;
        s8 *head = g_WifiSignalHistory;
        s8 *fill_ptr;
        s8 *fill_end;

        if (read_ptr >= head) {
            for (; read_ptr >= head; write_ptr--, read_ptr--)
                *write_ptr = *read_ptr;
        }
        fill_ptr = g_WifiSignalHistory;
        fill_end = fill_ptr + (sample_count - 1);
        while (fill_ptr <= fill_end)
            *fill_ptr++ = sample_val;
        return 1;
    }
    return 0;
}
