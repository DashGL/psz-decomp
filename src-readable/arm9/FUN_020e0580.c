// FUN_020e0580 - readable. matched: src/arm9/FUN_020e0580.c
/* Return the 32-byte DWC memory block header preceding a user allocation pointer. */
#include "psz_upper_v1.h"

DwcMemBlockHeader *DwcMem_GetBlockHeader(DwcMemBlockHeader *user_ptr)
{
    return user_ptr - 1;
}
