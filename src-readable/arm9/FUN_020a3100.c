// FUN_020a3100 - readable. matched: src/arm9/FUN_020a3100.c
/* Apply an incoming switch sync packet's action code (0, 1, or 2) to the area flag table. */
#include <psz_hud_sys.h>

void StageSwitchA_ApplySyncFlag(StageSwitchSyncPkt *pkt)
{
    u8 *flag_byte;

    if (pkt->action_code == 0) {
        flag_byte = AreaFlagTable_GetEntry(g_AreaFlagTable, pkt->key_bytes);
        if (Hud_BoolEnum(*flag_byte & STAGE_AREA_FLAG_ACTIVE) == 0)
            *flag_byte |= STAGE_AREA_FLAG_ACTIVE;
    } else if (pkt->action_code == 1) {
        flag_byte = AreaFlagTable_GetEntry(g_AreaFlagTable, pkt->key_bytes);
        *flag_byte |= STAGE_AREA_FLAG_BIT2;
    } else if (pkt->action_code == 2) {
        flag_byte = AreaFlagTable_GetEntry(g_AreaFlagTable, pkt->key_bytes);
        *flag_byte |= STAGE_AREA_FLAG_BIT3;
    }
}
