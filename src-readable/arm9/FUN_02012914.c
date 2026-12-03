// FUN_02012914 - readable. matched: src/arm9/FUN_02012914.c
/* Look up a cell data entry by index in an NNSG2dCellDataBank using 8-byte or 16-byte stride. */
#include "psz_sdk_arm_v4.h"

s32 NNS_G2dGetCellDataByIdx(NnsV4G2dCellDataBank *cell_bank, u32 cell_idx)
{
    u16 num_cells;
    u16 bank_attr;
    u32 cell_ptr;

    num_cells = cell_bank->num_cells;
    if (cell_idx >= num_cells)
        return 0;
    bank_attr = cell_bank->bank_attributes;
    cell_ptr = cell_bank->cell_array_base;
    if (bank_attr & 1)
        cell_ptr += cell_idx << 4;
    else
        cell_ptr += cell_idx << 3;
    return cell_ptr;
}
