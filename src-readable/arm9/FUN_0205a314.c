// FUN_0205a314 - readable. matched: src/arm9/FUN_0205a314.c
/* Initialize the built-in "rom" NitroFS archive using ROM header FNT/FAT descriptors or clone-boot stubs. */
#include "psz_arm_tail_v1.h"

void FSi_InitRom(int default_dma_no)
{
    At1FsBootRomInfo *boot_info;
    u32 fnt_off;
    u32 fat_off;

    g_FsRomInitWork.default_dma_no = default_dma_no;
    g_FsRomInitWork.lock_id = OS_GetLockID();
    g_FsRomInitWork.ovt9_offset = 0;
    g_FsRomInitWork.ovt9_len = 0;
    g_FsRomInitWork.ovt7_offset = 0;
    g_FsRomInitWork.ovt7_len = 0;
    CARD_Init();
    FS_InitArchive(g_FsRomArchive);
    FS_RegisterArchiveName(g_FsRomArchive, g_FsRomName, FS_ROM_ARCHIVE_NAME_LEN);
    boot_info = &g_FsBootRomInfo;
    if (boot_info->boot_type == 2) {
        g_FsRomInitWork.ovt9_offset = -1;
        g_FsRomInitWork.ovt9_len = 0;
        g_FsRomInitWork.ovt7_offset = -1;
        g_FsRomInitWork.ovt7_len = 0;
        FS_SetArchiveProc(g_FsRomArchive, FSi_RomEmptyProc, -1);
        FS_LoadArchive(g_FsRomArchive, 0, 0, 0, 0, 0, FSi_RomEmptyReadCallback, FSi_RomWriteCallback);
        return;
    }
    FS_SetArchiveProc(g_FsRomArchive, FSi_RomArchiveProc, FS_ROM_PROC_MASK);
    fnt_off = boot_info->fnt_offset;
    if (fnt_off != 0xffffffffu && fnt_off) {
        fat_off = boot_info->fat_offset;
        if (fat_off != 0xffffffffu && fat_off)
            FS_LoadArchive(g_FsRomArchive, 0, fat_off, boot_info->fat_size, fnt_off,
                           boot_info->fnt_size, FSi_RomReadCallback, FSi_RomWriteCallback);
    }
}
