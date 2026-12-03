// FUN_02062104 - readable. matched: src/arm9/FUN_02062104.c
/* Load a 512-byte Multiboot icon character file or 32-byte palette file from FS into MBGameInfo. */
#include "psz_nitro_arm_v5.h"

s32 MBi_LoadIconFile(const char *path, u8 *dst_base, s32 is_char_data)
{
    s32 expect_bytes = is_char_data ? MB_ICON_CHAR_BYTES : MB_ICON_PLTT_BYTES;
    FSFile icon_file;
    if (is_char_data)
        dst_base += MB_ICON_PLTT_BYTES;
    if (!path)
        return 0;
    FS_InitFile(&icon_file);
    if (!FS_OpenFile(&icon_file, path))
        return 0;
    if (expect_bytes != N5_S32(N5_FS_FILE_REC(&icon_file)->prop.file.bottom - N5_FS_FILE_REC(&icon_file)->prop.file.top)) {
        FS_CloseFile(&icon_file);
        return 0;
    }
    FS_ReadFile(&icon_file, dst_base, expect_bytes);
    FS_CloseFile(&icon_file);
    return 1;
}
