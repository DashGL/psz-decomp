// FUN_020103d0 - readable. matched: src/arm9/FUN_020103d0.c
/* Initialize a sound stream handle to an unattached empty state. */
#include <psz_sdk_arm.h>

void NNS_SndStrmHandleInit(NnsSndStrmHandle *strm_handle)
{
    strm_handle->player = 0;
}
