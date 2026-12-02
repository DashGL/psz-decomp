// FUN_020a6774 - readable. matched: src/arm9/FUN_020a6774.c
/* Load and register the 19 group-A preset visual-chat stamps (1-based filenames). */
#include <psz_hud_sys.h>

void HudStampMgr_LoadPresetGroupA(HudStampMgr *stamp_mgr)
{
    HudStampEntry stamp_entry;
    char path_buf[HUD_STAMP_PATH_BUF_LEN];
    int slot_idx;

    HudStampEntry_Init(&stamp_entry);
    for (slot_idx = 0; slot_idx < HUD_STAMP_PRESET_A_COUNT; slot_idx++) {
        crt_snprintf(path_buf, HUD_STAMP_PATH_BUF_LEN, g_StampFmtA, slot_idx + 1);
        HudStampFile_Load(path_buf, &stamp_entry);
        HudStampBank_Register(stamp_mgr->stamp_bank, slot_idx, &stamp_entry);
    }
}
