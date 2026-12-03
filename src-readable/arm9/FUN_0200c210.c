// FUN_0200c210 - readable. matched: src/arm9/FUN_0200c210.c
/* Invoke every non-null static C++ constructor function pointer in the initializer table. */
#include <psz_sdk_arm_v3.h>

void MW_CallStaticInitializers(void)
{
    MwInitFn *entry = g_MwStaticInitTable;

    while (entry && *entry) {
        (*entry)();
        ++entry;
    }
}
