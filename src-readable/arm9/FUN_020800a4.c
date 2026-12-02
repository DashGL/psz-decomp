// FUN_020800a4 - readable. matched: src/arm9/FUN_020800a4.c
/* Sync a status attachment from its party actor and apply the updated transform when non-null. */
#include <psz_gameplay_v2.h>

void StatusAttach_SyncAndApply(StatusAttachObj *attach)
{
    if (attach) {
        StatusAttach_CopyFromParty(attach);
        Gp2_StatusAttachApply(attach);
    }
}
