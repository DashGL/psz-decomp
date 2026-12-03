// FUN_020d71f8 - readable. matched: src/arm9/FUN_020d71f8.c
/* Match and clear a client-message key entry for the given endpoint IP, port, and key. */
#include "psz_upper_v8.h"

s32 Qr2_ConsumeClientMessageKey(Qr2Rec *rec, Qr2Endpoint *endpoint, u32 key)
{
    s32 slot;
    for (slot = 0; slot < QR2_CLIENT_MSG_SLOTS; slot++) {
        if (endpoint->ip == rec->client_msg_keys[slot].ip &&
            endpoint->port == rec->client_msg_keys[slot].port &&
            key == rec->client_msg_keys[slot].key) {
            rec->client_msg_keys[slot].ip = 0;
            rec->client_msg_keys[slot].port = 0;
            return 1;
        }
    }
    return 0;
}
