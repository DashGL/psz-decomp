// FUN_020622d0 - readable. matched: src/arm9/FUN_020622d0.c
/* Run the Multiboot game-info beacon state machine until a fixed or volatile fragment is sent. */
#include "psz_nitro_arm_v5.h"

s32 MBi_SendGameInfoBeacon(s32 dst_buf, s32 max_len, s32 mode)
{
    MBBeaconWork *beacon_work = &g_MbBeaconWork;
    for (;;) {
        switch (beacon_work->state) {
        case MB_BEACON_STATE_IDLE:
        case MB_BEACON_STATE_NEXT:
            if (!MBi_SelectNextGameInfo())
                return;
            break;
        case MB_BEACON_STATE_READY:
            MBi_PrepareBeaconFragment();
            break;
        case MB_BEACON_STATE_SEND_FIXED:
            return MBi_SendBeaconFixed(dst_buf, max_len, mode);
        case MB_BEACON_STATE_ADVANCE:
            MBi_AdvanceBeaconFragment();
            break;
        case MB_BEACON_STATE_SEND_VOLATILE:
            return MBi_SendBeaconVolatile(dst_buf, max_len, mode);
        case MB_BEACON_STATE_WAIT:
            break;
        }
    }
}
