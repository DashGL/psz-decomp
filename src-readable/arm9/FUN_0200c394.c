// FUN_0200c394 - readable. matched: src/arm9/FUN_0200c394.c
/* Construct count array elements in place, destroying constructed prefix via dtor if ctor throws. */
#include <psz_sdk_arm_v3.h>

#ifdef __cplusplus
extern "C" {
#endif

void MW_ConstructArray(void *ptr, u32 count, u32 size, MwArrayElemFn ctor, MwArrayElemFn dtor)
{
    if (ctor) {
        if (dtor) {
            char *cursor = SDK_V3_CHAR_PTR(ptr);
            try {
                for (; count; count--) {
                    ctor(cursor);
                    cursor += size;
                }
            } catch (...) {
                MW_DestroyArrayRange(ptr, cursor, size, dtor);
                throw;
            }
        } else {
            char *cursor = SDK_V3_CHAR_PTR(ptr);
            for (; count; count--) {
                ctor(cursor);
                cursor += size;
            }
        }
    }
}

#ifdef __cplusplus
}
#endif
