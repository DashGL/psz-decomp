// FUN_020afe0c - readable. matched: src/arm9/FUN_020afe0c.c
/* Open the shared ZARC archive and extract all 28 entries sequentially into the caller's output buffer. */
#include <psz_ui_v7.h>

#ifdef __cplusplus
extern "C" {
#endif

void ZarcTable_ExtractAll(u8 **out_ptrs, u8 *dst_buf, u32 buf_size)
{
    u32 write_off;
    u32 entry_idx;
    u8 *zarc_obj;

    if (dst_buf) {
        zarc_obj = UIV7_AS_PTR(u8, psz_new(ZARC_ARCHIVE_SIZE));
        if (zarc_obj)
            zarc_obj = UIV7_AS_PTR(u8, ZARC_Open(zarc_obj, g_ZarcTablePath));
        if (zarc_obj) {
            write_off = 0;
            for (entry_idx = 0; entry_idx < ZARC_TABLE_ENTRY_COUNT; entry_idx++) {
                s32 entry_len;
                out_ptrs[entry_idx] = 0;
                entry_len = ZARC_GetEntrySize(zarc_obj, entry_idx);
                if (entry_len > 0 && write_off + entry_len < buf_size) {
                    out_ptrs[entry_idx] = dst_buf + write_off;
                    ZARC_ReadEntrySync(UIV7_AS_PTR(ZARCArchive, zarc_obj), entry_idx, out_ptrs[entry_idx]);
                    write_off += entry_len;
                }
            }
            if (zarc_obj)
                delete UIV7_AS_PTR(ZarcArchiveDeletable, zarc_obj);
        }
    }
}

#ifdef __cplusplus
}
#endif
