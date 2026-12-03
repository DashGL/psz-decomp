// FUN_020058ac - readable. matched: src/arm9/FUN_020058ac.c
/* Query or set a stdio stream's byte/wide orientation mode (fwide). */
#include <psz_sdk_arm_v3.h>

s32 MSL_FileSetOrientation(MslFile *file, s32 mode)
{
    s32 orientation;

    if (!file || !file->mode.io_mode)
        return 0;
    switch (file->mode.orientation) {
    case MSL_FILE_ORIENT_UNSET:
        if (mode > 0)
            file->mode.orientation = MSL_FILE_ORIENT_WIDE;
        else if (mode < 0)
            file->mode.orientation = MSL_FILE_ORIENT_BYTE;
        orientation = mode;
        break;
    case MSL_FILE_ORIENT_BYTE:
        orientation = -1;
        break;
    case MSL_FILE_ORIENT_WIDE:
        orientation = 1;
        break;
    }
    return orientation;
}
