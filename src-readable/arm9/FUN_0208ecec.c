// FUN_0208ecec - readable. matched: src/arm9/FUN_0208ecec.c
/* Return 1 when bit 0 of the StageDoor's linked state flag byte is set. */
#include <psz_net.h>

s32 StageDoor_IsActivated(StageDoor *door)
{
    u8 *state_byte = door->state_ptr;
    u32 active_flag = NET_FLAG_BIT_U32(state_byte[0], STAGE_FLAG_ACTIVE);

    if (active_flag)
        return 1;
    return 0;
}
