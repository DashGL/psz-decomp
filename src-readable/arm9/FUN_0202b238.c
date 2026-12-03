// FUN_0202b238 - readable. matched: src/arm9/FUN_0202b238.c
/* Expect ChangeCipherSpec followed by Finished during SSL handshake; returns 0 on success. */
#include "psz_nns_arm_v3.h"

s32 CPSi_SslVerifyFinished(CpsSoc *soc)
{
    if (CPSi_SslReadHandshakeMsg(soc) != CPS_SSL_HS_CHANGE_CIPHER)
        return 1;
    return CPSi_SslReadHandshakeMsg(soc) != CPS_SSL_HS_FINISHED;
}
