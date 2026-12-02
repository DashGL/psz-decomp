// FUN_02099c90 - readable. matched: src/arm9/FUN_02099c90.c
/* Initialize an NPC Mag descriptor from preset style tables and stamp the table's Mag level bits. */
#include <psz_ui_v5.h>

s32 NpcTable_BuildMagAppearance(NpcDataTable *table, NpcMagDesc *out_mag, s32 preset_idx)
{
    if (preset_idx >= 0 && preset_idx < NPC_TABLE_PRESET_COUNT) {
        s32 status = MagDesc_InitFromStyle(out_mag, g_NpcMagStyleA[2 * preset_idx], g_NpcMagStyleB[2 * preset_idx]);
        out_mag->stat_bits = (out_mag->stat_bits & NPC_TABLE_MAG_LEVEL_MASK) | (table->mag_seed << NPC_TABLE_MAG_LEVEL_SHIFT);
        return status;
    }
    return 0;
}
