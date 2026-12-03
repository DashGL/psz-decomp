// FUN_020d8640 - readable. matched: src/arm9/FUN_020d8640.c
/* Test server status flags on an indirectly referenced ServerBrowsing server entry. */
#include "psz_upper_v1.h"

u32 SbServer_CheckFlagsPtr(void **server_slot, u32 flag_mask)
{
    return SbServer_TestFlags(*server_slot, flag_mask);
}
