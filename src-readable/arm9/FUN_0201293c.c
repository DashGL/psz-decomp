// FUN_0201293c - readable. matched: src/arm9/FUN_0201293c.c
/* Relocate internal byte offsets in an unpacked NNS_G2d cell data bank (NCER) into runtime pointers. */
#include "psz_arm_tail_v1.h"

void NNS_G2dUnpackNCE(At1G2dCellDataBank *bank)
{
    u32 base_addr;
    u32 vram_data;
    u16 idx;

    bank->cell_data_array += AT1_U32(bank);
    base_addr = NNSi_G2dGetCellBankBase(bank);
    for (idx = 0; idx < bank->num_cells; idx++) {
        void *cell_entry = NNSi_G2dGetCellEntryPtr(bank, idx);
        AT1_U32_AT(cell_entry, 4) += base_addr;
    }
    vram_data = bank->vram_transfer_data;
    if (vram_data) {
        vram_data += AT1_U32(bank);
        bank->vram_transfer_data = vram_data;
        AT1_U32_AT(vram_data, 4) = AT1_U32_AT(vram_data, 4) + vram_data;
        bank->vram_transfer_data = vram_data;
    }
    {
        u32 ext_attr = bank->user_ext_attr;
        if (!ext_attr)
            return;
        ext_attr += AT1_U32(bank);
        bank->user_ext_attr = ext_attr;
        NNSi_G2dUnpackUserExtAttr(AT1_PTR(ext_attr));
    }
}
