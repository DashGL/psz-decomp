// FUN_02033378 - readable. matched: src/arm9/FUN_02033378.c
/* Copy a 16-byte stage effect entry (tag, type, and parameter pair) and return dst_entry. */
#include <psz_stage_col.h>

StageEffectEntry *StageEffectEntry_Copy(StageEffectEntry *dst_entry, const StageEffectEntry *src_entry)
{
    dst_entry->tag = src_entry->tag;
    dst_entry->type = src_entry->type;
    dst_entry->params = src_entry->params;
    return dst_entry;
}
