// FUN_02069dec - readable. matched: src/arm9/FUN_02069dec.c
/* Flush pending sound commands and block until ARM7 finishes processing up to target_tag. */
#include <psz_nns_g3d.h>

void SND_WaitForCommandProc(u32 target_tag)
{
    if (SND_IsFinishedCommandTag(target_tag))
        return;
    while (SND_RecvCommandReply(0)) {}
    if (SND_IsFinishedCommandTag(target_tag))
        return;
    SND_SendCommandPxi();
    if (SND_IsFinishedCommandTag(target_tag))
        return;
    do
        SND_RecvCommandReply(1);
    while (!SND_IsFinishedCommandTag(target_tag));
}
