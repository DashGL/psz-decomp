// FUN_020504a4 - readable. matched: src/arm9/FUN_020504a4.c
/* Return pointer to the index-th 14-byte StageObjectResHandles in bank, or NULL. */
#include <psz_object.h>

StageObjectResHandles *StageObjectBank_GetHandles(StageObjectBank *bank, u32 index)
{
    StageObjectResHandles *handles = bank->handles;

    if (handles && index < bank->count)
        return &handles[index];
    return 0;
}
