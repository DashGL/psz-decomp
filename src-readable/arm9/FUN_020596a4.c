// FUN_020596a4 - readable. matched: src/arm9/FUN_020596a4.c
/* Look up a registered FSArchive by packed 3-character name with interrupts disabled. */
#include "psz_nitro_arm_v4.h"

FSArchiveDetail *FS_FindArchive(const char *name, s32 name_len)
{
    u32 packed_key = FSi_StrToPackedName(name, name_len);
    OSIntrMode prev_irq = OS_DisableInterrupts();
    FSArchiveDetail *cursor = g_FsArchiveListHead;
    while (cursor && cursor->packed_name != packed_key)
        cursor = cursor->next;
    OS_RestoreInterrupts(prev_irq);
    return cursor;
}
