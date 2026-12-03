// FUN_02057388 - readable. matched: src/arm9/FUN_02057388.c
/* Read Slot-2 GBA/option cartridge header over DMA, populate boot module info, and sync with ARM7 over PXI. */
#include "psz_arm_tail_v1.h"
#pragma opt_common_subs off
#pragma opt_propagation off

void AT1_CTRDGi_InitModuleInfo(void)
{
    u32 lock_save[2], timing_save[2], saved_mask;
    u16 saved_ime;
    int prev_owner, idx;

    {
        u32 already_init = g_CtrdgInitialized;
        if (already_init)
            return;
        {
            At1Vu16 *boot_flag = &g_CtrdgBootFlagReg;
            g_CtrdgInitialized = 1;
            if (!(*boot_flag & 1))
                return;
        }
    }

    saved_mask = OS_SetIrqMask(0x40000);
    saved_ime = At1_OsEnableIrq();

    CTRDGi_LockByProcessor(g_CtrdgPxiState[1], lock_save);

    prev_owner = (AT1_REG_EXMEMCNT & 0x8000) >> 15;
    CTRDGi_ChangeLatestAccessCycle(timing_save);
    AT1_REG_EXMEMCNT = AT1_U16(AT1_REG_EXMEMCNT & ~0x8000u);
    DC_InvalidateRange(AT1_CTRDG_DMA_DST_PTR, 0x40);
    MI_DmaCopy16(1, AT1_CTRDG_GBA_ROM_SRC, AT1_CTRDG_DMA_DST_PTR, 0x40);
    AT1_REG_EXMEMCNT = AT1_U16((AT1_REG_EXMEMCNT & ~0x8000u) | (prev_owner << 15));
    CTRDGi_RestoreAccessCycle(timing_save);

    CTRDGi_UnlockByProcessor(g_CtrdgPxiState[1], lock_save);

    if (AT1_CTRDG_FLAG_B || !AT1_CTRDG_FLAG_A) {
        At1CtrdgRomCacheHdr *hdr = &g_CtrdgRomCacheHdr;
        At1CtrdgModOut *out_info = AT1_CTRDG_MOD_OUT_PTR;
        out_info->module_id = hdr->option_id;
        for (idx = 0; idx < 3; idx++)
            out_info->rom_code_bytes[idx] = hdr->rom_code_bytes[idx];
        out_info->maker_code = hdr->maker_code;
        out_info->game_code = hdr->game_code;
        AT1_CTRDG_FLAG_B = AT1_U8(CTRDG_IsOptionCartridge() != 0);
        AT1_CTRDG_FLAG_A = 1;
    }

    AT1_MI_CpuCopy32(AT1_CTRDG_BIOS_SRC, g_CtrdgRomCacheBytes, 0x9c);
    DC_FlushAll();
    CTRDGi_SendPxiWord(AT1_CTRDG_PXI_CACHE_ARG());
    while (g_CtrdgPxiState[0] != 1)
        SVC_WaitByLoop(1);

    At1_OsRestoreIrq(saved_ime);
    OS_SetIrqMask(saved_mask);
}
