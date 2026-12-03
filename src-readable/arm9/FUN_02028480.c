// FUN_02028480 - readable. matched: src/arm9/FUN_02028480.c
/* Release a size-prefixed buffer previously allocated by SOCi_Alloc. */
#include <psz_nns_arm_v2.h>

void SOCi_Free(u32 *user_ptr)
{
    if (user_ptr)
        g_SocMemAllocTable.free_fn(0, user_ptr - 1, user_ptr[-1]);
}
