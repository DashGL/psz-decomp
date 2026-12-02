// FUN_020a8f40 - readable. matched: src/arm9/FUN_020a8f40.c
/* Add a signed delta to a Mag's 7-bit meter field (bits 25..31), clamping at 100. */
#include <psz_hud_sys.h>

void MagFeed_AddMeter(MagFeedData *mag_data, int delta)
{
    int cur_val = MagFeed_UnpackMeter(mag_data->meter_word);
    int updated = delta + cur_val;

    if (updated > MAG_METER_MAX_VALUE)
        updated = MAG_METER_MAX_VALUE;
    mag_data->meter_word = (mag_data->meter_word & MAG_METER_CLEAR_MASK) | (updated << MAG_METER_VALUE_SHIFT);
}
