// FUN_0200efc0 - readable. matched: src/arm9/FUN_0200efc0.c
/* Copy the NitroFS file ID of the currently active sound archive to the caller's output struct. */
#include <psz_sdk_arm.h>

void NNS_SndArcGetFileId(NnsSndArcFileId *out_file_id)
{
    *out_file_id = g_NnsSndArcCurrent->file_id;
}
