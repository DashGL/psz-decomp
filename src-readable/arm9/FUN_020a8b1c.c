// FUN_020a8b1c - readable. matched: src/arm9/FUN_020a8b1c.c
/* Return 1 if a Mag can be fed now (feed count < 5 or > 180 RTC seconds since last feed). */
#include <psz_hud_sys.h>

int MagFeed_CanFeedNow(const MagFeedData *mag_data)
{
    int can_feed = 0;

    if (((mag_data->feed_word & MAG_FEED_COUNT_MASK) >> MAG_FEED_COUNT_SHIFT) < MAG_FEED_MAX_BEFORE_WAIT)
        can_feed = 1;
    else {
        s32 curr_sec = RtcClock_GetMonthSeconds();
        s32 prev_sec = MagFeed_UnpackTimestamp(mag_data->feed_word);
        if (prev_sec <= curr_sec) {
            if (curr_sec - prev_sec > MAG_FEED_COOLDOWN_SECS)
                can_feed = 1;
        } else {
            s32 curr_day = ((curr_sec / MAG_FEED_SECS_PER_MIN) / MAG_FEED_SECS_PER_MIN) / 24;
            s32 prev_day;
            s32 prev_day_base;
            curr_sec -= curr_day * MAG_FEED_SECS_PER_DAY;
            prev_day = ((prev_sec / MAG_FEED_SECS_PER_MIN) / MAG_FEED_SECS_PER_MIN) / 24;
            prev_day_base = prev_day * MAG_FEED_SECS_PER_DAY;
            if (curr_day > 1 || prev_day < MAG_FEED_MONTH_ROLL_MIN_DAY)
                can_feed = 1;
            else if (curr_sec + MAG_FEED_SECS_PER_DAY - (prev_sec - prev_day_base) > MAG_FEED_COOLDOWN_SECS)
                can_feed = 1;
        }
    }
    return can_feed;
}
