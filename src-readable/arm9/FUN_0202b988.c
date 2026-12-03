// FUN_0202b988 - readable. matched: src/arm9/FUN_0202b988.c
/* Copy a byte range for MD5 state or digest serialization via MI_CpuCopy8. */
#include <psz_nns_arm_v2.h>

void CPSi_Md5CopyBytes(void *dst, const void *src, u32 byte_len)
{
    MI_CpuCopy8(src, dst, byte_len);
}
