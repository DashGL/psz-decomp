// FUN_020525b8 - readable. matched: src/arm9/FUN_020525b8.c
/* Copy the field spawn record matching the requested slot ID into the caller's output struct. */
#include <psz_gameplay_v5.h>

s32 FieldSpawnTable_CopyEntryById(FieldSpawnTable *table, u32 slot_id, FieldSpawnRecord *out_rec)
{
    s32 entry_idx;
    s32 total = table->record_count;

    if (slot_id < GP5_AS_U32(total)) {
        for (entry_idx = 0; entry_idx < total; entry_idx++) {
            if (slot_id == table->record_ids[entry_idx]) {
                FieldSpawnRecord *src_rec = table->records[entry_idx];
                if (src_rec) {
                    out_rec->header_bytes[0] = src_rec->header_bytes[0];
                    out_rec->header_bytes[1] = src_rec->header_bytes[1];
                    out_rec->header_bytes[2] = src_rec->header_bytes[2];
                    out_rec->header_bytes[3] = src_rec->header_bytes[3];
                    out_rec->head_pair = src_rec->head_pair;
                    out_rec->body_block = src_rec->body_block;
                    out_rec->param_a = src_rec->param_a;
                    out_rec->param_b = src_rec->param_b;
                    out_rec->param_c = src_rec->param_c;
                    out_rec->tail_pair = src_rec->tail_pair;
                    return 1;
                }
            }
        }
    }
    return 0;
}
