// FUN_020e98e0 - readable. matched: src/arm9/FUN_020e98e0.c
/* Send an unreliable transport payload to a valid peer AID and fire send callback. */
#include "psz_upper_v6.h"

s32 DwcTransport_SendUnreliable(s32 target_aid, const void *payload, s32 byte_len)
{
    void (*send_cb)(s32, s32);
    if (Upper6_DwcError_HasError())
        return 0;
    if (Upper6_DwcMain_IsValidAid(target_aid) == 0)
        return 0;
    if (byte_len > g_DwcTransportCtrl->send_split_max)
        return 0;
    DwcTransport_SendGt2Raw(target_aid, payload, byte_len, 0);
    send_cb = g_DwcTransportCtrl->send_cb;
    if (send_cb)
        send_cb(byte_len, target_aid);
    return 1;
}
