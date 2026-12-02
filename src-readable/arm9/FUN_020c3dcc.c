// FUN_020c3dcc - readable. matched: src/arm9/FUN_020c3dcc.c
/* Spawn an async ZARC read (or read+decompress) task for entry index into out_buf. */
#include <psz_core.h>

extern void *FUN_020ba918(u32);
extern void *FUN_020ba0bc(void);
extern void *FUN_020ba5c0(void *, FSFile *, void *, u32, u32, u32, u32, ZARCArchive *, void *);
extern void *FUN_020ba518(void *, FSFile *, void *, u32, u32, ZARCArchive *, void *);

u32 ZARC_ReadEntryAsync(void *zarc_ptr, u32 index, void *out_buf, u32 arg)
{
    ZARCArchive *zarc = zarc_ptr;
    ZarcEntry entry;
    void *task;
    void *mgr;

    if (ZARC_FindEntry(zarc, &entry, index)) {
        FS_SeekFile(&zarc->file, entry.offset, FS_SEEK_SET);
        if (entry.unpacked_size) {
            task = FUN_020ba918(0x8c);
            if (task) {
                mgr = FUN_020ba0bc();
                FUN_020ba5c0(task, &zarc->file, out_buf, entry.raw_size, entry.unpacked_size, entry.flags, arg, zarc, mgr);
            }
            return entry.unpacked_size;
        }
        task = FUN_020ba918(0x8c);
        if (task) {
            mgr = FUN_020ba0bc();
            FUN_020ba518(task, &zarc->file, out_buf, entry.raw_size, arg, zarc, mgr);
        }
        return entry.raw_size;
    }
    return ~0u;
}
