// FUN_020c3ca0 - readable. matched: src/arm9/FUN_020c3ca0.c
/* Construct a ZARC archive handle, open its file, validate the header magic, and store table metadata. */
#include <psz_engine_v5.h>

void *ZARC_Open(void *raw_arc, const char *file_path)
{
    ZARCArchive *arc = raw_arc;
    u32 hdr_words[ZARC_HEADER_WORDS];

    arc->vtable = ENG5_TO_PTR(g_ZarcVtbl);
    arc->entry_count = 0;
    arc->table_offset = 0;
    arc->entry_stride = 0;
    FS_InitFile(&arc->file);
    if (FS_OpenFile(&arc->file, file_path)) {
        if (FS_ReadFile(&arc->file, hdr_words, ZARC_HEADER_BYTES) > 0) {
            if (!crt_memcmp(hdr_words, g_ZarcMagic, ZARC_MAGIC_BYTES)) {
                arc->entry_count = hdr_words[4];
                arc->table_offset = hdr_words[3];
                arc->entry_stride = hdr_words[5];
            }
        }
    }
    return arc;
}
