// FUN_0202b9a0 - readable. matched: src/arm9/FUN_0202b9a0.c
/* Copy an MD5 input message block via MI_CpuCopy8. */
#include <psz_nns_arm_v2.h>

void CPSi_Md5CopyBlock(void *dst, const void *src, u32 byte_len)
{
    MI_CpuCopy8(src, dst, byte_len);
}
