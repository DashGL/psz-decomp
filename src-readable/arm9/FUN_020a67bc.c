// FUN_020a67bc - readable. matched: src/arm9/FUN_020a67bc.c
/* Load and register the 7 group-B preset visual-chat stamps (0-based filenames). */
#include <psz_hud_sys.h>

void HudStampMgr_LoadPresetGroupB(HudStampMgr *stamp_mgr)
{
    HudStampEntry stamp_entry;
    char path_buf[HUD_STAMP_PATH_BUF_LEN];
    int slot_idx;

    HudStampEntry_Init(&stamp_entry);
    for (slot_idx = 0; slot_idx < HUD_STAMP_PRESET_B_COUNT; slot_idx++) {
        crt_snprintf(path_buf, HUD_STAMP_PATH_BUF_LEN, g_StampFmtB, slot_idx);
        HudStampFile_Load(path_buf, &stamp_entry);
        HudStampBank_Register(stamp_mgr->stamp_bank, slot_idx, &stamp_entry);
    }
}
