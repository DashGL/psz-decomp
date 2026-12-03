// FUN_0200c2dc - readable. matched: src/arm9/FUN_0200c2dc.c
/* Allocate and construct a C++ array with optional cookie header, rolling back and freeing on throw. */
#include <psz_sdk_arm_v3.h>

#ifdef __cplusplus
extern "C" {
#endif

void *MW_ConstructNewArray(u32 count, u32 size, u32 pad, MwArrayElemFn ctor, MwArrayElemFn dtor)
{
    char *base = SDK_V3_CHAR_PTR(MW_OperatorNewArray(count * size + pad));

    if (!base)
        return 0;
    if (pad) {
        MW_ARRAY_COOKIE_COUNT(base, pad) = count;
        if (pad >= 8)
            MW_ARRAY_COOKIE_SIZE(base, pad) = size;
    }
    if (ctor) {
        char *cursor = base + pad;
        try {
            for (; count; count--) {
                ctor(cursor);
                cursor += size;
            }
        } catch (...) {
            if (dtor)
                MW_DestroyArrayRange(base + pad, cursor, size, dtor);
            MW_OperatorDeleteArray(base);
            throw;
        }
    }
    return base + pad;
}

#ifdef __cplusplus
}
#endif
