// FUN_02084ce8 - readable. matched: src/arm9/FUN_02084ce8.c
/* Return 1 when the local player's session slot matches the host slot. */
#include <psz_save.h>

u32 GameConfig_IsLocalHost(void)
{
    s32 local_slot = NetSession_GetLocalSlot();
    s32 host_slot = NetSession_GetHostSlot();

    if (host_slot == local_slot)
        return 1;
    return 0;
}
