// FUN_0205a160 - readable. matched: src/arm9/FUN_0205a160.c
/* Move the current file read position relative to SET, CUR, or END, clamped to file bounds. */
#include "psz_nitro_arm_v3.h"

int FS_SeekFile(FSFile *file, s32 offset, int origin)
{
    FSFileImpl *impl = FS_FILE_IMPL(file);
    s32 lower_bound;
    s32 upper_bound;

    switch (origin) {
    case FS_SEEK_SET:
        offset += impl->prop_top;
        break;
    case FS_SEEK_CUR:
        offset += impl->prop_pos;
        break;
    case FS_SEEK_END:
        offset += impl->prop_bottom;
        break;
    default:
        return FALSE;
    }
    lower_bound = impl->prop_top;
    if (offset < lower_bound)
        offset = lower_bound;
    upper_bound = impl->prop_bottom;
    if (offset > upper_bound)
        offset = upper_bound;
    impl->prop_pos = offset;
    return TRUE;
}
