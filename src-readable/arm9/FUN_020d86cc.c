// FUN_020d86cc - readable. matched: src/arm9/FUN_020d86cc.c
/* Store the split-packet sequence number on a ServerBrowsing server entry. */
#include "psz_upper_v1.h"

void SbServer_SetSplitNum(SbServer *server, s32 split_num)
{
    server->split_num = split_num;
}
