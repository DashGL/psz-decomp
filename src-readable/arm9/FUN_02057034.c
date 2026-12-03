// FUN_02057034 - readable. matched: src/arm9/FUN_02057034.c
/* Verify that the Slot-2 GBA/option cartridge has not been removed by checking header IDs under bus lock. */
#include "psz_arm_tail_v1.h"

int CTRDG_IsOptionCartridge(void)
{
    int lock_save[2];
    int cycle_save[2];
    int is_present = 1;
    At1GbaRomHeader *rom_hdr = CTRDG_GBA_ROM_HEADER_PTR;
    At1CtrdgModuleInfo *mod_info = CTRDG_MODULE_INFO_PTR;

    if (mod_info->module_id == CTRDG_INVALID_MODULE_ID)
        return 0;
    if (mod_info->detect_pull_out == 1)
        return 0;
    CTRDGi_LockByProcessor(g_CtrdgWork.lock_id, lock_save);
    CTRDGi_ChangeLatestAccessCycle(cycle_save);
    if ((rom_hdr->fixed_value == CTRDG_GBA_FIXED_MAGIC && mod_info->module_id != rom_hdr->option_id) ||
        (rom_hdr->fixed_value != CTRDG_GBA_FIXED_MAGIC && mod_info->module_id != CTRDG_OPTION_ALT_ID_REG) ||
        (mod_info->game_code != rom_hdr->game_code && mod_info->is_agb_cart != 0)) {
        is_present = 0;
        mod_info->detect_pull_out = 1;
    }
    CTRDGi_RestoreAccessCycle(cycle_save);
    CTRDGi_UnlockByProcessor(g_CtrdgWork.lock_id, lock_save);
    return is_present;
}
