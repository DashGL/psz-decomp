// FUN_0206235c - readable. matched: src/arm9/FUN_0206235c.c
/* Advance the Multiboot beacon cursor to the next registered MBGameInfo or send an empty beacon. */
#include "psz_nitro_arm_v5.h"

s32 MBi_SelectNextGameInfo(void)
{
    if (!g_MbBeaconWork.list_head) {
        u32 ggid = MBi_GetGgid();
        u16 tgid = MBi_GetTgid();
        WM_SetGameInfo(0, g_MbEmptyGameInfo, WM_GAMEINFO_MAX_BYTES, ggid, tgid, 8);
        return 0;
    } else {
        MBGameInfo *cur_info = g_MbBeaconWork.current;
        MBGameInfo *next_info;
        if (cur_info && (next_info = cur_info->next)) {
            /* keep advancing along linked list */
        } else
            next_info = g_MbBeaconWork.list_head;
        g_MbBeaconWork.current = next_info;
        MBi_ResetBeaconCursor();
        g_MbBeaconWork.last_seq = g_MbBeaconWork.current->seq_no_volat;
        g_MbBeaconWork.state = MB_BEACON_STATE_READY;
        return 1;
    }
}
