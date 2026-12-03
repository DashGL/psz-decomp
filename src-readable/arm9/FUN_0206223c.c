// FUN_0206223c - readable. matched: src/arm9/FUN_0206223c.c
/* Append a Multiboot game-info node to the tail of the registered game list. */
#include "psz_nitro_arm_v3.h"

void MBi_AppendGameInfoNode(MBGameInfoNode *entry)
{
    MBGameInfoNode *cursor = g_MbGameInfoWork.list_head;
    if (!cursor)
        g_MbGameInfoWork.list_head = entry;
    else {
        while (cursor->next)
            cursor = cursor->next;
        cursor->next = entry;
    }
    entry->next = 0;
}
