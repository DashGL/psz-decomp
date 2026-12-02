// FUN_02012770 - readable. matched: src/arm9/FUN_02012770.c
/* Resolve a mounted NARC archive file path via NitroFS and return a direct pointer into its image. */
#include <psz_sdk_arm.h>

void *NNS_FndGetArchiveFileByName(const char *file_path)
{
    NnsFsFileInternal fs_file;
    void *file_addr = 0;

    FS_InitFile(SDK_ARM_PTR(&fs_file));
    if (FS_OpenFile(SDK_ARM_PTR(&fs_file), file_path)) {
        NnsFndArchive *arc = fs_file.archive;
        u32 top_offset = fs_file.file_top;
        file_addr = arc->file_image + top_offset;
        FS_CloseFile(SDK_ARM_PTR(&fs_file));
    }
    return file_addr;
}
