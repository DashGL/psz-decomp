// FUN_0208011c - readable. matched: src/arm9/FUN_0208011c.c
/* Run the alternate status attachment sync and apply the updated transform when non-null. */
#include <psz_gameplay_v2.h>

void StatusAttach_SyncAltAndApply(StatusAttachObj *attach)
{
    if (attach) {
        Gp2_StatusAttachSyncAlt(attach);
        Gp2_StatusAttachApply(attach);
    }
}
