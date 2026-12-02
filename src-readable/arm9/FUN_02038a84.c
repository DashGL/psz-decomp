// FUN_02038a84 - readable. matched: src/arm9/FUN_02038a84.c
/* Reset a player profile data block to default scales (256, 128), zeroed flags, and cleared tech levels. */
#include <psz_stage_v4.h>

void PlayerProfileData_ResetDefaults(PlayerProfileDataV4 *profile)
{
    s32 idx;
    ProfileTail_ClearV4(profile->str_a);
    ProfileTail_ClearV4(profile->str_b);
    profile->flags[0] = 0;
    profile->flags[1] = 0;
    profile->flags[2] = 0;
    profile->flags[3] = 0;
    profile->flags[4] = 0;
    profile->flags[5] = 0;
    profile->flags[6] = 0;
    profile->flags[7] = 0;
    profile->flags[8] = 0;
    profile->flags[9] = 0;
    profile->score = 0;
    profile->base_scale_x = 256;
    profile->base_scale_y = 128;
    profile->offset_a = 0;
    profile->offset_b = 0;
    profile->offset_c = 0;
    profile->offset_d = 0;
    profile->head_flag = 0;
    profile->ready_flag = 1;
    for (idx = 0; idx < 5; idx++)
        profile->slot_a[idx] = 0;
    for (idx = 0; idx < 8; idx++)
        profile->slot_b[idx] = 0;
    for (idx = 0; idx < 11; idx++)
        profile->tech_levels[idx] = 0;
}
