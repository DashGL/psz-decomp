// FUN_0205994c - readable. matched: src/arm9/FUN_0205994c.c
/* Preload an archive's FAT and FNT tables into aligned RAM if within limit, returning required byte size. */
#include "psz_arm_tail_v1.h"

u32 FS_LoadArchiveTables(At1FsArchive *arc, u32 mem_addr, u32 mem_limit)
{
    u8 temp_file[0x48];
    u32 required_bytes = AT1_ALIGN32_PLUS32(arc->fat_size + arc->fnt_size);

    if (required_bytes <= mem_limit) {
        u32 aligned_addr = AT1_ALIGN32(mem_addr);
        AT1_FS_InitFile(temp_file);
        if (FS_OpenFileDirect(temp_file, arc, arc->fat_offset, arc->fat_offset + arc->fat_size, -1)) {
            if (AT1_FS_ReadFile(temp_file, aligned_addr, arc->fat_size) < 0)
                AT1_MI_FILL8_ADDR(aligned_addr, 0, arc->fat_size);
            AT1_FS_CloseFile(temp_file);
        }
        arc->fat_offset = aligned_addr;
        aligned_addr += arc->fat_size;
        if (FS_OpenFileDirect(temp_file, arc, arc->fnt_offset, arc->fnt_offset + arc->fnt_size, -1)) {
            if (AT1_FS_ReadFile(temp_file, aligned_addr, arc->fnt_size) < 0)
                AT1_MI_FILL8_ADDR(aligned_addr, 0, arc->fnt_size);
            AT1_FS_CloseFile(temp_file);
        }
        arc->fnt_offset = aligned_addr;
        arc->load_mem = mem_addr;
        arc->table_func = AT1_FN_PTR(FSi_ReadTableFromMem);
        arc->flags |= FS_ARCHIVE_FLAG_TABLE_LOAD;
    }
    return required_bytes;
}
