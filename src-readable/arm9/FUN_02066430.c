// FUN_02066430 - readable. matched: src/arm9/FUN_02066430.c
/* Insert an OSThread into the global thread list sorted by ascending priority. */
#include <psz_nitro_arm_v2.h>

void OSi_InsertThreadToList(OSThread *thread)
{
    OSThread *cursor = g_OSThreadInfo.list;
    OSThread *prev_thread = 0;

    while (cursor && cursor->priority < thread->priority) {
        prev_thread = cursor;
        cursor = cursor->next;
    }

    if (!prev_thread) {
        thread->next = g_OSThreadInfo.list;
        g_OSThreadInfo.list = thread;
    } else {
        thread->next = prev_thread->next;
        prev_thread->next = thread;
    }
}
