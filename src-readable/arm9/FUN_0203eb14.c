// FUN_0203eb14 - readable. matched: src/arm9/FUN_0203eb14.c
// Returns 1 on the staggered 40-frame tick slot assigned to player slot (frame % 40 == 10 * slot).

#include <psz_player.h>

extern PlayerManager *g_PlayerManager;

int PlayerManager_IsSlotTickFrame(u32 slot) {
    PlayerManager *mgr = g_PlayerManager;
    if (mgr) {
        u64 div_rem = rt_sdiv_rem(mgr->frame_counter, PLAYER_TICK_PERIOD);
        u32 rem = div_rem >> 32;
        if (rem == PLAYER_TICK_STRIDE * slot) {
            return 1;
        }
    }
    return 0;
}
