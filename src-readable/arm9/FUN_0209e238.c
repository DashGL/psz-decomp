// FUN_0209e238 - readable. matched: src/arm9/FUN_0209e238.c
/* Copy a string entry from an indexed string archive into a caller buffer, NUL-terminating on truncation. */
#include <psz_ui_v5.h>

s32 StringArchive_CopyEntry(StringArchive *arc, char *out_buf, s32 buf_cap, u32 group_idx, s32 entry_idx)
{
    if (arc->group_bases && out_buf) {
        s32 flat_idx = arc->group_bases[group_idx];
        s32 start_off, byte_len;

        flat_idx += entry_idx;
        start_off = arc->str_offsets[flat_idx];
        byte_len = arc->str_offsets[flat_idx + 1] - start_off;
        if (byte_len <= 0)
            return 0;
        if (byte_len < buf_cap)
            Mem_CopyBytes(out_buf, arc->str_pool + start_off, byte_len);
        else {
            Mem_CopyBytes(out_buf, arc->str_pool + start_off, buf_cap);
            out_buf[buf_cap - 1] = 0;
        }
        return 1;
    }
    return 0;
}
