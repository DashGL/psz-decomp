// FUN_0205981c - readable. matched: src/arm9/FUN_0205981c.c
/* Bind archive base, FAT/FNT table offsets, and read/write callbacks, marking the archive loaded. */
#include "psz_nitro_arm_v5.h"

s32 FS_LoadArchive(FSArchive *arc, u32 base, u32 fat, u32 fat_size, u32 fnt, u32 fnt_size,
                   s32 (*read_func)(FSArchive *, void *, u32, u32),
                   s32 (*write_func)(FSArchive *, const void *, u32, u32))
{
    arc->base = base;
    arc->fat_size = fat_size;
    arc->fat = arc->fat_bak = fat;
    arc->fnt_size = fnt_size;
    arc->fnt = arc->fnt_bak = fnt;
    arc->read_func = read_func ? read_func : FSi_DefaultReadFunc;
    arc->write_func = write_func ? write_func : FSi_DefaultWriteFunc;
    arc->table_func = arc->read_func;
    arc->load_mem = 0;
    arc->flag |= FS_ARCHIVE_FLAG_LOADED;
    return 1;
}
