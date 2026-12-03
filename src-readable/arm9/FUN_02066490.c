// FUN_02066490 - readable. matched: src/arm9/FUN_02066490.c
/* Unlink an OSThread from the global priority-sorted thread list. */
#include <psz_nitro_arm_v2.h>

void OSi_RemoveThreadFromList(OSThread *thread)
{
    OSThread *cursor = g_OSThreadInfo.list;
    OSThread *prev_thread = 0;

    while (cursor && cursor != thread) {
        prev_thread = cursor;
        cursor = cursor->next;
    }

    if (!prev_thread)
        g_OSThreadInfo.list = thread->next;
    else
        prev_thread->next = thread->next;
}
