// FUN_020d31ac - readable. matched: src/arm9/FUN_020d31ac.c
/* Copy initial connect data and callbacks, then send a GT2 client challenge packet. */
#include "psz_upper_v8.h"

s32 Gti2_StartConnectionAttempt(Gti2Connection *conn, void *init_msg, s32 init_len, Gti2ConnCallbacks *callbacks)
{
    u8 challenge[GTI2_CHALLENGE_LEN];
    Gti2_CheckMessageLen(&init_msg, &init_len);
    if (init_len > 0) {
        void *copy_buf = Gs_Malloc(init_len);
        conn->initial_data = copy_buf;
        if (!copy_buf)
            return 1;
        Upper8_MemCpy(copy_buf, init_msg, init_len);
        conn->initial_data_len = init_len;
    }
    if (callbacks)
        conn->callbacks = *callbacks;
    Gti2_GenerateChallenge(challenge);
    Gti2_ComputeChallengeResponse(conn->response, challenge);
    Gti2_SendClientChallenge(conn, challenge);
    conn->state = GTI2_STATE_AWAITING_SRV_CHAL;
    return 0;
}
