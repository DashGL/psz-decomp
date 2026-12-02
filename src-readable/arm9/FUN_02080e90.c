// FUN_02080e90 - readable. matched: src/arm9/FUN_02080e90.c
/* Zero the 7-slot preset bitmap table and load each preset file from disk. */
#include <psz_status.h>

void StageData_LoadTables(CanvasBitmap *presets)
{
    char path_buf[STAGE_PATH_BUF_BYTES];

    StageData_ZeroFast(presets, STAGE_DATA_PRESET_BYTES);
    for (int preset_idx = 0; preset_idx < STAGE_DATA_PRESET_COUNT; preset_idx++) {
        crt_snprintf(path_buf, STAGE_PATH_BUF_BYTES, g_StagePresetPathFmt, preset_idx);
        File_ReadToBuf(path_buf, &presets[preset_idx]);
    }
}
