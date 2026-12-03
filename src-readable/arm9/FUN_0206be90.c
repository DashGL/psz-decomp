// FUN_0206be90 - readable. matched: src/arm9/FUN_0206be90.c
/* Traverse a singly-linked list of PMSleepCallbackInfo nodes and invoke each callback in order. */
#include <psz_nitro_arm_v2.h>

void PMi_ExecuteCallbackList(PMSleepCallbackInfo *info)
{
    while (info) {
        info->callback(info->arg);
        info = info->next;
    }
}
