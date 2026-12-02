// FUN_020308bc - readable. matched: src/arm9/FUN_020308bc.c
/* Initialize an area flag bank header and allocate storage for row_count area rows. */
#include <psz_stage_v2.h>

AreaFlagBank *AreaFlagBank_Init(AreaFlagBank *bank, s32 row_count, u32 owner_flag)
{
    bank->buffer = 0;
    bank->row_count = 0;
    bank->active_area = STAGE_V2_SENTINEL_NONE;
    bank->owner_flag = owner_flag;
    AreaFlagBank_AllocRows(bank, row_count);
    return bank;
}
