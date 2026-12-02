// FUN_0208e9d8 - readable. matched: src/arm9/FUN_0208e9d8.c
/* Return 1 when mode 0 queries an activated door whose opening animation or suppression finished. */
#include <psz_net.h>

s32 StageDoor_IsOpenComplete(StageDoor *door, s32 query_mode)
{
    if (query_mode == 0) {
        u8 door_flags = *door->state_ptr;

        if (NET_FLAG_ENUM(door_flags, STAGE_FLAG_ACTIVE)) {
            if (NET_FLAG_ENUM(door_flags, STAGE_FLAG_OPENING)) {
                if (StageFx_IsSuppressed())
                    return 1;
                if (door->open_timer >= STAGE_DOOR_OPEN_TICKS)
                    return 1;
            } else
                return 1;
        }
    }
    return 0;
}
