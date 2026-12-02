// FUN_0209999c - readable. matched: src/arm9/FUN_0209999c.c
/* Copy an NPC preset's appearance bytes and name string into the output profile buffer. */
#include <psz_ui_v5.h>

s32 NpcTable_CopyPresetProfile(NpcDataTable *table, NpcPresetProfileOut *out_profile, s32 preset_idx)
{
    if (preset_idx >= 0 && preset_idx < NPC_TABLE_PRESET_COUNT) {
        out_profile->appearance_a = g_NpcPresetColA[preset_idx * 4];
        out_profile->appearance_b = g_NpcPresetColB[preset_idx * 4];
        out_profile->appearance_c = g_NpcPresetColC[preset_idx * 4];
        if (table->name_entries)
            NpcName_CopyRaw(out_profile->name_buf, &table->name_entries[preset_idx]);
        return 1;
    }
    return 0;
}
