// FUN_0200c4d4 - readable. matched: src/arm9/FUN_0200c4d4.c
/* Reverse-destroy count array elements, invoking terminate if any destructor throws. */
#include <psz_sdk_arm_v3.h>

#ifdef __cplusplus
extern "C" {
#endif

void MW_DestroyArrayTerminate(void *ptr, u32 count, u32 size, MwArrayElemFn dtor)
{
    if (dtor) {
        char *cursor = SDK_V3_CHAR_PTR(ptr) + count * size;
        try {
            for (; count; count--) {
                cursor -= size;
                dtor(cursor);
            }
        } catch (...) { MW_Terminate(); }
    }
}

#ifdef __cplusplus
}
#endif
