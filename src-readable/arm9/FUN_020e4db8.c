// FUN_020e4db8 - readable. matched: src/arm9/FUN_020e4db8.c
/* Remove a node from the matchmaking peer arrays, clear its AID bit, and return its profile ID. */
#include "psz_upper_v9.h"

s32 DwcMatch_RemoveNodeAt(s32 node_idx, s32 node_count)
{
    s32 removed_pid;
    s32 shift_idx;
    if (!DwcMatch_GetControl())
        return 0;
    removed_pid = DwcMatch_GetControl()->node_pids[node_idx];
    DwcMatch_GetControl()->aid_bitmap &= ~(1 << DwcMatch_GetControl()->node_aids[node_idx]);
    DwcMatch_SyncAidList();
    if (node_idx < node_count - 1) {
        for (shift_idx = 0; shift_idx < node_count - node_idx - 1; shift_idx++) {
            DwcMatch_GetControl()->node_ips[node_idx + shift_idx] = DwcMatch_GetControl()->node_ips[node_idx + shift_idx + 1];
            DwcMatch_GetControl()->node_ports[node_idx + shift_idx] = DwcMatch_GetControl()->node_ports[node_idx + shift_idx + 1];
            DwcMatch_GetControl()->node_pids[node_idx + shift_idx] = DwcMatch_GetControl()->node_pids[node_idx + shift_idx + 1];
            DwcMatch_GetControl()->node_pub_ips[node_idx + shift_idx] = DwcMatch_GetControl()->node_pub_ips[node_idx + shift_idx + 1];
            DwcMatch_GetControl()->node_pub_ports[node_idx + shift_idx] = DwcMatch_GetControl()->node_pub_ports[node_idx + shift_idx + 1];
            DwcMatch_GetControl()->node_aids[node_idx + shift_idx] = DwcMatch_GetControl()->node_aids[node_idx + shift_idx + 1];
        }
    }
    if (node_count > 0) {
        DwcMatch_GetControl()->node_ips[node_count - 1] = 0;
        DwcMatch_GetControl()->node_ports[node_count - 1] = 0;
        DwcMatch_GetControl()->node_pids[node_count - 1] = 0;
        DwcMatch_GetControl()->node_pub_ips[node_count - 1] = 0;
        DwcMatch_GetControl()->node_pub_ports[node_count - 1] = 0;
        DwcMatch_GetControl()->node_aids[node_count - 1] = 0;
    }
    return removed_pid;
}
