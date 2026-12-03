// FUN_02053ed8 - readable. matched: src/arm9/FUN_02053ed8.c
/* Validate parent parameters: user game info length, beacon period, and channel bounds. */
#include "psz_nitro_arm_v3.h"

s32 WMi_CheckParentParam(const WMParentParam *parent_cfg)
{
    if (parent_cfg->user_game_info_len > WM_USER_GAME_INFO_MAX_LEN)
        return FALSE;
    if (parent_cfg->beacon_period < WM_BEACON_PERIOD_MIN || parent_cfg->beacon_period > WM_BEACON_PERIOD_MAX)
        return FALSE;
    if (parent_cfg->channel < WM_CHANNEL_MIN || parent_cfg->channel > WM_CHANNEL_MAX)
        return FALSE;
    return TRUE;
}
