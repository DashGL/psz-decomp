// FUN_0200e300 - readable. matched: src/arm9/FUN_0200e300.c
/* Stop an active NNS_SndStrm object asynchronously if its active flag bit 0 is set, else return it unchanged. */
#include "psz_arm_tail_v1.h"

At1NnsSndStrmObj *NNS_SndStrmStopAsync(At1NnsSndStrmObj *strm)
{
    s32 active_bits = strm->active_flag;

    if ((active_bits << 31) >> 31 == 0)
        return strm;
    return NNSi_SndStrmStopInternal(strm);
}
