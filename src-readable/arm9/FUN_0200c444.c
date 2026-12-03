// FUN_0200c444 - readable. matched: src/arm9/FUN_0200c444.c
/* Reverse-destroy count array elements, finishing remaining elements on throw and rethrowing. */
#include <psz_sdk_arm_v3.h>

#ifdef __cplusplus
extern "C" {
#endif

void MW_DestroyArray(void *ptr, u32 count, u32 size, MwArrayElemFn dtor)
{
    if (dtor) {
        char *cursor = SDK_V3_CHAR_PTR(ptr) + count * size;
        try {
            for (; count; count--) {
                cursor -= size;
                dtor(cursor);
            }
        } catch (...) {
            try {
                for (count--; count; count--) {
                    cursor -= size;
                    dtor(cursor);
                }
            } catch (...) { MW_Terminate(); }
            throw;
        }
    }
}

#ifdef __cplusplus
}
#endif
