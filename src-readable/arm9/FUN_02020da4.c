// FUN_02020da4 - readable. matched: src/arm9/FUN_02020da4.c
/* Compute the required work buffer byte size for block_count linked-list palette VRAM nodes. */
#include "psz_nns_arm_v4.h"

u32 NNS_GfdGetLnkPlttVramManagerWorkSize(u32 block_count)
{
    return block_count << NNS_GFD_LNK_BLOCK_SIZE_SHIFT;
}
