// FUN_0200c280 - readable. matched: src/arm9/FUN_0200c280.c
/* Destroy array elements in reverse over [ptr, end), calling terminate if any destructor throws. */
#include <psz_sdk_arm_v3.h>

#ifdef __cplusplus
extern "C" {
#endif

void MW_DestroyArrayRange(void *ptr, void *end, u32 size, MwArrayElemFn dtor)
{
    try {
        while (SDK_V3_CHAR_PTR(end) > SDK_V3_CHAR_PTR(ptr)) {
            end = SDK_V3_CHAR_PTR(end) - size;
            dtor(end);
        }
    } catch (...) { MW_Terminate(); }
}

#ifdef __cplusplus
}
#endif
