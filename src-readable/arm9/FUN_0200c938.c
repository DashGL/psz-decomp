// FUN_0200c938 - readable. matched: src/arm9/FUN_0200c938.c
// Zero-fill a byte buffer and return its base pointer (MSL runtime __clear).
// name-prov: dst - matches destination buffer role in twin and callers.
#include <nitro_sdk.h>

u8 *crt_clear(u8 *dst, int count)
{
    u8 *cursor = dst;
    if (!dst || !count)
        return dst;
    do {
        *cursor++ = 0;
        count--;
    } while (count);
    return dst;
}
