// FUN_02086ff0 - readable. matched: src/arm9/FUN_02086ff0.c
/* Fold elapsed play seconds into profile->play_minutes (clamped to 59999) and keep remainder. */
#include <psz_save.h>

void SaveProfile_UpdatePlayTime(SaveProfile *profile)
{
    profile->play_minutes += PlayTimer_GetSeconds() / SAVE_SECONDS_PER_MINUTE;
    if (profile->play_minutes > SAVE_PLAYTIME_MAX_MINUTES)
        profile->play_minutes = SAVE_PLAYTIME_MAX_MINUTES;
    if (PlayTimer_GetSeconds())
        PlayTimer_SetSeconds(PlayTimer_GetSeconds() % SAVE_SECONDS_PER_MINUTE);
}
