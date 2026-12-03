// FUN_020e6b38 - readable. matched: src/arm9/FUN_020e6b38.c
/* Copy a host-provided peer profile ID list into the pending match peer buffer. */
#include "psz_upper_v6.h"

void DwcMatch_StorePendingPeerList(s32 host_pid, const s32 *src_list)
{
    s32 total_words = src_list[0] + 2;
    if (UPPER6_TO_U32(total_words) > 2)
        MI_CpuCopy32(src_list + 1, Upper6_DwcMatch_GetCtrl()->pending_peer_pids, (total_words - 2) * 4);
    Upper6_DwcMatch_GetCtrl()->pending_peer_count = total_words - 1;
    Upper6_DwcMatch_GetCtrl()->pending_host_pid = host_pid;
}
