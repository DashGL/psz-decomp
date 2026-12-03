// FUN_020128a8 - readable. matched: src/arm9/FUN_020128a8.c
/* Compute the end address of a cell data array using 16-byte (VRAM-transfer) or 8-byte stride. */
#include "psz_sdk_arm_v4.h"

s32 NNSi_G2dGetCellBankEnd(NnsV4G2dCellDataBank *cell_bank)
{
    if (cell_bank->bank_attributes & 1)
        return SDK_V4_VOL_S32(cell_bank->cell_array_base) + SDK_V4_S32(cell_bank->num_cells) * 16;
    return SDK_V4_VOL_S32(cell_bank->cell_array_base) + SDK_V4_S32(cell_bank->num_cells) * 8;
}
