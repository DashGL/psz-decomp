// FUN_020c0948 - readable. matched: src/arm9/FUN_020c0948.c
/* Overwrite the first sample_count (1..3) bytes of the Wi-Fi signal history buffer from samples. */
#include <psz_engine_ext.h>

s32 WifiSignalHistory_SetPrefix(const s8 *samples, s32 sample_count)
{
    if (sample_count >= WIFI_SIGNAL_BATCH_MIN && sample_count <= WIFI_SIGNAL_BATCH_MAX) {
        s8 *write_ptr = g_WifiSignalHistory;
        s8 *write_end = write_ptr + sample_count;

        if (write_ptr < write_end) {
            for (; write_ptr < write_end; write_ptr++, samples++)
                *write_ptr = *samples;
        }
        return 1;
    }
    return 0;
}
