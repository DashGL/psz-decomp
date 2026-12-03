// FUN_020e29bc - readable. matched: src/arm9/FUN_020e29bc.c
/* Request GameSpy GP status info for a buddy profile ID. */
#include "psz_upper_v4.h"

s32 DwcFriend_GetBuddyStatusInfo(void *gp_conn, const s32 *profile_id, s32 unused_arg)
{
    return Upper4_GpGetInfo(gp_conn, *profile_id, 0, 0, Upper4_DwcFriend_StatusInfoCb, 0);
}
