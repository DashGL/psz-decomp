// FUN_020e0670 - readable. matched: src/arm9/FUN_020e0670.c
/* Free a DWC memory block using default allocation type 5. */
#include "psz_upper_v4.h"

void DwcMem_FreeDefault(void *block_ptr)
{
    DwcMem_Free(DWC_MEM_TYPE_DEFAULT, block_ptr, 0);
}
