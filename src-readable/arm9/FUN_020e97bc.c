// FUN_020e97bc - readable. matched: src/arm9/FUN_020e97bc.c
/* Verify error, AID validity, send state, buffer space, and quota before sending. */
#include "psz_upper_v6.h"

s32 DwcTransport_CanSendPacket(s32 target_aid, s32 header_type)
{
    if (Upper6_DwcError_HasError()
        || (header_type == 1 && Upper6_DwcMain_IsValidAid(target_aid) == 0)
        || Upper6_DwcConn_HasAid(target_aid) == 0)
        return 0;
    if (Upper6_DwcTransport_GetSendSt(target_aid) == 1)
        return 0;
    if (Upper6_DwcTransport_GetFreeSp(target_aid) < Upper6_DwcTransport_GetHdrSize(header_type))
        return 0;
    if (Upper6_DwcTransport_CanSendMore())
        return 1;
    return 0;
}
