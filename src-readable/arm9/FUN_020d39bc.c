// FUN_020d39bc - readable. matched: src/arm9/FUN_020d39bc.c
/* Process a client challenge on the server side and transmit the server challenge/response. */
#include "psz_upper_v8.h"

s32 Gti2_HandleServerChallenge(Gti2Connection *conn, const u8 *msg, s32 msg_len)
{
    u8 response_buf[GTI2_CHALLENGE_LEN];
    u8 challenge_buf[GTI2_CHALLENGE_LEN];
    if (conn->state != GTI2_STATE_AWAITING_CLI_CHAL) {
        if (Gti2_HandleUnexpectedMsg(conn))
            return 1;
        return 0;
    }
    if (msg_len < GTI2_CHALLENGE_LEN) {
        if (Gti2_HandleUnexpectedMsg(conn))
            return 1;
        return 0;
    }
    Gti2_ComputeChallengeResponse(response_buf, msg);
    Gti2_GenerateChallenge(challenge_buf);
    Gti2_ComputeChallengeResponse(conn->response, challenge_buf);
    if (Gti2_SendServerChallenge(conn, response_buf, challenge_buf) == 0)
        return 0;
    conn->state = GTI2_STATE_AWAITING_CLI_RESP;
    return 1;
}
