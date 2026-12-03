// FUN_0205a298 - readable. matched: src/arm9/FUN_0205a298.c
/* Default ROM archive procedure: locks/unlocks the DS Game Card and rejects write commands. */
#include "psz_nitro_arm_v5.h"

s32 FSi_RomArchiveProc(FSFile *unused_file, s32 command)
{
    switch (command) {
    case FS_COMMAND_ACTIVATE:
        CARD_LockRom(N5_U16(g_FsRomLockId));
        return FS_RESULT_SUCCESS;
    case FS_COMMAND_IDLE:
        CARD_UnlockRom(N5_U16(g_FsRomLockId));
        return FS_RESULT_SUCCESS;
    case FS_COMMAND_WRITEFILE:
        return FS_RESULT_UNSUPPORTED;
    default:
        return FS_RESULT_PROC_UNKNOWN;
    }
}
