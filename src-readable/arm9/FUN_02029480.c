// FUN_02029480 - readable. matched: src/arm9/FUN_02029480.c
/* Return the byte length of a hostname label up to the next '.' separator or NUL terminator. */
#include "psz_nns_arm_v3.h"

u32 CPSi_HostnameLabelLen(const s8 *label)
{
    const s8 *start = label;

    while (*label != '.' && *label)
        label++;
    return NNS3_PTR_DIFF(label, start);
}
