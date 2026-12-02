// FUN_020103dc - readable. matched: src/arm9/FUN_020103dc.c
/* Detach a stream handle from its archive stream player if one is attached. */
#include <psz_sdk_arm.h>

void NNS_SndStrmHandleRelease(NnsSndStrmHandle *strm_handle)
{
    NnsSndArcStrmPlayer *strm_player = strm_handle->player;

    if (strm_player) {
        strm_player->handle = 0;
        strm_handle->player = 0;
    }
}
