// FUN_02027ec8 - readable. matched: src/arm9/FUN_02027ec8.c
/* Round a byte size upward to the next 4-byte boundary. */
#include <psz_nns_arm_v2.h>

u32 SOCLi_RoundUp4(u32 byte_len)
{
    return (byte_len + 3u) & ~3u;
}
